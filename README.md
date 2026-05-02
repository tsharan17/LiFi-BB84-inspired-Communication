# 💡 Li-Fi Communication System with BB84-Inspired Security

![Platform: ESP32](https://img.shields.io/badge/Platform-ESP32-red.svg)
![Protocol: VLC + BB84](https://img.shields.io/badge/Protocol-VLC%20%2B%20BB84-blue.svg)
![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)

## 🚀 Project Overview
This project implements a **Visible Light Communication (VLC)** system—commonly known as **Li-Fi**—enhanced with a **BB84-inspired Quantum Key Distribution (QKD)** logic. 

By modulating light from an LED to transmit data and using a photodiode to receive it, the system creates a wireless data link. To secure the communication, it employs a dual-basis key exchange protocol. This ensures that any attempt to intercept the light (eavesdropping) or environmental interference is detected through a spike in the **Quantum Bit Error Rate (QBER)**.

---

## 📑 Table of Contents
1. [Core Features](#-core-features)
2. [System Architecture](#-system-architecture)
3. [Hardware Specifications](#-hardware-specifications)
4. [BB84 Protocol Logic](#-bb84-protocol-logic)
5. [Installation & Setup](#-installation--setup)
6. [Security Analysis](#-security-analysis)
7. [Project Structure](#-project-structure)

---

## 🧠 Core Features

- **High-Speed Modulation:** Utilizes On-Off Keying (OOK) for digital-to-light conversion.
- **Signal Conditioning:** Real-time signal amplification using the LM358 Op-Amp for reliable ADC sampling.
- **Quantum-Inspired Security:** Implements random basis selection ($+$ and $\times$) to generate a secure shared key.
- **Intrusion Detection:** Real-time QBER calculation to identify channel compromise.
- **OLED Telemetry:** Live feedback on Bit Rate, Key Matching, and Error Percentages.

---

## 🏗️ System Architecture

### **The Signal Path**
`ESP32 (TX) -> Transistor Switch -> LED -> (Optical Channel) -> Photodiode -> LM358 Amp -> ESP32 (RX)`

1.  **Transmitter:** Generates a stream of random bits and assigns each a random basis.
2.  **Optical Channel:** Data is carried via visible light pulses.
3.  **Receiver:** Samples the light intensity, applies a dynamic threshold to recover bits, and compares bases with the transmitter.

---

## 🔌 Hardware Specifications

### **Pin Mapping (ESP32)**
| Component | ESP32 Pin | Function |
| :--- | :--- | :--- |
| **High-Bright LED** | GPIO 23 | Signal Output (TX) |
| **Photodiode** | Via LM358 -> GPIO 34 | Analog Signal Input (RX) |
| **OLED SDA** | GPIO 21 | Display Data |
| **OLED SCL** | GPIO 22 | Display Clock |
| **Noise Button** | GPIO 4 | Manual Error Injection |

### **Circuit Logic**
* **TX Side:** A 2N2222 transistor is used to drive the LED to ensure the ESP32 pins are not overloaded and light intensity is maximized.
* **RX Side:** The photodiode is used in photoconductive mode. The LM358 amplifies the millivolt-level signal to a 0–3.3V range suitable for the ESP32 ADC.

---

## ⚙️ BB84 Protocol Logic

This system simulates the four-state quantum protocol:
1.  **Bit Generation:** Alice (TX) picks random bits (0 or 1).
2.  **Basis Selection:** Alice picks random bases ($+$ or $\times$).
3.  **Transmission:** Bits are sent via Li-Fi.
4.  **Measurement:** Bob (RX) picks his own random bases to "measure" the incoming light.
5.  **Sifting:** Alice and Bob publicly share their bases. Only bits where the bases **match** are kept for the **Final Key**.
6.  **Eavesdropping Check:** If the light path was interrupted or "measured" by a third party, the error rate will exceed 20%, flagging the channel as insecure.

---

## 📊 Security Analysis

### **QBER (Quantum Bit Error Rate)**
The security is determined by:
$$QBER = \frac{Errors}{Total Sifted Bits} \times 100\%$$

* **< 10%:** Secure channel; Key is valid.
* **10% - 20%:** Weak channel; potential interference.
* **> 20%:** **Compromised!** The key is discarded.

---

## 🚀 Installation & Setup

1.  **Hardware:** Wire the components according to the `pin_connections.md` file.
2.  **Software:** * Upload `tx.ino` to the Transmitter ESP32.
    * Upload `rx.ino` to the Receiver ESP32.
3.  **Monitoring:** * Open the Serial Monitor at **115200 baud**.
    * Use the `lifi-quantum-sim.html` for a browser-based logic demonstration.

---

## 📁 Project Structure

```text
├── tx
│   ├── tx.ino               # Transmitter firmware
├── rx 
│   ├── rx.ino               # Receiver firmware
├── lifi-quantum-sim.html    # Web-based protocol simulator
├── pin_connections.md       # Detailed wiring guide
└── README.md                # Project Documentation