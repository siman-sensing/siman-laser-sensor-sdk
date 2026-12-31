#!/usr/bin/env python3
"""SDM20 / SDM50 I2C readout on Raspberry Pi / Linux (pip install smbus2)."""
import time
from smbus2 import SMBus

ADDR = 0x52          # 7-bit factory default
REG_DIST = 0x00      # 0x00 high byte, 0x01 low byte, unit mm
REG_LASER = 0x02
REG_ID = 0x03        # expected 0x4A

with SMBus(1) as bus:  # /dev/i2c-1 on Raspberry Pi
    print(f"LiDAR ID: 0x{bus.read_byte_data(ADDR, REG_ID):02X} (expect 0x4A)")
    bus.write_byte_data(ADDR, REG_LASER, 0x01)
    try:
        while True:
            hi, lo = bus.read_i2c_block_data(ADDR, REG_DIST, 2)
            mm = (hi << 8) | lo
            if mm in (20000, 50000):
                print("No target detected")
            else:
                print(f"Distance: {mm} mm ({mm / 1000.0:.3f} m)")
            time.sleep(0.05)
    except KeyboardInterrupt:
        bus.write_byte_data(ADDR, REG_LASER, 0x00)  # laser off
