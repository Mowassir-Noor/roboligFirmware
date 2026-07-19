/*
 * nRF24L01 Receiver on ESP32-S3 DevKit
 * Matches HowToMechatronics tutorial logic using custom pins.
 */
#include <Arduino.h>
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <printf.h>

// Pins: CE = 4, CSN = 5, SPI Speed = 1MHz
RF24 radio(4, 5, 1000000);

const byte address[6] = "00001";
unsigned long lastHeartbeat = 0;

void setup() {
    Serial.begin(115200);
    delay(2000);
    printf_begin();
    
    Serial.println("\n=== NRF24 RECEIVER INITIALIZING (DEVKIT) ===");
    Serial.println("Expected Pin Connections:");
    Serial.println("  nRF24 CE   -> DevKit GPIO 4");
    Serial.println("  nRF24 CSN  -> DevKit GPIO 5");
    Serial.println("  nRF24 SCK  -> DevKit GPIO 12");
    Serial.println("  nRF24 MISO -> DevKit GPIO 13");
    Serial.println("  nRF24 MOSI -> DevKit GPIO 11");
    Serial.println("  nRF24 VCC  -> DevKit 3.3V");
    Serial.println("  nRF24 GND  -> DevKit GND");
    Serial.println("---------------------------------------------");

    // Initialize custom SPI for DevKit: SCK=12, MISO=13, MOSI=11
    SPI.begin(12, 13, 11);

    Serial.println("Initializing nRF24L01 chip...");
    if (radio.begin(&SPI)) {
        Serial.println("SUCCESS: nRF24L01 hardware found!");
    } else {
        Serial.println("WARNING: nRF24L01 hardware NOT found!");
    }

    radio.openReadingPipe(0, address);
    radio.setPALevel(RF24_PA_MIN);
    
    // Disable auto-ACK to match transmitter
    radio.setAutoAck(false);
    
    radio.startListening();

    // Print internal registers to verify connection
    Serial.println("\n--- nRF24L01 Register Dump ---");
    radio.printDetails();
    Serial.println("---------------------------------\n");
    
    Serial.println("Receiver setup finished. Listening for packets...");
}

void loop() {
    if (millis() - lastHeartbeat >= 1000) {
        Serial.print("Listening heartbeat... time: ");
        Serial.println(millis());
        lastHeartbeat = millis();
    }

    if (radio.available()) {
        char text[32] = "";
        radio.read(&text, sizeof(text));
        Serial.print("[RECEIVED] Packet data: ");
        Serial.println(text);
    }
    
    delay(10);
}
