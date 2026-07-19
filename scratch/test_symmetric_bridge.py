import serial
import time

def test_direction(tx_port, rx_port, direction_name):
    print(f"\n--- Testing {direction_name} ---")
    try:
        ser_tx = serial.Serial(tx_port, 115200, timeout=2)
        ser_rx = serial.Serial(rx_port, 115200, timeout=2)
        
        # Flush buffers
        ser_tx.reset_output_buffer()
        ser_tx.reset_input_buffer()
        ser_rx.reset_input_buffer()
        ser_rx.reset_output_buffer()
        
        time.sleep(1) # Let serial settle
        
        # Prepare 32-byte exact message
        test_msg = f"Test MSG from {tx_port} to {rx_port}"
        packet = test_msg.ljust(32, '\0').encode('utf-8')
        
        print(f"[{direction_name}] Writing 32 bytes to {tx_port}...")
        ser_tx.write(packet)
        ser_tx.flush()
        
        print(f"[{direction_name}] Reading 32 bytes from {rx_port}...")
        received_data = ser_rx.read(32)
        
        if len(received_data) == 32:
            received_str = received_data.decode('utf-8', errors='ignore').strip('\0')
            print(f"[{direction_name}] SUCCESS: Received 32 bytes: '{received_str}'")
            status = True
        else:
            print(f"[{direction_name}] FAIL: Timed out or received partial data: {len(received_data)} bytes")
            status = False
            
        ser_tx.close()
        ser_rx.close()
        return status
    except Exception as e:
        print(f"[{direction_name}] ERROR: {e}")
        return False

# Swapped addresses and symmetric bridge configuration
time.sleep(2)
ok_tx = test_direction('/dev/ttyACM0', '/dev/ttyACM1', "ACM0 (Transmitter) -> ACM1 (Receiver)")
time.sleep(1)
ok_rx = test_direction('/dev/ttyACM1', '/dev/ttyACM0', "ACM1 (Receiver) -> ACM0 (Transmitter)")

print("\n=== FINAL TEST SUMMARY ===")
print(f"Transmitter -> Receiver (ACM0 -> ACM1): {'PASS' if ok_tx else 'FAIL'}")
print(f"Receiver -> Transmitter (ACM1 -> ACM0): {'PASS' if ok_rx else 'FAIL'}")
