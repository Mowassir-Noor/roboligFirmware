/*
 * nRF24L01 Receiver — Deneyap Kart 1A v2 (ACM1)
 * Pins: CE=38(D8), CSN=42(D4), SCK=41(D5), MISO=40(D6), MOSI=39(D7)
 */
#include <Arduino.h>
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(38, 42, 1000000);
const byte address[6] = "00001";

void setup() {
    Serial.begin(115200);
    delay(2000);
    Serial.println("\n=== NRF24 RECEIVER (DENEYAP) ===");

    SPI.begin(41, 40, 39);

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

    radio.openReadingPipe(0, address);
    radio.startListening();

    Serial.println("Listening for packets...\n");
}

void loop() {
    if (radio.available()) {
        char text[33] = "";
        radio.read(&text, 32);
        text[32] = '\0';
        Serial.printf("[RECEIVED] %s\n", text);
    }
}
