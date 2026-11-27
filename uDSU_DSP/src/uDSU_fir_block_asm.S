#define __SFR_OFFSET 0
#include <avr/io.h>

#define DSCS    0x00
#define DSIR    0x01
#define DSDX    0x10
#define DSDY    0x11
#define DSAL    0x38
#define DSAH    0x39

#define XMACSS  0x76
#define CLRA    0x80
#define ASRAS   0xF0

; ============================================================================
; extern "C" uint8_t uDSU_fir_block_asm(
;     int16_t *samples,          // r25:r24 -> moved to X (r27:r26)
;     uint16_t len,              // r23:r22 -> moved to r25:r24 (valid for sbiw!)
;     uint16_t coeffs_mirrored,  // r21:r20 -> moved to r5:r4
;     int16_t *history,          // r19:r18 -> moved to r7:r6
;     uint8_t numTaps,           // r16     -> stays in r16
;     uint8_t head,              // r14     -> stays in r14
;     uint8_t shift              // r12     -> masked into r20
; );
; Returns: updated _head index in r24
; ============================================================================
.global uDSU_fir_block_asm
.func uDSU_fir_block_asm
uDSU_fir_block_asm:
    push r2
    push r3
    push r4
    push r5
    push r6
    push r7
    push r8
    push r9
    push r10
    push r11
    push r12
    push r13
    push r14
    push r15
    push r16
    push r17
    push r28
    push r29

    ; Save interrupt state and disable interrupts once for the entire block
    in   r2, 0x3F ; _SFR_IO_ADDR(SREG)
    ;cli

    ; Set up persistent registers across the sample loop:
    movw r26, r24           ; X (r27:r26) = samples buffer pointer
    movw r24, r22           ; r25:r24 = len (supports sbiw!)
    movw r4,  r20           ; r5:r4 = coeffs_mirrored (_coeffs | 0x2000)
    movw r6,  r18           ; r7:r6 = normal SRAM base address of _history

    ; Precompute byte offset for mirrored double-write: r9:r8 = numTaps * 2
    mov  r8,  r16           ; r8 = numTaps
    clr  r9
    lsl  r8                 ; r9:r8 = numTaps * 2
    rol  r9

    ; Preload DSIR opcodes into upper registers (r16..r31)
    ldi  r18, CLRA          ; 0x80
    ldi  r19, XMACSS        ; 0x76
    mov  r20, r12           ; Copy shift into r20
    andi r20, 0x0F          ; r20 = shift (0..15). If 0, Z flag is set!
    breq shift_is_zero
    ori  r20, ASRAS         ; r20 = (ASRAS | shift) when shift > 0
shift_is_zero:

    ; Check if len == 0
    sbiw r24, 0             ; Valid on r25:r24!
    breq fir_block_done

fir_sample_loop:
    ; 1. Decrement circular buffer pointer: head = (head == 0) ? (numTaps - 1) : (head - 1)
    tst  r14
    brne head_dec
    mov  r14, r16           ; head = numTaps
head_dec:
    dec  r14                ; head--

    ; 2. Compute byte address of &_history[head] in normal SRAM
    mov  r30, r14           ; r30 = head
    clr  r31
    lsl  r30                ; r31:r30 = head * 2
    rol  r31
    add  r30, r6            ; Z = &_history[head] (normal SRAM)
    adc  r31, r7

    ; 3. Read next input sample x0 = *samples into r23:r22 (without advancing X yet)
    ld   r22, X+            ; Low byte, X++
    ld   r23, X             ; High byte (X now points to samples[i] + 1)
    sbiw r26, 1             ; Restore X to start of samples[i]

    ; 4. Mirrored double-write into _history[head] and _history[head + numTaps]
    st   Z+,  r22           ; _history[head] low byte, Z++
    st   Z,   r23           ; _history[head] high byte
    sbiw r30, 1             ; Restore Z = &_history[head]

    add  r30, r8            ; Z = &_history[head + numTaps]
    adc  r31, r9
    st   Z+,  r22           ; _history[head + numTaps] low byte, Z++
    st   Z,   r23           ; _history[head + numTaps] high byte
    sbiw r30, 1             ; Restore Z = &_history[head + numTaps]

    ; 5. Convert Z back to &_history[head] and remap to +0x2000 uDSC window
    sub  r30, r8            ; Z = &_history[head]
    sbc  r31, r9
    ori  r31, 0x20          ; Z = (&_history[head]) | 0x2000 (16-bit uDSC window)

    ; 6. Load Y (r29:r28) with coeffs_mirrored (_coeffs | 0x2000)
    movw r28, r4

    ; 7. Clear accumulator and execute 4x unrolled hardware MAC loop
    out  DSIR, r18          ; CLRA (1 cycle)

    mov  r21, r16           ; r21 = numTaps
    lsr  r21                ; r21 = numTaps / 2
    lsr  r21                ; r21 = numTaps / 4
    breq fir_rem_setup

fir_mac_4x_loop:
    ldd  r0, Z+2            ; Sample +0 -> DSDX, Z += 2
    ldd  r1, Y+2            ; Coeff  +0 -> DSDY, Y += 2
    out  DSIR, r19          ; XMACSS

    ldd  r0, Z+2            ; Sample +1 -> DSDX, Z += 2
    ldd  r1, Y+2            ; Coeff  +1 -> DSDY, Y += 2
    out  DSIR, r19          ; XMACSS

    ldd  r0, Z+2            ; Sample +2 -> DSDX, Z += 2
    ldd  r1, Y+2            ; Coeff  +2 -> DSDY, Y += 2
    out  DSIR, r19          ; XMACSS

    ldd  r0, Z+2            ; Sample +3 -> DSDX, Z += 2
    ldd  r1, Y+2            ; Coeff  +3 -> DSDY, Y += 2
    out  DSIR, r19          ; XMACSS

    dec  r21
    brne fir_mac_4x_loop

fir_rem_setup:
    mov  r21, r16           ; r21 = numTaps
    andi r21, 0x03          ; r21 = numTaps % 4
    breq fir_mac_done

fir_rem_loop:
    ldd  r0, Z+2
    ldd  r1, Y+2
    out  DSIR, r19
    dec  r21
    brne fir_rem_loop

fir_mac_done:
    ; 8. Arithmetic shift right in hardware (skip if r20 == 0!)
    tst  r20
    breq skip_shift
    out  DSIR, r20          ; Execute ASRAS (1 cycle)
    nop                     ; Required 1-cycle settle before reading DSAL
skip_shift:

    ; 9. Read 16-bit result from DSAL into r23:r22 and store back to *samples++
    ;in   r22, DSAL          ; Reads 16-bit pair r23:r22 from DSAL in 1 cycle
    in   r22, DSAL          ; Read low byte of result from DSAL
    ;in   r23, DSAH          ; Read high byte of result from DSAH
    st   X+,  r22           ; Write low byte and increment X
    st   X+,  r23           ; Write high byte and increment X

    ; 10. Advance outer sample loop
    sbiw r24, 1             ; len-- (valid on r25:r24!)
    brne fir_sample_loop

fir_block_done:
    ; Restore interrupts
    ;out  0x3F, r2           ; Restore SREG (I/O address 0x3F) ;out  _SFR_IO_ADDR(SREG), r2

    ; Move updated head (r14) into return register r24
    mov  r24, r14

    pop  r29
    pop  r28
    pop  r17
    pop  r16
    pop  r15
    pop  r14
    pop  r13
    pop  r12
    pop  r11
    pop  r10
    pop  r9
    pop  r8
    pop  r7
    pop  r6
    pop  r5
    pop  r4
    pop  r3
    pop  r2
    clr  r1                 ; Clear __zero_reg__ (r1) before returning to C/C++ ;clr  __zero_reg__
    ret
.endfunc
