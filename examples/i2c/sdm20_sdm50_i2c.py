#!/usr/bin/env python3
"""SIMAN SDM10 / SDM20 / SDM50 - UART TTL distance reader.

460800 bps, 8N1, 3.3 V TTL
Frame (4 bytes): 0x5C | low | high | checksum
  distance (mm) = low | (high << 8)   (little-endian)
  checksum      = ~(low + high) & 0xFF
No target: SDM10 -> 65535, SDM20 / SDM50 -> 20000
Requires: pip install pyserial
"""

import sys
import serial

BAUD = 460800
HEADER = 0x5C
FRAME_LEN = 4
NO_TARGET = (65535, 20000)


def decode(frame):
    if frame[0] != HEADER:
        return None
    if frame[3] != (~(frame[1] + frame[2])) & 0xFF:
        return None
    mm = frame[1] | (frame[2] << 8)
    return None if mm in NO_TARGET else mm


def main():
    port = sys.argv[1] if len(sys.argv) > 1 else "/dev/ttyUSB0"
    with serial.Serial(port, BAUD, bytesize=8, parity="N", stopbits=1, timeout=0.2) as s:
        print(f"Reading {port} @ {BAUD} bps ... Ctrl+C to stop")
        buf = bytearray()
        while True:
            buf.extend(s.read(64))
            while len(buf) >= FRAME_LEN:
                i = buf.find(HEADER)
                if i < 0:
                    buf.clear()
                    break
                if i:
                    del buf[:i]
                if len(buf) < FRAME_LEN:
                    break
                mm = decode(bytes(buf[:FRAME_LEN]))
                del buf[:FRAME_LEN]
                if mm is not None:
                    print(f"{mm} mm / {mm / 1000:.3f} m")


if __name__ == "__&#8203;main__":
    try:
        main()
    except KeyboardInterrupt:
        print("\nStopped.")
