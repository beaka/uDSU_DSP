#ifndef __UDSU_FIR_H__
#define __UDSU_FIR_H__

#include <Arduino.h>
#include "udsu.h"

#define UDSU_FIR_MAX_TAPS 64

extern "C" uint8_t uDSU_fir_block_asm(
    int16_t *samples,
    uint16_t len,
    uint16_t coeffs_mirrored,
    int16_t *history,
    uint8_t numTaps,
    uint8_t head,
    uint8_t shift
);

class uDSU_FIR {
  public:
    uDSU_FIR(const int16_t *coeffs, uint8_t numTaps);

    void processBlock(int16_t *samples, uint16_t len, uint8_t shift = 15);
    void begin(bool initDSU = true);
    void reset();

    int32_t update(int16_t input);
    int32_t update(int16_t input, int16_t *i_out);
    void setCoefficients(const int16_t *newCoeffs);

    uint8_t numTaps() const { return _numTaps; }

  private:
    const int16_t *_coeffs;
    int16_t _history[UDSU_FIR_MAX_TAPS * 2] __attribute__((aligned(2)));
    uint8_t _numTaps;
    uint8_t _head;
};

#endif
