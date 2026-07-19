# roboReceiver (Deneyap Kart 1A v2)

This firmware configures the **Deneyap Kart 1A v2** as a wireless receiver node using the nRF24L01+ radio module. It listens for incoming 32-byte packets sent by the `roboTransmitter` bridge and outputs them over USB serial.

## Hardware Pin Connections

| nRF24 Pin | Deneyap Pin | Board Label | Notes |
|-----------|-------------|-------------|-------|
| **VCC**   | 3.3V        | 3.3V        | Add a 10µF bypass capacitor across VCC/GND to reduce noise |
| **GND**   | GND         | GND         | Common ground |
| **CE**    | GPIO 38     | D8          | Also shares the physical BOOT button |
| **CSN**   | GPIO 42     | D4          | |
| **SCK**   | GPIO 41     | D5          | SPI Clock |
| **MISO**  | GPIO 40     | D6          | SPI MISO |
| **MOSI**  | GPIO 39     | D7          | SPI MOSI |
| **IRQ**   | —           | —           | Unused / Not connected |

## Radio Settings

To communicate successfully with the `roboTransmitter` bridge, the configuration must match exactly:

- **Channel**: `110` (2510 MHz) — selected to avoid 2.4 GHz WiFi and Bluetooth channel noise.
- **Data Rate**: `1 Mbps` — matching transmitter speed.
- **PA Power Level**: `RF24_PA_LOW` — reduces power supply noise on the Deneyap board.
- **Auto-ACK**: `Enabled` (`true`) — matching transmitter's Auto-ACK.
- **Retries**: `(3, 5)` — matching retry configuration.
- **Payload Size**: Fixed `32 bytes`.
- **CRC**: `16-bit` (`RF24_CRC_16`).
- **TX Address**: `0x00 0x00 0x00 0x00 0x02`
- **RX Address**: `0x00 0x00 0x00 0x00 0x01` (pipe 1)

## Build & Upload

1. Connect the Deneyap Kart 1A v2 to the PC. It typically enumerates on `/dev/ttyACM1` (Linux) or `COMx` (Windows).
2. Upload the code using PlatformIO:
   ```bash
   pio run -t upload
   ```
4. In operation, the receiver will forward raw 32-byte chunks directly to the serial interface without any decorating headers (ensuring transparent data forwarding).

## RoboLig Link Visualizer Dashboard

We have included a premium web-based diagnostic application to monitor incoming packets in real-time right from your browser using the browser's native **Web Serial API** (no backend server required).

### How to Use the Visualizer:
1. Start the local server by running:
   ```bash
   ./serve_visualizer.sh
   ```
2. Open your browser (Google Chrome, Microsoft Edge, or Opera) and navigate to:
   **[http://localhost:8000](http://localhost:8000)**
3. Click the **Connect Port** button.
4. Select the Deneyap Kart port (typically `/dev/ttyACM1`) and click **Connect**.
5. Watch live packets stream in as they are received. You can also send raw 32-byte messages back to the transmitter!

