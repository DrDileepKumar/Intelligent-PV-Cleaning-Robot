# Intelligent PV Cleaning Robot

![Platform](https://img.shields.io/badge/Platform-ESP32-blue)
![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C)
![Framework](https://img.shields.io/badge/Framework-Arduino-00979D)
![Publication](https://img.shields.io/badge/Publication-Energy%20Reports%202026-orange)
[![DOI](https://img.shields.io/badge/DOI-10.1016%2Fj.egyr.2026.109884-blue)](https://doi.org/10.1016/j.egyr.2026.109884)

## Overview

A low-cost, data-driven, self-powered robotic system for intelligent photovoltaic (PV) panel maintenance in water-scarce regions. The research combines embedded control, voltage-differential soiling detection, environmental sensing, and autonomous dry-brush cleaning to restore PV power output without relying on fixed cleaning schedules or external power infrastructure.

This repository provides an ESP32 hardware-testing firmware associated with the research published in **Energy Reports (Elsevier), 2026**.

**Published paper:** [A low-cost, data-driven, self-powered robotic system for intelligent PV panel maintenance in water-scarce regions](https://doi.org/10.1016/j.egyr.2026.109884)

## Research Highlights

- Performance-driven soiling detection using two miniature PV reference panels.
- Multi-criteria cleaning decisions with environmental and thermal constraints.
- Self-powered operation using a dedicated 20 W PV panel and battery.
- Rail-free, waterless dry-brush cleaning in the published prototype.
- ESP32-based embedded control and ultrasonic boundary detection.
- Three-month field evaluation in Bahawalpur, Pakistan (Cholistan Desert region).

## Published System Architecture

```mermaid
flowchart TD
    A[Dual PV reference panels] --> D[ESP32 controller]
    B[Particulate matter sensor] --> D
    C[Temperature sensor] --> D
    D --> E{Cleaning criteria satisfied?}
    E -- No --> F[Standby and monitoring]
    F --> D
    E -- Yes --> G[Drive and brush motors]
    G --> H[Ultrasonic boundary detection]
    H --> I[Reverse traversal and parking]
    I --> F
    J[20 W PV panel and battery] --> D
    J --> G
```

The published control framework uses the following criteria:

| Parameter | Reported threshold | Function |
|---|---:|---|
| Voltage differential (clean minus soiled reference) | ≥ 2 V | Primary performance-loss indicator |
| Airborne particulate concentration | ≥ 250 µg/m³ | Environmental validation |
| Panel temperature | ≤ 45 °C | Thermal safeguard |

The above diagram describes the published system, not the behavior of the uploaded testing sketch.

## Experimental Results

| Metric | Reported result |
|---|---:|
| Rated PV module power | 180 W |
| Average output before cleaning | 93 W |
| Average output after cleaning | 173.7 W |
| Relative power output improvement | 86.7% |
| Estimated recovery of soiling-induced losses | Approximately 93% |
| Post-cleaning output relative to rated power | 96.5% |
| Calibration measurement instances | 132 |
| Evaluated cleaning cycles | 30 |
| Field deployment | May–July 2025 |
| Prototype hardware cost | USD 64.33 |

These values are reported in the published paper and reflect the evaluated field conditions. The hardware cost excludes labor, installation, maintenance, and manufacturing overhead. They are not independently reproduced by the testing firmware in this repository.

## Hardware Components

The published prototype includes an ESP32-WROOM controller, two 5 V reference PV panels, SG90 servos, GP2Y1010AU0F optical dust sensor, DHT11 temperature/humidity sensor, HC-SR04 ultrasonic sensors, ACS712 current sensor, L298N motor drivers, relay modules, DC gear motors, nylon roller brush, microSD logging module, dedicated 20 W PV panel, and 12 V battery.

## Repository Structure

```text
Intelligent-PV-Cleaning-Robot/
├── README.md
└── firmware/
    └── solar_cleaner_logic/
        └── solar_cleaner_logic.ino
```

Suggested layout for the supplied sketch. Additional documentation, datasets, and full experimental firmware may be added when available and authorized for release.

## Firmware and Dependencies

- Arduino IDE with Espressif ESP32 Arduino core 3.x (the sketch uses `ledcAttach` and pin-based `ledcWrite`).
- ESP32Servo library.
- DHT sensor library providing `DHT.h` (and its required dependencies).
- ESP32-compatible hardware with appropriately rated motor drivers, power supplies, and sensor interfaces.

The exact library/core versions used for the field experiments have not been supplied. Compilation and hardware compatibility have not been independently tested.

## Firmware Status and Safety

**The supplied `solar_cleaner_logic.ino` is a hardware-testing sketch, not the complete field-deployment firmware described in the paper. Do not operate it unattended or upload it to a connected moving robot without review.**

| Feature | Supplied testing firmware |
|---|---|
| Reference voltage measurement | Implemented using ADC inputs |
| Voltage and temperature cleaning gates | Defined but bypassed |
| Optical dust concentration sensing | Not implemented |
| Reference-panel wiping | Functions present; scheduled wiping disabled |
| Drive and brush control | Forward/reverse test sequence |
| Ultrasonic edge detection | Test logic with an 18 cm threshold |
| Data output | CSV-style serial readings, approximately once per second, mixed with debug messages |
| SD logging and motor-current acquisition | Not implemented |
| Pump relay | Activated during forward motion; differs from published dry-brush operation |

The sketch starts motion automatically and can restart after completing a cycle. Sensor timeout handling does not guarantee a safe stop, and rear sensing is temporarily bypassed during reversal. Before powered testing, review the relay behavior, voltage-divider scaling, GPIO voltage limits, ultrasonic interfaces, motor direction, emergency stop, boundary protection, and fail-safe logic. Begin with motors disconnected and use a secured bench setup. Do not test on an elevated PV array until appropriate safeguards have been implemented and verified.

### Serial Output

Serial baud rate: `115200`.

```csv
Time(Sec),V_Clean,V_Dust,Difference,Temp_C,Humidity,Robot_Running
```

The temperature and humidity readings are updated while the robot is idle. Debug messages are interleaved with measurement rows and must be filtered before CSV analysis.

## Publication and Citation

If you use this research or its associated materials, please cite the original publication:

Kumar, D., Husnain, A., Anjum, M. R., Abdullah, M., Arshad, S., Asif, A. B., Rahman, H. A., Shahid, M., Ren, X.-C., & Kanwal, S. (2026). A low-cost, data-driven, self-powered robotic system for intelligent PV panel maintenance in water-scarce regions. *Energy Reports, 16*, 109884. https://doi.org/10.1016/j.egyr.2026.109884

```bibtex
@article{kumar2026pvcleaning,
  title   = {A low-cost, data-driven, self-powered robotic system for intelligent PV panel maintenance in water-scarce regions},
  author  = {Kumar, Dileep and Husnain, Ali and Anjum, M. Rizwan and Abdullah, Muhammad and Arshad, Saqib and Asif, Ali Bin and Rahman, H. Abdul and Shahid, Muhammad and Ren, Xin-Cheng and Kanwal, Saima},
  journal = {Energy Reports},
  volume  = {16},
  pages   = {109884},
  year    = {2026},
  doi     = {10.1016/j.egyr.2026.109884}
}
```

## License and Research Materials

The published article is available under CC BY-NC-ND 4.0. This article license does not automatically apply to the source code. No software license is asserted here pending authorization from the relevant rights holders. Release of datasets, figures, and additional firmware is subject to applicable permissions.

## Acknowledgments

This work reflects collaborative research by the authors and their affiliated institutions. Full authorship and affiliations are provided in the linked publication.
