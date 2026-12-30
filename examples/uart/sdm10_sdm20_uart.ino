// SIMAN SDM10 / SDM20 / SDM50 — UART TTL distance reader
// Verified against the official SDM10 and SDM20 user manuals:
//   460800 bps, 8 data bits, 1 stop bit, no parity (8N1), 3.3 V TTL
//   Frame (4 bytes): 0x5C | distance low | distance high | checksum
//   distance (mm) = low | (high << 8)  (little-endian)
//   checksum = ~(low + high) & 0xFF
//   Example: 5C 02 11 EC -> 4354 mm
//   No target: SDM10 outputs 65535, SDM20 / SDM50 output 20000
//
// Use a board with a spare HARDWARE UART (Arduino Mega / Leonardo Serial1,
// ESP32 Serial1). SoftwareSerial is not reliable at 460800 bps.

const uint8_t FRAME_HEADER = 0x5C;
const uint32_t BAUD_RATE   = 460800;

uint8_t frame[4];
uint8_t idx = 0;

bool decodeFrame(uint8_t *f, uint16_t &mm) {
  uint8_t expected = (uint8_t)~(f[1] + f[2]);
  if (f[3] != expected) return false;
  mm = (uint16_t)f[1] | ((uint16_t)f[2] << 8);
  return true;
}

void setup() {
  Serial.begin(115200);
  Serial1.begin(BAUD_RATE, SERIAL_8N1);   // module UART (Mega, Leonardo, ESP32)
  Serial.println("SIMAN SDM10/SDM20/SDM50 UART reader - 460800 bps");
}

void loop() {
  while (Serial1.available()) {
    uint8_t b = (uint8_t)Serial1.read();

    if (idx == 0 && b != FRAME_HEADER) continue;   // sync on 0x5C
    frame[idx++] = b;
    if (idx < 4) continue;

    uint16_t mm;
    if (decodeFrame(frame, mm)) {
      if (mm == 65535 || mm == 20000) {
        Serial.println("No target");
      } else {
        Serial.print(mm);
        Serial.print(" mm / ");
        Serial.print(mm / 1000.0, 3);
        Serial.println(" m");
      }
      idx = 0;
    } else {
      // Checksum failed: resync if a 0x5C appeared inside the payload
      uint8_t next = 0;
      for (uint8_t i = 1; i < 4; i++) {
        if (frame[i] == FRAME_HEADER) { next = i; break; }
      }
      if (next > 0) {
        frame[0] = FRAME_HEADER;
        idx = 1;
      } else {
        idx = 0;
      }
    }
  }
}
