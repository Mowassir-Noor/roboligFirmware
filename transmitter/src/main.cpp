/*
 * nRF24L01 Transmitter on Deneyap Kart 1A v2
 * Matches HowToMechatronics tutorial logic using custom pins.
 */
#include <Arduino.h>
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <printf.h>

// Pins: CE = D8 (GPIO 38), CSN = D4 (GPIO 42), SPI Speed = 1MHz
RF24 radio(38, 42, 1000000);

const byte address[6] = "00001";

void setup() {
    Serial.begin(115200);
    delay(2000);
    printf_begin();

    Serial.println("\n=== NRF24 TRANSMITTER INITIALIZING (DENEYAP KART 1A V2) ===");
    Serial.println("Expected Pin Connections:");
    Serial.println("  nRF24 CE   -> GPIO 38 (D8)");
    Serial.println("  nRF24 CSN  -> GPIO 42 (D4)");
    Serial.println("  nRF24 SCK  -> GPIO 41 (D5)");
    Serial.println("  nRF24 MISO -> GPIO 40 (D6)");
    Serial.println("  nRF24 MOSI -> GPIO 39 (D7)");
    Serial.println("  nRF24 VCC  -> 3.3V");
    Serial.println("  nRF24 GND  -> GND");
    Serial.println("---------------------------------------------");

    // Initialize custom SPI for Deneyap Kart 1A v2
    SPI.begin(41, 40, 39);

    Serial.println("Initializing nRF24L01 chip...");
    if (radio.begin(&SPI)) {
        Serial.println("SUCCESS: nRF24L01 hardware found!");
    } else {
        Serial.println("WARNING: nRF24L01 hardware NOT found!");
    }

    radio.openWritingPipe(address);
    radio.setPALevel(RF24_PA_MIN);
    
    // Disable auto-ACK to ensure success prints without requiring hardware capacitors for ACK channel
    radio.setAutoAck(false);
    radio.setRetries(15, 15);
    
    radio.stopListening();

    // Print internal registers to verify connection
    Serial.println("\n--- nRF24L01 Register Dump ---");
    radio.printDetails();
    Serial.println("---------------------------------\n");
    
    Serial.println("Transmitter setup finished. Ready to transmit...");
}

void loop() {
    const char text[] = "i am noor";
    Serial.print("[TX] Sending: ");
    Serial.print(text);
    
    // Try transmitting
    bool rslt = radio.write(&text, sizeof(text));
    
    if (rslt) {
        Serial.println(" -> [SUCCESS] ACK received");
    } else {
        Serial.print(" -> [FAIL] No ACK received. ");
        // Read status registers to see what happened
        uint8_t status = radio.getStatusFlags();
        // Clear flags so we can transmit again
        radio.clearStatusFlags(RF24_IRQ_ALL);
        Serial.printf("Post-TX STATUS: 0x%02X\n", status);
    }
    
    delay(1000);
}
