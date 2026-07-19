// #pragma once
/*
 * Board: ESP32-S3 DevKit
 * Pin Map:
 *   - CE   -> GPIO 4
 *   - CSN  -> GPIO 5
 *   - SCK  -> GPIO 12
 *   - MISO -> GPIO 13
 *   - MOSI -> GPIO 11
 *   - IRQ  -> Not connected (polling mode)
 *
 * Radio Configuration:
 *   - Channel: 110
 *   - Data Rate: 1 Mbps
 *   - PA Level: LOW
 *   - Auto-ACK: Enabled
 *   - Retry Setup: 750 us delay, up to 5 retries (3, 5)
 *   - Payload Size: 32 bytes (fixed), dynamic payloads disabled
 *   - CRC: 16-bit
 *   - TX Address: 0x00 0x00 0x00 0x00 0x01
 *   - RX Address: 0x00 0x00 0x00 0x00 0x02 (pipe 1)
 *
 * Protocol Invariant:
 *   - 32-byte packets, byte-exact forwarding, no interpretation.
 *   - No partial packet padding or buffering beyond one packet.
 *
 * How to Flash:
 *   - Use PlatformIO: pio run -t upload
 *   - Or Arduino IDE: Open roboTransmitter.ino, select ESP32S3 Dev Module, select USB CDC On Boot: Enabled, and upload.
 *
 * How to Verify:
 *   - Open a serial terminal at 115200. You should see "OK: nRF24L01 found" on startup.
 *   - Use a logic analyzer on SCK, MISO, MOSI, CSN pins to inspect raw 32-byte SPI transactions.
 *   - Connect to the Android controller app; check bytesReceived incrementing in lockstep with packets sent.
 */

#include <Arduino.h>
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <esp_task_wdt.h>

// Instantiate RF24 with CE=4, CSN=5, SPI Speed = 1MHz
RF24 radio(4, 5, 1000000);

// Address definitions (5 bytes width)
// TX Address: 0x00 0x00 0x00 0x00 0x01
// RX Address: 0x00 0x00 0x00 0x00 0x02
const uint8_t tx_address[5] = {0x00, 0x00, 0x00, 0x00, 0x01};
const uint8_t rx_address[5] = {0x00, 0x00, 0x00, 0x00, 0x02};

// Alternative ASCII Address representations if needed:
// const uint8_t tx_address[5] = {'0', '0', '0', '0', '1'};
// const uint8_t rx_address[5] = {'0', '0', '0', '0', '2'};

// Single 32-byte buffer reused for both directions (no dynamic allocation)
static uint8_t bridge_buffer[32];

// ESP32 Task Watchdog configuration (1s timeout)
#if ESP_ARDUINO_VERSION_MAJOR >= 3
esp_task_wdt_config_t wdt_config = {
    .timeout_ms = 1000,
    .idle_core_mask = (1 << portNUM_PROCESSORS) - 1,
    .trigger_panic = true
};
#endif

void setup() {
    // Native USB CDC initialization
    Serial.begin(115200);
    
    // Wait 2 s for USB CDC enumeration before any logging
    delay(2000);

    // Initialize SPI on custom pins
    SPI.begin(12, 13, 11);

    // Initialize radio
    while (!radio.begin(&SPI)) {
        Serial.println("[bridge] ERROR: nRF24L01 NOT found");
        delay(1000);
    }
    
    Serial.println("OK: nRF24L01 found");

    // Configure radio parameters
    radio.setChannel(110);
    radio.setDataRate(RF24_1MBPS);
    radio.setPALevel(RF24_PA_LOW);
    radio.setAutoAck(true);
    radio.setRetries(3, 5); // 750us delay, 5 retries
    radio.setPayloadSize(32);
    radio.disableDynamicPayloads();
    radio.setCRCLength(RF24_CRC_16);

    // Open pipes
    radio.openWritingPipe(tx_address);
    radio.openReadingPipe(1, rx_address);
    
    // Begin listening mode for RX path
    radio.startListening();

    // Enable Watchdog Timer with 1s timeout
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    esp_task_wdt_deinit();
    esp_task_wdt_init(&wdt_config);
    esp_task_wdt_add(NULL);
#else
    esp_task_wdt_init(1, true); // 1 second timeout, panic trigger enabled
    esp_task_wdt_add(NULL);
#endif
}

void loop() {
    // Feed the watchdog timer
    esp_task_wdt_reset();

    // 1. Forward USB CDC -> nRF24L01 (Android to Robot)
    // Only read if a full 32-byte packet is available in the serial buffer
    while (Serial.available() >= 32) {
        size_t read_bytes = Serial.readBytes(bridge_buffer, 32);
        if (read_bytes == 32) {
            // Stop listening before sending
            radio.stopListening();
            
            // Write payload (hardware retries are handled by nRF24 auto-ack/retry configuration)
            radio.write(bridge_buffer, 32);
            
            // Resume listening immediately
            radio.startListening();
        }
    }

    // 2. Forward nRF24L01 -> USB CDC (Robot to Android)
    while (radio.available()) {
        radio.read(bridge_buffer, 32);
        size_t written = Serial.write(bridge_buffer, 32);
        if (written < 32) {
            // If USB write fails or drops, do not retry - host will reconnect
        }
    }

    // Prevent busy-waiting to allow idle tasks / RF tasks to execute
    yield();
}
