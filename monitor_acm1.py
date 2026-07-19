#!/usr/bin/env python3
"""Monitor single port for board diagnostic (40s)."""
import serial, time

ser = serial.Serial('/dev/ttyACM1', 115200, timeout=1)
ser.dtr = False; time.sleep(0.1); ser.dtr = True; time.sleep(0.5)
ser.reset_input_buffer()

start = time.time()
while time.time() - start < 40:
    if ser.in_waiting:
        line = ser.readline().decode('utf-8', errors='replace').strip()
        if line: print(line, flush=True)
    else:
        time.sleep(0.01)
ser.close()
