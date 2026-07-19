# Troubleshooting Findings: nRF24L01 Wireless Communication

This document details the diagnostic steps, testing history, and ultimate findings regarding the nRF24L01 wireless communication troubleshooting between the **ESP32-S3 DevKit** and the **Deneyap Kart 1A v2**.

---

## 1. Executive Summary

*   **Core Issue:** Bidirectional communication was failing, and one of the two modules consistently failed to receive any packets.
*   **Root Cause:** The nRF24L01 module originally assigned to the Deneyap board is a **Si24R1 clone chip** (identifiable by `RF_SETUP = 0x43`) with a **defective RX (receiver) path** (likely a damaged Low Noise Amplifier (LNA)). 
*   **Resolution / Workaround:** 
    1. Swapped the physical modules. The genuine nRF24L01+ module (identifiable by `RF_SETUP = 0x03`) was moved to the Deneyap board, and the Si24R1 clone was moved to the ESP32-S3 DevKit.
    2. Configured the DevKit as the **Transmitter (TX)** and the Deneyap Kart as the **Receiver (RX)**.
    3. Confirmed stable, functional communication in this direction: **DevKit (TX) → Deneyap (RX)**.

---

## 2. Hardware Profiles & Register Dumps

During the register dump diagnostics, we identified the exact chip signatures:

### Module A: Genuine nRF24L01+
*   **Found on:** Originally DevKit, currently **Deneyap Kart**.
*   **RF_SETUP Register:** `0x03` (indicates 0dBm output power, 1MBPS data rate, genuine Nordic chip behavior).
*   **Functionality:** Fully functional (both TX and RX work perfectly).

### Module B: Si24R1 Clone
*   **Found on:** Originally Deneyap Kart, currently **DevKit**.
*   **RF_SETUP Register:** `0x43` (The `0x40` bit is unique to Si24R1 clones, representing their +7dBm power mode selection).
*   **Functionality:** **Defective RX section.** This module can successfully modulate and transmit RF signals, but its receiver circuitry does not register incoming payloads.

---

## 3. Systematic Testing Log

### Test 1: Original Configuration (Failed RX)
*   **Roles:** DevKit (Genuine) = TX | Deneyap (Si24R1 Clone) = RX
*   **Result:** **0% Packet Delivery.** DevKit transmitted successfully, but Deneyap's radio received nothing.

### Test 2: First Role Swap (Succeeded RX)
*   **Roles:** DevKit (Genuine) = RX | Deneyap (Si24R1 Clone) = TX
*   **Result:** **100% Packet Delivery.** Deneyap (Si24R1) successfully transmitted to DevKit (Genuine), confirming that:
    1. SPI pin configuration and wiring on both boards were correct.
    2. The Si24R1 clone's transmitter was functional, and the Genuine module's receiver was functional.
    3. The Si24R1 clone module on the Deneyap was highly suspect of a dead RX circuit.

### Test 3: Physical Module Swap (Verifying the Defect)
We physically swapped the modules between the boards to see if the behavior stayed with the module or the microcontroller board:
*   **Roles (DevKit TX → Deneyap RX):** DevKit (Si24R1 Clone) = TX | Deneyap (Genuine) = RX
    *   **Result:** **Working.** Deneyap (now with the Genuine module) received packets from DevKit.
*   **Roles (Deneyap TX → DevKit RX):** Deneyap (Genuine) = TX | DevKit (Si24R1 Clone) = RX
    *   **Result:** **0% Packet Delivery.** DevKit (now with the Si24R1 clone) received absolutely nothing.

**Conclusion:** The Si24R1 clone module has a dead receiver path, regardless of which microcontroller or SPI bus controls it.

---

## 4. Current Stable Configuration

The code is currently deployed with the working direction:

```
[ ESP32-S3 DevKit (TX) ]                     [ Deneyap Kart 1A v2 (RX) ]
    (Si24R1 Clone)                                (Genuine nRF24+)
   CE=4, CSN=5, SCK=12                           CE=38, CSN=42, SCK=41
   MISO=13, MOSI=11                              MISO=40, MOSI=39
          │                                             ▲
          └─────────── [ 2.4GHz Wireless Link ] ────────┘
                      Channel 110, 1MBPS, PA_LOW
```

---

## 5. Next Steps / Recommendations

1.  **Discard or Mark the Bad Module:** Label the Si24R1 module as **"TX Only / Dead RX"** to prevent future confusion.
2.  **Purchase Replacement Module:** If bidirectional communication is required for your project, replace the defective clone with a working nRF24L01+ module.
3.  **Ensure Decoupling Capacitors:** For both modules, ensure a 10µF bypass capacitor is connected directly between the VCC and GND pins of the nRF24L01 to stabilize the power rails and optimize RF range.
