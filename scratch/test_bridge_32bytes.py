import serial
import time
import threading

def monitor_rx():
    print("[RX] Starting monitor on ACM1...")
    try:
        ser_rx = serial.Serial('/dev/ttyACM1', 115200, timeout=1)
        ser_rx.reset_input_buffer()
        start_time = time.time()
        while time.time() - start_time < 12:
            if ser_rx.in_waiting:
                line = ser_rx.readline().decode('utf-8', errors='ignore').strip()
                print(f"[RX] {line}")
            time.sleep(0.01)
        ser_rx.close()
    except Exception as e:
        print(f"[RX Error] {e}")

def run_tx():
    print("[TX] Starting transmitter on ACM0...")
    try:
        ser_tx = serial.Serial('/dev/ttyACM0', 115200, timeout=1)
        time.sleep(3) # Wait for bridge initialization and USB CDC setup
        
        # We need to send exactly 32 bytes packets to the bridge
        for i in range(10):
            # Create a 32-byte packet
            msg = f"Hello from Bridge Packet #{i}"
            # Pad with spaces to exactly 32 bytes
            packet = msg.ljust(32, ' ').encode('utf-8')
            print(f"[TX] Sending 32 bytes: '{msg}'")
            ser_tx.write(packet)
            time.sleep(0.5)
            
        ser_tx.close()
    except Exception as e:
        print(f"[TX Error] {e}")

# Start RX monitor thread
rx_thread = threading.Thread(target=monitor_rx)
rx_thread.start()

time.sleep(1)

# Run TX
run_tx()

rx_thread.join()
print("Test completed.")
