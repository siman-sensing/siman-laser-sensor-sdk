// SDAM dToF module I2C readout (7-bit address 0x51, distance in mm)
// Pins: 1 = 3.3V LASER, 2 = 3.3V (BOTH to 3.3 V), 3 = SDA, 4 = SCL,
//       5 = GPIO (pull up or leave floating for I2C mode), 6 = GND
#include <Wire.h>

const uint8_t SENSOR_ADDR = 0x51;
const uint8_t REG_DIST_H  = 0x00;
const uint8_t REG_MEASURE = 0x02;   // 1 = start, 0 = stop
const uint8_t REG_TEST    = 0x03;   // default 0x3B

uint16_t readDistanceMm() {
  Wire.beginTransmission(SENSOR_ADDR);
  Wire.write(REG_DIST_H);
  if (Wire.endTransmission(false) != 0) return 0xFFFF;
  if (Wire.requestFrom(SENSOR_ADDR, (uint8_t)2) != 2) return 0xFFFF;
  return ((uint16_t)Wire.read() << 8) | Wire.read();
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  Wire.setClock(400000);

  Wire.beginTransmission(SENSOR_ADDR);
  Wire.write(REG_TEST);
  Wire.endTransmission(false);
  Wire.requestFrom(SENSOR_ADDR, (uint8_t)1);
  Serial.print("Test register (expect 0x3B): 0x");
  Serial.println(Wire.read(), HEX);

  Wire.beginTransmission(SENSOR_ADDR);
  Wire.write(REG_MEASURE);
  Wire.write(0x01);                  // start measurement
  Wire.endTransmission();
}

void loop() {
  uint16_t mm = readDistanceMm();
  if (mm == 0xFFFF) {
    Serial.println("I2C read failed");
  } else {
    Serial.print("Distance: ");
    Serial.print(mm);
    Serial.print(" mm / ");
    Serial.print(mm / 1000.0, 3);
    Serial.println(" m");
  }
  delay(20);                         // SDAM default 100 fps
}
