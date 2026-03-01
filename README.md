# Arduino GPIO Controller

A professional-grade, debounce-handled button-controlled LED system built on Arduino Uno. Demonstrates core embedded firmware concepts including modular code architecture, non-blocking timing, edge detection, and UART serial logging.

---

## 📌 Project Overview

| Property     | Details                              |
| ------------ | ------------------------------------ | --- |
| **Board**    | Arduino Uno / Nano                   |
| **Language** | C++ (Arduino Framework)              |
| **IDE**      | VSCode + PlatformIO                  |     |
| **Concepts** | GPIO, Debounce, UART, Edge Detection |

---

## ✨ Features

- ✅ Toggle LED on every button press
- ✅ Software debounce — filters mechanical button bounce noise
- ✅ Falling-edge detection — fires exactly once per press, never on hold
- ✅ Real-time UART serial logging with timestamps
- ✅ Press counter tracked across session
- ✅ Non-blocking design — no `delay()` used anywhere
- ✅ Modular code — Button logic separated into its own module

---

## 🔌 Circuit Diagram

```
Arduino Uno/Nano

                   330Ω
Pin 13  ──────────/\/\/──── LED(+)
                             LED(-) ──── GND

          10kΩ
5V ──────/\/\/──── Pin 2 ──── [BUTTON] ──── GND
```

### Component List

| Component        | Value     | Qty |
| ---------------- | --------- | --- |
| Arduino Uno/Nano | —         | 1   |
| LED              | Any color | 1   |
| Resistor         | 330Ω      | 1   |
| Resistor         | 10kΩ      | 1   |
| Push Button      | Momentary | 1   |
| Breadboard       | —         | 1   |
| Jumper Wires     | —         | ~5  |

> **Why Pin 2?** Pin 2 is the INT0 hardware interrupt pin on the Uno. Wiring the button here is forward-compatible with interrupt-driven designs in later stages.

> **Why 10kΩ pull-up?** Without a pull-up resistor, the pin floats between HIGH and LOW randomly. The resistor ties the pin firmly to 5V (HIGH) by default. Pressing the button connects it to GND (LOW), giving us a clean signal.

---

## 📁 Project Structure

```
arduino-gpio-controller/
├── src/
│   ├── main.cpp        ← Entry point, setup & loop
│   ├── button.h        ← Button module interface
│   └── button.cpp      ← Button module implementation
├── docs/
│   └── circuit_diagram.png
├── platformio.ini      ← Board & build configuration
├── .gitignore
└── README.md
```

---

## 🚀 Getting Started

### Prerequisites

- [VSCode](https://code.visualstudio.com/)
- [PlatformIO IDE Extension](https://platformio.org/install/ide?install=vscode)
- Arduino Uno or Nano board
- USB cable

### Installation

```bash
# Clone the repository
git clone https://github.com/samuel-shaibu/arduino-gpio-controller.git
cd arduino-gpio-controller

# Open in VSCode
code .
```

### Build & Upload

1. Connect Arduino via USB
2. In VSCode, click the **PlatformIO Upload** button (→) in the bottom toolbar
3. Or run in terminal:

```bash
pio run --target upload
```

### Monitor Serial Output

```bash
pio device monitor
```

Expected output:

```
========================================
  Arduino GPIO Controller
  Author: Samuel Shaibu
========================================
System ready. Press the button.

[1023ms] Press #1 → LED: ON
[2418ms] Press #2 → LED: OFF
[3905ms] Press #3 → LED: ON
```

---

## 🧠 Key Concepts Explained

### Debouncing

Mechanical buttons don't produce a clean HIGH/LOW signal — they "bounce" between states for 5–20ms before settling. Without debounce logic, a single press can register as 10–50 events. Our software debounce timer ignores any state change that doesn't remain stable for at least 50ms.

### Edge Detection

Rather than acting whenever the button is LOW (which would fire continuously while held), we detect only the **falling edge** — the exact moment it transitions from HIGH to LOW. This guarantees exactly one event per press regardless of how long the button is held.

### Non-Blocking Timing

`delay()` freezes the CPU completely. We use `millis()` instead — a non-blocking millisecond counter that lets the CPU continue running while we wait for debounce timing. This is the standard pattern in production embedded firmware.

---

## 🔬 Challenges & Extensions

- [ ] Make the LED blink 3 times on press instead of toggling
- [ ] Add a second LED that mirrors the opposite state
- [ ] Change debounce delay to 5ms vs 200ms — observe the difference
- [ ] Upgrade to hardware interrupt using `attachInterrupt()` on Pin 2

---

## 👤 Author

**Samuel Shaibu** — Embedded Systems Engineer
[GitHub](https://github.com/samuel-shaibu)

---

## 📄 License

MIT License — feel free to use, modify, and build on this project.
