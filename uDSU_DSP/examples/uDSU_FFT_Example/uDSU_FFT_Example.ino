#include <Arduino.h>
#include <math.h>
#include <uDSU_FFT.h> // Uses the templated uDSU_FFT<N> class

// Choose desired number of output frequency bins: 64, 32, or 16
// (A real N-point FFT produces N / 2 positive-frequency bins)
constexpr uint16_t FFT_BINS = 32;
constexpr uint16_t FFT_SIZE = FFT_BINS * 2; // 128, 64, or 32 samples

constexpr float SAMPLE_RATE_HZ = 8000.0f;
constexpr float SIGNAL_FREQ_HZ = 1000.0f;
constexpr float BIN_RESOLUTION_HZ = SAMPLE_RATE_HZ / FFT_SIZE;

uDSU_FFT<FFT_SIZE> fft;

int16_t vReal[FFT_SIZE];
int16_t vImag[FFT_SIZE];
int16_t vMagnitude[FFT_BINS]; // Holds the N / 2 magnitude bins

void setup() {
  Serial.begin(115200);
  DDRB |= (1 << PB5); // Pin 13 tracking output

  fft.begin(); // Initializes tables in RAM and configures uDSU
  Serial.println(F("--- Templated uDSU FFT Test ---"));
  Serial.print(F("FFT Size (N): "));
  Serial.print(FFT_SIZE);
  Serial.print(F(" | Output Bins: "));
  Serial.println(FFT_BINS);
}

void loop() {
  // Synthesize test signal: 1000 Hz Sine wave sampled at 8000 Hz
  for (uint16_t i = 0; i < FFT_SIZE; i++) {
    vReal[i] = (int16_t)(sinf(2.0f * (float)M_PI * SIGNAL_FREQ_HZ * i / SAMPLE_RATE_HZ) * 16000.0f);
    vImag[i] = 0;
  }

  // Timed hardware-accelerated transform window
  noInterrupts();
  PORTB |= (1 << PB5); // Pin 13 HIGH

  fft.compute(vReal, vImag);

  PORTB &= ~(1 << PB5); // Pin 13 LOW
  interrupts();

  // Convert complex bins to magnitude approximations
  fft.complexToMagnitude(vReal, vImag, vMagnitude);

  // Expected bin index for SIGNAL_FREQ_HZ
  uint16_t targetBin = (uint16_t)((SIGNAL_FREQ_HZ / BIN_RESOLUTION_HZ) + 0.5f);

  // Print active bins and the expected signal bin
  for (uint16_t i = 0; i < FFT_BINS; i++) {
    //if (vMagnitude[i] > 10 || i == targetBin) {
      Serial.print(F("Bin "));
      Serial.print(i);
      Serial.print(F(" | Freq: "));
      Serial.print(i * BIN_RESOLUTION_HZ);
      Serial.print(F(" Hz | Volume: "));
      Serial.println(vMagnitude[i]);
    //}
  }

  //delay(5000);
}