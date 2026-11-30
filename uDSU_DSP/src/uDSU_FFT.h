#ifndef UDSU_FFT_H
#define UDSU_FFT_H

#include <Arduino.h>
#include <math.h>
#include "udsu.h" // Links to your existing hardware library headers

template <uint16_t N>
class uDSU_FFT {
public:
    static_assert(N >= 16 && N <= 128 && ((N & (N - 1)) == 0),
                  "uDSU_FFT requires N to be a power of two between 16 and 128");

    static constexpr uint8_t STAGES =
        (N == 128) ? 7 : (N == 64) ? 6 : (N == 32) ? 5 : 4;
    static constexpr uint16_t QUARTER = N / 4;
    static constexpr uint16_t HALF    = N / 2;
    static constexpr uint16_t MASK    = N - 1;

    uDSU_FFT() {}
    ~uDSU_FFT() {}

    // Initializes the uDSU hardware and populates the RAM tables
    void begin() {
        dsu_init(DSU_MM_FAST); // Lock hardware coprocessor to FAST I/O mode

        // 1. Populate the 0-90 degree Sine Table directly into safe RAM channels
        for (uint16_t i = 0; i <= QUARTER; i++) {
            _twiddleQuarter[i] =
                (int16_t)(sinf((i * (float)M_PI) / (2.0f * QUARTER)) * 32767.0f);
        }

        // 2. Generate the N-point Bit-Reversal Table cleanly at runtime inside RAM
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

    // Executes the high-speed N-point Radix-2 hardware-accelerated transform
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

                    // Secure original samples in core working CPU registers
                    int16_t rP = vReal[p];
                    int16_t iP = vImag[p];
                    int16_t rQ = vReal[q];
                    int16_t iQ = vImag[q];

                    // ------------------------------------------------------------
                    // VERIFIED SIGNED MULTIPLIER COPROCESSOR MATH
                    // ------------------------------------------------------------
                    int32_t p1 = (int32_t)dsu_xmulss(rQ, wr);
                    int32_t p2 = (int32_t)dsu_xmulss(iQ, wi);
                    int32_t p3 = (int32_t)dsu_xmulss(rQ, wi);
                    int32_t p4 = (int32_t)dsu_xmulss(iQ, wr);

                    // Combine terms matching standard complex vector orientations
                    int32_t tRealLong = p1 + p2;
                    int32_t tImagLong = p4 - p3;

                    // Scale back from Q15 down to 16-bit boundaries
                    int16_t tReal = (int16_t)(tRealLong >> 15);
                    int16_t tImag = (int16_t)(tImagLong >> 15);

                    // In-place Radix-2 butterfly scaling updates to safely prevent overflows
                    vReal[p] = (rP + tReal) >> 1;
                    vReal[q] = (rP - tReal) >> 1;
                    vImag[p] = (iP + tImag) >> 1;
                    vImag[q] = (iP - tImag) >> 1;
                }
            }
            bSize = nextSize;
        }
    }

    // High-speed Alpha-Max Beta-Min complex magnitude approximation vector
    void complexToMagnitude(int16_t *vReal, int16_t *vImag, int16_t *vOutput) {
        for (uint16_t i = 0; i < HALF; i++) {
            int16_t absR = abs(vReal[i]);
            int16_t absI = abs(vImag[i]);

            int16_t maxVal = (absR > absI) ? absR : absI;
            int16_t minVal = (absR > absI) ? absI : absR;

            // Alpha-Max Beta-Min vector approximation: max + (0.25 * min)
            vOutput[i] = maxVal + (minVal >> 2);
        }
    }

private:
    // Protected RAM arrays sized dynamically to N at compile time
    int16_t _twiddleQuarter[QUARTER + 1];
    uint8_t _bitReverseRAM[N];

    // Internal processing helper methods
    void lookupTwiddle(uint16_t index, int16_t &sinOut, int16_t &cosOut) {
        index &= MASK; // Keep index wrapped to an N-point circle

        // --- Calculate SINE ---
        uint16_t sIdx = index & (QUARTER - 1);
        bool sinNeg   = (index >= HALF);
        bool sinFlip  = (index & QUARTER);

        int16_t rawSin = sinFlip ? _twiddleQuarter[QUARTER - sIdx]
                                 : _twiddleQuarter[sIdx];
        sinOut = sinNeg ? -rawSin : rawSin;

        // --- Calculate COSINE ---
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

#endif // UDSU_FFT_H

