import serial
import sys
import time

port = '/dev/ttyACM1'
baud = 115200

print(f"=== Monitoring {port} at {baud} ===")
try:
    ser = serial.Serial(port, baud, timeout=1)
    # Toggle DTR/RTS to reset the board and capture the boot logs
    ser.setDTR(False)
    ser.setRTS(False)
    time.sleep(0.1)
    ser.setDTR(True)
    ser.setRTS(True)
    
    while True:
        if ser.in_waiting > 0:
            data = ser.read(ser.in_waiting)
            try:
                text = data.decode('utf-8', errors='replace')
                sys.stdout.write(text)
                sys.stdout.flush()
            except Exception as e:
                print(f"\n[decode error: {e}]")
        time.sleep(0.01)
except KeyboardInterrupt:
    print("\nExiting.")
except Exception as e:
    print(f"\nError: {e}")
