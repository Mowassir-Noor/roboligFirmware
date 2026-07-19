import serial
import time
import threading

def monitor_rx():
    print("[RX] Starting monitor on ACM1...")
    try:
        ser_rx = serial.Serial('/dev/ttyACM1', 115200, timeout=1)
        # Flush input buffer
        ser_rx.reset_input_buffer()
        start_time = time.time()
        while time.time() - start_time < 10:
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
        time.sleep(2) # Wait for reset/init
        for i in range(10):
            msg = f"Packet #{i}\n"
            print(f"[TX] Sending: {msg.strip()}")
            ser_tx.write(msg.encode('utf-8'))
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
