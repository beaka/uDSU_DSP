#define __SFR_OFFSET 0
#include <avr/io.h>

#define DSIR    0x01
#define DSDX    0x10
#define DSAL    0x38

#define XMACSS  0x76
#define CLRA    0x80
#define ASRAS   0xF0

; ============================================================================
; extern "C" void uDSU_biquad_cascade_block_asm(
;     int16_t *samples,          // r25:r24 -> saved in r3:r2
;     uint16_t len,              // r23:r22 -> saved in r5:r4
;     BiquadStage *stages,       // r21:r20 -> Y pointer (r29:r28)
;     uint8_t numStages          // r18     -> stage counter in r21
; );
; ============================================================================
.global uDSU_biquad_cascade_block_asm
.func uDSU_biquad_cascade_block_asm
uDSU_biquad_cascade_block_asm:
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

    ; Save interrupt state and disable interrupts for entire cascade
    in   r6, 0x3F
    cli

    ; Preserve base buffer pointer, length, stages pointer, and stage count
    movw r2,  r24           ; r3:r2 = base samples pointer
    movw r4,  r22           ; r5:r4 = len
    movw r28, r20           ; Y (r29:r28) = &stages[0]
    mov  r21, r18           ; r21 = numStages

    ; Constants
    ldi  r18, CLRA          ; 0x80
    ldi  r19, XMACSS        ; 0x76

    ; Guard: exit if len == 0 or numStages == 0
    tst  r21
    breq cascade_done
        ; Guard: exit if len == 0 or numStages == 0
    tst  r21
    breq cascade_done
    mov  r0, r22
    or   r0, r23
    breq cascade_done

stage_loop:
    ; Compute mirrored coefficient address: r7:r6_ptr = Y | 0x2000
    ; (We reuse r28:r29 for stage base, and Z for coeff/state access)
    movw r30, r28           ; Z = &stages[s].coeffs[0]

    ; Load stage state [x1, x2, y1, y2] from offset +10..+17 into r10..r17
    ldd  r10, Y+10          ; x1 low
    ldd  r11, Y+11          ; x1 high
    ldd  r12, Y+12          ; x2 low
    ldd  r13, Y+13          ; x2 high
    ldd  r14, Y+14          ; y1 low
    ldd  r15, Y+15          ; y1 high
    ldd  r16, Y+16          ; y2 low
    ldd  r17, Y+17          ; y2 high

    ; Load stage shift from offset +18 and prepare ASRAS opcode in r20
    ldd  r20, Y+18
    andi r20, 0x0F
    breq stg_shift_zero
    ori  r20, ASRAS
stg_shift_zero:

    ; Reset sample pointer X and sample counter r25:r24 for this stage
    movw r26, r2            ; X = samples
    movw r24, r4            ; r25:r24 = len

sample_loop:
    ; Point Z to mirrored coefficients: (Y | 0x2000)
    movw r30, r28
    ori  r31, 0x20          ; +0x2000 hardware mirror

    ; Clear 32-bit uDSC accumulator
    out  DSIR, r18          ; CLRA

    ; Load x0 = *samples into r23:r22
    ld   r22, X+
    ld   r23, X
    sbiw r26, 1

    ; --- Tap 0: b0 * x0 ---
    out  DSDX, r22
    ldd  r1, Z+2            ; 16-bit load + Z += 2
    out  DSIR, r19

    ; --- Tap 1: b1 * x1 ---
    out  DSDX, r10
    ldd  r1, Z+2
    out  DSIR, r19

    ; --- Tap 2: b2 * x2 ---
    out  DSDX, r12
    ldd  r1, Z+2
    out  DSIR, r19

    ; Rotate X history
    movw r12, r10
    movw r10, r22

    ; --- Tap 3: (-a1) * y1 ---
    out  DSDX, r14
    ldd  r1, Z+2
    out  DSIR, r19

    ; --- Tap 4: (-a2) * y2 ---
    out  DSDX, r16
    ldd  r1, Z+2
    out  DSIR, r19

    ; Arithmetic shift right
    tst  r20
    breq stg_skip_shift
    out  DSIR, r20
    nop
stg_skip_shift:

    ; Read y0 from DSAL and store in-place to samples[i]
    in   r22, DSAL
    st   X+, r22
    st   X+, r23

    ; Rotate Y history
    movw r16, r14
    movw r14, r22

    ; Next sample
    sbiw r24, 1
    brne sample_loop

    ; Save updated stage state [x1, x2, y1, y2] back to Y+10..Y+17
    std  Y+10, r10
    std  Y+11, r11
    std  Y+12, r12
    std  Y+13, r13
    std  Y+14, r14
    std  Y+15, r15
    std  Y+16, r16
    std  Y+17, r17

    ; Advance Y to next 20-byte BiquadStage struct
    adiw r28, 20

    ; Next stage
    dec  r21
    brne stage_loop

cascade_done:
    out  0x3F, r6           ; Restore SREG / interrupts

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
