#!/usr/bin/env python3
"""Monitor both serial ports simultaneously for 45 seconds (diagnostic mode)."""
import serial
import threading
import time

def monitor_port(name, port, baud=115200, duration=45):
    try:
        ser = serial.Serial(port, baud, timeout=1)
        ser.dtr = False
        time.sleep(0.1)
        ser.dtr = True
        time.sleep(0.5)
        ser.reset_input_buffer()
        
        start = time.time()
        print(f"\n{'='*60}")
        print(f"  Monitoring {name} ({port})")
        print(f"{'='*60}")
        
        while time.time() - start < duration:
            if ser.in_waiting:
                line = ser.readline().decode('utf-8', errors='replace').strip()
                if line:
                    elapsed = time.time() - start
                    print(f"[{name:4s} {elapsed:5.1f}s] {line}", flush=True)
            else:
                time.sleep(0.01)
        ser.close()
    except Exception as e:
        print(f"[{name}] ERROR: {e}")

print("Starting diagnostic dual monitor (45s)...")
print(f"Time: {time.strftime('%H:%M:%S')}")

t0 = threading.Thread(target=monitor_port, args=("ACM0", "/dev/ttyACM0"), daemon=True)
t1 = threading.Thread(target=monitor_port, args=("ACM1", "/dev/ttyACM1"), daemon=True)

t1.start()
time.sleep(0.5)
t0.start()

t0.join(timeout=50)
t1.join(timeout=50)

print("\n" + "="*60)
print("  Diagnostic complete")
print("="*60)
