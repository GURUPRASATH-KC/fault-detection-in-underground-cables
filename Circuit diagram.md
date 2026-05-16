# Circuit Diagram — Fault Detection in Underground Cables

## Wiring Reference

### Voltage Sensor Modules → Arduino Uno

| Sensor | Arduino Pin | Cable Junction |
|---|---|---|
| VT Sensor (S+) | A0 | Main supply tap |
| J1 Sensor (S+) | A1 | Junction 1 tap |
| J2 Sensor (S+) | A2 | Junction 2 tap |
| J3 Sensor (S+) | A3 | Junction 3 tap |
| All sensors (GND) | GND | Common ground |
| All sensors (VCC) | 5V | Arduino 5V rail |

---

### Relay Module → Arduino Uno

| Relay Pin | Arduino Pin | Notes |
|---|---|---|
| IN | D8 | Control signal (active LOW) |
| VCC | 5V | Module power |
| GND | GND | Common ground |
| COM | Supply line | Common terminal |
| NO | Load | Normally-open — connects on LOW signal |

> **Note:** The relay is active LOW. `HIGH` on D8 = relay OFF (supply cut). `LOW` on D8 = relay ON (supply active).

---

### LCD 16×2 (I2C Module) → Arduino Uno

| LCD I2C Pin | Arduino Pin |
|---|---|
| VCC | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

> Default I2C address: `0x27`. If your LCD doesn't respond, try `0x3F`.
> Use an I2C scanner sketch to confirm your address.

---

### Underground Cable Junction Setup

```
Power Source
     │
  [VT Tap] ── to A0
     │
  ─────── Cable Segment 1 ───────
     │
  [J1 Tap] ── to A1
     │
  ─────── Cable Segment 2 ───────
     │
  [J2 Tap] ── to A2
     │
  ─────── Cable Segment 3 ───────
     │
  [J3 Tap] ── to A3
     │
   Load
```

Each voltage tap uses a **voltage divider circuit** to scale the cable voltage down to the Arduino's safe 0–5 V input range.

---

### Voltage Divider Formula

If cable voltage is up to 20 V and Arduino input max is 5 V:

```
Vout = Vin × R2 / (R1 + R2)
5 V  = 20 V × R2 / (R1 + R2)

Recommended: R1 = 30 kΩ, R2 = 10 kΩ
```

Adjust `scaleFactor` in firmware to match your actual divider ratio:
```cpp
const float scaleFactor = actualMaxVoltage / 1023.0;
```

---

### I2C Address Scanner (if LCD doesn't work)

Upload this minimal sketch to find your LCD's I2C address:

```cpp
#include <Wire.h>
void setup() {
  Wire.begin();
  Serial.begin(9600);
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.print("Found I2C device at 0x");
      Serial.println(addr, HEX);
    }
  }
}
void loop() {}
```
