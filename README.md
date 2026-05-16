# ⚡ Fault Detection in Underground Cables Using Integrated AI

> Real-time fault detection system for underground power cable junctions using Arduino Uno, 4 voltage sensors, LCD display, and relay-based protection. AI analysis identifies the exact fault location from sensor data.

<p align="center">
  <img src="https://img.shields.io/badge/Platform-Arduino%20Uno-00979D?style=for-the-badge&logo=arduino&logoColor=white"/>
  <img src="https://img.shields.io/badge/Language-C%2B%2B%20%2F%20Python-blue?style=for-the-badge"/>
  <img src="https://img.shields.io/badge/Domain-Power%20Systems-orange?style=for-the-badge"/>
  <img src="https://img.shields.io/badge/College-VSB%20Engineering-green?style=for-the-badge"/>
</p>

---

## 📌 Overview

Underground power cables are critical infrastructure — but when faults occur, locating them is slow, expensive, and error-prone using conventional trial-and-error methods. This project solves that.

We built an **automated fault detection system** that:
- Continuously monitors voltage at 3 cable junctions
- Detects fault conditions in real time
- Identifies the **exact junction** where the fault occurred
- Displays the location on an LCD and isolates the section via relay
- Uses **AI/ML analysis** in Python for pattern-based fault classification

---

## 🏗️ System Architecture

```
Power Supply
     │
  [VT Sensor] ── A0 ──┐
  [J1 Sensor] ── A1 ──┤
  [J2 Sensor] ── A2 ──┤──► Arduino Uno ──► LCD Display (I2C)
  [J3 Sensor] ── A3 ──┘         │
                                 └──► Relay (Pin 8) ──► Supply Isolation
```

**Flow:**
1. Arduino reads all 4 sensor voltages every 500 ms
2. If main voltage (VT) drops below threshold → fault detected
3. Junction sensors (J1, J2, J3) pinpoint the fault location
4. Relay activates to cut supply to the faulty segment
5. LCD shows fault location; Serial output logs data for AI processing

---

## 🔧 Hardware Components

| Component | Quantity | Purpose |
|---|---|---|
| Arduino Uno | 1 | Main microcontroller |
| Voltage Sensor Module | 4 | VT (main) + J1, J2, J3 junction monitoring |
| Relay Module (Active LOW) | 1 | Supply isolation on fault |
| LCD 16×2 with I2C Module | 1 | Real-time status display |
| Connecting Wires | — | Circuit connections |
| Power Supply (5V/12V) | 1 | System power |
| Underground Cable Junction Setup | 1 | Test bed for simulation |

---

## 💻 Software Stack

| Tool | Purpose |
|---|---|
| Arduino IDE | Firmware development (C++) |
| Python | AI/ML fault classification model |
| LiquidCrystal_I2C Library | LCD control over I2C |
| Serial Monitor | Real-time data logging |
| Visualization Software | Output graphs and dashboards |

---

## 📦 Pin Configuration

| Arduino Pin | Connected To | Role |
|---|---|---|
| A0 | VT Voltage Sensor | Main supply voltage monitoring |
| A1 | J1 Voltage Sensor | Junction 1 monitoring |
| A2 | J2 Voltage Sensor | Junction 2 monitoring |
| A3 | J3 Voltage Sensor | Junction 3 monitoring |
| D8 | Relay Module (IN) | Supply isolation (active LOW) |
| SDA (A4) | LCD I2C | Data line |
| SCL (A5) | LCD I2C | Clock line |

---

## ⚙️ How It Works

### Voltage Scaling
Raw ADC values (0–1023) are scaled to real voltage (0–20 V):
```
voltage = analogRead(pin) × (20.0 / 1023.0)
```
*(Adjust `scaleFactor` to match your actual voltage divider ratio)*

### Fault Detection Logic
```
if VT < 3.0 V  →  FAULT
    if J1 < 3.0 V  →  "Fault at Junction 1"
    if J2 < 3.0 V  →  "Fault at Junction 2"
    if J3 < 3.0 V  →  "Fault at Junction 3"
    else           →  "Unknown Fault"
    Relay → HIGH   (supply cut)

else            →  "Line Healthy — Supply Active"
    Relay → LOW    (supply ON)
```

---

## 🚀 Getting Started

### 1. Install Arduino Libraries
In Arduino IDE → Library Manager, install:
- `LiquidCrystal I2C` by Frank de Brabander

### 2. Wire the Circuit
See [`CIRCUIT_DIAGRAM.md`](CIRCUIT_DIAGRAM.md) for full wiring details.

### 3. Upload Firmware
```
1. Open fault_detection.ino in Arduino IDE
2. Select Board: Arduino Uno
3. Select correct COM port
4. Click Upload
```

### 4. Monitor Output
Open Serial Monitor at **9600 baud** to see live voltage readings:
```
VT=12.43V  J1=12.30V  J2=12.25V  J3=11.98V
>>> Line healthy — supply active.
```

### 5. Adjust Threshold
Edit this line in the sketch if your system voltage is different:
```cpp
const float vtThreshold = 3.0;  // change to match your setup
```

---

## 📊 Sample Output

**Normal State:**
```
┌────────────────┐
│ Line Healthy   │
│ Supply Active  │
└────────────────┘
```

**Fault State (Junction 2):**
```
┌────────────────┐
│ Fault Detected!│
│ Loc: Junction 2│
└────────────────┘
```

---

## 📁 Repository Structure

```
fault-detection-in-underground-cables/
├── fault_detection.ino       # Arduino firmware (C++)
├── CIRCUIT_DIAGRAM.md        # Wiring and connection guide
├── Circuit Diagram.png       # Visual circuit diagram
├── README.md                 # This file
└── references/               # Research papers cited
```
