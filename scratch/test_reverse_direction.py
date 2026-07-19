import serial
import time
import threading

def monitor_tx_bridge():
    print("[BRIDGE RX] Starting monitor on ACM0...")
    try:
        ser_bridge = serial.Serial('/dev/ttyACM0', 115200, timeout=1)
        ser_bridge.reset_input_buffer()
        start_time = time.time()
        # Read raw 32-byte packets
        while time.time() - start_time < 12:
            if ser_bridge.in_waiting >= 32:
                data = ser_bridge.read(32)
                print(f"[BRIDGE RX] Received 32 bytes: {data}")
            time.sleep(0.01)
        ser_bridge.close()
    except Exception as e:
        print(f"[BRIDGE RX Error] {e}")

def run_rx_sender():
    print("[RX SENDER] Starting sender on ACM1...")
    try:
        ser_rx = serial.Serial('/dev/ttyACM1', 115200, timeout=1)
        time.sleep(3) # Wait for setup
        
        # We can send a command to Deneyap Kart, but wait! Does the receiver firmware have a command to send packets?
        # Let's check receiver/src/main.cpp to see if it listens on Serial and sends over nRF24.
        # No, the receiver/src/main.cpp ONLY listens on nRF24 and writes to Serial. It does NOT read from Serial and write to nRF24!
        # If we want to test reverse direction, we can write a quick firmware on Deneyap Kart to send packets to the bridge!
        pass
    except Exception as e:
        print(f"[RX SENDER Error] {e}")
