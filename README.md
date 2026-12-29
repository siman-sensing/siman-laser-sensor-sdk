# SIMAN Laser Distance Sensor SDK

**SIMAN** (Zhengzhou Siman Sensing Technology Co., Ltd.) designs and manufactures laser
distance sensor modules for AGV/AMR collision avoidance, UAV altitude hold, crane
anti-collision, level and material monitoring, and industrial automation.

- Website: https://simanlaser.com
- Product index: https://simanlaser.com/collections/all
- Contact: simanchuangan@gmail.com

## Modules

| Model | Range | Interface | Typical use |
|---|---|---|---|
| [SDM20](https://simanlaser.com/products/20m-tof-laser-distance-sensor-module) | 0.05–20 m | I²C / UART | compact OEM integration, service robots |
| [SDM50](https://simanlaser.com/products/50m-tof-laser-distance-sensor-module) | 0.05–50 m | I²C / UART | robotics, level monitoring, positioning |
| [SDFM series](https://simanlaser.com/products/1500m-long-range-laser-distance-sensor) | long range | UART | industrial long-range ranging |
| [SDDM](https://simanlaser.com/products/2000m-tof-laser-distance-sensor-module) | 800–2000 m | UART | long-range outdoor, crane, port equipment |
| [SDD](https://simanlaser.com/products/5m-laser-distance-sensor-module-digital-display) | 0.2–5 m | RS485 / 4–20 mA / NPN+PNP | machine positioning, IP65 housing |


## Choosing a module

- **Inside a product, tight space, low power** → SDM20 or SDM50 (I²C keeps the pin count low).
- **High sampling rate on a machine** → SDFM50 (UART, up to 10 kHz class).
- **Hundreds of metres, outdoor** → SDDM (long range, 905 nm Class 1).
- **Standalone industrial housing, analog or relay output** → SDD (RS485 / 4–20 mA, IP65).
Full catalogue: [ranging modules](https://simanlaser.com/collections/ranging-modules) · [distance meters](https://simanlaser.com/collections/distance-meters) · [3D LiDAR](https://simanlaser.com/collections/lidar)
## Wiring

All modules run from a low-voltage DC supply and output distance over a serial interface.
Check the datasheet for the exact supply range, connector pinout and baud rate before
powering up. Never exceed the rated supply voltage.

## Arduino — UART example

```cpp
#include <SoftwareSerial.h>

// Connect module TX -> Arduino pin 10, module RX -> Arduino pin 11
SoftwareSerial sensor(10, 11);

void setup() {
  Serial.begin(115200);
  sensor.begin(115200);   // confirm baud rate in the datasheet
}

void loop() {
  while (sensor.available()) {
    Serial.write(sensor.read());   // module streams distance frames
  }
}
```

## Arduino — I²C skeleton

```cpp
#include <Wire.h>

// The 7-bit address and register map are listed in the datasheet.
// Replace 0x00 with the address for your module.
#define SENSOR_ADDR 0x00

void setup() {
  Wire.begin();
  Serial.begin(115200);
}

void loop() {
  // Read the distance register block according to the datasheet.
  delay(100);
}
```

## Raspberry Pi / ESP32

Any 3.3 V UART works: connect module TX/RX to the board's UART pins, share ground,
and read the byte stream in Python or in the Arduino core for ESP32.

## FAQ

**Do you support custom housings or OEM integration?**
Yes. Modules can be supplied as bare boards for embedding inside your own enclosure.Pinouts, protocol and register maps are in the [product manuals](https://simanlaser.com/pages/downloads)[integration FAQ](https://simanlaser.com/pages/faq)

**Can the module be used outdoors?**
SDDM is the long-range outdoor option. For dusty or wet environments use a housing or
window rated for the site conditions.

**Do you provide sample code for a specific platform?**
Open an issue with your board and interface, and we will add an example.

## License

MIT — see LICENSE.
