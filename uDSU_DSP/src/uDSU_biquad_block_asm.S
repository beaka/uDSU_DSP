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
; extern "C" void uDSU_biquad_block_asm(
;     int16_t *samples,          // r25:r24 -> moved to X (r27:r26)
;     uint16_t len,              // r23:r22 -> moved to r25:r24 (valid for sbiw!)
;     uint16_t coeffs_mirrored,  // r21:r20 -> moved to r5:r4
;     int16_t *state,            // r19:r18 -> moved to r7:r6 (holds [x1, x2, y1, y2])
;     uint8_t shift              // r16     -> masked into r20
; );
; ============================================================================
.global uDSU_biquad_block_asm
.func uDSU_biquad_block_asm
uDSU_biquad_block_asm:
    push r2
    push r3
    push r4
    push r5
    push r6
    push r7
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
    in   r2, 0x3F
    cli

        ; Set up persistent registers
    movw r26, r24           ; X (r27:r26) = samples buffer pointer
    movw r24, r22           ; r25:r24 = len (supports sbiw!)
    movw r4,  r20           ; r5:r4 = coeffs_mirrored (_coeffs | 0x2000)
    movw r6,  r18           ; r7:r6 = state pointer [x1, x2, y1, y2]  <-- THE ONLY FIX NEEDED!


        ; 1. Read shift argument from r16 into r20 BEFORE loading state into r10..r17!
    ldi  r18, CLRA          ; 0x80
    ldi  r19, XMACSS        ; 0x76
    mov  r20, r16           ; Copy shift argument (in r16) into r20
    andi r20, 0x0F          ; r20 = shift (0..15)
    breq bq_shift_zero
    ori  r20, ASRAS         ; r20 = (ASRAS | shift) when shift > 0
bq_shift_zero:

    ; 2. Now safely load filter state [x1, x2, y1, y2] into r10..r17
    movw r30, r6            ; Z = &state
    ld   r10, Z+            ; r11:r10 = x1
    ld   r11, Z+
    ld   r12, Z+            ; r13:r12 = x2
    ld   r13, Z+
    ld   r14, Z+            ; r15:r14 = y1
    ld   r15, Z+
    ld   r16, Z+            ; r17:r16 = y2
    ld   r17, Z+

    ; Check if len == 0
    sbiw r24, 0
    breq biquad_done

biquad_loop:
    ; Point Z to start of mirrored coefficients (_coeffs | 0x2000)
    movw r30, r4            ; 1 cycle

    ; Clear 32-bit uDSC accumulator
    out  DSIR, r18          ; CLRA (1 cycle)

    ; Load current input sample x0 = *samples into r23:r22 (without advancing X yet)
    ld   r22, X+            ; 2 cycles
    ld   r23, X             ; 2 cycles (r23:r22 = x0)
    sbiw r26, 1             ; 2 cycles (restore X to samples[i])

    ; --- Tap 0: b0 * x0 ---
    out  DSDX, r22          ; 1 cycle: load 16-bit x0 into DSDX
    ldd  r1, Z+2            ; 1 cycle: load 16-bit b0 into DSDY via +0x2000, Z += 2
    out  DSIR, r19          ; 1 cycle: XMACSS

    ; --- Tap 1: b1 * x1 ---
    out  DSDX, r10          ; 1 cycle: load 16-bit x1 into DSDX
    ldd  r1, Z+2            ; 1 cycle: load 16-bit b1 into DSDY, Z += 2
    out  DSIR, r19          ; 1 cycle: XMACSS

    ; --- Tap 2: b2 * x2 ---
    out  DSDX, r12          ; 1 cycle: load 16-bit x2 into DSDX
    ldd  r1, Z+2            ; 1 cycle: load 16-bit b2 into DSDY, Z += 2
    out  DSIR, r19          ; 1 cycle: XMACSS

    ; Rotate X history now (2 cycles) so r23:r22 is free for 16-bit IN DSAL!
    movw r12, r10           ; x2 = x1
    movw r10, r22           ; x1 = x0

    ; --- Tap 3: (-a1) * y1 ---
    out  DSDX, r14          ; 1 cycle: load 16-bit y1 into DSDX
    ldd  r1, Z+2            ; 1 cycle: load 16-bit -a1 into DSDY, Z += 2
    out  DSIR, r19          ; 1 cycle: XMACSS

    ; --- Tap 4: (-a2) * y2 ---
    out  DSDX, r16          ; 1 cycle: load 16-bit y2 into DSDX
    ldd  r1, Z+2            ; 1 cycle: load 16-bit -a2 into DSDY, Z += 2
    out  DSIR, r19          ; 1 cycle: XMACSS


    ; --- Arithmetic Shift Right by shiftAmount (skip if shift == 0) ---
    tst  r20
    breq bq_skip_shift
    out  DSIR, r20          ; 1 cycle: ASRAS | shift
    nop                     ; 1 cycle: settle before DSAL read
bq_skip_shift:

    ; Read 16-bit result y0 from DSAL into r23:r22 (proven 16-bit pair!)
    in   r22, DSAL          ; 1 cycle: r23:r22 = y0

    ; Write y0 back to samples[i] and advance X pointer by 2 bytes
    st   X+, r22            ; 2 cycles
    st   X+, r23            ; 2 cycles

    ; Rotate Y history states in registers (2 cycles)
    movw r16, r14           ; y2 = y1
    movw r14, r22           ; y1 = y0

    ; Loop control
    sbiw r24, 1             ; 2 cycles: len--
    brne biquad_loop        ; 2 cycles


biquad_done:
    ; Write updated filter state [x1, x2, y1, y2] back to SRAM state[4]
    movw r30, r6            ; Z = &state
    st   Z+, r10
    st   Z+, r11
    st   Z+, r12
    st   Z+, r13
    st   Z+, r14
    st   Z+, r15
    st   Z+, r16
    st   Z+, r17

    ; Restore interrupts
    out  0x3F, r2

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
    pop  r7
    pop  r6
    pop  r5
    pop  r4
    pop  r3
    pop  r2
    clr  r1
    ret
.endfunc
