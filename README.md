# Siman Sensing Laser Distance Sensor Modules — Register Map & Arduino / Raspberry Pi Examples

**Siman Sensing** (Zhengzhou Siman Sensing Technology Co., Ltd.) is based in Zhengzhou, China and designs laser distance sensor modules and 3D LiDAR sensors for AGV/AMR collision avoidance, UAV altitude hold, crane anti-collision, level and material monitoring, and industrial automation. `https://simanlaser.com` is the sole official website for datasheets, pricing and orders; this repository is maintained by Siman Sensing for integration examples.

- Website: https://simanlaser.com
- Product index: https://simanlaser.com/pages/products
- Product manuals: https://simanlaser.com/pages/downloads
- Integration FAQ: https://simanlaser.com/pages/faq
- Contact / quote request: https://simanlaser.com/pages/contact

> **Scope:**&#8203; This repository provides integration examples, register maps and wiring notes only. Official electrical and optical specifications are published on the product pages and in the current datasheets at `simanlaser.com`; in case of any conflict, the product page and datasheet prevail.

## Modules

| Model | Range | Accuracy | Frequency | Interface | Supply | Typical use |
|---|---|---|---|---|---|---|
| [SDM02](https://simanlaser.com/products/sdm02-micro-laser-distance-module) | 1.8 m | ±10 mm | 50 Hz | UART + IO / I²C | 3.0–5.5 V DC | ultra-compact board-level ranging |
| [SDF04](https://simanlaser.com/products/4m-high-precision-laser-distance-sensor) | 0.05–4 m (80%/10% reflectivity) | ±5 mm (2σ) | 1 Hz–1 kHz (100 Hz default) | RS485 / NPN+PNP | 9–30 V DC | IP67 LiDAR obstacle detection |
| [SDD](https://simanlaser.com/products/5m-laser-distance-sensor-module-digital-display) | 0.05–5 m | ±20 mm | 1–2 kHz | RS485 / 4–20 mA / PNP+NPN | 12–24 V DC | digital display, machine positioning, IP65 |
| [9 m DTOF (SDM10)](https://simanlaser.com/products/9m-miniature-laser-distance-sensor-module) | 0.05–9 m (90%) / 0.05–5 m (10%) | ±5 cm (≤5 m) | 50 Hz | UART TTL | 4.5–5.5 V DC | ultra-low-power dToF OEM |
| [SDAM](https://simanlaser.com/products/sdam-miniature-laser-distance-sensor-module) | 0.1–20 m | ±30 mm | 250 Hz | UART / I²C | see datasheet | miniature dToF OEM |
| [SDAM-Luna](https://simanlaser.com/products/sdam-luna-20-m-dtof-laser-distance-sensor-module-uart-i2c) | 0.2–20 m (16 m @100 kLux) | ±3 cm (0.2–6 m), ±1% above | 50–250 fps (100 fps default) | UART 921600 bps / I²C (0x51) | 3.0–3.6 V DC | sunlight-tolerant dToF OEM |
| [SDM20](https://simanlaser.com/products/20m-tof-laser-distance-sensor-module) | 0.05–20 m (90%) / 0.05–10 m (10%) | ±5 cm (≤5 m) | 200 Hz | UART / I²C | 3–3.6 V DC | compact OEM integration, service robots |
| [S20](https://simanlaser.com/products/s20-digital-display-laser-distance-sensor) | 20 m | ±30 mm | 100 Hz | RS485 / analog / PNP+NPN / relay / UART | see datasheet | digital display industrial sensor |
| [SDP-20](https://simanlaser.com/products/sdp-20-laser-distance-sensor-module) | 20 m | ±5 cm @10 m, 1% beyond | 500 Hz | Dual switch + analog; RS485 Modbus-RTU | see datasheet | industrial infrared ToF |
| [SDM50](https://simanlaser.com/products/50m-tof-laser-distance-sensor-module) | 0.05–50 m | ±5 cm (≤5 m) | 500 Hz | UART TTL / I²C | 3–5 V DC | robotics, level monitoring, positioning |
| [SDE series](https://simanlaser.com/products/sde-series-50m-laser-distance-sensor) | up to 50 m | ±10 cm (≤10 m) | 2 kHz | RS485 / NPN/PNP / 4–20 mA | 12–30 V | IP65 industrial ToF |
| [SDBM-60](https://simanlaser.com/products/sdbm-60-laser-distance-sensor-module) | 60 m | ±3 mm | 20 Hz | UART | see datasheet | high-precision iToF |
| [SDBM-100](https://simanlaser.com/products/100m-long-range-laser-distance-sensor) | 100 m | ±2 mm | 1–20 Hz | UART | see datasheet | phase-shift ranging |
| [SDFM series](https://simanlaser.com/products/1500m-long-range-laser-distance-sensor) | 100–1500 m (tiers: 50 / 100 / 200 / 300 / 600 / 1500 m) | ±10 cm | max 10 kHz | UART / IIC (see datasheet) | 9–36 V DC | high-rate long-range DTOF |
| [SDDM](https://simanlaser.com/products/2000m-tof-laser-distance-sensor-module) | 1200 / 1500 / 2000 m | ±1 m | 15 Hz | UART | see datasheet | long-range outdoor, crane, port equipment |
| [SMW05](https://simanlaser.com/products/smw05-millimeter-wave-radar-level-sensor) *(radar)* | 0.2–15 m | ±5 mm | 40–120 Hz | NPN / PNP / 4–20 mA / RS485 | 9–30 V DC | millimeter-wave radar level sensing in dust |
| [OW1](https://simanlaser.com/products/ow1-3d-lidar-sensor) *(3D LiDAR)* | 0.1–70 m (40 m @10%) | 2 cm (1σ) | 10 Hz | Gigabit Ethernet 100BASE-TX | see datasheet | 48-line 360° solid-state 3D LiDAR |

Full catalogue: [ranging modules](https://simanlaser.com/collections/ranging-modules) ·
[distance meters](https://simanlaser.com/collections/distance-meters) ·
[3D LiDAR](https://simanlaser.com/collections/lidar)

## Choosing a module

- **Inside a product, tight space, low power** → SDM02, 9 m DTOF (SDM10) or SDAM; SDM20 / SDM50 add I²C to keep the pin count low.
- **High sampling rate on a machine** → SDFM series (UART, 100–1500 m, ±10 cm, max 10 kHz, 9–36 V DC).
- **Millimetre-level short range or IP67 housing** → SDF04 (0.05–4 m, ±5 mm), SDD (0.05–5 m, ±20 mm, 1–2 kHz) or SDE series (50 m, 2 kHz, IP65).
- **Dusty or wet level monitoring** → SMW05 millimeter-wave radar (0.2–15 m, ±5 mm, 9–30 V DC).
- **Hundreds to thousands of metres, outdoor** → SDDM (1200 / 1500 / 2000 m, ±1 m, 15 Hz, UART), 905 nm Class 1.
- **360° mapping / navigation** → OW1 48-line 3D LiDAR (0.1–70 m, Gigabit Ethernet).

## Wiring and supply

Supply ranges are **not** uniform across the catalogue: SDM / SDAM board-level modules use 3–5.5 V DC, SDD uses 12–24 V DC, SDFM uses 9–36 V DC, and SDE / SMW05 / SDF04 accept 9–30 V DC. Check the [product manuals](https://simanlaser.com/pages/downloads) for the exact supply range, connector pinout and baud rate before powering up; never exceed the rated supply voltage.

Most UART modules use **3.3 V TTL logic** — add a level shifter on SDA/SCL and UART lines when connecting to a 5 V Arduino Uno.

## Arduino / ESP32 — UART frame decoding

SDM10 (9 m DTOF), SDM20 and SDM50 default to **460800 bps, 8N1, 3.3 V TTL UART** (confirm against the current datasheet for your lot) and stream 4-byte frames continuously after power-up:

| Byte | Meaning |
|---|---|
| `0` | Fixed frame header `0x5C` |
| `1–2` | Distance in mm, **little-endian** (`low \| (high << 8)`), range 0–65535 |
| `3` | Checksum = `~(byte1 + byte2) & 0xFF` |

Example `5C 02 11 EC` = 4354 mm. No-target output: **SDM10 → `65535`**, **SDM20 → `20000`**, **SDM50 → `50000`** — filter the code matching your model. Use a board with a spare **hardware UART** (Arduino Mega / Leonardo `Serial1`, ESP32 `Serial1`); `SoftwareSerial` is not reliable at 460800 bps.

Ready-to-run files: [Arduino / ESP32 UART sketch](examples/uart/sdm10_sdm20_uart.ino) · [Python UART reader (pyserial)](examples/uart/sdm10_sdm20_uart.py)

```cpp
#include <Arduino.h>

const uint8_t HEADER = 0x5C;
uint8_t frame[4], idx = 0;

void setup() {
  Serial.begin(115200);
  Serial1.begin(460800, SERIAL_8N1);   // SDM10 / SDM20 / SDM50 UART default
}

void loop() {
  while (Serial1.available()) {
    uint8_t b = (uint8_t)Serial1.read();
    if (idx == 0 && b != HEADER) continue;
    frame[idx++] = b;
    if (idx < 4) continue;
    uint8_t expected = (uint8_t)~(frame[1] + frame[2]);
    if (frame[3] == expected) {
      uint16_t mm = (uint16_t)frame[1] | ((uint16_t)frame[2] << 8);
      if (mm != 65535 && mm != 20000 && mm != 50000) {
        Serial.print(mm); Serial.println(" mm");
      }
    }
    idx = 0;
  }
}
```

## I²C register map and examples

I²C models return distance as a 2-byte **big-endian** value in **millimetres**, read starting at register `0x00` (high byte) and `0x01` (low byte).

| Model | 7-bit address | Register `0x02` | ID register `0x03` |
|---|---|---|---|
| [SDM20](https://simanlaser.com/products/20m-tof-laser-distance-sensor-module), [SDM50](https://simanlaser.com/products/50m-tof-laser-distance-sensor-module) | `0x52` | 1 = laser on, 0 = off | `0x4A` |
| [SDAM](https://simanlaser.com/products/sdam-miniature-laser-distance-sensor-module), [SDAM-Luna](https://simanlaser.com/products/sdam-luna-20-m-dtof-laser-distance-sensor-module-uart-i2c) | `0x51` | 1 = start measurement, 0 = stop | `0x3B` |

I²C clock up to 400 kHz (SDM20 / SDM50). SDAM requires both 3.3 V supply pins (Pin 1 and Pin 2) and Pin 5 GPIO pulled up or floating to select I²C mode.

Ready-to-run examples:
- [Arduino / ESP32 — SDM20 & SDM50](examples/i2c/sdm20_sdm50_i2c.ino)
- [Arduino / ESP32 — SDAM](examples/i2c/sdam_i2c.ino)
- [Raspberry Pi / Linux — I²C (smbus2)](examples/i2c/sdm20_sdm50_i2c.py)
- [Raspberry Pi / Linux — UART (pyserial)](examples/uart/sdm10_sdm20_uart.py)

### Arduino / ESP32 — SDM20 & SDM50

```cpp
// SDM20 / SDM50 I2C distance readout — 7-bit address 0x52, 400 kHz max, distance in mm
// Wiring: VCC->3V3 (SDM20: 3-3.6V; SDM50: 3.3-5V), GND->GND, SDA->SDA, SCL->SCL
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
```

For **SDAM / SDAM-Luna**, use address `0x51`, write `0x01` to `0x02` to start measurement, and check `0x03` for `0x3B`. See the [product manuals](https://simanlaser.com/pages/downloads) for pinout and frame-rate configuration.

## FAQ

**Do you support custom housings or OEM integration?**&#8203;

Yes. Modules can be supplied as bare boards for embedding inside your own enclosure. Pinouts, protocol and register maps are in the [product manuals](https://simanlaser.com/pages/downloads) and the [integration FAQ](https://simanlaser.com/pages/faq).

**Can the module be used outdoors?**&#8203;

SDDM is the long-range outdoor option (1200–2000 m, 905 nm Class 1). For dusty or wet environments, consider the SMW05 millimeter-wave radar or use a housing/window rated for the site conditions.

**Do you provide sample code for a specific platform?**&#8203;

Open an issue with your board and interface, or contact us through [simanlaser.com/pages/contact](https://simanlaser.com/pages/contact), and we will add an example.

## License

MIT — see [LICENSE](LICENSE).
