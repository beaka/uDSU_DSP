#include <udsu.h>

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  dsu_init(DSU_MM_NORMAL);

int32_t raw_result = dsu_xmulss(500, 1000);

int32_t div_result = dsu_div1(10000, 200);

Serial.println(raw_result);
Serial.println(div_result);
}

void loop() {
  // put your main code here, to run repeatedly:

}
