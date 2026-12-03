// Changelog:
// - Converted impulse / impulseBlock to <uint8_t N> templates (declared above macros, defined below loop)
// - Added checkMultiBlockContinuity() across uneven chunks vs. update()
// - Next: sine wave test

#ifndef __UDSU_FIR_H__
#define __UDSU_FIR_H__

#include <Arduino.h>
#include "udsu.h"

extern "C" uint8_t uDSU_fir_block_asm(
    int16_t *samples,
    uint16_t len,
    uint16_t coeffs_mirrored,
    int16_t *history,
    uint8_t numTaps,
    uint8_t head,
    uint8_t shift
);

template <uint8_t MAX_TAPS>
class uDSU_FIR {
  public:
    uDSU_FIR(const int16_t *coeffs, uint8_t numTaps = MAX_TAPS)
      : _coeffs(coeffs), _numTaps(numTaps > MAX_TAPS ? MAX_TAPS : numTaps), _head(0) {
      reset();
    }

    void begin(bool initDSU = true) {
      if (initDSU) {
        dsu_init(DSU_MM_FAST);
      }
      reset();
    }

    void reset() {
      _head = 0;
      for (uint16_t i = 0; i < (MAX_TAPS * 2); i++) {
        _history[i] = 0;
      }
    }

    void processBlock(int16_t *samples, uint16_t len, uint8_t shift = 15) {
      if (len == 0 || _numTaps == 0) return;

      uint16_t coeffs_mirrored = ((uint16_t)(uintptr_t)_coeffs) | 0x2000;
      _head = uDSU_fir_block_asm(
          samples,
          len,
          coeffs_mirrored,
          _history,
          _numTaps,
          _head,
          shift
      );
    }

    int32_t update(int16_t input) {
      return update(input, nullptr);
    }

    int32_t update(int16_t input, int16_t *i_out) {
      if (_head == 0) {
        _head = _numTaps - 1;
      } else {
        _head--;
      }

      _history[_head] = input;
      _history[_head + _numTaps] = input;

      if (i_out != nullptr) {
        uint8_t centerTapOffset = (_numTaps - 1) >> 1;
        *i_out = _history[_head + centerTapOffset];
      }

      dsu_clr();
      return dsu_fmacss(
          ((uint16_t)(uintptr_t)_coeffs) | 0x2000,
          ((uint16_t)(uintptr_t)&_history[_head]) | 0x2000,
          _numTaps);
    }

    void setCoefficients(const int16_t *newCoeffs) {
      _coeffs = newCoeffs;
    }

    uint8_t numTaps() const { return _numTaps; }

  private:
    const int16_t *_coeffs;
    int16_t _history[MAX_TAPS * 2] __attribute__((aligned(2)));
    uint8_t _numTaps;
    uint8_t _head;
};

#endif
