# roboTransmitter (ESP32-S3 DevKit)

This firmware configures the **ESP32-S3 DevKit** as a transparent, full-duplex serial bridge between a USB Host (such as an Android controller app) and an **nRF24L01+** radio module.

## Core Features
- **Transparent Packet-Based Forwarding**: Every byte received on the native USB CDC interface is forwarded as-is over the nRF24L01+ link in exact 32-byte chunks.
- **Protocol Independence**: No packet inspection, framing, modification, or padding is performed by the bridge.
- **Task Watchdog Timer (WDT)**: Configured with a 1-second timeout to automatically panic and reset the chip in case of loop stalls or SPI lockups.
- **Non-blocking Loop**: Utilizes non-blocking serial polls and `yield()` to maintain high performance.

## Hardware Pin Connections

| nRF24 Pin | ESP32-S3 GPIO | Notes |
|-----------|---------------|-------|
| **VCC**   | 3.3V          | Add a 10µF bypass capacitor across VCC/GND to reduce voltage ripple |
| **GND**   | GND           | Common ground |
| **CE**    | GPIO 4        | Chip Enable |
| **CSN**   | GPIO 5        | SPI Chip Select |
| **SCK**   | GPIO 12       | SPI Clock |
| **MISO**  | GPIO 13       | SPI Master In Slave Out |
| **MOSI**  | GPIO 11       | SPI Master Out Slave In |
| **IRQ**   | —             | Unused / Not connected (Polled mode) |

*Note: The native USB CDC port (Serial) is used for host communication. This is distinct from Serial0 (UART pins).*

## Communication & Radio Settings

To guarantee high-throughput, low-latency, and reliable wireless transmission:

- **Channel**: `110` (2510 MHz) — selected to avoid congested 2.4 GHz WiFi and Bluetooth bands.
- **Data Rate**: `1 Mbps` — optimal balance of range, throughput, and receiver sensitivity.
- **PA Power Level**: `RF24_PA_LOW` — reduces peak current draw to prevent hardware brownouts on DevKit 3.3V rails.
- **Auto-ACK**: `Enabled` (`true`) — automatic hardware acknowledgment enabled.
- **Retries**: `(3, 5)` — configured for a 750 µs retry delay and up to 5 hardware retries.
- **Payload Size**: Fixed `32 bytes` (dynamic payloads disabled).
- **CRC**: `16-bit` (`RF24_CRC_16`).
- **TX Address**: `0x00 0x00 0x00 0x00 0x01`
- **RX Address**: `0x00 0x00 0x00 0x00 0x02` (pipe 1)

## Build & Upload

### Option A: PlatformIO (Recommended)
1. Connect the ESP32-S3 DevKit's native USB port to your PC. It will typically enumerate as `/dev/ttyACM0` (Linux) or `COMx` (Windows).
2. Run the upload command:
   ```bash
   pio run -t upload
   ```

### Option B: Arduino IDE 2.x
1. Open the included `roboTransmitter.ino` file.
2. Install the **RF24** library by TMRh20 via the Library Manager.
3. Select board **ESP32S3 Dev Module** and set configuration:
   - **USB CDC On Boot**: *Enabled*
4. Click Upload.

## Validation and Acceptance Testing

### 1. SPI Interface Verification
Verify SPI communication by viewing the boot logs on serial.
1. Connect a serial terminal to the ESP32-S3 at `115200` baud.
2. Press the reset button on the ESP32-S3.
3. Verify that the terminal outputs:
   ```text
   OK: nRF24L01 found
   ```
   If it prints `ERROR: nRF24L01 NOT found`, double-check your SPI pins (11, 12, 13) and power connection.

### 2. Transparent Forwarding Test
1. Connect both the transmitter bridge (ESP32-S3) and receiver (Deneyap Kart) to the host PC.
2. Run the testing python script to send exactly 32-byte chunks:
   ```bash
   python3 scratch/test_bridge_32bytes.py
   ```
3. Observe that all packets are transmitted by the bridge and printed cleanly by the receiver.

### 3. Host Application Integration
When interfacing with the Android host application:
- Configure the USB Serial driver to read/write packets in blocks of exactly **32 bytes**.
- Monitor the app's diagnostic overlay: the `bytesReceived` counter must increment in lockstep with packets transmitted.
