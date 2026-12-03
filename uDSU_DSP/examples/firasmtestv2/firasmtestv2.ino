#include <uDSU_FIR.h>

template <uint8_t N> static bool impulse(uDSU_FIR<N> &f, uint8_t n);
template <uint8_t N> static bool impulseBlock(uDSU_FIR<N> &f, uint8_t n);
template <uint8_t N>
static bool checkMultiBlockContinuity(uDSU_FIR<N> &f, const int16_t *src, uint16_t totalLen, uint8_t shift = 0);

#define REPS 16

static int16_t coef[47] __attribute__((aligned(2)));

uDSU_FIR<15> f15(coef, 15);
uDSU_FIR<31> f31(coef, 31);
uDSU_FIR<47> f47(coef, 47);

static volatile int32_t sink;

// Run EXPR REPS times, store elapsed cycles in OUT (0xFFFFFFFF on overflow).
#define TIME_IT(OUT, EXPR) do {                                   \
    cli();                                                        \
    TCCR1B = 0; TCCR1A = 0; TCNT1 = 0; TIFR1 = _BV(TOV1);         \
    TCCR1B = _BV(CS10);                       /* start, /1 */     \
    for (uint8_t k = 0; k < REPS; k++) { sink ^= (EXPR); }        \
    uint16_t t_ = TCNT1;                                          \
    TCCR1B = 0;                               /* stop */          \
    bool ov_ = TIFR1 & _BV(TOV1);                                 \
    sei();                                                        \
    (OUT) = ov_ ? 0xFFFFFFFFul : (uint32_t)t_;                    \
  } while (0)

// Time one processBlock() call over REPS samples
#define TIME_BLOCK(OUT, FIR_OBJ, BUF) do {                        \
    cli();                                                        \
    TCCR1B = 0; TCCR1A = 0; TCNT1 = 0; TIFR1 = _BV(TOV1);         \
    TCCR1B = _BV(CS10);                                           \
    (FIR_OBJ).processBlock((BUF), REPS, 0);                       \
    uint16_t t_ = TCNT1;                                          \
    sink ^= (BUF)[0];                                             \
    TCCR1B = 0;                                                   \
    bool ov_ = TIFR1 & _BV(TOV1);                                 \
    sei();                                                        \
    (OUT) = ov_ ? 0xFFFFFFFFul : (uint32_t)t_;                    \
  } while (0)

// static bool impulse(uDSU_FIR &f, uint8_t n) {
//   f.reset();
//   bool ok = true;
//   for (uint8_t k = 0; k < n; k++) {
//     int32_t y = f.update(k == 0 ? 1 : 0);
//     if (k < 6) { Serial.print(y); Serial.print(' '); }
//     if (y != (int32_t)coef[k]) ok = false;
//   }
//   return ok;
// }

// static bool impulseBlock(uDSU_FIR &f, uint8_t n) {
//   f.reset();
//   bool ok = true;
//   for (uint8_t k = 0; k < n; k++) {
//     int16_t x = (k == 0) ? 1 : 0;
//     f.processBlock(&x, 1, 0);
//     if (k < 6) { Serial.print(x); Serial.print(' '); }
//     if (x != coef[k]) ok = false;
//   }
//   return ok;
// }



static void report(const __FlashStringHelper *name, uint32_t total, uint32_t base) {
  Serial.print(name);
  if (total == 0xFFFFFFFFul) { Serial.println(F(" OVERFLOW - reduce REPS")); return; }
  float cyc = (float)(total - base) / REPS;
  Serial.print(F(" per call=")); Serial.print(cyc, 1);
  Serial.print(F(" cycles = ")); Serial.print(cyc * 1e6f / (float)F_CPU, 2);
  Serial.println(F(" us"));
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {}
  delay(200);

  for (uint8_t i = 0; i < 47; i++) coef[i] = i + 1;

  f15.begin();          // dsu_init(DSU_MM_FAST) + clear history
  f31.begin(false);
  f47.begin(false);

  Serial.println(F("--- impulse response: update() ---"));
  Serial.print(F("15 taps: ")); Serial.println(impulse(f15, 15) ? F(" PASS") : F(" FAIL"));
  Serial.print(F("31 taps: ")); Serial.println(impulse(f31, 31) ? F(" PASS") : F(" FAIL"));
  Serial.print(F("47 taps: ")); Serial.println(impulse(f47, 47) ? F(" PASS") : F(" FAIL"));

  Serial.println(F("--- impulse response: processBlock() ---"));
  Serial.print(F("15 taps: ")); Serial.println(impulseBlock(f15, 15) ? F(" PASS") : F(" FAIL"));
  Serial.print(F("31 taps: ")); Serial.println(impulseBlock(f31, 31) ? F(" PASS") : F(" FAIL"));
  Serial.print(F("47 taps: ")); Serial.println(impulseBlock(f47, 47) ? F(" PASS") : F(" FAIL"));

  Serial.println(F("--- timing of processBlock(REPS=16) ---"));
  static int16_t buf[REPS] __attribute__((aligned(2)));
  for (uint8_t i = 0; i < REPS; i++) buf[i] = i;

  uint32_t base, t15, t31, t47;
  cli();
  TCCR1B = 0; TCCR1A = 0; TCNT1 = 0; TIFR1 = _BV(TOV1);
  TCCR1B = _BV(CS10);
  sink ^= buf[0];
  base = TCNT1;
  TCCR1B = 0;
  sei();

  TIME_BLOCK(t15, f15, buf);
  TIME_BLOCK(t31, f31, buf);
  TIME_BLOCK(t47, f47, buf);

  report(F("  15 taps"), t15, base);
  report(F("  31 taps"), t31, base);
  report(F("  47 taps"), t47, base);

  int16_t sig[64];
for (uint16_t i = 0; i < 64; i++) {
  // Ramp with a gentle step/variation; avoid huge values with shift = 0
  sig[i] = (int16_t)((i % 13) - 6);
}

  Serial.print(F("15 taps: ")); Serial.println(checkMultiBlockContinuity(f15, sig, 64, 0) ? F("PASS") : F("FAIL"));
Serial.print(F("31 taps: ")); Serial.println(checkMultiBlockContinuity(f31, sig, 64, 0) ? F("PASS") : F("FAIL"));
Serial.print(F("47 taps: ")); Serial.println(checkMultiBlockContinuity(f47, sig, 64, 0) ? F("PASS") : F("FAIL"));

  Serial.println(F("=== done ==="));
}


template <uint8_t N>
static bool impulse(uDSU_FIR<N> &f, uint8_t n) {
  f.reset();
  bool ok = true;
  for (uint8_t k = 0; k < n; k++) {
    int32_t y = f.update(k == 0 ? 1 : 0);
    if (k < 6) { Serial.print(y); Serial.print(' '); }
    if (y != (int32_t)coef[k]) ok = false;
  }
  return ok;
}

template <uint8_t N>
static bool impulseBlock(uDSU_FIR<N> &f, uint8_t n) {
  f.reset();
  bool ok = true;
  for (uint8_t k = 0; k < n; k++) {
    int16_t x = (k == 0) ? 1 : 0;
    f.processBlock(&x, 1, 0);
    if (k < 6) { Serial.print(x); Serial.print(' '); }
    if (x != coef[k]) ok = false;
  }
  return ok;
}

template <uint8_t N>
static bool checkMultiBlockContinuity(uDSU_FIR<N> &f, const int16_t *src, uint16_t totalLen, uint8_t shift = 0){
  static int32_t refOut[64];
  static int16_t work[32] __attribute__((aligned(2)));
  if (totalLen > 64) return false;

  // 1. Reference pass using update()
  f.reset();
  for (uint16_t i = 0; i < totalLen; i++) {
    int32_t y = f.update(src[i]);
    refOut[i] = (shift > 0) ? (y >> shift) : y;
  }

  // 2. Multi-block pass using processBlock() across uneven chunk sizes
  static const uint8_t chunkSizes[] = {5, 7, 11, 9, 16, 16};
  f.reset();

  uint16_t pos = 0;
  uint8_t cIdx = 0;
  while (pos < totalLen) {
    uint8_t want = chunkSizes[cIdx % (sizeof(chunkSizes) / sizeof(chunkSizes[0]))];
    uint8_t n = (totalLen - pos < want) ? (uint8_t)(totalLen - pos) : want;
    if (n > 32) n = 32;

    for (uint8_t j = 0; j < n; j++) {
      work[j] = src[pos + j];
    }

    f.processBlock(work, n, shift);

    for (uint8_t j = 0; j < n; j++) {
      if ((int32_t)work[j] != refOut[pos + j]) {
        Serial.print(F("Mismatch at idx=")); Serial.print(pos + j);
        Serial.print(F(" got=")); Serial.print(work[j]);
        Serial.print(F(" exp=")); Serial.println(refOut[pos + j]);
        return false;
      }
    }

    pos += n;
    cIdx++;
  }
  return true;
}

void loop() { delay(1000); }
