/*
 * nRF24L01 Transmitter — ESP32-S3 DevKit (ACM0)
 * Pins: CE=4, CSN=5, SCK=12, MISO=13, MOSI=11
 */
#include <Arduino.h>
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(4, 5, 1000000);
const byte address[6] = "00001";

void setup() {
    Serial.begin(115200);
    delay(2000);
    Serial.println("\n=== NRF24 TRANSMITTER (DEVKIT) ===");

    SPI.begin(12, 13, 11);

    if (!radio.begin(&SPI)) {
        Serial.println("ERROR: nRF24L01 NOT found!");
        while (1) { delay(1000); }
    }
    Serial.println("OK: nRF24L01 found");

    radio.setChannel(110);
    radio.setDataRate(RF24_1MBPS);
    radio.setPALevel(RF24_PA_LOW);
    radio.setAutoAck(false);
    radio.setPayloadSize(32);
    radio.disableDynamicPayloads();
    radio.setCRCLength(RF24_CRC_16);
    radio.setRetries(0, 0);

    radio.openWritingPipe(address);
    radio.stopListening();

    Serial.println("Ready to transmit.\n");
}

void loop() {
    char payload[32];
    memset(payload, 0, 32);
    snprintf(payload, 32, "i am noor #%lu", millis() / 1000);

    bool ok = radio.write(&payload, 32);
    Serial.printf("[TX] '%s' -> %s\n", payload, ok ? "sent" : "fail");

    delay(1000);
}
