#include "uDSU_Biquad.h"

extern "C" void uDSU_biquad_block_asm(
    int16_t *samples,          // r25:r24
    uint16_t len,              // r23:r22
    uint16_t coeffs_mirrored,  // r21:r20
    int16_t *state,            // r19:r18
    uint8_t shift              // r16
);

uDSU_Biquad::uDSU_Biquad(int16_t b0, int16_t b1, int16_t b2, int16_t a1, int16_t a2, uint8_t shift)
    : _shift(shift), _x1(0), _x2(0), _y1(0), _y2(0) {
  _coeffs[0] = b0; _coeffs[1] = b1; _coeffs[2] = b2;
  _coeffs[3] = (int16_t)(-a1); _coeffs[4] = (int16_t)(-a2);
}

void uDSU_Biquad::processBlock(int16_t *samples, uint16_t len, uint8_t customShift) {
  if (len == 0) return;

  uint8_t shiftAmount = (customShift == 0xFF) ? _shift : customShift;
  uint16_t coeff_addr = ((uint16_t)(uintptr_t)_coeffs) | 0x2000;

  // Pack current state into _data[0..3] once before entering assembly
  _data[0] = _x1;
  _data[1] = _x2;
  _data[2] = _y1;
  _data[3] = _y2;

  uDSU_biquad_block_asm(samples, len, coeff_addr, _data, shiftAmount);

  // Unpack updated state once after block finishes
  _x1 = _data[0];
  _x2 = _data[1];
  _y1 = _data[2];
  _y2 = _data[3];
}


void uDSU_Biquad::reset() {
  _x1 = _x2 = 0;
  _y1 = _y2 = 0;
}

void uDSU_Biquad::begin(bool initDSU) {
  if (initDSU) dsu_init(DSU_MM_FAST);   // fmacss requires FAST, always
  reset();
}

int16_t uDSU_Biquad::update(int16_t x0, uint8_t customShift) {
  _data[0] = x0; _data[1] = _x1; _data[2] = _x2; _data[3] = _y1; _data[4] = _y2;

  dsu_clr();
  long acc = dsu_fmacss(((uint16_t)(uintptr_t)_coeffs) | 0x2000,
                         ((uint16_t)(uintptr_t)_data)   | 0x2000,
                         5);

  uint8_t shiftAmount = (customShift == 0xFF) ? _shift : customShift;
  int16_t y0 = (int16_t)dsu_ashr3(acc, shiftAmount);

  _x2 = _x1; _x1 = x0;
  _y2 = _y1; _y1 = y0;
  return y0;
}

//void uDSU_Biquad::processBlock(int16_t *samples, uint16_t len, uint8_t customShift) {
  //uint8_t shiftAmount = (customShift == 0xFF) ? _shift : customShift;
  
  //uint16_t coeff_addr = ((uint16_t)(uintptr_t)_coeffs) | 0x2000;
  //uint16_t data_addr  = ((uint16_t)(uintptr_t)_data)   | 0x2000;

  //// Local register/stack variables to avoid shuffling array memory mid-loop
  //int16_t x0, y0;
  //int16_t x1 = _x1, x2 = _x2, y1 = _y1, y2 = _y2;

  //for (uint16_t i = 0; i < len; i++) {
    //x0 = samples[i];

    ////// Explicitly write values into the memory space tracked by the _data address
    ////// Each int16_t is 2 bytes wide, so we offset the address accordingly
    ////*(volatile int16_t*)(_data + 0) = x0;
    ////*(volatile int16_t*)(_data + 2) = x1;
    ////*(volatile int16_t*)(_data + 4) = x2;
    ////*(volatile int16_t*)(_data + 6) = y1;
    ////*(volatile int16_t*)(_data + 8) = y2;
    
    //_data[0] = x0;
	//_data[1] = x1;
	//_data[2] = x2;
	//_data[3] = y1;
	//_data[4] = y2;


    //// Run the hardware burst multiply-accumulate
    //dsu_clr();
    //long acc = dsu_fmacss(coeff_addr, data_addr, 5);

    //// Shift and extract 16-bit output
    //y0 = (int16_t)dsu_ashr3(acc, shiftAmount);
    //samples[i] = y0;

    //// Rotate history states purely inside CPU registers
    //x2 = x1;
    //x1 = x0;
    //y2 = y1;
    //y1 = y0;
  //}

  //// Save the final execution state back to the class variables for the next block run
  //_x1 = x1;   _x2 = x2;
  //_y1 = y1;   _y2 = y2;
//}


//void uDSU_Biquad::processBlock(int16_t *samples, uint16_t len, uint8_t customShift) {
  //uint8_t shiftAmount = (customShift) ? _shift : customShift;
  
  //uint16_t coeff_addr = ((uint16_t)(uintptr_t)_coeffs) | 0x2000;
  //uint16_t data_addr  = ((uint16_t)(uintptr_t)_data)   | 0x2000;

  //for (uint16_t i = 0; i < len; i++) {
    //_data[0] = samples[i]; 

    //dsu_clr();
    //long acc = dsu_fmacss(coeff_addr, data_addr, 5);

    //int16_t y0 = (int16_t)dsu_ashr3(acc, shiftAmount);
    //samples[i] = y0;

    ////_data[2] = _data[1]; // x[n-2] = x[n-1]
    ////_data[1] = _data[0]; // x[n-1] = x[n]
    ////_data[4] = _data[3]; // y[n-2] = y[n-1]
    ////_data[3] = y0;       // y[n-1] = y[n]
    //// --- REPLACE STEP 5 WITH THIS OPTIMIZATION ---
    //// Move 32-bits of X history simultaneously by casting to uint32_t
    //*(uint32_t*)&_data[1] = *(uint32_t*)&_data[0];

    //// Move 16-bits of Y history and load the new y0 output
    //_data[4] = _data[3];
    //_data[3] = y0;
  //}

  //_x1 = _data[1]; _x2 = _data[2];
  //_y1 = _data[3]; _y2 = _data[4];
//}

// Cascade wrapper implementation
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
  for (uint8_t i = 0; i < _numSections - 1; i++) {
    y = _sections[i].update(y, _sections[i].getShift());
  }
  y = _sections[_numSections - 1].update(y, _sections[_numSections - 1].getShift());
  return y;
}

void uDSU_BiquadCascade::processBlock(int16_t *samples, uint16_t len) {
  if (len == 0 || _numSections == 0) return;

  for (uint8_t i = 0; i < _numSections - 1; i++) {
    _sections[i].processBlock(samples, len, _sections[i].getShift());
  }
  _sections[_numSections - 1].processBlock(
      samples, len, _sections[_numSections - 1].getShift());
}



