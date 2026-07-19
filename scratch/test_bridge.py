#!/usr/bin/env python3
import serial
import threading
import time

def read_receiver():
    try:
        # ACM1 is Deneyap (Receiver)
        rx = serial.Serial('/dev/ttyACM1', 115200, timeout=1)
        rx.dtr = True
        time.sleep(0.5)
        rx.reset_input_buffer()
        print("[RX Thread] Connected to Deneyap (ACM1). Listening for packets...")
        
        while running:
            if rx.in_waiting:
                line = rx.readline().decode('utf-8', errors='replace').strip()
                if line:
                    print(f"  [Deneyap Received] {line}")
            else:
                time.sleep(0.01)
        rx.close()
    except Exception as e:
        print(f"[RX Thread] Error: {e}")

running = True
t = threading.Thread(target=read_receiver, daemon=True)
t.start()

time.sleep(1) # wait for receiver thread to initialize

try:
    # ACM0 is DevKit (Transmitter Bridge)
    tx = serial.Serial('/dev/ttyACM0', 115200, timeout=1)
    tx.dtr = True
    time.sleep(0.5)
    tx.reset_input_buffer()
    print("[TX Thread] Connected to DevKit Bridge (ACM0).")
    
    # Wait for the startup prints from DevKit
    time.sleep(1.5)
    while tx.in_waiting:
        line = tx.readline().decode('utf-8', errors='replace').strip()
        if line:
            print(f"  [DevKit Boot] {line}")

    test_messages = [
        "Hello Noor",
        "nRF24 Bridge",
        "Bytes via USB!"
    ]
    
    for msg in test_messages:
        print(f"\n---> Sending via USB to DevKit: '{msg}'")
        tx.write((msg + '\n').encode('utf-8'))
        tx.flush()
        
        # Read DevKit output response
        time.sleep(0.5)
        while tx.in_waiting:
            line = tx.readline().decode('utf-8', errors='replace').strip()
            if line:
                print(f"  [DevKit Output] {line}")
        time.sleep(0.5)

    print("\nWaiting 2 more seconds for any trailing output...")
    time.sleep(2)
    tx.close()

except Exception as e:
    print(f"[TX Thread] Error: {e}")

running = False
time.sleep(0.5)
print("Bridge test complete.")
