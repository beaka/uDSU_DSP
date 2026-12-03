#include "uDSU_Biquad.h"

extern "C" void uDSU_biquad_block_asm(
    int16_t *samples,          // r25:r24
    uint16_t len,              // r23:r22
    uint16_t coeffs_mirrored,  // r21:r20
    int16_t *state,            // r19:r18 (expects [x1, x2, y1, y2])
    uint8_t shift              // r16
);

uDSU_Biquad::uDSU_Biquad(int16_t b0, int16_t b1, int16_t b2, int16_t a1, int16_t a2, uint8_t shift)
    : _shift(shift) {
  _coeffs[0] = b0; _coeffs[1] = b1; _coeffs[2] = b2;
  _coeffs[3] = (int16_t)(-a1); _coeffs[4] = (int16_t)(-a2);
  reset();
}

void uDSU_Biquad::reset() {
  for (uint8_t i = 0; i < 5; i++) {
    _data[i] = 0;
  }
}

void uDSU_Biquad::begin(bool initDSU) {
  if (initDSU) dsu_init(DSU_MM_FAST);
  reset();
}

void uDSU_Biquad::processBlock(int16_t *samples, uint16_t len, uint8_t customShift) {
  if (len == 0) return;

  uint8_t shiftAmount = (customShift == 0xFF) ? _shift : customShift;
  uint16_t coeff_addr = ((uint16_t)(uintptr_t)_coeffs) | 0x2000;

  // &_data[1] is [x1, x2, y1, y2], already 2-byte aligned in SRAM
  uDSU_biquad_block_asm(samples, len, coeff_addr, &_data[1], shiftAmount);
}

int16_t uDSU_Biquad::update(int16_t x0, uint8_t customShift) {
  _data[0] = x0;

  dsu_clr();
  long acc = dsu_fmacss(((uint16_t)(uintptr_t)_coeffs) | 0x2000,
                        ((uint16_t)(uintptr_t)_data)   | 0x2000,
                        5);

  uint8_t shiftAmount = (customShift == 0xFF) ? _shift : customShift;
  int16_t y0 = (int16_t)dsu_ashr3(acc, shiftAmount);

  _data[2] = _data[1]; // x2 = x1
  _data[1] = x0;       // x1 = x0
  _data[4] = _data[3]; // y2 = y1
  _data[3] = y0;       // y1 = y0
  return y0;
}

uDSU_BiquadCascade::uDSU_BiquadCascade(uDSU_Biquad *sections, uint8_t numSections)
    : _sections(sections), _numSections(numSections) {}

void uDSU_BiquadCascade::begin(bool initDSU) {
  if (initDSU) dsu_init(DSU_MM_FAST);
  reset();
}

void uDSU_BiquadCascade::reset() {
  for (uint8_t i = 0; i < _numSections; i++) {
    _sections[i].reset();
  }
}

int16_t uDSU_BiquadCascade::update(int16_t x0) {
  int16_t y = x0;
  for (uint8_t i = 0; i < _numSections; i++) {
    y = _sections[i].update(y, _sections[i].getShift());
  }
  return y;
}

void uDSU_BiquadCascade::processBlock(int16_t *samples, uint16_t len) {
  if (len == 0 || _numSections == 0) return;

  for (uint8_t i = 0; i < _numSections; i++) {
    _sections[i].processBlock(samples, len, _sections[i].getShift());
  }
}
