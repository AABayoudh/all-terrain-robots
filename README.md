# All-terrain competition robots (2023–2025)

ESP32 four-wheel-drive robots built for Tunisian student robotics competitions (all-terrain category), driven by a PlayStation controller over Bluetooth. This repository holds every firmware generation we wrote, from the first L298 test in 2023 to the 2025 robots, plus the wiring diagrams, laser-cut files and specification sheets.

**Results:** 🥇 1st place, ISTIC Robots 2.0 (February 2025) · 🥈 2nd place, ESPRIT RAS Robots 2.0 (February 2024)

**Robots:** DEAD-SHOT (2nd place, ESPRIT, February 2024) and LA7NACH (1st place, ISTIC, February 2025). Team leader: Amen Allah Bayoudh. The first 2023 test was written with Rayen ElGhozzi.

<p align="center">
  <img src="docs/images/chassis-painted.jpg" width="32%" alt="Painted chassis">
  <img src="docs/images/deadshot-render.jpg" width="32%" alt="DEAD-SHOT render">
  <img src="docs/images/laff3a-render.jpg" width="32%" alt="Design render from the LAFF3A specification">
</p>

## How it works

```mermaid
flowchart LR
    PAD[PS3 / PS4 controller] -- Bluetooth --> ESP[ESP32-WROOM]
    ESP -- R/L PWM + enables --> B1[BTS7960 left]
    ESP -- R/L PWM + enables --> B2[BTS7960 right]
    B1 --> ML[2 × 37GB-555 gear motors]
    B2 --> MR[2 × 37GB-555 gear motors]
    BAT[LiPo 3S 11.1 V 5000 mAh] --> B1
    BAT --> B2
```

- The ESP32 pairs with the controller by MAC address (Ps3Controller / PS4Controller libraries).
- Each side of the robot (two motors in parallel) is driven by one BTS7960 H-bridge, so the robot is skid-steered: same direction to go straight, opposite directions to pivot.
- Speed comes from PWM duty cycle. Later versions add several speed presets, soft turns (one side slowed down), diagonal moves and pivot turns proportional to the analog triggers.
- The motors stop when the controller disconnects, so a lost link never leaves the robot running.

## Firmware generations

Each folder is a complete Arduino sketch. The first line of each file says what changed.

| Folder | What it adds |
|---|---|
| `01_first_test_l298_2023` | First drive test (2023, with Rayen ElGhozzi): L298 driver, PS3 controller, full speed on the D-pad. |
| `02_callback_drive_2024` | Event callback (Ps3.attach) instead of polling in loop(); on/off drive. |
| `03_bts7960_ps3_2024` | Switch to BTS7960 high-current drivers (R/L PWM + enables) for the 300 RPM gear motors. |
| `04_deadshot_speed_modes_2024` | DEAD-SHOT: PWM speed modes on the face buttons, motors stop when the controller disconnects. |
| `05_speed_modes_v2_2024` | Five speed levels on L1/L2/R1/R2/triangle and soft turns (one side at half speed). |
| `06_diagonals_and_triggers_2025` | Diagonal moves from button combinations and pivot turns proportional to the analog L2/R2 triggers. |
| `07_ps4_speed_modes_2025` | PS4 controller version with speed presets, U-turns and serial debug messages. |
| `08_relay_drive_2025` | LA7NACH (2025): four relays switch the motors on and off, so no speed control, but the robot is simple and tough. |
| `tools/serial_drive_test` | Bench tool for an Arduino Uno: drive two BTS7960 drivers from the serial monitor (z/q/s/d keys), without a controller. |

### Pin map (BTS7960 versions)

| Signal | Left driver | Right driver |
|---|---|---|
| L_PWM | GPIO 33 | GPIO 25 |
| R_PWM | GPIO 32 | GPIO 13 |
| R_EN | GPIO 27 | GPIO 14 |
| L_EN | GPIO 26 | GPIO 12 |

Taken from `06_diagonals_and_triggers_2025`; check the `#define` lines at the top of each sketch, since some generations differ.

### Build and flash

1. Install the ESP32 board package in the Arduino IDE and the **Ps3Controller** library (or **PS4Controller** for sketch 07).
2. Write the ESP32's Bluetooth MAC into the controller with SixaxisPairTool (PS3) or a similar tool (PS4).
3. Put that same MAC in the `Ps3.begin("…")` / `PS4.begin("…")` line (the repository uses `00:00:00:00:00:00` as a placeholder).
4. Select *ESP32 Dev Module*, upload, then press the PS button on the controller.

## Hardware

### Parts list (from the planning file)

| Part | Qty |
|---|---|
| ESP32-WROOM dev board | 1 |
| BTS7960 43 A H-bridge driver | 2 |
| 37GB-555 12 V 300 RPM gear motor | 4 |
| 130 mm spiked off-road wheel | 4 |
| 6 mm hex brass wheel coupling (30 mm) | 4 |
| LiPo 3S 11.1 V 5000 mAh 60C battery + B3 charger | 1 |
| On/off toggle switch, 400-point breadboard, PH2.0 connectors, jumper wires | — |

This is the shopping list we started from. The robots as built differ in power and motor stage; see the table below.

### The robots as built

| | DEAD-SHOT | LA7NACH |
|---|---|---|
| Built | 2023, upgraded until the 2024 competition | 2024 |
| Result | 2nd place, RAS Robots 2.0, ESPRIT (Feb 2024) | 1st place, ISTIC Robots 2.0 (Feb 2025) |
| Drive | 4 × 300 RPM gear motors, 2 × BTS7960 (speed control) | 4 × 300 RPM gear motors, 4 relays (on/off) |
| Power | 3S Li-ion pack (three 1850 mAh cells) with a BMS | 4S LiPo, 5200 mAh |
| Control | ESP32 + PS3 controller | ESP32 + PS3 controller |
| Body | Laser-cut MDF | Laser-cut MDF |

The specification sheets in [`hardware/specs`](hardware/specs) (in French) were written before the builds: DEAD-SHOT's (about 3 kg, team of 3, budget under 500 TND) and LAFF3A's, a design study (22 × 20 × 6 cm, 4.2 kg, BTS drivers, PS4 controller). The table above describes the robots as they competed.

### Files

| Folder | Contents |
|---|---|
| `hardware/wiring` | Fritzing (`.fzz`) and Proteus 8 (`.pdsprj`) wiring diagrams: the 2023 L298 robot, DEAD-SHOT, the 2024 BTS7960 drive and the relay drive. |
| `hardware/laser-cut` | DEAD-SHOT logo (`.dxf`) and the parts from the LAFF3A design (`.rld`, RDWorks laser-cutter file). |
| `hardware/specs` | Specification sheets for DEAD-SHOT and the LAFF3A design (PDF, French). |
| `docs/images` | Chassis photos and 3D renders. |

<p align="center">
  <img src="docs/images/chassis-top.jpg" width="45%" alt="Chassis, top view">
  <img src="docs/images/chassis-in-hand.jpg" width="45%" alt="Chassis held in hand">
</p>

## Design notes

- **L298 → BTS7960.** The 2023 test used an L298 board; from generation 03 on, each side has a BTS7960 high-current driver sized for the 12 V 300 RPM gear motors.
- **Fail-safe.** From DEAD-SHOT on, the firmware checks `isConnected()` and stops all motors if the Bluetooth link drops.
- **Control first.** Later versions spend most of their code on driving feel: speed presets, soft turns, diagonals and trigger-proportional pivots.

## Author

Amen Allah Bayoudh — embedded systems and robotics engineering student (ISI Ariana, Tunisia).
