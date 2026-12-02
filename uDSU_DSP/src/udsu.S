// ============================================================================
//  Final Patched lgt8xp uDSU Assembly Library (Garbage-Collectible Sections)
// ============================================================================

#include <avr/io.h>

// DSCS - Control Status Register see "Register Definitions" section
// DSIR - Arithmetic Instruction Register
// DSSD - DA Saturation Operation Register
// DSDX - Operand Register DSDX
// DSDY - Operand Register DSDY
// DSAL - Least Significant 16 bits of DA
// DSAH - Most Significant 16 bits of DA

// address for IN/OUT - FAST IO mapping
#define	DSCS	0x00 
#define	DSIR	0x01 
#define	DSSD	0x02 
#define	DSDX	0x10 
#define	DSDY	0x11 
#define	DSAL	0x38
#define	DSAH	0x39

// address for LD/ST - normal LD/ST mapping
#define	LS_DSCS	0x20
#define	LS_DSIR	0x21
#define	LS_DSSD	0x22
#define	LS_DSDX	0x30
#define	LS_DSDY	0x31
#define	LS_DSAL	0x58
#define	LS_DSAH	0x59

#define	XADD	0x05	
#define	XADS	0x25	
#define	XSUB	0x01	
#define	XSBS	0x21	
#define	MVY		0x1d	
#define	MVNY	0x19	
#define	MVNYS	0x39	
#define	ADAY	0x17	
#define	ADAYS	0x37	
#define	SBAY	0x13	
#define	SBAYS	0x33	

#define	XMULUU	0x44	
#define	XMULUS	0x54	
#define	XMULSU	0x64	
#define	XMULSS	0x74	

#define	XMNLUU	0x40	
#define	XMNLUS	0x50	
#define	XMNLSU	0x60	
#define	XMNLSS	0x70	

#define	FXMULUU	0x4c	
#define	FXMULUS	0x5c	
#define	FXMULSU	0x6c	
#define	FXMULSS	0x7c	

#define	FXMNLUU	0x48	
#define	FXMNLUS	0x58	
#define	FXMNLSU	0x68	
#define	FXMNLSS	0x78	
#define	XMACUU	0x46	
#define	XMACUS	0x56	
#define	XMACSU	0x66	
#define	XMACSS	0x76	

#define	SMACUU	0x47	
#define	SMACUS	0x57	
#define	SMACSU	0x67	
#define	SMACSS	0x77	

#define	FXMACUU	0x4e	
#define	FXMACUS	0x5e	
#define	FXMACSU	0x6e	
#define	FXMACSS	0x7e	

#define	FSMACUU	0x4f	
#define	FSMACUS	0x5f	
#define	FSMACSU	0x6f	
#define	FSMACSS	0x7f	

#define	XMSCUU	0x42	
#define	XMSCUS	0x52	
#define	XMSCSU	0x62	
#define	XMSCSS	0x72	

#define	SMSCUU	0x43	
#define	SMSCUS	0x53	
#define	SMSCSU	0x63	
#define	SMSCSS	0x73	

#define	FMSCUU	0x4a	
#define	FMSCUS	0x5a	
#define	FMSCSU	0x6a	
#define	FMSCSS	0x7a	

#define	FSMSCUU	0x4b	
#define	FSMSCUS	0x5b	
#define	FSMSCSU	0x6b	
#define	FSMSCSS	0x7b	

#define CLRA	0x80	
#define NEGA	0x84	
#define NEGAS	0x85	
#define USQX	0x88	
#define SSQX	0x89	
#define USQY	0x8a	
#define SSQY	0x8b	
#define ABSA	0xa0	
#define XDIVA	0xb0	
#define XDIVR	0xb1	

#define ASLA	0xc0	
#define ASRA	0xd0	
#define ASRAS	0xf0	

; ============================================================================
; Math & Trig Functions
; ============================================================================

; uint16_t dsu_mag(int16_t i, int16_t q)
.section .text.dsu_mag, "ax", @progbits
.global dsu_mag
dsu_mag:
out   DSDX, r24
ldi   r20, SSQX
out   DSIR, r20
nop

out   DSDX, r22
out   DSDY, r22
ldi   r20, SMACSS
out   DSIR, r20
nop
nop

in    r22, DSAL
in    r24, DSAH

clr   r18
clr   r19
clr   r20
clr   r21
ldi   r26, 16
1:
lsl   r22
rol   r23
rol   r24
rol   r25
rol   r20
rol   r21

lsl   r22
rol   r23
rol   r24
rol   r25
rol   r20
rol   r21

lsl   r18
rol   r19

movw  r30, r18
lsl   r30
rol   r31
ori   r30, 1

cp    r20, r30
cpc   r21, r31
brlo  2f
sub   r20, r30
sbc   r21, r31
ori   r18, 1
2:
dec   r26
brne  1b

movw  r24, r18
ret


; uint16_t dsu_atan2(int16_t y, int16_t x)
.section .text.dsu_atan2, "ax", @progbits
.global dsu_atan2
dsu_atan2:
push  r16
push  r17

mov   r16, r25
andi  r16, 0x80
sbrc  r23, 7
ori   r16, 0x40

sbrs  r25, 7
rjmp  1f
com   r24
com   r25
adiw  r24, 1
1:
sbrs  r23, 7
rjmp  2f
com   r22
com   r23
subi  r22, 0xFF
sbci  r23, 0xFF
2:
mov   r18, r24
or    r18, r25
or    r18, r22
or    r18, r23
brne  3f
clr   r24
clr   r25
rjmp  8f
3:
cp    r22, r24
cpc   r23, r25
brsh  4f
movw  r18, r24
movw  r24, r22
movw  r22, r18
ori   r16, 0x01
4:
clr   r18
out   DSDX, r18
out   DSAL, r18
out   DSAH, r24
out   DSDY, r22
ldi   r20, XDIVR
out   DSIR, r20
nop
nop
nop
nop
nop
nop
nop
nop
in    r26, DSAL

cp    r24, r22
cpc   r25, r23
brne  5f
ldi   r24, 0x00
ldi   r25, 0x20
rjmp  6f
5:
movw  r24, r26
ldi   r22, 0xFF
ldi   r23, 0xFF
sub   r22, r26
sbc   r23, r27
rcall dsu_xmuluu

ldi   r22, 0x7D
ldi   r23, 0x11
rcall dsu_xmuluu

lsr   r27
ror   r26
lsr   r27
ror   r26
lsr   r27
ror   r26
add   r24, r26
adc   r25, r27
6:
sbrs  r16, 0
rjmp  7f
ldi   r22, 0x00
ldi   r23, 0x40
sub   r22, r24
sbc   r23, r25
movw  r24, r22
7:
sbrs  r16, 6
rjmp  9f
ldi   r22, 0x00
ldi   r23, 0x80
sub   r22, r24
sbc   r23, r25
movw  r24, r22
9:
sbrs  r16, 7
rjmp  8f
com   r24
com   r25
adiw  r24, 1
8:
pop   r17
pop   r16
ret


; Kept together because dsu_sin_fix falls through directly into dsu_cos_fix
.section .text.dsu_sincos_fix_pair, "ax", @progbits
.global dsu_cos_fix
.global dsu_sin_fix

dsu_sin_fix:
subi r25, 0x40

dsu_cos_fix:
mov  r18, r25
andi r25, 0x3F
sbrs r18, 6
rjmp 1f
ldi  r20, 0x00
ldi  r21, 0x40
sub  r20, r24
sbc  r21, r25
movw r24, r20

cpi  r25, 0x40
brne 1f
clr  r24
clr  r25
ret
1:
lsl  r24
rol  r25
lsl  r24
rol  r25

movw r22, r24
rcall dsu_xmuluu
movw r26, r24

ldi  r22, 0xE4
ldi  r23, 0x04
rcall dsu_xmuluu

ldi  r22, 0xC8
ldi  r23, 0x3B
sub  r22, r24
sbc  r23, r25

movw r24, r26
rcall dsu_xmuluu

lsr  r25
ror  r24
ldi  r22, 0x00
ldi  r23, 0x80
sub  r22, r24
sbc  r23, r25

lsr  r27
ror  r26
ldi  r24, 0x00
ldi  r25, 0x80
sub  r24, r26
sbc  r25, r27

rcall dsu_xmuluu
lsl  r24
rol  r25

cpi  r25, 0x80
brne 2f
ldi  r24, 0xFF
ldi  r25, 0x7F
2:
mov  r20, r18
lsl  r20
eor  r18, r20
sbrs r18, 7
rjmp 3f
com  r24
com  r25
adiw r24, 1
3:
ret


.section .text.dsu_sincos_fix, "ax", @progbits
.global dsu_sincos_fix
dsu_sincos_fix:
push  r16
push  r17
push  r28
push  r29

movw  r16, r24
movw  r28, r22
movw  r30, r20

rcall dsu_cos_fix
st    Z+, r24
st    Z,  r25

movw  r24, r16
subi  r25, 0x40
rcall dsu_cos_fix
st    Y+, r24
st    Y,  r25

pop   r29
pop   r28
pop   r17
pop   r16
ret


.section .text.dsu_probe_opcode, "ax", @progbits
.global dsu_probe_opcode
dsu_probe_opcode:
clr r0
out DSDX, r0
out DSDY, r0
nop

out DSAL, r22
out DSAH, r24
nop

out DSDX, r20
out DSDY, r18
nop

out DSIR, r16
nop

in r20, 0x20

in r22, DSAL
in r24, DSAH

ret

; ============================================================================
; Init & Local Functions
; ============================================================================

.section .text.dsu_init, "ax", @progbits
.global dsu_init
dsu_init:
ldi r20, 0x80
or r20, r24
out DSCS, r20
ret

.section .text.local_dsu_reset, "ax", @progbits
.global local_dsu_reset
local_dsu_reset:
ldi r20, CLRA
out DSIR, r20
nop
ret

.section .text.local_xmnluu, "ax", @progbits
.global local_xmnluu
local_xmnluu:
clr r0
out DSDX, r0
out DSDY, r0
nop
out DSDX, r24
out DSDY, r22
ldi r20, XMULUU
out DSIR, r20
nop
ldi r20, NEGA
out DSIR, r20
nop
in	r22, DSAL
in	r24, DSAH
ret

.section .text.local_xmnlss, "ax", @progbits
.global local_xmnlss
local_xmnlss:
clr r0
out DSDX, r0
out DSDY, r0
nop
out DSDX, r24
out DSDY, r22
ldi r20, XMULSS
out DSIR, r20
nop
ldi r20, NEGAS
out DSIR, r20
nop
in	r22, DSAL
in	r24, DSAH
ret

.section .text.local_fxmnluu, "ax", @progbits
.global local_fxmnluu
local_fxmnluu:
out DSDX, r24
out DSDY, r22
ldi r20, FXMULUU
out DSIR, r20
nop
ldi r20, NEGA
out DSIR, r20
nop
in  r22, DSAL
in  r24, DSAH
ret

.section .text.local_fxmnlss, "ax", @progbits
.global local_fxmnlss
local_fxmnlss:
out DSDX, r24
out DSDY, r22
ldi r20, FXMULSS
out DSIR, r20
nop
ldi r20, NEGAS
out DSIR, r20
nop
in  r22, DSAL
in  r24, DSAH
ret

.section .text.local_xmacsu0, "ax", @progbits
.global local_xmacsu0
local_xmacsu0:
out DSDX, r24
out DSDY, r22
ldi r20, XMACSU
out DSIR, r20
nop
nop
in	r22, DSAL
in	r24, DSAH
ret

.section .text.local_xmacus0, "ax", @progbits
.global local_xmacus0
local_xmacus0:
out DSDX, r24
out DSDY, r22
ldi r20, XMACUS
out DSIR, r20
nop
nop
in	r22, DSAL
in	r24, DSAH
ret

.section .text.local_xmacss0, "ax", @progbits
.global local_xmacss0
local_xmacss0:
out DSDX, r24
out DSDY, r22
ldi r20, XMACSS
out DSIR, r20
nop
nop
in	r22, DSAL
in	r24, DSAH
ret

.section .text.local_smacuu0, "ax", @progbits
.global local_smacuu0
local_smacuu0:
out DSDX, r24
out DSDY, r22
ldi r20, SMACUU
out DSIR, r20
nop
nop
in	r22, DSAL
in	r24, DSAH
ret

.section .text.local_xmscuu0, "ax", @progbits
.global local_xmscuu0
local_xmscuu0:
clr r0
out DSDX, r0
out DSDY, r0
nop
out DSDX, r24
out DSDY, r22
ldi r20, XMULUU
out DSIR, r20
nop
out DSIR, r20
nop
in  r22, DSAL
in  r24, DSAH
ret

.section .text.local_xmscuu1, "ax", @progbits
.global local_xmscuu1
local_xmscuu1:
clr r0
out DSDX, r0
out DSDY, r0
nop
out DSAL, r22       
out DSAH, r24
nop
out DSDX, r20       
out DSDY, r18
ldi r20, XMULUU
out DSIR, r20
nop
in  r22, DSAL
in  r24, DSAH
ret

.section .text.local_xmscss0, "ax", @progbits
.global local_xmscss0
local_xmscss0:
clr r0
out DSDX, r0
out DSDY, r0
nop
out DSDX, r24
out DSDY, r22
ldi r20, XMULSS
out DSIR, r20
nop
ldi r20, NEGAS
out DSIR, r20
nop
out DSIR, r20
nop
in  r22, DSAL
in  r24, DSAH
ret
.section .text.local_xmscss1, "ax", @progbits
.global local_xmscss1
local_xmscss1:
clr r0
out DSDX, r0
out DSDY, r0
nop
out DSAL, r22
out DSAH, r24
out DSDX, r20
out DSDY, r18
ldi r20, XMULSS
out DSIR, r20
nop
ldi r20, NEGAS
out DSIR, r20
nop
out DSIR, r20
nop
in  r22, DSAL
in  r24, DSAH
ret
.section .text.local_dsu_div0, "ax", @progbits
.global local_dsu_div0
local_dsu_div0:
ldi r20, XDIVA
out DSIR, r20
nop
nop
nop
nop
nop
nop
nop
nop
in  r22, DSAL
in  r24, DSAH
ret
.section .text.local_dsu_ashr0, "ax", @progbits
.global local_dsu_ashr0
local_dsu_ashr0:
ldi r25, ASRA
or  r24, r25
out DSIR, r24
nop
in  r22, DSAL
in  r24, DSAH
ret
.section .text.local_dsu_ashr2, "ax", @progbits
.global local_dsu_ashr2
local_dsu_ashr2:
ldi r25, ASRAS
or  r24, r25
out DSIR, r24
nop
in  r22, DSAL
in  r24, DSAH
ret
; ============================================================================
; Register Access & Basic Arithmetic
; ============================================================================
.section .text.dsu_da, "ax", @progbits
.global dsu_da
dsu_da:
in r22, DSAL
in r24, DSAH
ret
.section .text.dsu_dx, "ax", @progbits
.global dsu_dx
dsu_dx:
in r24, DSDX
ret
.section .text.dsu_dy, "ax", @progbits
.global dsu_dy
dsu_dy:
in r24, DSDY
ret
.section .text.dsu_xadd, "ax", @progbits
.global dsu_xadd
dsu_xadd:
out DSDX, r24
out DSDY, r22
ldi r20, XADD
out DSIR, r20
in r24, DSAL
ret
.section .text.dsu_xads, "ax", @progbits
.global dsu_xads
dsu_xads:
out DSDX, r24
out DSDY, r22
ldi r20, XADS
out DSIR, r20
in	r24, DSAL
ret
.section .text.dsu_xsub, "ax", @progbits
.global dsu_xsub
dsu_xsub:
out DSDX, r24
out DSDY, r22
ldi r20, XSUB
out DSIR, r20
in	r24, DSAL
ret
.section .text.dsu_xsbs, "ax", @progbits
.global dsu_xsbs
dsu_xsbs:
out DSDX, r24
out DSDY, r22
ldi r20, XSBS
out DSIR, r20
in	r24, DSAL
ret
.section .text.dsu_mvy, "ax", @progbits
.global dsu_mvy
dsu_mvy:
ldi r20, MVY
out DSIR, r20
ret
.section .text.dsu_mvny, "ax", @progbits
.global dsu_mvny
dsu_mvny:
ldi r20, MVNY
out DSIR, r20
ret
.section .text.dsu_mvnys, "ax", @progbits
.global dsu_mvnys
dsu_mvnys:
ldi r20, MVNYS
out DSIR, r20
ret
.section .text.dsu_aday, "ax", @progbits
.global dsu_aday
dsu_aday:
out DSAH, r24
out DSAL, r22
out DSDY, r20
ldi r20, ADAY
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_adays, "ax", @progbits
.global dsu_adays
dsu_adays:
out DSAH, r24
out DSAL, r22
out DSDY, r20
ldi r20, ADAYS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_sbay, "ax", @progbits
.global dsu_sbay
dsu_sbay:
out DSAH, r24
out DSAL, r22
out DSDY, r20
ldi r20, SBAY
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_sbays, "ax", @progbits
.global dsu_sbays
dsu_sbays:
out DSAH, r24
out DSAL, r22
out DSDY, r20
ldi r20, SBAYS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
; ============================================================================
; Multiply & Negative Multiply
; ============================================================================
.section .text.dsu_xmuluu, "ax", @progbits
.global dsu_xmuluu
dsu_xmuluu:
out DSDX, r24
out DSDY, r22
ldi r20, XMULUU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmulsu, "ax", @progbits
.global dsu_xmulsu
dsu_xmulsu:
out DSDX, r24
out DSDY, r22
ldi r20, XMULSU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmulus, "ax", @progbits
.global dsu_xmulus
dsu_xmulus:
out DSDX, r24
out DSDY, r22
ldi r20, XMULUS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmulss, "ax", @progbits
.global dsu_xmulss
dsu_xmulss:
out DSDX, r24
out DSDY, r22
ldi r20, XMULSS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmnluu, "ax", @progbits
.global dsu_xmnluu
dsu_xmnluu:
out DSDX, r24
out DSDY, r22
ldi r20, XMNLUU
out DSIR, r20
nop
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmnlsu, "ax", @progbits
.global dsu_xmnlsu
dsu_xmnlsu:
out DSDX, r24
out DSDY, r22
ldi r20, XMNLSU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmnlus, "ax", @progbits
.global dsu_xmnlus
dsu_xmnlus:
out DSDX, r24
out DSDY, r22
ldi r20, XMNLUS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmnlss, "ax", @progbits
.global dsu_xmnlss
dsu_xmnlss:
out DSDX, r24
out DSDY, r22
ldi r20, XMNLSS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
; ============================================================================
; Fixed-Point Multiply & Negative Multiply
; ============================================================================
.section .text.dsu_fxmuluu, "ax", @progbits
.global dsu_fxmuluu
dsu_fxmuluu:
out DSDX, r24
out DSDY, r22
ldi r20, FXMULUU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_fxmulsu, "ax", @progbits
.global dsu_fxmulsu
dsu_fxmulsu:
out DSDX, r24
out DSDY, r22
ldi r20, FXMULSU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_fxmulus, "ax", @progbits
.global dsu_fxmulus
dsu_fxmulus:
out DSDX, r24
out DSDY, r22
ldi r20, FXMULUS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_fxmulss, "ax", @progbits
.global dsu_fxmulss
dsu_fxmulss:
out DSDX, r24
out DSDY, r22
ldi r20, FXMULSS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_fxmnluu, "ax", @progbits
.global dsu_fxmnluu
dsu_fxmnluu:
out DSDX, r24
out DSDY, r22
ldi r20, FXMNLUU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_fxmnlsu, "ax", @progbits
.global dsu_fxmnlsu
dsu_fxmnlsu:
out DSDX, r24
out DSDY, r22
ldi r20, FXMNLSU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_fxmnlus, "ax", @progbits
.global dsu_fxmnlus
dsu_fxmnlus:
out DSDX, r24
out DSDY, r22
ldi r20, FXMNLUS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_fxmnlss, "ax", @progbits
.global dsu_fxmnlss
dsu_fxmnlss:
out DSDX, r24
out DSDY, r22
ldi r20, FXMNLSS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
; ============================================================================
; MAC & Saturating MAC
; ============================================================================
.section .text.dsu_xmacuu0, "ax", @progbits
.global dsu_xmacuu0
dsu_xmacuu0:
out DSDX, r24
out DSDY, r22
ldi r20, XMACUU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmacuu1, "ax", @progbits
.global dsu_xmacuu1
dsu_xmacuu1:
out DSAL, r22
out DSAH, r24
out DSDX, r20
out DSDY, r18
ldi r20, XMACUU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmacus0, "ax", @progbits
.global dsu_xmacus0
dsu_xmacus0:
out DSDX, r24
out DSDY, r22
ldi r20, XMACUS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmacus1, "ax", @progbits
.global dsu_xmacus1
dsu_xmacus1:
out DSAL, r22
out DSAH, r24
out DSDX, r20
out DSDY, r18
ldi r20, XMACUS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmacsu0, "ax", @progbits
.global dsu_xmacsu0
dsu_xmacsu0:
out DSDX, r24
out DSDY, r22
ldi r20, XMACSU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmacsu1, "ax", @progbits
.global dsu_xmacsu1
dsu_xmacsu1:
out DSAL, r22
out DSAH, r24
out DSDX, r20
out DSDY, r18
ldi r20, XMACSU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmacss0, "ax", @progbits
.global dsu_xmacss0
dsu_xmacss0:
out DSDX, r24
out DSDY, r22
ldi r20, XMACSS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmacss1, "ax", @progbits
.global dsu_xmacss1
dsu_xmacss1:
out DSAL, r22
out DSAH, r24
out DSDX, r20
out DSDY, r18
ldi r20, XMACSS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_smacuu0, "ax", @progbits
.global dsu_smacuu0
dsu_smacuu0:
out DSDX, r24
out DSDY, r22
ldi r20, SMACUU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_smacuu1, "ax", @progbits
.global dsu_smacuu1
dsu_smacuu1:
out DSAL, r22
out DSAH, r24
out DSDX, r20
out DSDY, r18
ldi r20, SMACUU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_smacus0, "ax", @progbits
.global dsu_smacus0
dsu_smacus0:
out DSDX, r24
out DSDY, r22
ldi r20, SMACUS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_smacus1, "ax", @progbits
.global dsu_smacus1
dsu_smacus1:
out DSAL, r22
out DSAH, r24
out DSDX, r20
out DSDY, r18
ldi r20, SMACUS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_smacsu0, "ax", @progbits
.global dsu_smacsu0
dsu_smacsu0:
out DSDX, r24
out DSDY, r22
ldi r20, SMACSU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_smacsu1, "ax", @progbits
.global dsu_smacsu1
dsu_smacsu1:
out DSAL, r22
out DSAH, r24
out DSDX, r20
out DSDY, r18
ldi r20, SMACSU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_smacss0, "ax", @progbits
.global dsu_smacss0
dsu_smacss0:
out DSDX, r24
out DSDY, r22
ldi r20, SMACSS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_smacss1, "ax", @progbits
.global dsu_smacss1
dsu_smacss1:
out DSAL, r22
out DSAH, r24
out DSDX, r20
out DSDY, r18
ldi r20, SMACSS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
; ============================================================================
; Multiply-Subtract (MSC) & Saturating MSC
; ============================================================================
.section .text.dsu_xmscuu0, "ax", @progbits
.global dsu_xmscuu0
dsu_xmscuu0:
out DSDX, r24
out DSDY, r22
ldi r20, XMSCUU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmscuu1, "ax", @progbits
.global dsu_xmscuu1
dsu_xmscuu1:
out DSAL, r22
out DSAH, r24
out DSDX, r20
out DSDY, r18
ldi r20, XMSCUU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmscus0, "ax", @progbits
.global dsu_xmscus0
dsu_xmscus0:
out DSDX, r24
out DSDY, r22
ldi r20, XMSCUS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmscus1, "ax", @progbits
.global dsu_xmscus1
dsu_xmscus1:
out DSAL, r22
out DSAH, r24
out DSDX, r20
out DSDY, r18
ldi r20, XMSCUS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmscsu0, "ax", @progbits
.global dsu_xmscsu0
dsu_xmscsu0:
out DSDX, r24
out DSDY, r22
ldi r20, XMSCSU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmscsu1, "ax", @progbits
.global dsu_xmscsu1
dsu_xmscsu1:
out DSAL, r22
out DSAH, r24
out DSDX, r20
out DSDY, r18
ldi r20, XMSCSU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmscss0, "ax", @progbits
.global dsu_xmscss0
dsu_xmscss0:
out DSDX, r24
out DSDY, r22
ldi r20, XMSCSS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_xmscss1, "ax", @progbits
.global dsu_xmscss1
dsu_xmscss1:
out DSAL, r22
out DSAH, r24
out DSDX, r20
out DSDY, r18
ldi r20, XMSCSS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_smscuu0, "ax", @progbits
.global dsu_smscuu0
dsu_smscuu0:
out DSDX, r24
out DSDY, r22
ldi r20, SMSCUU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_smscuu1, "ax", @progbits
.global dsu_smscuu1
dsu_smscuu1:
out DSAL, r22
out DSAH, r24
out DSDX, r20
out DSDY, r18
ldi r20, SMSCUU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_smscus0, "ax", @progbits
.global dsu_smscus0
dsu_smscus0:
out DSDX, r24
out DSDY, r22
ldi r20, SMSCUS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_smscus1, "ax", @progbits
.global dsu_smscus1
dsu_smscus1:
out DSAL, r22
out DSAH, r24
out DSDX, r20
out DSDY, r18
ldi r20, SMSCUS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_smscsu0, "ax", @progbits
.global dsu_smscsu0
dsu_smscsu0:
out DSDX, r24
out DSDY, r22
ldi r20, SMSCSU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_smscsu1, "ax", @progbits
.global dsu_smscsu1
dsu_smscsu1:
out DSAL, r22
out DSAH, r24
out DSDX, r20
out DSDY, r18
ldi r20, SMSCSU
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_smscss0, "ax", @progbits
.global dsu_smscss0
dsu_smscss0:
out DSDX, r24
out DSDY, r22
ldi r20, SMSCSS
out DSIR, r20
in	r22, DSAL
in	r24, DSAH
ret
.section .text.dsu_smscss1, "ax", @progbits
.global dsu_smscss1
dsu_smscss1:
out DSAL, r22
out DSAH, r24
out DSDX, r20
out DSDY, r18
ldi r20, SMSCSS
out DSIR, r20
in  r22, DSAL
in  r24, DSAH
ret
; ============================================================================
; Square, Clear, Abs, Negate, Divide, Shift, Block MAC
; ============================================================================
.section .text.dsu_usqx0, "ax", @progbits
.global dsu_usqx0
dsu_usqx0:
out DSDX, r24
ldi r20, USQX
out DSIR, r20
ret
.section .text.dsu_usqx1, "ax", @progbits
.global dsu_usqx1
dsu_usqx1:
out DSDX, r24
ldi r20, USQX
out DSIR, r20
in  r22, DSAL
in  r24, DSAH
ret
.section .text.dsu_ssqx0, "ax", @progbits
.global dsu_ssqx0
dsu_ssqx0:
out DSDX, r24
ldi r20, SSQX
out DSIR, r20
ret
.section .text.dsu_ssqx1, "ax", @progbits
.global dsu_ssqx1
dsu_ssqx1:
out DSDX, r24
ldi r20, SSQX
out DSIR, r20
in  r22, DSAL
in  r24, DSAH
ret
.section .text.dsu_usqy0, "ax", @progbits
.global dsu_usqy0
dsu_usqy0:
out DSDY, r24
ldi r20, USQY
out DSIR, r20
ret
.section .text.dsu_usqy1, "ax", @progbits
.global dsu_usqy1
dsu_usqy1:
out DSDY, r24
ldi r20, USQY
out DSIR, r20
in  r22, DSAL
in  r24, DSAH
ret
.section .text.dsu_ssqy0, "ax", @progbits
.global dsu_ssqy0
dsu_ssqy0:
out DSDY, r24
ldi r20, SSQY
out DSIR, r20
ret
.section .text.dsu_ssqy1, "ax", @progbits
.global dsu_ssqy1
dsu_ssqy1:
out DSDY, r24
ldi r20, SSQY
out DSIR, r20
in  r22, DSAL
in  r24, DSAH
ret
.section .text.dsu_clr, "ax", @progbits
.global dsu_clr
dsu_clr:
ldi r20, CLRA
out DSIR, r20
ret
.section .text.dsu_abs0, "ax", @progbits
.global dsu_abs0
dsu_abs0:
ldi r20, ABSA
out DSIR, r20
ret
.section .text.dsu_abs1, "ax", @progbits
.global dsu_abs1
dsu_abs1:
out DSAL, r22
out DSAH, r24
ldi r20, ABSA
out DSIR, r20
ret
.section .text.dsu_abs2, "ax", @progbits
.global dsu_abs2
dsu_abs2:
ldi r20, ABSA
out DSIR, r20
in  r22, DSAL
in  r24, DSAH
ret
.section .text.dsu_abs3, "ax", @progbits
.global dsu_abs3
dsu_abs3:
out DSAL, r22
out DSAH, r24
ldi r20, ABSA
out DSIR, r20
in  r22, DSAL
in  r24, DSAH
ret
.section .text.dsu_uneg0, "ax", @progbits
.global dsu_uneg0
dsu_uneg0:
ldi r20, NEGA
out DSIR, r20
ret
.section .text.dsu_uneg1, "ax", @progbits
.global dsu_uneg1
dsu_uneg1:
out DSAL, r22
out DSAH, r24
ldi r20, NEGA
out DSIR, r20
ret
.section .text.dsu_uneg2, "ax", @progbits
.global dsu_uneg2
dsu_uneg2:
ldi r20, NEGA
out DSIR, r20
in  r22, DSAL
in  r24, DSAH
ret
.section .text.dsu_uneg3, "ax", @progbits
.global dsu_uneg3
dsu_uneg3:
out DSAL, r22
out DSAH, r24
ldi r20, NEGA
out DSIR, r20
in  r22, DSAL
in  r24, DSAH
ret
.section .text.dsu_sneg0, "ax", @progbits
.global dsu_sneg0
dsu_sneg0:
ldi r20, NEGAS
out DSIR, r20
ret
.section .text.dsu_sneg1, "ax", @progbits
.global dsu_sneg1
dsu_sneg1:
out DSAL, r22
out DSAH, r24
ldi r20, NEGAS
out DSIR, r20
ret
.section .text.dsu_sneg2, "ax", @progbits
.global dsu_sneg2
dsu_sneg2:
ldi r20, NEGAS
out DSIR, r20
in  r22, DSAL
in  r24, DSAH
ret
.section .text.dsu_sneg3, "ax", @progbits
.global dsu_sneg3
dsu_sneg3:
out DSAL, r22
out DSAH, r24
ldi r20, NEGAS
out DSIR, r20
in  r22, DSAL
in  r24, DSAH
ret
.section .text.dsu_div0, "ax", @progbits
.global dsu_div0
dsu_div0:
ldi r20, XDIVA
out DSIR, r20
chk_dc0:
nop
nop
nop
in	r20, DSCS
andi r20, 0x20
brbc 1, chk_dc0
nop
in  r22, DSAL
in  r24, DSAH
ret
.section .text.dsu_div1, "ax", @progbits
.global dsu_div1
dsu_div1:
out DSAL, r22
out DSAH, r24
out DSDY, r20
ldi r20, XDIVR
out DSIR, r20
nop
nop
nop
nop
nop
nop
nop
nop
in  r22, DSAL
in  r24, DSAH
ret
.section .text.dsu_ashl0, "ax", @progbits
.global dsu_ashl0
dsu_ashl0:
ldi r25, ASLA
or r24, r25
out DSIR, r24
in  r22, DSAL
in  r24, DSAH
ret
.section .text.dsu_ashl1, "ax", @progbits
.global dsu_ashl1
dsu_ashl1:
out DSAL, r22
out DSAH, r24
ldi r21, ASLA
or r20, r21
out DSIR, r20
in  r22, DSAL
in  r24, DSAH
ret
.section .text.dsu_ashr0, "ax", @progbits
.global dsu_ashr0
dsu_ashr0:
ldi r25, ASRA
or r24, r25
out DSIR, r24
in  r22, DSAL
in  r24, DSAH
ret
.section .text.dsu_ashr1, "ax", @progbits
.global dsu_ashr1
dsu_ashr1:
out DSAL, r22
out DSAH, r24
ldi r21, ASRA
or r20, r21
out DSIR, r20
in  r22, DSAL
in  r24, DSAH
ret
.section .text.dsu_ashr2, "ax", @progbits
.global dsu_ashr2
dsu_ashr2:
ldi r25, ASRAS
or r24, r25
out DSIR, r24
in  r22, DSAL
in  r24, DSAH
ret
.section .text.dsu_ashr3, "ax", @progbits
.global dsu_ashr3
dsu_ashr3:
out DSAL, r22
out DSAH, r24
ldi r21, ASRAS
or r20, r21
out DSIR, r20
nop
in  r22, DSAL
in  r24, DSAH
ret
.section .text.dsu_fmacss, "ax", @progbits
.global dsu_fmacss
dsu_fmacss:
push r28
push r29
movw r30, r24
movw r28, r22
ldi r21, XMACSS
fmacss2_loop:
ldd r0, Z+2
ldd r1, Y+2
out DSIR, r21
dec r20
breq fmacss2_done
rjmp fmacss2_loop
fmacss2_done:
in	r22, DSAL
in	r24, DSAH
pop r29
pop r28
ret
