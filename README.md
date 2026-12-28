# Suzuki PassThru Pro (J2534 Diagnostic Suite) — Open Source

<div align="center">

![Suzuki PassThru Pro Banner](docs/screenshots/03_service_calibrations.png)

### Professional Multi-ECU Diagnostic, Calibration, Coding & Key Programming Software for Suzuki Vehicles
**Lead Engineer:** [Ayem Kaan Yildirim — Automotive Systems & Energy Storage Engineer](https://kaanyildirim.com/)  
**Zero External Dependencies · Native C++ Server Engine · Standalone SAE J2534 Stack**

[![Release](https://img.shields.io/badge/Release-v2.28.07--BETA-blue.svg)](https://github.com/AyemKaan/suzuki-passthru-pro/releases)
[![Engineer](https://img.shields.io/badge/Engineer-Ayem%20Kaan%20Yildirim-0284c7.svg)](https://kaanyildirim.com/)
[![Website](https://img.shields.io/badge/Website-kaanyildirim.com-10b981.svg)](https://kaanyildirim.com/)
[![Platform](https://img.shields.io/badge/Platform-Windows%2010%20%7C%2011%20(x86%20%2F%20x64)-lightgrey.svg)](https://github.com)
[![Protocols](https://img.shields.io/badge/Protocols-ISO%2015765%20(CAN)%20%7C%20ISO%2014230%20(K--Line)%20%7C%20ISO%2014229%20(UDS)-orange.svg)](https://github.com)
[![Hardware](https://img.shields.io/badge/Hardware-SAE%20J2534%20PassThru-success.svg)](https://github.com)
[![Language](https://img.shields.io/badge/Language-English%20(Default)%20%7C%20T%C3%BCrk%C3%A7e-blueviolet.svg)](https://github.com)
[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](LICENSE)

</div>

---

> [!WARNING]
> **BETA RELEASE — HARDWARE VERIFICATION NOTICE**
> This software is currently in active **BETA** stage. Not 100% of Suzuki models or write routines have been physically field-tested yet.
> - **Physically Hardware-Verified Operations (Suzuki Grand Vitara 1.9 DDiS JB419D / F9Q):**
>   - **7 Live ECUs Scanned & Cleared (`0x54` Verified):** CAN ECM (`0x7E0`, `33920-67J20`), K-Line ABS/ESP (`0x29`, `56100-65J6*`), 4WD (`0x21`, `38885-65J0*`), BCM (`0x5A`, `36770-65J5*`), SRS Airbag (`0x59`, `38910-65J3*`), Keyless/Immobilizer (`0x5D`, `33970-67J0*`), and HVAC Climate Control (`0x99`).
>   - **50/54 Official Database Live Parameters (`/api/db/live`):** Real-time decoding across all 4 pages of Base 93 (`21 80..C1`).
>   - **Injector IMA Coding Read (`21 AD`):** Verified live cylinder 1–4 6-character IMA codes (`7TID66`, `7O87AB`, `AR1O76`, `7Y825B`).
>   - **BCM Hidden Feature State Read (`21 08`):** 37-byte EEPROM read on K-Line `0x5A` decoding all 11 supported personalization states.
>   - **ECM Local ID Discovery (`21 00..FE`) & Freeze-Frame (`21 82`):** Discovered all 28 active `21 xx` blocks and decoded KWP snapshot data.
> - **Unverified / Factory Catalog Mapped Routines:** Calibration resets, Injector IMA writing, VIN registration, BCM hidden-feature writes, Immobilizer key programming (`0x5D` / `0x5B` / UDS), and other Suzuki chassis/models are mapped from factory OEM diagnostic definitions with session/variant safety guards and are **awaiting physical vehicle validation**. Use write/key/BCM routines cautiously on a real vehicle.

---

## 📸 Interface Walkthrough & Screenshots

All 5 core functional modules have been captured directly from the live application running in high-resolution:

<div align="center">

### Tab 1: System Scan & Multi-ECU DTC Inspection
*Full vehicle diagnostic scan across Powertrain, ABS/ESP, BCM, Airbag, EPS, IPC, Climate, and Keyless with 1-click HTML report export.*
![Tab 1: System Scan & DTC](docs/screenshots/01_system_scan_dtc.png)

---

### Tab 2: Live Sensor Telemetry & Road-Test CSV Logger
*Real-time sensor monitoring (RPM, Rail Pressure, Boost, DPF Soot/Differential Pressure, SAS Angle, Yaw Rate) + timestamped CSV recording.*
![Tab 2: Live Data Telemetry](docs/screenshots/02_live_data_telemetry.png)

---

### Tab 3: Service, Calibrations & Actuator Tests
*27 vehicle-filtered quick calibration cards, Injector IMA (Cyl 1–4) coding, 17-digit VIN registration, 631 active tests & 570 utility routines.*
![Tab 3: Service & Calibrations](docs/screenshots/03_service_calibrations.png)

---

### Tab 4: Direct K-Line Terminal & ECU Identification
*Direct ISO 14230 Fast Init terminal for Suzuki Pin 7 K-Line controllers (0x29 ABS, 0x21 4WD, 0x5A BCM, 0x59 Airbag, 0x5B IMM, 0x99 AC, 0x11 ECM).*
![Tab 4: ECU Identity & K-Line Tools](docs/screenshots/04_ecu_kline_tools.png)

---

### Tab 5: Hidden Features (BCM Coding) & Immobilizer Key Programming
*21 model-specific personalization features + complete Immobilizer transponder chip registration, remote coding, and ESL unlock.*
![Tab 5: Hidden Features & Immobilizer Coding](docs/screenshots/05_hidden_features_immo.png)

</div>

---

## 🌟 Overview & Architecture

**Suzuki PassThru Pro** is a standalone, high-performance diagnostic suite specifically engineered for Suzuki vehicles using any compliant **SAE J2534 PassThru** interface (MongoosePro JLR/Toyota, Scanmatik 2 Pro, Tactrix OpenPort 2.0, VCX SE, Chipsoft, etc.).

- **100% Single-File Standalone EXE:** Compiled into one self-contained 32-bit Windows executable (`suzuki_diag_server.exe`) with the full web UI (`index.html`), custom icon, all OEM diagnostic databases, and static C++ runtime embedded directly inside — copy the `.exe` anywhere (e.g. Desktop) and run with zero external files or runtime dependencies.
- **Embedded Web Dashboard:** Responsive single-screen interface served directly from inside the executable, with English set as permanent default and instant one-click Turkish localization.
- **Multi-Protocol Engine:** Synchronous support for **CAN (500 kbps)**, **K-Line Pin 7 (ISO 14230-4 Fast Init @ 10,400 baud)**, and **UDS (ISO 14229)** with automatic bus arbitration and fallback.

---

## 🚀 Key Modules & Capabilities

### 1. System Scan & Full Vehicle DTC Inspection (Tab 1)
- **Deep Multi-ECU Topology:** Scans Powertrain (ECM/TCM), ABS/ESP/VDC, 4WD/AllGrip, BCM (Body Control), SRS Airbag, EPS (Electric Power Steering), IPC (Combination Meter), HVAC Climate Control, TPMS, and Keyless Entry/Immobilizer.
- **Intelligent ECU Recognition:** Matches against `4,058` ECU identity rules and `1,636` model variants to configure service scripts specifically for your chassis.
- **Extensive DTC Library:** `18,225` factory DTC descriptions with diagnostic check points.
- **Freeze-Frame Analysis:** Automatic frame decoding across Service `12`, Service `19 04`, and Service `21 87`.
- **1-Click HTML Report Export:** Generates clean, printable `.html` diagnostic health reports.

### 2. Live Data Telemetry & Road-Test CSV Logger (Tab 2)
- High-rate streaming of essential engine and chassis parameters (RPM, Common Rail Pressure, Boost Pressure, DPF Soot Load, Differential Pressure, EGT Temperatures, Steering Angle Sensor [SAS], Yaw Rate, Lateral Acceleration).
- Extended access to `6,337` parameters (Services `21` / `22`) and `165` computed formulas.
- **Road-Test CSV Recorder:** Timestamped `.csv` logging with one-click export for spreadsheet tuning and diagnosis.

### 3. OEM Service, Calibrations & Actuator Tests (Tab 3)
- **27 One-Click Quick Service & Calibration Cards:**
  - **Grand Vitara 1.9 DDiS (`F9Q`):** EGR adaptation reset, Inlet throttle flap calibration, Injector IMA read & ZFC reset, DPF soot initialization, DPF service regeneration, Oil dilution counter reset, Common rail high-pressure leak check, ECM memory transfer, Starter motor check.
  - **CAN Diesel (`D13A` / `D16AA` / `D20AA`):** DPF regeneration, Oil service reset, EGR learning value reset, Diff-pressure / MAF / Rail component replacement resets.
  - **Petrol Powertrain:** Electronic throttle learning, Idle Air Control (`IAC`) reset, Short/Long term fuel trim reset, Brake stroke learning, GPF adaptation.
  - **Chassis & Body Systems:** ABS/ESP Steering Angle (`SAS`) & G-Sensor calibration, ABS hydraulic air bleeding, TCM/CVT/AMT clutch learning reset, EPS zero-point calibration, Airbag crash history clear, TPMS sensor registration, IPC service reminder reset, Auto Headlight Leveling (`ALC`) sensor init.
  - **New Calibrations:** `EPB-01` Electronic Parking Brake pad replacement mode, `HVAC-01` Climate air mix flap & compressor init, `HVBMU-01` SHVS Mild-Hybrid / Strong Hybrid BMU reset, and `ADAS-01` Camera/Radar/BSM calibration.
- **Injector IMA Coding Box:** Cylinder 1–4 individual 7-character IMA code read (`21 AD` / `21 54`) and write (`3B AD FF`) with automated Zero Fuel Calibration (`3B 7E FE`) reset.
- **17-Digit VIN Read & Write Box:** ECM chassis number read (`1A 90`, `22 F1 90`, `21 90`, `09 02`) and registration/write (`3B 90` / `2E F1 90`) with security access unlock.
- **Database Catalog:** Searchable catalog of **631 Active Tests** and **570 Utility Procedures** (note: parametric/interactive factory service routines are exposed primarily as catalog metadata and single/basic raw command candidates rather than complete interactive multi-step wizards; Nissan-platform Landy C27 UDS BCM Base `169` [`0x745/0x765`] is strictly separated from native Suzuki CAN models).

### 4. ECU Identification & Direct K-Line Access (Tab 4)
- Direct ISO 14230 Fast Init terminal for Suzuki Pin 7 K-Line controllers (`0x29` ABS, `0x21` 4WD, `0x5A` BCM, `0x59` SRS, `0x5B` IMM, `0x99` AC, `0x11` ECM, `0x13` TCM, `0x31` EPS).
- Local ID scanner (`21 01` .. `21 FE`) and offline hex packet decoder.

### 5. Hidden Features, BCM Coding & Immobilizer Key Programming (Tab 5)
- **Model-Specific BCM Coding & Safety Locks:**
  - **Dynamic Compatibility Filter:** Features not present in the vehicle's electrical architecture (e.g., auto folding mirrors, cornering fogs, comfort lane flash on Grand Vitara JB) are automatically disabled, locked (`disabled`), and prevented from executing by dual-layer safety locks.
  - **Live EEPROM State Readout (`21 08` / `21 01`):** Reads active vehicle coding and instantly highlights feature states with high-visibility badges (`● ON / ACTIVE` vs `○ OFF / DISABLED`), automatically pre-selecting current parameters in dropdowns.
  - **21 Cataloged Functions:** Speed-dependent auto locking (15 km/h), auto unlock on IG-OFF / Shift-P, 1-press vs 2-stage unlock, interior dimmer fade timer, retained power window timer, factory security alarm, lock answerback (hazard flash vs interior dome light), acoustic buzzer, follow-me-home headlight delay, and ESP Dyno / Off-road full deactivation mode.
- **Immobilizer & Key Programming (`IMMO-01..207`):**
  - **Safe Read-Only Operations:** Key count & date (`21 A1`), Transponder chip ID (`21 B0`), Direct EEPROM PIN read (`10 C0 -> 21 21`), Keyless interior antenna check.
  - **4-Digit PIN Operations:** Presets (`0895`, `9502`, `5634`, `0325`), Safe PIN test, Transponder key registration (`30 A1 80` / `A5 A1 80`), Remote fob programming (`A5 A1 20` / `30 62 07`), ECM-Immobilizer sync, Electronic Steering Lock (`ESL`) unlock, and Double-confirmed erase all keys.
  - **2015+ UDS Seed-Key Routine:** Dynamic seed request (`27 03`) and calculated key unlock (`27 04 -> 31 01 01 0D`).

---

## ✅ Field-Tested & Hardware-Verified Features (Live Vehicle Read / Scan / Clear)

The following diagnostic scan, DTC clear, live database telemetry, and coding-read functions have been **physically field-tested on a live vehicle** (Suzuki Grand Vitara 1.9 DDiS JB419D / Bosch EDC16C39 / F9Q, Base 93, Variant `16330983`, Part `33920-67J20`) connected via MongoosePro JLR PassThru:

| Module / System | Physical Layer | Protocol / Address | Validated Operations on Live Vehicle | Current Status |
| :--- | :--- | :--- | :--- | :--- |
| **Engine ECM (Bosch EDC16C39)** | High-Speed CAN | `ISO 15765-4` (`0x7E0` / `0x7E8`) | • Auto-Detection (`21 80` -> `33920-67J20`, HW `8200518648`, SW `00C1`)<br>• Full DTC Read (`18 00 FF 00`) & Clear (`14 FF 00` -> `54 FF 00` + `7F 14 78` P2* handling)<br>• **50/54 Official DB Live Parameters** across 4 pages (`21 A0..FE`)<br>• **Injector IMA Read (`21 AD`):** Verified Cyl 1–4 (`7TID66`, `7O87AB`, `AR1O76`, `7Y825B`)<br>• **28 Local ID Discovery** (`21 71..FE`) & **Freeze-Frame Snapshot** (`21 82`) | **READ / SCAN / DTC CLEAR VERIFIED** *(IMA/Calib writes unverified)* |
| **Body Control Module (BCM)** | K-Line Pin 7 | `ISO 14230` Fast Init (`0x5A`) | • Part Number Read (`21 80` -> `36770-65J5*`)<br>• Body DTC Inspection (`18 00 80 00`) & Clear (`14 80 00` -> `54`)<br>• **37-Byte EEPROM Read (`21 08`):** Decoded all 11 supported hidden features (Alarm, Auto-Lock, Auto-Unlock, Follow-Me-Home, Unlock Mode, Dimmer, Buzzer) | **READ / SCAN / DTC CLEAR VERIFIED** *(Coding writes unverified)* |
| **Brake & Stability (ABS/ESP)** | K-Line Pin 7 | `ISO 14230` Fast Init (`0x29`) | • Part Number Read (`21 80` -> `56100-65J6*`)<br>• 34-Byte Live Telemetry (`21 00`: Steering Angle `-201.0°`, Lateral G, Yaw Rate, Battery)<br>• Chassis DTC Inspection (`18 00 40 00`: `C1021`, `C1057`) & Clear (`14 40 00` -> `54`) | **READ / SCAN / DTC CLEAR VERIFIED** *(SAS calibration untested)* |
| **4WD / Transfer Case** | K-Line Pin 7 | `ISO 14230` Fast Init (`0x21`) | • Part Number Read (`21 80` -> `38885-65J0*`)<br>• Chassis DTC Inspection (`18 00 40 00` -> `0 DTC`) & Clear (`14 40 00` -> `54`) | **READ / SCAN / DTC CLEAR VERIFIED** |
| **SRS Airbag** | K-Line Pin 7 | `ISO 14230` Fast Init (`0x59`) | • Part Number Read (`21 80` -> `38910-65J3*`)<br>• Body DTC Inspection (`18 00 80 00` -> `B1013` historical) & Clear (`14 80 00` -> `54`, cleared to `0 DTC`) | **READ / SCAN / DTC CLEAR VERIFIED** |
| **Keyless & Immobilizer (KLS/IMM)** | K-Line Pin 7 & CAN | `ISO 14230` (`0x5D`) / CAN (`0x7E0`) | • Part Number Read (`21 80` -> `33970-67J0*`)<br>• Body DTC Inspection (`18 00 80 00` -> `B1705`) & Clear (`14 80 00` -> `54`)<br>• Registered Key Count Read (`21 A1` -> `1 Key`) | **READ / SCAN / DTC CLEAR VERIFIED** *(Key programming untested)* |
| **HVAC / Climate Control** | K-Line Pin 7 | `ISO 14230` Fast Init (`0x99`) | • ECU Identity Read (`21 80` -> `61 80 01 95...`)<br>• Body DTC Inspection (`18 00 80 00` -> `B1521`) & Clear (`14 80 00`) | **READ / SCAN VERIFIED** |
| **Vehicle Architecture Filter** | Frontend & C++ | Multi-Tab Safety Core | • Fails closed on unidentified `auto` / unknown profiles for all calibrations, BCM coding, and EEPROM writes (standard `0x14`/`0x04` DTC clear works in `auto` mode with automatic ECU detection)<br>• Disables unsupported features per model profile | **ACTIVE SAFETY GUARD** |
| **Telemetry CSV Recorder** | Native Web App | Client-side File Stream | • Real-time road-test telemetry logging to timestamped CSV files | **VERIFIED** |

---

## 📊 OEM Diagnostic Database Coverage & Comparison

Our engineering stack directly integrates and references standard factory OEM diagnostic catalogs:

| Database Asset | Factory OEM Reference Catalog | Suzuki PassThru Pro (Current Release) | Coverage & Status |
| :--- | :--- | :--- | :--- |
| **Diagnostic Trouble Codes (DTC)** | **18,329** Factory DTCs | **18,329** Comprehensive DTC Definitions | **100% Matched** across Powertrain, Chassis, Body, Airbag, Network |
| **ECU Variants & Base IDs** | **3,806** Variants / **238** Base IDs | **3,806** ECU Variants / **238** Base IDs | **100% Matched** (`suzuki_db_catalog.h` catalog engine) |
| **ECU Identification Signatures** | **4,421** Identification Signatures | **4,421** Ident Rules | **100% Matched** for 1-click Auto-Detection |
| **Actuator & Active Tests** | **1,426** Official Active Tests | **631** Core Catalog Entries & Raw Commands | Exposed as searchable catalog metadata / basic hex command candidates (complex interactive/parametric wizards not reproduced end-to-end; live vehicle tests pending) |
| **OEM Service Utilities** | **988** OEM Service Utilities | **570** Catalog Entries / Command Candidates + **27** Dedicated Quick Cards | Parametric/interactive OEM scripts appear as catalog metadata & base command candidates; 27 quick cards add session/step guards, awaiting live vehicle write verification |
| **Live Telemetry Parameters** | **25,016** PIDs / 221,454 links | Core Powertrain, Turbo, Fuel, DPF, SAS, Yaw, Battery, Trans Telemetry | Fast multi-frame parser mapped for essential live road diagnostics |
| **CAN Network Bus Check** | 199 Vehicle Topology Profiles | Multi-ECU Ping Scan (Tab 1) | Deep CAN/LIN Gateway tree analysis roadmap |
| **Security Gateway (SGW)** | 2018+ Suzuki SGW Unlock | UDS Seed-Key (IMMO-110..113) | Standard UDS Security Access implemented; SGW cloud token bypass planned for future release |
| **Multilingual Support** | 19 Languages (453k strings) | Bilingual: **English (Default)** & **Türkçe** | Instant one-click toggle with zero UI disruption |

---

## 🛠️ Hardware Requirements & Tested Interfaces

Compatible with any SAE J2534-1 / J2534-2 compliant PassThru adapter running on 32-bit DLLs:
- **Drew Technologies:** MongoosePro JLR, MongoosePro Toyota, CarDAQ-Plus
- **Scanmatik:** SM2 / SM2 Pro (USB & Bluetooth)
- **Tactrix:** OpenPort 2.0
- **Allscanner:** VCX SE, VCX Nano
- **Chipsoft:** J2534 Pro / Lite
- **Generic:** Any PassThru device registered under Windows `Software\PassThruSupport.04.04`
- **PEAK-System PCAN-USB (Native `PCANBasic.dll`):** Built-in 32-bit `PCANBasic.dll` backend with software ISO 15765-2 (ISO-TP) single/multi-frame support at **500 kbps CAN**. Ch1 & Ch2 always listed (supports dual-channel PCAN-USB Pro / Pro FD; Ch3–Ch8 auto-detected) — *(CAN-only: no Pin 7 K-Line or KL30 battery voltage reading; install 32-bit `PCANBasic.dll` into `SysWOW64` or place it next to `suzuki_diag_server.exe`)*

---

## ⚡ Quick Start & Download

### 1. Pre-Compiled Standalone Release (Ready to Use)
Download the standalone portable release archive directly from this repository:
- **Download Ready-to-Run Package (Latest):** [Suzuki PassThru Pro v2.28.07 (BETA Release)](https://github.com/AyemKaan/suzuki-passthru-pro/releases/tag/v2.28.07-beta) *(Previous releases: [All Releases](https://github.com/AyemKaan/suzuki-passthru-pro/releases))*

**Setup Steps:**
1. Download `suzuki_diag_server.exe` directly (or extract it from the `.zip` archive) — you can place the single `.exe` file anywhere (e.g., on your Desktop), no other files are required.
2. Connect your SAE J2534 PassThru interface to your computer's USB port and the car's OBD-II port.
3. Turn the vehicle's **Ignition ON** (engine stopped for calibrations/coding; engine idling for live sensor streaming).
4. Double-click `suzuki_diag_server.exe`.
5. The diagnostic dashboard will automatically open in your default browser at `http://127.0.0.1:8890` (use `--no-browser` to start headless).
6. Select your detected J2534 interface from the dropdown list and click **Connect**.

### 2. Standalone Architecture & Distribution
- **100% Single-File Portable EXE:** No Python, Node.js, .NET runtime, external HTML/JS files, or web server installation required — everything is compiled/embedded inside `suzuki_diag_server.exe`.
- **Embedded Web Server:** High-speed native C++ HTTP server handling all ISO PassThru frame arbitration internally.
- **Client Interface:** Single-page responsive dashboard embedded inside the EXE (`RCDATA`) running locally with zero internet dependency.
- **Licensing:** Distributed under the [GNU General Public License v3.0](LICENSE) (`GPL-3.0`). Derivative works and redistributions must remain open source under the same license.

---

## 👨‍💻 Engineering & Lead Developer

Developed and engineered by **[Ayem Kaan Yildirim](https://kaanyildirim.com/)**  
*Automotive Systems & Energy Storage Engineer*  
- **Official Website & Portfolio:** [https://kaanyildirim.com/](https://kaanyildirim.com/)
- **Specialization:** Automotive Embedded Diagnostics, CAN/K-Line Protocol Engineering, Battery Management Systems (BMS), Electric Vehicle Energy Storage Solutions.

---

## ⚖️ Disclaimer
This project is an independent diagnostic development for standard SAE J2534 PassThru hardware. It is not affiliated with, sponsored by, or endorsed by Suzuki Motor Corporation. All trademarks and brand names belong to their respective owners. Provided strictly "AS IS" under BETA testing terms.
