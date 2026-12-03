#ifndef __UDSU_BIQUAD_H__
#define __UDSU_BIQUAD_H__

#include <Arduino.h>
#include "udsu.h"

class __attribute__((aligned(2))) uDSU_Biquad {
  public:
    uDSU_Biquad(int16_t b0, int16_t b1, int16_t b2, int16_t a1, int16_t a2, uint8_t shift = 14);
    void begin(bool initDSU = true);
    void reset();
    int16_t update(int16_t x0, uint8_t customShift = 0xFF);
    uint8_t getShift() const { return _shift; }
    void processBlock(int16_t *samples, uint16_t len, uint8_t customShift = 0xFF);

  private:
    int16_t _coeffs[5] __attribute__((aligned(2))); // b0, b1, b2, -a1, -a2
    int16_t _data[5]   __attribute__((aligned(2))); // x0, x1, x2, y1, y2
    uint8_t _shift;
};

class uDSU_BiquadCascade {
  public:
    uDSU_BiquadCascade(uDSU_Biquad *sections, uint8_t numSections);
    void begin(bool initDSU = true);
    void reset();
    int16_t update(int16_t x0);
    void processBlock(int16_t *samples, uint16_t len);

  private:
    uDSU_Biquad *_sections;
    uint8_t _numSections;
};

#endif
