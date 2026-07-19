# nRF24L01 Pin Mapping

## ESP32-S3 DevKit — Transmitter (ACM0)

| nRF24L01 Pin | DevKit GPIO | Notes |
|--------------|-------------|-------|
| VCC | 3.3V | |
| GND | GND | |
| CE | GPIO 4 | |
| CSN | GPIO 5 | |
| SCK | GPIO 12 | |
| MISO | GPIO 13 | |
| MOSI | GPIO 11 | |
| IRQ | — | Not connected |

## Deneyap Kart 1A v2 — Receiver (ACM1)

| nRF24L01 Pin | Deneyap GPIO | Board Label | Notes |
|--------------|-------------|-------------|-------|
| VCC | 3.3V | | |
| GND | GND | | |
| CE | GPIO 38 | D8 | Also BOOT button / PWM4 |
| CSN | GPIO 42 | D4 | Default SPI SS |
| SCK | GPIO 41 | D5 | Default SPI SCK |
| MISO | GPIO 40 | D6 | Default SPI MISO |
| MOSI | GPIO 39 | D7 | Default SPI MOSI |
| IRQ | — | | Not connected |

## Radio Configuration

| Parameter | Value |
|-----------|-------|
| Channel | 110 (0x6E) |
| Data Rate | 1 MBPS |
| PA Level | PA_LOW |
| Auto-ACK | Disabled |
| Payload Size | 32 bytes (fixed) |
| Dynamic Payloads | Disabled |
| CRC | 16-bit |
| Address | `"00001"` |

## Hardware Notes

- The nRF24L01 module on the **DevKit** is a **Si24R1 clone** (`RF_SETUP = 0x43`). Its **receiver is dead** — it can transmit but not receive.
- The nRF24L01 module on the **Deneyap** is a **genuine nRF24L01+** (`RF_SETUP = 0x03`). Works in both TX and RX.
- Communication only works in the direction: **DevKit (TX) → Deneyap (RX)**.
- Replace the Si24R1 clone for bidirectional communication.
