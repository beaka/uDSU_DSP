// ============================================================================
//  LGT8FX8P Complete uDSU Zero-Overhead Inline Intrinsics (Rev 1.0)
// ============================================================================
#ifndef __UDSU_INLINE_H__
#define __UDSU_INLINE_H__

#include <stdint.h>

// Fast I/O space addresses
#define _DSU_DSCS   0x00
#define _DSU_DSIR   0x01
#define _DSU_DSSD   0x02
#define _DSU_DSDX   0x10
#define _DSU_DSDY   0x11
#define _DSU_DSAL   0x38
#define _DSU_DSAH   0x39

// DSIR Instruction Opcodes
#define _OP_XADD    0x05
#define _OP_XADS    0x25
#define _OP_XSUB    0x01
#define _OP_XSBS    0x21
#define _OP_MVY     0x1D
#define _OP_MVNY    0x19
#define _OP_MVNYS   0x39
#define _OP_ADAY    0x17
#define _OP_ADAYS   0x37
#define _OP_SBAY    0x13
#define _OP_SBAYS   0x33

#define _OP_XMULUU  0x44
#define _OP_XMULUS  0x54
#define _OP_XMULSU  0x64
#define _OP_XMULSS  0x74

#define _OP_XMNLUU  0x40
#define _OP_XMNLUS  0x50
#define _OP_XMNLSU  0x60
#define _OP_XMNLSS  0x70

#define _OP_FXMULUU 0x4C
#define _OP_FXMULUS 0x5C
#define _OP_FXMULSU 0x6C
#define _OP_FXMULSS 0x7C

#define _OP_FXMNLUU 0x48
#define _OP_FXMNLUS 0x58
#define _OP_FXMNLSU 0x68
#define _OP_FXMNLSS 0x78

#define _OP_XMACUU  0x46
#define _OP_XMACUS  0x56
#define _OP_XMACSU  0x66
#define _OP_XMACSS  0x76

#define _OP_SMACUU  0x47
#define _OP_SMACUS  0x57
#define _OP_SMACSU  0x67
#define _OP_SMACSS  0x77

#define _OP_FXMACUU 0x4E
#define _OP_FXMACUS 0x5E
#define _OP_FXMACSU 0x6E
#define _OP_FXMACSS 0x7E

#define _OP_FSMACUU 0x4F
#define _OP_FSMACUS 0x5F
#define _OP_FSMACSU 0x6F
#define _OP_FSMACSS 0x7F

#define _OP_XMSCUU  0x42
#define _OP_XMSCUS  0x52
#define _OP_XMSCSU  0x62
#define _OP_XMSCSS  0x72

#define _OP_SMSCUU  0x43
#define _OP_SMSCUS  0x53
#define _OP_SMSCSU  0x63
#define _OP_SMSCSS  0x73

#define _OP_FMSCUU  0x4A
#define _OP_FMSCUS  0x5A
#define _OP_FMSCSU  0x6A
#define _OP_FMSCSS  0x7A

#define _OP_FSMSCUU 0x4B
#define _OP_FSMSCUS 0x5B
#define _OP_FSMSCSU 0x6B
#define _OP_FSMSCSS 0x7B

#define _OP_CLRA    0x80
#define _OP_NEGA    0x84
#define _OP_NEGAS   0x85
#define _OP_USQX    0x88
#define _OP_SSQX    0x89
#define _OP_USQY    0x8A
#define _OP_SSQY    0x8B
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

// ============================================================================
// Internal Helper Macros to Generate Clean, Zero-Overhead Inline Asm
// ============================================================================

#define _DSU_OP_ONLY(OPCODE) do { \
    uint8_t _op; \
    __asm__ __volatile__ ( \
        "ldi %[op], %[code] \n\t" \
        "out %[dsir], %[op] \n\t" \
        : [op] "=&d" (_op) \
        : [code] "M" (OPCODE), [dsir] "I" (_DSU_DSIR) \
    ); \
} while (0)

#define _DSU_DA_OP_VOID(DA_IN, OPCODE) do { \
    uint8_t _op; \
    __asm__ __volatile__ ( \
        "out %[dsal], %A[din] \n\t" \
        "out %[dsah], %C[din] \n\t" \
        "ldi %[op], %[code]   \n\t" \
        "out %[dsir], %[op]   \n\t" \
        : [op] "=&d" (_op) \
        : [din] "r" (DA_IN), [code] "M" (OPCODE), \
          [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH), [dsir] "I" (_DSU_DSIR) \
    ); \
} while (0)

#define _DSU_OP_RET32(RET_TYPE, OPCODE) ({ \
    RET_TYPE _da; \
    uint8_t _op; \
    __asm__ __volatile__ ( \
        "ldi %[op], %[code]  \n\t" \
        "out %[dsir], %[op]  \n\t" \
        "in  %A[da], %[dsal] \n\t" \
        "in  %C[da], %[dsah] \n\t" \
        : [da] "=&r" (_da), [op] "=&d" (_op) \
        : [code] "M" (OPCODE), \
          [dsir] "I" (_DSU_DSIR), [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH) \
    ); \
    _da; \
})

#define _DSU_DA_OP_RET32(RET_TYPE, DA_IN, OPCODE) ({ \
    RET_TYPE _da; \
    uint8_t _op; \
    __asm__ __volatile__ ( \
        "out %[dsal], %A[din] \n\t" \
        "out %[dsah], %C[din] \n\t" \
        "ldi %[op], %[code]   \n\t" \
        "out %[dsir], %[op]   \n\t" \
        "in  %A[da], %[dsal]  \n\t" \
        "in  %C[da], %[dsah]  \n\t" \
        : [da] "=&r" (_da), [op] "=&d" (_op) \
        : [din] "r" (DA_IN), [code] "M" (OPCODE), \
          [dsir] "I" (_DSU_DSIR), [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH) \
    ); \
    _da; \
})

#define _DSU_DX_DY_RET16(RET_TYPE, DX, DY, OPCODE) ({ \
    RET_TYPE _res; \
    uint8_t _op; \
    __asm__ __volatile__ ( \
        "out %[dsdx], %A[dx]  \n\t" \
        "out %[dsdy], %A[dy]  \n\t" \
        "ldi %[op], %[code]   \n\t" \
        "out %[dsir], %[op]   \n\t" \
        "in  %A[res], %[dsal] \n\t" \
        : [res] "=&r" (_res), [op] "=&d" (_op) \
        : [dx] "r" (DX), [dy] "r" (DY), [code] "M" (OPCODE), \
          [dsdx] "I" (_DSU_DSDX), [dsdy] "I" (_DSU_DSDY), \
          [dsir] "I" (_DSU_DSIR), [dsal] "I" (_DSU_DSAL) \
    ); \
    _res; \
})

#define _DSU_DX_DY_RET32(RET_TYPE, DX, DY, OPCODE) ({ \
    RET_TYPE _da; \
    uint8_t _op; \
    __asm__ __volatile__ ( \
        "out %[dsdx], %A[dx] \n\t" \
        "out %[dsdy], %A[dy] \n\t" \
        "ldi %[op], %[code]  \n\t" \
        "out %[dsir], %[op]  \n\t" \
        "in  %A[da], %[dsal] \n\t" \
        "in  %C[da], %[dsah] \n\t" \
        : [da] "=&r" (_da), [op] "=&d" (_op) \
        : [dx] "r" (DX), [dy] "r" (DY), [code] "M" (OPCODE), \
          [dsdx] "I" (_DSU_DSDX), [dsdy] "I" (_DSU_DSDY), \
          [dsir] "I" (_DSU_DSIR), [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH) \
    ); \
    _da; \
})

#define _DSU_DA_DX_DY_RET32(RET_TYPE, DA_IN, DX, DY, OPCODE) ({ \
    RET_TYPE _da; \
    uint8_t _op; \
    __asm__ __volatile__ ( \
        "out %[dsal], %A[din] \n\t" \
        "out %[dsah], %C[din] \n\t" \
        "out %[dsdx], %A[dx]  \n\t" \
        "out %[dsdy], %A[dy]  \n\t" \
        "ldi %[op], %[code]   \n\t" \
        "out %[dsir], %[op]   \n\t" \
        "in  %A[da], %[dsal]  \n\t" \
        "in  %C[da], %[dsah]  \n\t" \
        : [da] "=&r" (_da), [op] "=&d" (_op) \
        : [din] "r" (DA_IN), [dx] "r" (DX), [dy] "r" (DY), [code] "M" (OPCODE), \
          [dsdx] "I" (_DSU_DSDX), [dsdy] "I" (_DSU_DSDY), \
          [dsir] "I" (_DSU_DSIR), [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH) \
    ); \
    _da; \
})

// ============================================================================
// Control & Direct Register Reads
// ============================================================================

_DSU_INLINE void dsu_init(uint8_t dsu_mm) {
    uint8_t tmp;
    __asm__ __volatile__ (
        "ldi %[tmp], 0x80    \n\t"
        "or  %[tmp], %[mm]   \n\t"
        "out %[dscs], %[tmp] \n\t"
        : [tmp] "=&d" (tmp)
        : [mm] "r" (dsu_mm), [dscs] "I" (_DSU_DSCS)
    );
}

_DSU_INLINE void dsu_clr(void) { _DSU_OP_ONLY(_OP_CLRA); }

_DSU_INLINE uint32_t dsu_da(void) {
    uint32_t da;
    __asm__ __volatile__ (
        "in %A[da], %[dsal] \n\t"
        "in %C[da], %[dsah] \n\t"
        : [da] "=&r" (da)
        : [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH)
    );
    return da;
}

_DSU_INLINE uint16_t dsu_dx(void) {
    uint16_t dx;
    __asm__ __volatile__ ("in %A[dx], %[dsdx]" : [dx] "=&r" (dx) : [dsdx] "I" (_DSU_DSDX));
    return dx;
}

_DSU_INLINE uint16_t dsu_dy(void) {
    uint16_t dy;
    __asm__ __volatile__ ("in %A[dy], %[dsdy]" : [dy] "=&r" (dy) : [dsdy] "I" (_DSU_DSDY));
    return dy;
}

// ============================================================================
// 16-Bit Add / Subtract & 32-Bit Accumulator Add / Subtract
// ============================================================================

_DSU_INLINE uint16_t dsu_xadd(uint16_t dx, uint16_t dy) { return _DSU_DX_DY_RET16(uint16_t, dx, dy, _OP_XADD); }
_DSU_INLINE int16_t  dsu_xads(int16_t dx, int16_t dy)   { return _DSU_DX_DY_RET16(int16_t,  dx, dy, _OP_XADS); }
_DSU_INLINE uint16_t dsu_xsub(uint16_t dx, uint16_t dy) { return _DSU_DX_DY_RET16(uint16_t, dx, dy, _OP_XSUB); }
_DSU_INLINE int16_t  dsu_xsbs(int16_t dx, int16_t dy)   { return _DSU_DX_DY_RET16(int16_t,  dx, dy, _OP_XSBS); }

#define _DSU_DA_DY_RET32(RET_TYPE, DA_IN, DY, OPCODE) ({ \
    RET_TYPE _da; \
    uint8_t _op; \
    __asm__ __volatile__ ( \
        "out %[dsal], %A[din] \n\t" \
        "out %[dsah], %C[din] \n\t" \
        "out %[dsdy], %A[dy]  \n\t" \
        "ldi %[op], %[code]   \n\t" \
        "out %[dsir], %[op]   \n\t" \
        "in  %A[da], %[dsal]  \n\t" \
        "in  %C[da], %[dsah]  \n\t" \
        : [da] "=&r" (_da), [op] "=&d" (_op) \
        : [din] "r" (DA_IN), [dy] "r" (DY), [code] "M" (OPCODE), \
          [dsdy] "I" (_DSU_DSDY), [dsir] "I" (_DSU_DSIR), \
          [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH) \
    ); \
    _da; \
})

_DSU_INLINE uint32_t dsu_aday(uint32_t da, uint16_t dy) { return _DSU_DA_DY_RET32(uint32_t, da, dy, _OP_ADAY); }
_DSU_INLINE int32_t  dsu_adays(int32_t da, int16_t dy)  { return _DSU_DA_DY_RET32(int32_t,  da, dy, _OP_ADAYS); }
_DSU_INLINE uint32_t dsu_sbay(uint32_t da, uint16_t dy) { return _DSU_DA_DY_RET32(uint32_t, da, dy, _OP_SBAY); }
_DSU_INLINE int32_t  dsu_sbays(int32_t da, int16_t dy)  { return _DSU_DA_DY_RET32(int32_t,  da, dy, _OP_SBAYS); }

// ============================================================================
// Multiplies: Standard, Negative, Fixed-Point, Fixed-Negative
// ============================================================================

_DSU_INLINE uint32_t dsu_xmuluu(uint16_t dx, uint16_t dy) { return _DSU_DX_DY_RET32(uint32_t, dx, dy, _OP_XMULUU); }
_DSU_INLINE int32_t  dsu_xmulsu(int16_t dx, uint16_t dy)  { return _DSU_DX_DY_RET32(int32_t,  dx, dy, _OP_XMULSU); }
_DSU_INLINE int32_t  dsu_xmulus(uint16_t dx, int16_t dy)  { return _DSU_DX_DY_RET32(int32_t,  dx, dy, _OP_XMULUS); }
_DSU_INLINE int32_t  dsu_xmulss(int16_t dx, int16_t dy)   { return _DSU_DX_DY_RET32(int32_t,  dx, dy, _OP_XMULSS); }
_DSU_INLINE uint32_t dsu_xmnluu(uint16_t dx, uint16_t dy) { return _DSU_DX_DY_RET32(uint32_t, dx, dy, _OP_XMNLUU); }
_DSU_INLINE int32_t  dsu_xmnlsu(int16_t dx, uint16_t dy)  { return _DSU_DX_DY_RET32(int32_t,  dx, dy, _OP_XMNLSU); }
_DSU_INLINE int32_t  dsu_xmnlus(uint16_t dx, int16_t dy)  { return _DSU_DX_DY_RET32(int32_t,  dx, dy, _OP_XMNLUS); }
_DSU_INLINE int32_t  dsu_xmnlss(int16_t dx, int16_t dy)   { return _DSU_DX_DY_RET32(int32_t,  dx, dy, _OP_XMNLSS); }
_DSU_INLINE uint32_t dsu_fxmuluu(uint16_t dx, uint16_t dy) { return _DSU_DX_DY_RET32(uint32_t, dx, dy, _OP_FXMULUU); }
_DSU_INLINE int32_t  dsu_fxmulsu(int16_t dx, uint16_t dy)  { return _DSU_DX_DY_RET32(int32_t,  dx, dy, _OP_FXMULSU); }
_DSU_INLINE int32_t  dsu_fxmulus(uint16_t dx, int16_t dy)  { return _DSU_DX_DY_RET32(int32_t,  dx, dy, _OP_FXMULUS); }
_DSU_INLINE int32_t  dsu_fxmulss(int16_t dx, int16_t dy)   { return _DSU_DX_DY_RET32(int32_t,  dx, dy, _OP_FXMULSS); }
_DSU_INLINE uint32_t dsu_fxmnluu(uint16_t dx, uint16_t dy) { return _DSU_DX_DY_RET32(uint32_t, dx, dy, _OP_FXMNLUU); }
_DSU_INLINE int32_t  dsu_fxmnlsu(int16_t dx, uint16_t dy)  { return _DSU_DX_DY_RET32(int32_t,  dx, dy, _OP_FXMNLSU); }
_DSU_INLINE int32_t  dsu_fxmnlus(uint16_t dx, int16_t dy)  { return _DSU_DX_DY_RET32(int32_t,  dx, dy, _OP_FXMNLUS); }
_DSU_INLINE int32_t  dsu_fxmnlss(int16_t dx, int16_t dy)   { return _DSU_DX_DY_RET32(int32_t,  dx, dy, _OP_FXMNLSS); }
// ============================================================================
// Multiply-Accumulate (Standard & Saturating)
// ============================================================================
_DSU_INLINE uint32_t dsu_xmacuu0(uint16_t dx, uint16_t dy)              { return _DSU_DX_DY_RET32(uint32_t, dx, dy, _OP_XMACUU); }
_DSU_INLINE uint32_t dsu_xmacuu1(uint32_t da, uint16_t dx, uint16_t dy) { return _DSU_DA_DX_DY_RET32(uint32_t, da, dx, dy, _OP_XMACUU); }
_DSU_INLINE uint32_t dsu_xmacus0(uint16_t dx, int16_t dy)               { return _DSU_DX_DY_RET32(uint32_t, dx, dy, _OP_XMACUS); }
_DSU_INLINE uint32_t dsu_xmacus1(uint32_t da, uint16_t dx, int16_t dy)  { return _DSU_DA_DX_DY_RET32(uint32_t, da, dx, dy, _OP_XMACUS); }
_DSU_INLINE uint32_t dsu_xmacsu0(int16_t dx, uint16_t dy)               { return _DSU_DX_DY_RET32(uint32_t, dx, dy, _OP_XMACSU); }
_DSU_INLINE uint32_t dsu_xmacsu1(uint32_t da, int16_t dx, uint16_t dy)  { return _DSU_DA_DX_DY_RET32(uint32_t, da, dx, dy, _OP_XMACSU); }
_DSU_INLINE uint32_t dsu_xmacss0(int16_t dx, int16_t dy)                { return _DSU_DX_DY_RET32(uint32_t, dx, dy, _OP_XMACSS); }
_DSU_INLINE uint32_t dsu_xmacss1(uint32_t da, int16_t dx, int16_t dy)   { return _DSU_DA_DX_DY_RET32(uint32_t, da, dx, dy, _OP_XMACSS); }
_DSU_INLINE int32_t  dsu_smacuu0(uint16_t dx, uint16_t dy)              { return _DSU_DX_DY_RET32(int32_t, dx, dy, _OP_SMACUU); }
_DSU_INLINE int32_t  dsu_smacuu1(int32_t da, uint16_t dx, uint16_t dy)  { return _DSU_DA_DX_DY_RET32(int32_t, da, dx, dy, _OP_SMACUU); }
_DSU_INLINE int32_t  dsu_smacus0(uint16_t dx, int16_t dy)               { return _DSU_DX_DY_RET32(int32_t, dx, dy, _OP_SMACUS); }
_DSU_INLINE int32_t  dsu_smacus1(int32_t da, uint16_t dx, int16_t dy)   { return _DSU_DA_DX_DY_RET32(int32_t, da, dx, dy, _OP_SMACUS); }
_DSU_INLINE int32_t  dsu_smacsu0(int16_t dx, uint16_t dy)               { return _DSU_DX_DY_RET32(int32_t, dx, dy, _OP_SMACSU); }
_DSU_INLINE int32_t  dsu_smacsu1(int32_t da, int16_t dx, uint16_t dy)   { return _DSU_DA_DX_DY_RET32(int32_t, da, dx, dy, _OP_SMACSU); }
_DSU_INLINE int32_t  dsu_smacss0(int16_t dx, int16_t dy)                { return _DSU_DX_DY_RET32(int32_t, dx, dy, _OP_SMACSS); }
_DSU_INLINE int32_t  dsu_smacss1(int32_t da, int16_t dx, int16_t dy)    { return _DSU_DA_DX_DY_RET32(int32_t, da, dx, dy, _OP_SMACSS); }
// ============================================================================
// Multiply-Subtract (Standard & Saturating)
// ============================================================================
_DSU_INLINE uint32_t dsu_xmscuu0(uint16_t dx, uint16_t dy)              { return _DSU_DX_DY_RET32(uint32_t, dx, dy, _OP_XMSCUU); }
_DSU_INLINE uint32_t dsu_xmscuu1(uint32_t da, uint16_t dx, uint16_t dy) { return _DSU_DA_DX_DY_RET32(uint32_t, da, dx, dy, _OP_XMSCUU); }
_DSU_INLINE uint32_t dsu_xmscus0(uint16_t dx, int16_t dy)               { return _DSU_DX_DY_RET32(uint32_t, dx, dy, _OP_XMSCUS); }
_DSU_INLINE uint32_t dsu_xmscus1(uint32_t da, uint16_t dx, int16_t dy)  { return _DSU_DA_DX_DY_RET32(uint32_t, da, dx, dy, _OP_XMSCUS); }
_DSU_INLINE uint32_t dsu_xmscsu0(int16_t dx, uint16_t dy)               { return _DSU_DX_DY_RET32(uint32_t, dx, dy, _OP_XMSCSU); }
_DSU_INLINE uint32_t dsu_xmscsu1(uint32_t da, int16_t dx, uint16_t dy)  { return _DSU_DA_DX_DY_RET32(uint32_t, da, dx, dy, _OP_XMSCSU); }
_DSU_INLINE uint32_t dsu_xmscss0(int16_t dx, int16_t dy)                { return _DSU_DX_DY_RET32(uint32_t, dx, dy, _OP_XMSCSS); }
_DSU_INLINE uint32_t dsu_xmscss1(uint32_t da, int16_t dx, int16_t dy)   { return _DSU_DA_DX_DY_RET32(uint32_t, da, dx, dy, _OP_XMSCSS); }
_DSU_INLINE int32_t  dsu_smscuu0(uint16_t dx, uint16_t dy)              { return _DSU_DX_DY_RET32(int32_t, dx, dy, _OP_SMSCUU); }
_DSU_INLINE int32_t  dsu_smscuu1(int32_t da, uint16_t dx, uint16_t dy)  { return _DSU_DA_DX_DY_RET32(int32_t, da, dx, dy, _OP_SMSCUU); }
_DSU_INLINE int32_t  dsu_smscus0(uint16_t dx, int16_t dy)               { return _DSU_DX_DY_RET32(int32_t, dx, dy, _OP_SMSCUS); }
_DSU_INLINE int32_t  dsu_smscus1(int32_t da, uint16_t dx, int16_t dy)   { return _DSU_DA_DX_DY_RET32(int32_t, da, dx, dy, _OP_SMSCUS); }
_DSU_INLINE int32_t  dsu_smscsu0(int16_t dx, uint16_t dy)               { return _DSU_DX_DY_RET32(int32_t, dx, dy, _OP_SMSCSU); }
_DSU_INLINE int32_t  dsu_smscsu1(int32_t da, int16_t dx, uint16_t dy)   { return _DSU_DA_DX_DY_RET32(int32_t, da, dx, dy, _OP_SMSCSU); }
_DSU_INLINE int32_t  dsu_smscss0(int16_t dx, int16_t dy)                { return _DSU_DX_DY_RET32(int32_t, dx, dy, _OP_SMSCSS); }
_DSU_INLINE int32_t  dsu_smscss1(int32_t da, int16_t dx, int16_t dy)    { return _DSU_DA_DX_DY_RET32(int32_t, da, dx, dy, _OP_SMSCSS); }
// ============================================================================
// Squaring (DX^2 and DY^2)
// ============================================================================
#define _DSU_SQ_VOID(REG_IO, VAL, OPCODE) do { 
uint8_t _op; 
asm volatile ( 
"out %[reg], %A[val] \n\t" 
"ldi %[op], %[code]  \n\t" 
"out %[dsir], %[op]  \n\t" 
: [op] "=&d" (_op) 
: [val] "r" (VAL), [code] "M" (OPCODE), 
[reg] "I" (REG_IO), [dsir] "I" (_DSU_DSIR) 
); 
} while (0)
#define _DSU_SQ_RET32(REG_IO, VAL, OPCODE) ({ 
uint32_t _da; 
uint8_t _op; 
asm volatile ( 
"out %[reg], %A[val] \n\t" 
"ldi %[op], %[code]  \n\t" 
"out %[dsir], %[op]  \n\t" 
"in  %A[da], %[dsal] \n\t" 
"in  %C[da], %[dsah] \n\t" 
: [da] "=&r" (_da), [op] "=&d" (_op) 
: [val] "r" (VAL), [code] "M" (OPCODE), 
[reg] "I" (REG_IO), [dsir] "I" (_DSU_DSIR), 
[dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH) 
); 
_da; 
})
_DSU_INLINE void     dsu_usqx0(uint16_t dx) { _DSU_SQ_VOID(_DSU_DSDX, dx, _OP_USQX); }
_DSU_INLINE void     dsu_ssqx0(int16_t dx)  { _DSU_SQ_VOID(_DSU_DSDX, dx, _OP_SSQX); }
_DSU_INLINE void     dsu_usqy0(uint16_t dy) { _DSU_SQ_VOID(_DSU_DSDY, dy, _OP_USQY); }
_DSU_INLINE void     dsu_ssqy0(int16_t dy)  { _DSU_SQ_VOID(_DSU_DSDY, dy, _OP_SSQY); }
_DSU_INLINE uint32_t dsu_usqx1(uint16_t dx) { return _DSU_SQ_RET32(_DSU_DSDX, dx, _OP_USQX); }
_DSU_INLINE uint32_t dsu_ssqx1(int16_t dx)  { return _DSU_SQ_RET32(_DSU_DSDX, dx, _OP_SSQX); }
_DSU_INLINE uint32_t dsu_usqy1(uint16_t dy) { return _DSU_SQ_RET32(_DSU_DSDY, dy, _OP_USQY); }
_DSU_INLINE uint32_t dsu_ssqy1(int16_t dy)  { return _DSU_SQ_RET32(_DSU_DSDY, dy, _OP_SSQY); }
// ============================================================================
// Negate & Absolute Value
// ============================================================================
_DSU_INLINE void     dsu_uneg0(void)        { _DSU_OP_ONLY(_OP_NEGA); }
_DSU_INLINE void     dsu_uneg1(uint32_t da) { _DSU_DA_OP_VOID(da, _OP_NEGA); }
_DSU_INLINE int32_t  dsu_uneg2(void)        { return _DSU_OP_RET32(int32_t, _OP_NEGA); }
_DSU_INLINE int32_t  dsu_uneg3(uint32_t da) { return _DSU_DA_OP_RET32(int32_t, da, _OP_NEGA); }
_DSU_INLINE void     dsu_sneg0(void)        { _DSU_OP_ONLY(_OP_NEGAS); }
_DSU_INLINE void     dsu_sneg1(int32_t da)  { _DSU_DA_OP_VOID(da, _OP_NEGAS); }
_DSU_INLINE int32_t  dsu_sneg2(void)        { return _DSU_OP_RET32(int32_t, _OP_NEGAS); }
_DSU_INLINE int32_t  dsu_sneg3(int32_t da)  { return _DSU_DA_OP_RET32(int32_t, da, _OP_NEGAS); }
_DSU_INLINE void     dsu_abs0(void)         { _DSU_OP_ONLY(_OP_ABSA); }
_DSU_INLINE void     dsu_abs1(int32_t da)   { _DSU_DA_OP_VOID(da, _OP_ABSA); }
_DSU_INLINE uint32_t dsu_abs2(void)         { return _DSU_OP_RET32(uint32_t, _OP_ABSA); }
_DSU_INLINE uint32_t dsu_abs3(int32_t da)   { return _DSU_DA_OP_RET32(uint32_t, da, _OP_ABSA); }
// ============================================================================
// Barrel Shifter (Left, Logical Right, Arithmetic Right)
// ============================================================================
#define _DSU_SHIFT0(RET_TYPE, SHN, OPCODE) ({ 
RET_TYPE _da; 
uint8_t _op; 
asm volatile ( 
"ldi %[op], %[code]  \n\t" 
"or  %[op], %[sh]    \n\t" 
"out %[dsir], %[op]  \n\t" 
"nop                 \n\t" 
"in  %A[da], %[dsal] \n\t" 
"in  %C[da], %[dsah] \n\t" 
: [da] "=&r" (_da), [op] "=&d" (_op) 
: [sh] "r" (SHN), [code] "M" (OPCODE), 
[dsir] "I" (_DSU_DSIR), [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH) 
); 
_da; 
})
#define _DSU_SHIFT1(RET_TYPE, DA_IN, SHN, OPCODE) ({ 
RET_TYPE _da; 
uint8_t _op; 
asm volatile ( 
"out %[dsal], %A[din] \n\t" 
"out %[dsah], %C[din] \n\t" 
"ldi %[op], %[code]   \n\t" 
"or  %[op], %[sh]     \n\t" 
"out %[dsir], %[op]   \n\t" 
"nop                  \n\t" 
"in  %A[da], %[dsal]  \n\t" 
"in  %C[da], %[dsah]  \n\t" 
: [da] "=&r" (_da), [op] "=&d" (_op) 
: [din] "r" (DA_IN), [sh] "r" (SHN), [code] "M" (OPCODE), 
[dsir] "I" (_DSU_DSIR), [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH) 
); 
_da; 
})
_DSU_INLINE uint32_t dsu_ashl0(uint8_t shn)               { return _DSU_SHIFT0(uint32_t, shn, _OP_ASLA); }
_DSU_INLINE uint32_t dsu_ashl1(uint32_t da, uint8_t shn)  { return _DSU_SHIFT1(uint32_t, da, shn, _OP_ASLA); }
_DSU_INLINE uint32_t dsu_ashr0(uint8_t shn)               { return _DSU_SHIFT0(uint32_t, shn, _OP_ASRA); }
_DSU_INLINE uint32_t dsu_ashr1(uint32_t da, uint8_t shn)  { return _DSU_SHIFT1(uint32_t, da, shn, _OP_ASRA); }
_DSU_INLINE int32_t  dsu_ashr2(uint8_t shn)               { return _DSU_SHIFT0(int32_t,  shn, _OP_ASRAS); }
_DSU_INLINE int32_t  dsu_ashr3(int32_t da, uint8_t shn)   { return _DSU_SHIFT1(int32_t,  da, shn, _OP_ASRAS); }
// ============================================================================
// 32/16-Bit Hardware Divider & Burst FMAC
// ============================================================================
_DSU_INLINE uint32_t dsu_div0(void) {
uint32_t da;
uint8_t op;
asm volatile (
"ldi %[op], %[code] \n\t"
"out %[dsir], %[op] \n\t"
"nop \n\t nop \n\t nop \n\t nop \n\t"
"nop \n\t nop \n\t nop \n\t nop \n\t"
"in  %A[da], %[dsal] \n\t"
"in  %C[da], %[dsah] \n\t"
: [da] "=&r" (da), [op] "=&d" (_op)
: [code] "M" (_OP_XDIVA),
[dsir] "I" (_DSU_DSIR), [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH)
);
return da;
}
_DSU_INLINE uint32_t dsu_div1(uint32_t da_in, uint16_t dy) {
uint32_t da;
uint8_t op;
asm volatile (
"out %[dsal], %A[din] \n\t"
"out %[dsah], %C[din] \n\t"
"out %[dsdy], %A[dy]  \n\t"
"ldi %[op], %[code]   \n\t"
"out %[dsir], %[op]   \n\t"
"nop \n\t nop \n\t nop \n\t nop \n\t"
"nop \n\t nop \n\t nop \n\t nop \n\t"
"in  %A[da], %[dsal]  \n\t"
"in  %C[da], %[dsah]  \n\t"
: [da] "=&r" (da), [op] "=&d" (op)
: [din] "r" (da_in), [dy] "r" (dy), [code] "M" (_OP_XDIVR),
[dsdy] "I" (_DSU_DSDY), [dsir] "I" (_DSU_DSIR),
[dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH)
);
return da;
}
_DSU_INLINE int32_t dsu_fmacss(uint16_t dx_addr, uint16_t dy_addr, uint8_t cnt) {
int32_t da;
uint8_t op;
asm volatile (
"ldi  %[op], %[code]  \n\t"
"1:                   \n\t"
"ldd  r0, Z+2         \n\t"
"ldd  r1, Y+2         \n\t"
"out  %[dsir], %[op]  \n\t"
"dec  %[cnt]          \n\t"
"brne 1b              \n\t"
"in   %A[da], %[dsal] \n\t"
"in   %C[da], %[dsah] \n\t"
: [da] "=&r" (da), [op] "=&d" (op),
[dx] "+z" (dx_addr), [dy] "+y" (dy_addr), [cnt] "+r" (cnt)
: [code] "M" (_OP_XMACSS),
[dsir] "I" (_DSU_DSIR), [dsal] "I" (_DSU_DSAL), [dsah] "I" (_DSU_DSAH)
: "memory"
);
return da;
}
#endif // UDSU_INLINE_H
