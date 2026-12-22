<div align="center">

<img src="docs/images/banner.svg" alt="Li-Fi with BB84-inspired security" width="100%">

# Li-Fi with BB84-inspired security

## ***"Messages on a beam of light"***

**Type a message, send it as flashes of visible light, and read it on a second ESP32.**<br>
Every byte is scrambled with a shared key, and a raised error rate flags the channel as eavesdropped.

![platform: 2 x ESP32](https://img.shields.io/badge/platform-2%20x%20ESP32-e7352c?logo=espressif&logoColor=white)
![link: visible light, OOK](https://img.shields.io/badge/link-visible%20light,%20OOK-f5b700)
![inspired by: BB84](https://img.shields.io/badge/inspired%20by-BB84-6f42c1)
![simulator: runs in a browser](https://img.shields.io/badge/simulator-runs%20in%20a%20browser-2ea44f)

**[See it](#see-it)** · **[The simulator](#the-simulator)** · **[Run it yourself](#run-it-yourself)**

<table>
  <tr>
    <td align="center" width="25%"><h3>💡 Light link</h3><sub>On-off keying from a single LED</sub></td>
    <td align="center" width="25%"><h3>🔑 Shared key</h3><sub>Each bit is XORed with a key before it is sent</sub></td>
    <td align="center" width="25%"><h3>🕵️ Eve button</h3><sub>Injects errors so you can watch detection happen</sub></td>
    <td align="center" width="25%"><h3>🧪 Simulator</h3><sub>Five interactive tabs, no hardware needed</sub></td>
  </tr>
</table>

> **What is in the box:** a working optical link that borrows BB84's *idea* (interception shows up as errors), plus a
> browser simulator that plays the real protocol, bases and all.

</div>

---

## Contents

[The problem](#the-problem) · [See it](#see-it) · [Hardware and simulator: what each one does](#hardware-and-simulator-what-each-one-does) · [How the hardware works](#how-the-hardware-works) · [The simulator](#the-simulator) · [Run it yourself](#run-it-yourself) · [Repository map](#repository-map) · [What is and is not verified](#what-is-and-is-not-verified) · [Tech stack](#tech-stack) · [Licence](#licence)

## The problem

> [!NOTE]
> Radio leaks through walls. Visible light does not. Quantum key distribution goes further: measuring the signal disturbs
> it, so a listener gives themselves away. This project shows both ideas with parts that cost a few hundred rupees.

## See it

<table>
  <tr>
    <td width="50%"><a href="docs/images/bb84.jpg"><img src="docs/images/bb84.jpg" alt="Simulator: BB84 table with Alice and Bob bases and sifted key bits"></a><br><sub><b>BB84, step by step.</b> Alice's bits and bases, Bob's bases, and the key bits that survive.</sub></td>
    <td width="50%"><a href="docs/images/lifi-basics.jpg"><img src="docs/images/lifi-basics.jpg" alt="Simulator: Li-Fi channel and on-off keying waveform"></a><br><sub><b>Li-Fi basics.</b> Change intensity, wavelength and noise and watch the waveform.</sub></td>
  </tr>
</table>

<sub>Screenshots are from the browser simulator, not from the hardware.</sub>

## Hardware and simulator: what each one does

This project has two parts, and they are different on purpose.

| | 🔌 ESP32 firmware | 🌐 Browser simulator |
|---|---|---|
| **Sends real light** | Yes | No |
| **Random bases (+ and ×)** | No | Yes |
| **Sifting** | No | Yes |
| **Key** | Both boards generate the same key from a fixed seed (`randomSeed(42)`) | Built from the matching bases |
| **Eavesdropper** | Simulated by a button that flips about 40% of bits | Toggle in the interface |
| **Alarm** | Error rate above **10%** shows `EAVESDROPPED` | Error rate shown live |

> [!IMPORTANT]
> The hardware link is **BB84-inspired, not quantum-secure**. It uses ordinary light and a fixed seed, so it is a teaching
> demo and must not be used to protect real secrets.

## How the hardware works

```mermaid
flowchart LR
    U([Message typed in<br/>Serial Monitor]) --> K1[XOR with<br/>shared key]
    K1 --> TX[ESP32 sender<br/>LED on GPIO23]
    TX -->|light, 200 ms per bit| PD[Photodiode<br/>+ LM358]
    PD --> RX[ESP32 receiver<br/>GPIO25]
    EVE([Noise button<br/>GPIO4]) -.->|flips bits| RX
    RX --> K2[XOR with<br/>same key]
    K2 --> OUT([OLED and Serial:<br/>message + SECURE or EAVESDROPPED])
```

1. The sender lights the LED for 600 ms as a start signal, pauses, then sends 8 bits at 200 ms each.
2. The receiver samples each bit four times and takes the majority.
3. A newline marks the end of the message.
4. The receiver shows the text, the error rate and the verdict.

<details>
<summary><b>The BB84 protocol, as the simulator plays it</b></summary>

1. **Bits:** Alice picks random bits.
2. **Bases:** she picks a random basis for each, + or ×.
3. **Send:** each bit travels as a polarised photon.
4. **Measure:** Bob picks his own random bases.
5. **Sift:** they compare bases in public and keep only the bits where the bases match.
6. **Check:** they estimate the quantum bit error rate, QBER = errors ÷ sifted bits × 100%.

| QBER | Usual reading |
|---|---|
| Below 10% | Channel looks secure |
| 10% to 20% | Weak channel, possible interference |
| Above 20% | Treat as compromised and discard the key |

</details>

## The simulator

Open **`lifi-quantum-sim.html`** in any modern browser. Nothing to install.

| Tab | What you can do |
|---|---|
| 📡 **Li-Fi basics** | Transmit, add noise, change intensity and wavelength |
| 🔆 **Photon modulation** | Emit photons, set polarisation, explore multi-wavelength channels |
| 🔐 **Quantum key distribution** | Step through BB84 and switch the eavesdropper on |
| 🔗 **Entanglement** | Generate pairs, measure, add decoherence, teleport a qubit |
| 📊 **Li-Fi vs Wi-Fi** | Run a comparison and add walls |

## Run it yourself

**Wiring**

| Part | ESP32 pin |
|---|---|
| Sender LED (+), through ~220 Ω | GPIO 23 |
| Receiver signal from the LM358 | **GPIO 25** (digital input) |
| Noise button to GND (receiver) | GPIO 4 |
| OLED SDA / SCL, both boards | GPIO 21 / GPIO 22 |

> [!WARNING]
> `pin_connections.md` lists the receiver input as **GPIO 34**, but `rx/rx.ino` reads **GPIO 25**. Wire to GPIO 25, or change
> `RX_PIN` in the code. The LM358, feedback and photodiode wiring is in [pin_connections.md](pin_connections.md).

**Flash and send**

1. Install **Adafruit GFX** and **Adafruit SSD1306** in the Arduino IDE.
2. Upload `tx/tx.ino` to one ESP32 and `rx/rx.ino` to the other.
3. Point the LED at the photodiode, close together, away from bright light.
4. Open the sender's Serial Monitor at **115200**, set line ending to *Newline*, type a message and press Enter.
5. Hold the noise button while it sends to see `EAVESDROPPED`.

Keep messages to **20 characters or fewer**: the receiver generates a key for 20 characters.

## Repository map

| Path | What is in it |
|---|---|
| `tx/tx.ino` | Sender: key, scrambling, LED timing, OLED progress bar |
| `rx/rx.ino` | Receiver: sampling, unscrambling, error rate, verdict |
| `lifi-quantum-sim.html` | Browser simulator |
| `pin_connections.md` | Wiring notes |

## What is and is not verified

| Piece | Status |
|---|---|
| Simulator | Opened and stepped through in Chrome, 22 Dec 2026 |
| Firmware | Read against this page; not re-run on hardware for it |
| Speed | About 5 bits per second by design (200 ms per bit), roughly 2.4 s per character |
| Error rate on the hardware | Counts only the bits flipped by the noise button. Real optical errors are **not** counted |
| Range and ambient-light tolerance | Not measured here |

## Tech stack

ESP32 · Arduino C++ · LM358 · Photodiode · SSD1306 OLED · HTML, CSS and JavaScript

## Licence

No licence file is included yet. An earlier version of this page showed an MIT badge; add a `LICENSE` file to make that official.
