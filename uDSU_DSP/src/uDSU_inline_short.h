// ============================================================================
//  LGT8FX8P uDSU Zero-Overhead Inline Intrinsics
// ============================================================================
#ifndef __UDSU_INLINE_H__
#define __UDSU_INLINE_H__

#include <stdint.h>

// Fast I/O space addresses (matching udsu.S)
#define _DSU_DSCS   0x00
#define _DSU_DSIR   0x01
#define _DSU_DSSD   0x02
#define _DSU_DSDX   0x10
#define _DSU_DSDY   0x11
#define _DSU_DSAL   0x38
#define _DSU_DSAH   0x39

// DSIR Instruction Opcodes (matching udsu.S)
#define _OP_XADD    0x05
#define _OP_XADS    0x25
#define _OP_XSUB    0x01
#define _OP_XSBS    0x21
#define _OP_XMULUU  0x44
#define _OP_XMULUS  0x54
#define _OP_XMULSU  0x64
#define _OP_XMULSS  0x74
#define _OP_FXMULUU 0x4C
#define _OP_FXMULSS 0x7C
#define _OP_XMACUU  0x46
#define _OP_XMACSS  0x76
#define _OP_SMACSS  0x77
#define _OP_CLRA    0x80
#define _OP_NEGA    0x84
#define _OP_NEGAS   0x85
#define _OP_USQX    0x88
#define _OP_SSQX    0x89
#define _OP_ABSA    0xA0
#define _OP_XDIVA   0xB0
#define _OP_XDIVR   0xB1
#define _OP_ASLA    0xC0
#define _OP_ASRA    0xD0
#define _OP_ASRAS   0xF0

#ifndef DSU_MM_FAST
#define DSU_MM_FAST   0x00
#define DSU_MM_NORMAL 0x40
#endif

#define _DSU_INLINE static inline __attribute__((always_inline))

// --- Control & Accumulator Access ---

_DSU_INLINE void dsu_init(uint8_t dsu_mm) {
    uint8_t tmp;
    __asm__ __volatile__ (
        "ldi %[tmp], 0x80      \n\t"
        "or  %[tmp], %[mm]     \n\t"
        "out %[dscs], %[tmp]   \n\t"
        : [tmp] "=&d" (tmp)
        : [mm] "r" (dsu_mm), [dscs] "I" (_DSU_DSCS)
    );
}

_DSU_INLINE void dsu_clr(void) {
    uint8_t op;
    __asm__ __volatile__ (
        "ldi %[op], %[code]    \n\t"
        "out %[dsir], %[op]    \n\t"
        : [op] "=&d" (op)
        : [code] "M" (_OP_CLRA), [dsir] "I" (_DSU_DSIR)
    );
}

_DSU_INLINE uint32_t dsu_da(void) {
    uint32_t da;
    __asm__ __volatile__ (
        "in %A[da], %[dsal]    \n\t"
        "in %C[da], %[dsah]    \n\t"
        : [da] "=&r" (da)
        : [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH)
    );
    return da;
}

// --- 16-Bit Add / Subtract ---

_DSU_INLINE uint16_t dsu_xadd(uint16_t dx, uint16_t dy) {
    uint16_t res;
    uint8_t op;
    __asm__ __volatile__ (
        "out %[dsdx], %A[dx]   \n\t"
        "out %[dsdy], %A[dy]   \n\t"
        "ldi %[op], %[code]    \n\t"
        "out %[dsir], %[op]    \n\t"
        "in  %A[res], %[dsal]  \n\t"
        : [res] "=&r" (res), [op] "=&d" (op)
        : [dx] "r" (dx), [dy] "r" (dy), [code] "M" (_OP_XADD),
          [dsdx] "I" (_DSU_DSDX), [dsdy] "I" (_DSU_DSDY),
          [dsir] "I" (_DSU_DSIR), [dsal] "I" (_DSU_DSAL)
    );
    return res;
}

_DSU_INLINE uint16_t dsu_xsub(uint16_t dx, uint16_t dy) {
    uint16_t res;
    uint8_t op;
    __asm__ __volatile__ (
        "out %[dsdx], %A[dx]   \n\t"
        "out %[dsdy], %A[dy]   \n\t"
        "ldi %[op], %[code]    \n\t"
        "out %[dsir], %[op]    \n\t"
        "in  %A[res], %[dsal]  \n\t"
        : [res] "=&r" (res), [op] "=&d" (op)
        : [dx] "r" (dx), [dy] "r" (dy), [code] "M" (_OP_XSUB),
          [dsdx] "I" (_DSU_DSDX), [dsdy] "I" (_DSU_DSDY),
          [dsir] "I" (_DSU_DSIR), [dsal] "I" (_DSU_DSAL)
    );
    return res;
}

// --- 16x16 -> 32-Bit Multipliers ---

_DSU_INLINE uint32_t dsu_xmuluu(uint16_t dx, uint16_t dy) {
    uint32_t da;
    uint8_t op;
    __asm__ __volatile__ (
        "out %[dsdx], %A[dx]   \n\t"
        "out %[dsdy], %A[dy]   \n\t"
        "ldi %[op], %[code]    \n\t"
        "out %[dsir], %[op]    \n\t"
        "in  %A[da], %[dsal]   \n\t"
        "in  %C[da], %[dsah]   \n\t"
        : [da] "=&r" (da), [op] "=&d" (op)
        : [dx] "r" (dx), [dy] "r" (dy), [code] "M" (_OP_XMULUU),
          [dsdx] "I" (_DSU_DSDX), [dsdy] "I" (_DSU_DSDY),
          [dsir] "I" (_DSU_DSIR), [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH)
    );
    return da;
}

_DSU_INLINE int32_t dsu_xmulss(int16_t dx, int16_t dy) {
    int32_t da;
    uint8_t op;
    __asm__ __volatile__ (
        "out %[dsdx], %A[dx]   \n\t"
        "out %[dsdy], %A[dy]   \n\t"
        "ldi %[op], %[code]    \n\t"
        "out %[dsir], %[op]    \n\t"
        "in  %A[da], %[dsal]   \n\t"
        "in  %C[da], %[dsah]   \n\t"
        : [da] "=&r" (da), [op] "=&d" (op)
        : [dx] "r" (dx), [dy] "r" (dy), [code] "M" (_OP_XMULSS),
          [dsdx] "I" (_DSU_DSDX), [dsdy] "I" (_DSU_DSDY),
          [dsir] "I" (_DSU_DSIR), [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH)
    );
    return da;
}

// --- Accumulator-Resident & Preloaded MACs ---

_DSU_INLINE int32_t dsu_xmacss0(int16_t dx, int16_t dy) {
    int32_t da;
    uint8_t op;
    __asm__ __volatile__ (
        "out %[dsdx], %A[dx]   \n\t"
        "out %[dsdy], %A[dy]   \n\t"
        "ldi %[op], %[code]    \n\t"
        "out %[dsir], %[op]    \n\t"
        "in  %A[da], %[dsal]   \n\t"
        "in  %C[da], %[dsah]   \n\t"
        : [da] "=&r" (da), [op] "=&d" (op)
        : [dx] "r" (dx), [dy] "r" (dy), [code] "M" (_OP_XMACSS),
          [dsdx] "I" (_DSU_DSDX), [dsdy] "I" (_DSU_DSDY),
          [dsir] "I" (_DSU_DSIR), [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH)
    );
    return da;
}

_DSU_INLINE int32_t dsu_xmacss1(int32_t da_in, int16_t dx, int16_t dy) {
    int32_t da;
    uint8_t op;
    __asm__ __volatile__ (
        "out %[dsal], %A[din]  \n\t"
        "out %[dsah], %C[din]  \n\t"
        "out %[dsdx], %A[dx]   \n\t"
        "out %[dsdy], %A[dy]   \n\t"
        "ldi %[op], %[code]    \n\t"
        "out %[dsir], %[op]    \n\t"
        "in  %A[da], %[dsal]   \n\t"
        "in  %C[da], %[dsah]   \n\t"
        : [da] "=&r" (da), [op] "=&d" (op)
        : [din] "r" (da_in), [dx] "r" (dx), [dy] "r" (dy), [code] "M" (_OP_XMACSS),
          [dsdx] "I" (_DSU_DSDX), [dsdy] "I" (_DSU_DSDY),
          [dsir] "I" (_DSU_DSIR), [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH)
    );
    return da;
}

// --- 32-Bit Barrel Shifter (Signed & Unsigned) ---

_DSU_INLINE int32_t dsu_ashr2(uint8_t shn) {
    int32_t da;
    uint8_t op;
    __asm__ __volatile__ (
        "ldi %[op], %[code]    \n\t"
        "or  %[op], %[sh]      \n\t"
        "out %[dsir], %[op]    \n\t"
        "nop                   \n\t"
        "in  %A[da], %[dsal]   \n\t"
        "in  %C[da], %[dsah]   \n\t"
        : [da] "=&r" (da), [op] "=&d" (op)
        : [sh] "r" (shn), [code] "M" (_OP_ASRAS),
          [dsir] "I" (_DSU_DSIR), [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH)
    );
    return da;
}

_DSU_INLINE int32_t dsu_ashr3(int32_t da_in, uint8_t shn) {
    int32_t da;
    uint8_t op;
    __asm__ __volatile__ (
        "out %[dsal], %A[din]  \n\t"
        "out %[dsah], %C[din]  \n\t"
        "ldi %[op], %[code]    \n\t"
        "or  %[op], %[sh]      \n\t"
        "out %[dsir], %[op]    \n\t"
        "nop                   \n\t"
        "in  %A[da], %[dsal]   \n\t"
        "in  %C[da], %[dsah]   \n\t"
        : [da] "=&r" (da), [op] "=&d" (op)
        : [din] "r" (da_in), [sh] "r" (shn), [code] "M" (_OP_ASRAS),
          [dsir] "I" (_DSU_DSIR), [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH)
    );
    return da;
}

// --- 32/16-Bit Hardware Divider (8-Cycle Unrolled) ---

_DSU_INLINE uint32_t dsu_div1(uint32_t da_in, uint16_t dy) {
    uint32_t da;
    uint8_t op;
    __asm__ __volatile__ (
        "out %[dsal], %A[din]  \n\t"
        "out %[dsah], %C[din]  \n\t"
        "out %[dsdy], %A[dy]   \n\t"
        "ldi %[op], %[code]    \n\t"
        "out %[dsir], %[op]    \n\t"
        "nop \n\t nop \n\t nop \n\t nop \n\t"
        "nop \n\t nop \n\t nop \n\t nop \n\t"
        "in  %A[da], %[dsal]   \n\t"
        "in  %C[da], %[dsah]   \n\t"
        : [da] "=&r" (da), [op] "=&d" (op)
        : [din] "r" (da_in), [dy] "r" (dy), [code] "M" (_OP_XDIVR),
          [dsdy] "I" (_DSU_DSDY), [dsir] "I" (_DSU_DSIR),
          [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH)
    );
    return da;
}

#endif // __UDSU_INLINE_H__
