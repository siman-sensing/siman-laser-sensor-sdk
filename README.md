# SIMAN Laser Distance Sensor SDK

**SIMAN** (Zhengzhou Siman Sensing Technology Co., Ltd.) designs and manufactures laser
distance sensor modules for AGV/AMR collision avoidance, UAV altitude hold, crane
anti-collision, level and material monitoring, and industrial automation.

- Website: https://simanlaser.com
- Product index: https://simanlaser.com/pages/products
- Product manuals: https://simanlaser.com/pages/downloads
- Contact: simanchuangan@gmail.com

## Modules

| Model | Range | Interface | Typical use |
|---|---|---|---|
| [SDM20](https://simanlaser.com/products/20m-tof-laser-distance-sensor-module) | 0.05–20 m | I²C / UART | compact OEM integration, service robots |
| [SDM50](https://simanlaser.com/products/50m-tof-laser-distance-sensor-module) | 0.05–50 m | I²C / UART | robotics, level monitoring, positioning |
| [SDFM series](https://simanlaser.com/products/1500m-long-range-laser-distance-sensor) | long range | UART | industrial long-range ranging |
| [SDDM](https://simanlaser.com/products/2000m-tof-laser-distance-sensor-module) | 800–2000 m | UART | long-range outdoor, crane, port equipment |
| [SDD](https://simanlaser.com/products/5m-laser-distance-sensor-module-digital-display) | 0.2–5 m | RS485 / 4–20 mA / NPN+PNP | machine positioning, IP65 housing |

Full electrical and optical specifications are on each product page. Values above are nominal
and must be confirmed against the current datasheet.

## Choosing a module

- **Inside a product, tight space, low power** → SDM20 or SDM50 (I²C keeps the pin count low).
- **High sampling rate on a machine** → SDFM series (UART, up to 10 kHz class).
- **Hundreds of metres, outdoor** → SDDM (long range, 905 nm Class 1).
- **Standalone industrial housing, analog or relay output** → SDD (RS485 / 4–20 mA, IP65).

Full catalogue: [ranging modules](https://simanlaser.com/collections/ranging-modules) ·
[distance meters](https://simanlaser.com/collections/distance-meters) ·
[3D LiDAR](https://simanlaser.com/collections/lidar)

## Wiring

All modules run from a low-voltage DC supply and output distance over a UART or I²C interface.
Check the [product manuals](https://simanlaser.com/pages/downloads) for the exact supply range,
connector pinout and baud rate before powering up. Never exceed the rated supply voltage.
Most UART modules use **3.3 V TTL logic** — add a level shifter on SDA/SCL and UART lines
when connecting to a 5 V Arduino Uno.

## Arduino / ESP32 — UART example (complete frame decode)

SDM10, SDM20 and SDM50 default to **460800 bps, 8N1, 3.3 V TTL UART** and stream
4-byte frames continuously after power-up:

| Byte | Meaning |
|---|---|
| `0` | Fixed frame header `0x5C` |
| `1–2` | Distance in mm, **little-endian** (`low \| (high << 8)`), range 0–65535 |
| `3` | Checksum = `~(byte1 + byte2) & 0xFF` |

Example `5C 02 11 EC` = 4354 mm. No target: SDM10 outputs `65535`, SDM20 / SDM50
output `20000`. Use a board with a spare **hardware UART** (Arduino Mega / Leonardo
`Serial1`, ESP32 `Serial1`) — `SoftwareSerial` is not reliable at 460800 bps.

Full ready-to-run sketch:
[examples/uart/sdm10_sdm20_uart.ino](examples/uart/sdm10_sdm20_uart.ino)

```cpp
#include <Arduino.h>

const uint8_t HEADER = 0x5C;
uint8_t frame[4], idx = 0;

void setup() {
  Serial.begin(115200);
  Serial1.begin(460800, SERIAL_8N1);   // SDM10 / SDM20 / SDM50 default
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
      if (mm != 65535 && mm != 20000) {
        Serial.print(mm); Serial.println(" mm");
      }
    }
    idx = 0;
  }
}
## I²C examples (verified against the official manuals)

All modules return distance as a 2-byte **big-endian** value in **millimetres**,
read starting at register `0x00` (high byte) and `0x01` (low byte).

| Model | 7-bit address | Register `0x02` | ID register `0x03` |
|---|---|---|---|
| [SDM20](https://simanlaser.com/products/20m-tof-laser-distance-sensor-module), [SDM50](https://simanlaser.com/products/50m-tof-laser-distance-sensor-module) | `0x52` | 1 = laser on, 0 = off | `0x4A` |
| [SDAM](https://simanlaser.com/products/sdam-miniature-laser-distance-sensor-module) | `0x51` | 1 = start measurement, 0 = stop | `0x3B` |

I²C clock up to 400 kHz (SDM20 / SDM50). SDAM requires both 3.3 V supply pins (Pin 1 and Pin 2)
and Pin 5 GPIO pulled up or floating to select I²C mode.
Ready-to-run sketches:
- [Arduino / ESP32 — SDM20 & SDM50](examples/i2c/sdm20_sdm50_i2c.ino)
- [Arduino / ESP32 — SDAM](examples/i2c/sdam_i2c.ino)
- [Raspberry Pi / Linux (smbus2)](examples/i2c/sdm20_sdm50_i2c.py)
- [Raspberry Pi / Linux (UART, pyserial)](examples/uart/sdm10_sdm20_uart.py)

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

For **SDAM**, use address `0x51`, write `0x01` to `0x02` to start measurement, and check
`0x03` for `0x3B`. See the [SDAM manual](https://simanlaser.com/pages/downloads) for pinout
and frame-rate configuration.

## Raspberry Pi / ESP32

Any 3.3 V UART works: connect module TX/RX to the board's UART pins, share ground,
and read the byte stream in Python or in the Arduino core for ESP32.
For I²C on Raspberry Pi / Linux, `smbus2` can read the same two distance registers
with `bus.read_i2c_block_data(0x52, 0x00, 2)`.

## FAQ

**Do you support custom housings or OEM integration?**&#8203;
Yes. Modules can be supplied as bare boards for embedding inside your own enclosure.
Pinouts, protocol and register maps are in the [product manuals](https://simanlaser.com/pages/downloads)
and the [integration FAQ](https://simanlaser.com/pages/faq).

**Can the module be used outdoors?**&#8203;
SDDM is the long-range outdoor option. For dusty or wet environments use a housing or
window rated for the site conditions.

**Do you provide sample code for a specific platform?**&#8203;
Open an issue with your board and interface, and we will add an example.

## License

MIT — see LICENSE.
