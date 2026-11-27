#include "uDSU_FIR.h"

uDSU_FIR::uDSU_FIR(const int16_t *coeffs, uint8_t numTaps)
  : _coeffs(coeffs), _numTaps(numTaps), _head(0) {
  if (_numTaps > UDSU_FIR_MAX_TAPS) _numTaps = UDSU_FIR_MAX_TAPS;
  reset();
}

void uDSU_FIR::begin(bool initDSU) {
  if (initDSU) {
    dsu_init(DSU_MM_FAST);
  }
  reset();
}

void uDSU_FIR::reset() {
  _head = 0;
  for (uint16_t i = 0; i < (UDSU_FIR_MAX_TAPS * 2); i++) {
    _history[i] = 0;
  }
}

void uDSU_FIR::processBlock(int16_t *samples, uint16_t len, uint8_t shift) {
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

int32_t uDSU_FIR::update(int16_t input) {
  return update(input, nullptr);
}

void uDSU_FIR::setCoefficients(const int16_t *newCoeffs) {
  _coeffs = newCoeffs;
}

int32_t uDSU_FIR::update(int16_t input, int16_t *i_out) {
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
  int32_t acc = dsu_fmacss(
      ((uint16_t)(uintptr_t)_coeffs) | 0x2000,
      ((uint16_t)(uintptr_t)&_history[_head]) | 0x2000,
      _numTaps);

  return acc;
}
