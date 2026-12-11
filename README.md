# Smart Home Control and Monitoring System — PIC18F6722


---

## 1. Overview

An embedded smart-home system built around the **Microchip PIC18F6722**. It integrates:

- Temperature monitoring (LM35) and PWM fan control
- Ambient light monitoring (LDR) and PWM lighting control
- Seven-segment numeric display
- Relay-based appliance control with emergency stop
- Password authentication, servo door lock, and alarm
- Keypad + LCD user interface
- Timer-interrupt driven periodic updates and auto-off timing

**Tools:** MPLAB IDE v8.56 · MPLAB C18 v3.36 · MPLAB SIM · Proteus VSM (final integration)

---

## 2. Team Members and Workload

| Name | Responsibilities | Workload |
|---|---|---:|
| Mina | Temperature Control, PWM Fan, Timers & Interrupts, Project Report | 20% |
| Mostafa | Lighting Control, PWM, Seven-Segment Display | 15% |
| Nadia | Electrical Devices, Relay Control, Emergency Stop, Pin Connections | 15% |
| Heba | Security, Password, Servo Motor, Alarm, Flowchart | 17% |
| Amr | Keypad, LCD, User Interface | 16% |
| Hamada | Main Code, System Integration, Final Proteus Simulation | 17% |

---

## 3. Repository / Folder Layout

```
D:\smart home\                      <- active team project
├── main.c                          integration + main loop
├── temperature.c / .h              Mina  - LM35, ADC, PWM fan
├── timer.c / .h                    Mina  - Timer0 interrupt, update flag, timeout
├── display.c / .h                  Amr   - LCD (Mina uses it to show temperature)
├── devices.c / .h                  Nadia - relays + emergency stop
├── samr_home.hex / .cof / .map     build output
├── Final_Project_Report.docx       final report (English)
└── README.md                       this file
```

A separate earlier standalone module exists at:

```
C:\Users\Meda\Documents\Codex\2026-12-10\mina-pic18f6722-module\
├── outputs\   final handoff files (temperature.c/.h, timer.c/.h, mina.hex, Handoff.md, MPLAB-SIM-results.md)
└── work\      logs, scripts, probes
```

> **Important:** the standalone version uses **RC2/ECCP1 for the fan**, **Timer4**, and an **8 MHz HS crystal**. The active team project uses **RC1/CCP2 for the fan** and **RC2 for lighting**. Confirm the final pin map with Nadia and Hamada before integration.

---

## 4. Hardware Components

| Component | Function |
|---|---|
| PIC18F6722 | Main microcontroller |
| LM35 | Temperature sensor (10 mV/°C) |
| LDR | Ambient light sensor |
| 16×2 LCD | Text and value display |
| 4×4 Keypad | Password, modes, manual control |
| Seven-segment | Numeric display |
| DC Fan + driver | Cooling, speed by PWM |
| Relays + drivers | Appliance switching |
| Servo motor | Door lock/unlock simulation |
| Buzzer + LED | Warnings |
| Emergency stop | Overrides all commands |

---

## 5. Pin Connection Table

| MCU Pin | Signal | Connected To | Owner |
|---|---|---|---|
| RA0 / AN0 | Analog input | LM35 output | Mina |
| RA1 / AN1 | Analog input | LDR divider | Mostafa |
| RA2–RA5 | Digital outputs | Seven-segment a–d | Mostafa |
| RE0–RE2 | Digital outputs | Seven-segment e–g | Mostafa |
| RC1 / CCP2 | PWM output | Fan driver | Mina |
| RC2 / CCP1 | PWM output | Lighting driver | Mostafa |
| RC0 | Digital output | Relay 1 | Nadia |
| RC5 | Digital output | Relay 2 | Nadia |
| RB0 | Digital input | Emergency stop | Nadia |
| RB1–RB4 | Digital inputs | Keypad rows | Amr |
| RB5–RB7, RC6 | Digital outputs | Keypad columns | Amr |
| RD0–RD3 | Digital outputs | LCD data (D4–D7) | Amr |
| RD4 | Digital output | LCD RS | Amr |
| RD5 | Digital output | LCD E | Amr |
| RD6 | Digital output | Buzzer | Heba / Mina |
| RD7 | Digital output | Alarm LED | Heba / Mina |
| RC7 | Digital output | Servo control | Heba |

---

## 6. Software Modules

| File | Owner | Description |
|---|---|---|
| `temperature.c/.h` | Mina | ADC read of LM35, Celsius conversion, graded fan PWM (0/50/80%) |
| `timer.c/.h` | Mina | Timer0 interrupt, periodic update flag, device auto-off timeout |
| `light.c/.h` | Mostafa | LDR reading, auto/manual lighting PWM, seven-segment |
| `devices.c/.h` | Nadia | Relay control + emergency stop latch |
| `security.c/.h` | Heba | Password check, servo door, buzzer/LED alarm |
| `keypad.c/.h` | Amr | 4×4 keypad scanning with debounce |
| `display.c/.h` | Amr | LCD init, text/number display, seven-segment helpers |
| `main.c` | Hamada | Initialization, main loop, emergency priority |

**Fan policy:** 0% ≤30 °C · 50% for 31–34 °C · 80% ≥35 °C, on `RC1/CCP2` via `Fan_SetSpeed(0/127/204)`.

**Config bits (in code):** `#pragma config OSC = HS, WDT = OFF, LVP = OFF, XINST = OFF, MCLRE = ON`

---

## 7. Build Instructions

1. Open **MPLAB IDE 8.56**.
2. `File → Open Project` → `D:\smart home\samr_home.mcp`.
3. Make sure every `.c` file is added: `Project → Add Files to Project`.
4. `Project → Build All` (or the hammer icon 🔨).
5. Expected output ends with **BUILD SUCCEEDED** and produces `samr_home.hex`.

> Keep the project **outside OneDrive**. Files under `OneDrive\Desktop` cause `FileTime Warning: Access is denied` and `Sourceview Error` in MPLAB 8.56. Use `D:\smart home` or a plain local folder.

---

## 8. Testing

Verified with **MPLAB SIM**:

- Project builds with 0 errors → `samr_home.hex` generated
- Timer0 interrupt: `g_update_flag` changed to `0x01` in the Watch window
- Graded PWM duty implemented (0 / 127 / 204)
- WDT disabled through `#pragma config`

Documented in the standalone harness (`MPLAB-SIM-results.md`):

- ADC counts 0/51/61/63/72 → 0/25/30/31/35 °C
- PWM: 500 µs period, 250 µs (50%) and 400 µs (80%) high time
- Timer tick ≈10 ms, sample ≈250 ms, timeout 3 s

**Pending:** physical ADC measurement, on-pin waveform capture, and full Proteus simulation (Hamada).

---

## 9. Known Issues / Integration Notes

1. **Pin conflict:** old standalone module used RC2 for fan; team map uses RC1 for fan and RC2 for lighting. Resolve with Nadia + Hamada.
2. **Two different timer implementations:** standalone uses Timer4 at 8 MHz; team code uses Timer0. Only one may own the interrupt vector in the final build.
3. **Compiler warnings:** `type qualifier mismatch in assignment` from `LATDbits` writes — harmless.
4. **Proteus not installed** at build time — final simulation is pending.
5. **WDT:** previously stopped the simulator; now disabled in code.

---

## 10. Handoff Checklist

- [x] `temperature.c/.h` — temperature + PWM fan
- [x] `timer.c/.h` — interrupt + update flag + timeout
- [x] `display.c/.h` — LCD used to show temperature + warning
- [x] `devices.c/.h` — relays + emergency stop
- [x] Graded PWM (0/50/80%) added
- [x] Config bits moved into code
- [x] MPLAB SIM test of interrupt passed
- [x] Final report (`Final_Project_Report.docx`) with 5 flowcharts
- [ ] Proteus schematic and screenshots — **Hamada**
- [ ] Final pin-map confirmation — **Nadia + Hamada**

---

*Report: `Final_Project_Report.docx` · Last updated: December 2026*
