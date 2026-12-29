// SDM20 / SDM50 I2C distance readout
// 7-bit address 0x52, 400 kHz max, distance in mm (big-endian)
// Wiring: VCC->3V3 (SDM20: 3-3.6V; SDM50: 3.3-5V), GND->GND, SDA->SDA, SCL->SCL
// Use a 3.3 V board (ESP32 / Pico); level-shift SDA/SCL on 5 V Arduinos.
// Manuals: https://simanlaser.com/pages/downloads
#include <Wire.h>

const uint8_t SENSOR_ADDR = 0x52;
const uint8_t REG_DIST_H  = 0x00;
const uint8_t REG_LASER   = 0x02;
const uint8_t REG_ID      = 0x03;   // factory default 0x4A

uint16_t readDistanceMm() {
  Wire.beginTransmission(SENSOR_ADDR);
  Wire.write(REG_DIST_H);
  if (Wire.endTransmission(false) != 0) return 0xFFFF;
  if (Wire.requestFrom(SENSOR_ADDR, (uint8_t)2) != 2) return 0xFFFF;
  uint8_t hi = Wire.read();
  uint8_t lo = Wire.read();
  return ((uint16_t)hi << 8) | lo;
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  Wire.setClock(400000);

  Wire.beginTransmission(SENSOR_ADDR);
  Wire.write(REG_ID);
  Wire.endTransmission(false);
  Wire.requestFrom(SENSOR_ADDR, (uint8_t)1);
  Serial.print("LiDAR ID (expect 0x4A): 0x");
  Serial.println(Wire.read(), HEX);

  Wire.beginTransmission(SENSOR_ADDR);
  Wire.write(REG_LASER);
  Wire.write(0x01);                  // laser on
  Wire.endTransmission();
}

void loop() {
  uint16_t mm = readDistanceMm();
  if (mm == 0xFFFF) {
    Serial.println("I2C read failed");
  } else if (mm == 20000 || mm == 50000) {
    Serial.println("No target detected");   // 20000 = SDM20, 50000 = SDM50
  } else {
    Serial.print("Distance: ");
    Serial.print(mm);
    Serial.print(" mm / ");
    Serial.print(mm / 1000.0, 3);
    Serial.println(" m");
  }
  delay(50);
}
