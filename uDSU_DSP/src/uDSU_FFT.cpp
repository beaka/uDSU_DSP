#ifndef UDSU_FFT_H
#define UDSU_FFT_H

#include <Arduino.h>
#include <math.h>
#include "udsu.h"

template <uint16_t N>
class uDSU_FFT {
public:
  static_assert(N >= 16 && N <= 128 && ((N & (N - 1)) == 0),
                "N must be a power of two between 16 and 128");

  static constexpr uint8_t STAGES =
      (N == 128) ? 7 : (N == 64) ? 6 : (N == 32) ? 5 : 4;
  static constexpr uint16_t QUARTER = N / 4;
  static constexpr uint16_t HALF    = N / 2;
  static constexpr uint16_t MASK    = N - 1;

  void begin() {
    dsu_init(DSU_MM_FAST);

    for (uint16_t i = 0; i <= QUARTER; i++) {
      _twiddleQuarter[i] =
          (int16_t)(sin((i * M_PI) / (2.0 * QUARTER)) * 32767.0);
    }

    for (uint16_t i = 0; i < N; i++) {
      uint16_t reversed = 0;
      uint16_t temp = i;
      for (uint8_t bit = 0; bit < STAGES; bit++) {
        reversed = (reversed << 1) | (temp & 1);
        temp >>= 1;
      }
      _bitReverseRAM[i] = (uint8_t)reversed;
    }
  }

  void compute(int16_t *vReal, int16_t *vImag) {
    shuffleData(vReal, vImag);

    uint16_t bSize = 1;
    for (uint8_t stage = 0; stage < STAGES; stage++) {
      uint16_t nextSize = bSize << 1;
      uint16_t tStep = N / nextSize;

      for (uint16_t baseIdx = 0; baseIdx < N; baseIdx += nextSize) {
        for (uint16_t i = 0; i < bSize; i++) {
          uint16_t p = baseIdx + i;
          uint16_t q = p + bSize;

          int16_t wr, wi;
          lookupTwiddle((uint16_t)(i * tStep), wi, wr);

          int16_t rP = vReal[p], iP = vImag[p];
          int16_t rQ = vReal[q], iQ = vImag[q];

          int32_t p1 = (int32_t)dsu_xmulss(rQ, wr);
          int32_t p2 = (int32_t)dsu_xmulss(iQ, wi);
          int32_t p3 = (int32_t)dsu_xmulss(rQ, wi);
          int32_t p4 = (int32_t)dsu_xmulss(iQ, wr);

          int16_t tReal = (int16_t)((p1 + p2) >> 15);
          int16_t tImag = (int16_t)((p4 - p3) >> 15);

          vReal[p] = (rP + tReal) >> 1;
          vReal[q] = (rP - tReal) >> 1;
          vImag[p] = (iP + tImag) >> 1;
          vImag[q] = (iP - tImag) >> 1;
        }
      }
      bSize = nextSize;
    }
  }

  void complexToMagnitude(int16_t *vReal, int16_t *vImag, int16_t *vOutput) {
    for (uint16_t i = 0; i < HALF; i++) {
      int16_t absR = abs(vReal[i]);
      int16_t absI = abs(vImag[i]);
      int16_t maxVal = (absR > absI) ? absR : absI;
      int16_t minVal = (absR > absI) ? absI : absR;
      vOutput[i] = maxVal + (minVal >> 2);
    }
  }

private:
  int16_t _twiddleQuarter[QUARTER + 1];
  uint8_t _bitReverseRAM[N];

  void lookupTwiddle(uint16_t index, int16_t &sinOut, int16_t &cosOut) {
    index &= MASK;

    uint16_t sIdx = index & (QUARTER - 1);
    bool sinNeg   = (index >= HALF);
    bool sinFlip  = (index & QUARTER);
    int16_t rawSin = sinFlip ? _twiddleQuarter[QUARTER - sIdx]
                             : _twiddleQuarter[sIdx];
    sinOut = sinNeg ? -rawSin : rawSin;

    uint16_t cIndex = (index + QUARTER) & MASK;
    uint16_t cIdx   = cIndex & (QUARTER - 1);
    bool cosNeg     = (cIndex >= HALF);
    bool cosFlip    = (cIndex & QUARTER);
    int16_t rawCos = cosFlip ? _twiddleQuarter[QUARTER - cIdx]
                             : _twiddleQuarter[cIdx];
    cosOut = cosNeg ? -rawCos : rawCos;
  }

  void shuffleData(int16_t *vReal, int16_t *vImag) {
    for (uint16_t i = 0; i < N; i++) {
      uint16_t j = _bitReverseRAM[i];
      if (i < j) {
        int16_t tempR = vReal[i]; vReal[i] = vReal[j]; vReal[j] = tempR;
        int16_t tempI = vImag[i]; vImag[i] = vImag[j]; vImag[j] = tempI;
      }
    }
  }
};

#endif
