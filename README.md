# Suzuki PassThru Pro (J2534 Diagnostic Suite) — Open Source

<div align="center">

![Suzuki PassThru Pro Banner](docs/screenshots/03_service_calibrations.png)

### Multi-ECU Diagnostic, Live Telemetry, Calibration & Coding Software for Suzuki Vehicles
**Lead Engineer:** [Ayem Kaan Yildirim — Automotive Systems & Energy Storage Engineer](https://kaanyildirim.com/)  
**Zero External Dependencies · Native C++ Server Engine · Standalone SAE J2534 & PEAK PCAN-USB Stack**

[![Release](https://img.shields.io/badge/Release-v2.28.14-green.svg)](https://github.com/AyemKaan/suzuki-passthru-pro/releases/latest)
[![Engineer](https://img.shields.io/badge/Engineer-Ayem%20Kaan%20Yildirim-0284c7.svg)](https://kaanyildirim.com/)
[![Website](https://img.shields.io/badge/Website-kaanyildirim.com-10b981.svg)](https://kaanyildirim.com/)
[![Platform](https://img.shields.io/badge/Platform-Windows%2010%20%7C%2011%20(x86%20%2F%20x64)-lightgrey.svg)](https://github.com/AyemKaan/suzuki-passthru-pro/releases/latest)
[![Protocols](https://img.shields.io/badge/Protocols-ISO%2015765%20(CAN)%20%7C%20ISO%2014230%20(K--Line)%20%7C%20ISO%2014229%20(UDS)-orange.svg)](https://github.com/AyemKaan/suzuki-passthru-pro)
[![Hardware](https://img.shields.io/badge/Hardware-SAE%20J2534%20%7C%20PEAK%20PCAN--USB-success.svg)](https://github.com/AyemKaan/suzuki-passthru-pro#hardware-requirements--supported-interfaces)
[![Language](https://img.shields.io/badge/Language-15%20Languages%20(EN%20%C2%B7%20TR%20%C2%B7%20DE%20%C2%B7%20NL%20%C2%B7%20FR%20%C2%B7%20ES%20%C2%B7%20IT%20%C2%B7%20SV%20%C2%B7%20PL%20%C2%B7%20PT%20%C2%B7%20ZH%20%C2%B7%20RU%20%C2%B7%20JA%20%C2%B7%20KO%20%C2%B7%20AR)-blueviolet.svg)](https://github.com/AyemKaan/suzuki-passthru-pro)
[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](LICENSE)

</div>

---

> [!WARNING]
> **HARDWARE VERIFICATION NOTICE (`v2.28.14`)**
> Stable release (`v2.28.14`). Core diagnostics and read/clear workflows are field-verified on real hardware; always verify battery voltage and vehicle compatibility before coding or write routines.
> - **Physically Hardware-Verified (Suzuki Grand Vitara 1.9 DDiS `JB419D` / `F9Q` — MongoosePro JLR):**
>   - **7 Live ECUs Scanned & Cleared (`0x54` Verified):** CAN ECM (`0x7E0`, `33920-67J20`), K-Line ABS/ESP (`0x29`, `56100-65J6*`), 4WD (`0x21`, `38885-65J0*`), BCM (`0x5A`, `36770-65J5*`), SRS Airbag (`0x59`, `38910-65J3*`), Keyless/Immobilizer (`0x5D`, `33970-67J0*`), and HVAC Climate Control (`0x99`).
>   - **50/54 Base-93 Live Parameters (`/api/db/live`):** Real-time decoding across all 4 pages (`21 80..C1`).
>   - **Injector IMA Read (`21 AD`):** Verified cylinder 1–4 codes (`7TID66`, `7O87AB`, `AR1O76`, `7Y825B`).
>   - **BCM Hidden Feature State Read (`21 08`):** 37-byte EEPROM read on K-Line `0x5A` decoding all 11 supported personalization states.
>   - **ECM Local ID Discovery (`21 00..FE`) & Freeze-Frame (`21 82`):** Discovered 28 active `21 xx` blocks and decoded KWP snapshot data.
> - **Community-Verified (2012 Suzuki Grand Vitara 2.4L Petrol `J24B` — Scanmatik SM2 USB):**
>   - **5 CAN ECUs Communicating:** ECM (`0x7E0`), ABS/ESP (`0x261`), BCM (`0x271`), 4WD (`0x262`), and SRS (`0x273`).
>   - **CAN BCM `21 08` Read:** Direct `21 08` probing when `0x10` returns `7F 10 11`, with `0xFF` unsupported-byte filtering so unavailable options are hidden/disabled accurately.
>   - **Petrol Live Data:** Added Mode `01` fallback scaling for J24B petrol live readings (awaiting further user confirmation).
> - **Unverified / Catalog-Mapped Routines:** Calibration resets, Injector IMA writes, VIN writes, BCM personalization writes, Immobilizer key programming (`0x5D` / `0x5B` / UDS), `PEAK PCAN-USB` on a physical vehicle, and other Suzuki chassis/models are implemented with session/variant safety guards and are **awaiting live vehicle validation**. Use write/coding/key routines carefully.

---

## Interface Walkthrough & Screenshots

The 5 screenshots below illustrate the **`v2.28.07-beta`** web interface populated with real field-verified **Grand Vitara 1.9 DDiS (`JB419D` / `33920-67J20`, Base `93`)** diagnostic responses:

<div align="center">

### Tab 1: System Scan & Multi-ECU DTC Inspection
*7 / 7 live ECUs scanned across CAN and K-Line (`ECM`, `ABS/ESP`, `4WD`, `BCM`, `SRS`, `KLS/IMM`, `HVAC`) with DTC descriptions, service check points, and 1-click HTML report export.*
![Tab 1: System Scan & DTC](docs/screenshots/01_system_scan_dtc.png)

---

### Tab 2: Live Sensor Telemetry & Road-Test CSV Logger
*Active real-time sensor streaming (RPM, rail pressure, boost, DPF soot/differential pressure, SAS angle, yaw rate) with timestamped CSV recording and Base-93 extended parameters.*
![Tab 2: Live Data Telemetry](docs/screenshots/02_live_data_telemetry.png)

---

### Tab 3: Service, Calibrations & Actuator Tests
*Vehicle-filtered quick calibration cards (`17/27`), read Injector IMA codes (`21 AD -> 61 AD`), 17-digit VIN tool, and Base-93 active test / utility catalogs.*
![Tab 3: Service & Calibrations](docs/screenshots/03_service_calibrations.png)

---

### Tab 4: Direct K-Line Terminal & ECU Identification
*Direct ISO 14230 Fast Init terminal for Pin 7 K-Line modules (`0x29` ABS/ESP response shown) alongside CAN ECM `21 80` identification (`33920-67J20`).*
![Tab 4: ECU Identity & K-Line Tools](docs/screenshots/04_ecu_kline_tools.png)

---

### Tab 5: Hidden Features (BCM Coding) & Immobilizer Key Programming
*Live `K-Line 0x5A (21 08)` BCM state readout with `● ON / ACTIVE` and `○ OFF` indicators across all 11 supported Grand Vitara JB features, plus Immobilizer / PIN tools and execution log.*
![Tab 5: Hidden Features & Immobilizer Coding](docs/screenshots/05_hidden_features_immo.png)

</div>

---

## Overview & Architecture

**Suzuki PassThru Pro** is a portable, single-file Windows diagnostic suite built for Suzuki vehicles using standard **SAE J2534 PassThru** adapters or **PEAK-System PCAN-USB** interfaces.

- **Single-File Portable EXE:** Compiled into one self-contained 32-bit Windows executable (`suzuki_diag_server.exe`) with the full web UI (`index.html`), icon (`suzuki_diag_server.ico`), and embedded diagnostic header catalogs built directly inside PE `RCDATA` (linked against the standard Windows Universal CRT `/MD`). The release `.zip` contains only 3 files (`suzuki_diag_server.exe`, `README.md`, `LICENSE`) with no loose `index.html` script file.
- **Embedded Web Dashboard:** Local HTTP dashboard (`http://127.0.0.1:8890`) served from inside the executable, defaulting to **English** with one-click switching across **15 languages** (`EN · TR · DE · NL · FR · ES · IT · SV · PL · PT · ZH · RU · JA · KO · AR`, including RTL layout for Arabic).
- **Multi-Protocol Engine:** Supports **ISO 15765-4 CAN (500 kbps)**, **ISO 14230-4 K-Line Pin 7 (Fast Init @ 10,400 baud)**, and **ISO 14229 UDS**, plus a built-in software **ISO 15765-2 (ISO-TP)** stack for `PCANBasic.dll`.

---

## Key Modules & Capabilities

### 1. System Scan & Full Vehicle DTC Inspection (Tab 1)
- **Multi-ECU Topology:** Scans Powertrain (`ECM`/`TCM`), `ABS`/`ESP`/`VDC`, `4WD`/`AllGrip`, `BCM`, `SRS` Airbag, `EPS`, `IPC`, `HVAC`, `TPMS`, and Keyless/Immobilizer.
- **ECU Auto-Recognition:** Matches against **4,053** ECU identity rules and **1,633** vehicle/model variant records to filter compatible services and coding options.
- **DTC Library:** **18,246** embedded DTC definitions with English and Turkish descriptions.
- **Freeze-Frame & Reports:** Reads freeze-frame snapshots (`12` / `19 04` / `21 87`) and exports printable `.html` diagnostic reports.

### 2. Live Data Telemetry & Road-Test CSV Logger (Tab 2)
- Real-time polling of core engine and chassis sensors (`RPM`, target idle, rail pressure, boost, DPF soot/temp/diff pressure, steering angle, yaw rate, lateral G, battery voltage).
- Extended access to **6,332** live parameter definitions (`Services 21 / 22`) and **71** computed formula specs.
- **CSV Recorder:** Timestamped client-side `.csv` logging with one-click download.

### 3. OEM Service, Calibrations & Actuator Tests (Tab 3)
- **27 Quick Service & Calibration Cards** (model-filtered):
  - **Grand Vitara 1.9 DDiS (`F9Q`):** EGR adaptation reset, inlet throttle init, Injector IMA read & ZFC reset, DPF soot init, DPF service regen, oil dilution counter reset, high-pressure test, ECM memory transfer, starter check.
  - **CAN Diesel (`D13A` / `D16AA` / `D20AA`):** DPF regen, oil service reset, EGR learning reset, diff-pressure / MAF / rail replacement resets.
  - **Petrol Powertrain:** Throttle learning, IAC reset, fuel trim reset, brake stroke learning, GPF adaptation.
  - **Chassis & Body:** ABS/ESP SAS & G-Sensor calibration, ABS air bleeding, TCM/CVT/AMT clutch reset, EPS zero-point calibration, airbag crash clear, TPMS registration, IPC service reset, auto headlight leveling init, `EPB-01`, `HVAC-01`, `HVBMU-01`, and `ADAS-01`.
- **Injector IMA Coding Box:** Cylinder 1–4 IMA code read (`21 AD` / `21 54`) and write (`3B AD FF`) with Zero Fuel Calibration (`3B 7E FE`) reset.
- **17-Digit VIN Tool:** Read (`1A 90`, `22 F1 90`, `21 90`, `09 02`) and write (`3B 90` / `2E F1 90`) with security guards.
- **Catalog Browser:** Searchable **631 Active Tests** and **570 Utility Procedures** (exposed primarily as catalog metadata and basic command candidates; complex interactive multi-step OEM wizards are not fully reproduced).

### 4. ECU Identification & Direct K-Line Terminal (Tab 4)
- Direct ISO 14230 Fast Init buttons for Pin 7 K-Line targets (`0x29` ABS, `0x21` 4WD, `0x5A` BCM, `0x59` SRS, `0x5B` IMM, `0x99` AC, `0x11` ECM, `0x13` TCM, `0x31` EPS).
- ECM Local ID scanner (`21 01..FE`) and offline hex capture/DTC/freeze-frame decoder.

### 5. Hidden Features, BCM Coding & Immobilizer (Tab 5)
- **Model-Specific BCM Personalization (21 Functions):**
  - **Dynamic Compatibility Filter:** Automatically disables unsupported features per model profile and marks firmware-unsupported (`0xFF`) bytes returned by `21 08`.
  - **Live EEPROM Readout (`21 08` / `21 01`):** Works over both K-Line (`0x5A`) and CAN (`0x271`), highlighting decoded values with `● ON / ACTIVE` and `○ OFF` pills.
- **Immobilizer & Key Programming (`IMMO-01..207`):**
  - Read-only diagnostics (`21 A1` key count, `21 B0` transponder ID, `10 C0 -> 21 21` PIN read, `2F 01 06` antenna test).
  - 4-digit PIN operations (verify PIN, register key/remote, ECM-Immo pairing, ESL unlock, double-confirmed erase all keys) and UDS seed-key (`27 03 / 27 04`).

---

## Field-Tested & Hardware-Verified Matrix

| Module / Vehicle | Physical Layer | Protocol / Address | Validated Operations | Current Status |
| :--- | :--- | :--- | :--- | :--- |
| **Grand Vitara 1.9 DDiS — Engine ECM (`Bosch EDC16C39`)** | High-Speed CAN | `ISO 15765-4` (`0x7E0` / `0x7E8`) | Auto-detect (`21 80` → `33920-67J20`, HW `8200518648`, SW `00C1`), DTC read (`18 00 FF 00`) & clear (`14 FF 00` → `54`), **50/54** Base-93 live params, IMA read (`21 AD`), 28 Local IDs (`21 71..FE`), freeze-frame (`21 82`) | **READ / SCAN / DTC CLEAR VERIFIED** *(writes untested)* |
| **Grand Vitara 1.9 DDiS — BCM** | K-Line Pin 7 | `ISO 14230` (`0x5A`) | Part number (`36770-65J5*`), DTC read & clear (`54`), 37-byte `21 08` EEPROM read (11 features decoded) | **READ / SCAN / DTC CLEAR VERIFIED** *(writes untested)* |
| **Grand Vitara 1.9 DDiS — ABS/ESP** | K-Line Pin 7 | `ISO 14230` (`0x29`) | Part number (`56100-65J6*`), 34-byte live frame (`21 00`: SAS, lateral G, yaw, voltage), DTC read (`C1021`, `C1057`) & clear (`54`) | **READ / SCAN / DTC CLEAR VERIFIED** *(SAS calib untested)* |
| **Grand Vitara 1.9 DDiS — 4WD** | K-Line Pin 7 | `ISO 14230` (`0x21`) | Part number (`38885-65J0*`), DTC read & clear (`54`) | **READ / SCAN / DTC CLEAR VERIFIED** |
| **Grand Vitara 1.9 DDiS — SRS Airbag** | K-Line Pin 7 | `ISO 14230` (`0x59`) | Part number (`38910-65J3*`), DTC read (`B1013`) & clear (`54` → `0 DTC`) | **READ / SCAN / DTC CLEAR VERIFIED** |
| **Grand Vitara 1.9 DDiS — KLS/IMM** | K-Line Pin 7 & CAN | `ISO 14230` (`0x5D`) / CAN | Part number (`33970-67J0*`), DTC read (`B1705`) & clear (`54`), key count read (`21 A1`) | **READ / SCAN / DTC CLEAR VERIFIED** *(key coding untested)* |
| **Grand Vitara 1.9 DDiS — HVAC** | K-Line Pin 7 | `ISO 14230` (`0x99`) | Identity (`21 80`), DTC read (`B1521`) & clear | **READ / SCAN VERIFIED** |
| **2012 Grand Vitara 2.4L Petrol (`J24B`) — Scanmatik SM2** | High-Speed CAN | `ISO 15765-4` (`0x7E0`, `0x261`, `0x271`, `0x262`, `0x273`) | Community-confirmed communication with all 5 CAN ECUs + CAN BCM `21 08` payload capture (`0xFF` filtering added) | **CAN COMM & `21 08` READ CONFIRMED** *(Mode `01` & writes pending feedback)* |
| **Vehicle Architecture Safety Filter** | Frontend & C++ | Multi-Tab Guards | Blocks calibrations, coding, and EEPROM writes on unidentified `auto` / unknown profiles (standard `0x14`/`0x04` DTC clear allowed with auto-detection) | **ACTIVE SAFETY GUARD** |
| **Telemetry CSV Recorder** | Web Dashboard | Client-side Stream | Timestamped `.csv` export from Tab 2 | **VERIFIED** |

---

## Embedded Diagnostic Database Coverage

Counts below match the compiled `suzuki_*.generated.h` headers shipped in this repository:

| Database Asset | Source Header | Embedded Record Count | Notes |
| :--- | :--- | ---: | :--- |
| **Diagnostic Trouble Codes (DTC)** | `suzuki_dtc.generated.h` | **18,246** | Bilingual EN/TR fault definitions |
| **ECU Identification Rules** | `suzuki_identity.generated.h` | **4,053** | Used for 1-click auto-detection & variant matching |
| **Vehicle / Model Variants** | `suzuki_models.generated.h` | **1,633** | Model filtering & architecture attributes |
| **Live Telemetry Parameters** | `suzuki_live.generated.h` | **6,332** | Services `21` / `22` scaling definitions |
| **Computed Live Formulas** | `suzuki_computed.generated.h` | **71** | Derived multi-field diagnostic expressions |
| **Active / Actuator Tests** | `suzuki_active_tests.generated.h` | **631** | Searchable catalog & basic command candidates |
| **OEM Service Utilities** | `suzuki_utilities.generated.h` | **570** | Plus **27** quick calibration cards & **21** BCM features |

> [!NOTE]
> **Data Provenance & License Scope (`suzuki_*.generated.h`):** These generated lookup tables were originally derived from an SDT-II / NGDS2 diagnostic database export. **GNU GPL-3.0 applies strictly to the original source code** authored in this repository (`suzuki_diag_server.cpp`, `index.html`, helper headers, build scripts, and documentation). The author does not claim copyright over third-party OEM descriptions or catalog data, and GPL-3.0 does not grant a license over that third-party data. A future release plans to decouple these tables into an optional, user-supplied external catalog file.

---

## Hardware Requirements & Supported Interfaces

### SAE J2534-1 / J2534-2 PassThru (32-bit DLL)
Compatible with compliant adapters registered under Windows `Software\PassThruSupport.04.04`:
- **Drew Technologies:** MongoosePro JLR, MongoosePro Toyota, CarDAQ-Plus
- **Scanmatik:** SM2 / SM2 Pro (USB & Bluetooth)
- **Tactrix:** OpenPort 2.0
- **Allscanner:** VCX SE, VCX Nano
- **Chipsoft:** J2534 Pro / Lite
- **Generic:** Any 32-bit J2534-compatible PassThru interface

### PEAK-System PCAN-USB (Native 32-bit `PCANBasic.dll`)
- Built-in **500 kbps CAN** backend with software **ISO 15765-2 (ISO-TP)** single/multi-frame support.
- **Channel Selection:** **Ch1 (`0x51`)** and **Ch2 (`0x52`)** are always listed (supports dual-channel PCAN-USB Pro / Pro FD and hot-plugging), with **Ch3–Ch8** auto-detected when available.
- **Setup:** Install the 32-bit `PCANBasic.dll` into `C:\Windows\SysWOW64\` or place it next to `suzuki_diag_server.exe`.
- **Limitation:** CAN-only (no Pin 7 K-Line or KL30 battery voltage reading).

---

## Quick Start & Download

### 1. Pre-Compiled Standalone Release
- **Latest Release:** [Suzuki PassThru Pro v2.28.14 (Latest)](https://github.com/AyemKaan/suzuki-passthru-pro/releases/latest)
- **All Versions:** [GitHub Releases](https://github.com/AyemKaan/suzuki-passthru-pro/releases)

**Steps:**
1. Download `Suzuki_PassThru_Pro_v2.28.14.zip` and extract `suzuki_diag_server.exe` — you can place the single `.exe` anywhere (no other files are required).
2. Plug in your J2534 PassThru or PCAN-USB interface and connect it to the vehicle OBD-II port.
3. Turn **Ignition ON** (engine stopped for coding/calibrations; idling for live telemetry).
4. Double-click `suzuki_diag_server.exe` — the UI opens automatically at `http://127.0.0.1:8890` (pass `--no-browser` for headless mode).
5. Choose your interface from the dropdown and click **Connect**.

> [!NOTE]
> ### SmartScreen, SHA-256, Build Provenance & VirusTotal Verification
> Because this is an independent open-source (`GNU GPL-3.0`) Windows release pending **SignPath Foundation** EV code signing, Chrome may show *"Uncommon download"* or Windows SmartScreen may show *"Windows protected your PC"*. After verifying integrity below, click **More info → Run anyway** (never disable antivirus software).
> - **Verify SHA-256 checksum (PowerShell):**
>   ```powershell
>   Get-FileHash .\Suzuki_PassThru_Pro_v2.28.14.zip -Algorithm SHA256
>   Get-FileHash .\suzuki_diag_server.exe -Algorithm SHA256
>   ```
>   Compare against the checksums in the [latest release notes](https://github.com/AyemKaan/suzuki-passthru-pro/releases/latest) or `SHA256SUMS.txt`.
> - **Verify GitHub Build Provenance Attestation (upcoming CI releases):**
>   ```powershell
>   gh attestation verify .\Suzuki_PassThru_Pro_<tag>.zip --owner AyemKaan
>   ```
> - **Check on VirusTotal:** Search any release SHA-256 at `https://www.virustotal.com/gui/search/<SHA256>` (direct links are published in every release description).

### 2. Build from Source (Windows MSVC x86)
Requires Visual Studio 2022 Build Tools (or Desktop C++ workload) with the 32-bit `x86` toolset:

```cmd
build_diag.cmd
suzuki_diag_server.exe --check-identity
```

`build_diag.cmd` embeds `index.html`, `suzuki_diag_server.ico`, version resources (`suzuki_diag_server.rc`), and all generated headers into a single standalone 32-bit `/MD` `/O2` executable (`suzuki_diag_server.exe`). `--check-identity` runs offline regression tests (database lookups, BCM `21 08` decoding, PCAN `Ch1/Ch2/Ch8` virtual paths, and software ISO-TP round-trips) without opening hardware.

---

## License

Licensed under the **[GNU General Public License v3.0](LICENSE)** (`GPL-3.0`). Redistributions and derivative works must remain open source under the same license.

**Additional Attribution Term (GPL-3.0 Section 7(b)):** In accordance with Section 7(b) of the GNU GPL-3.0, all redistributions and modified versions must preserve the reasonable legal notices and author attributions (`Ayem Kaan Yildirim`, `https://kaanyildirim.com`, and `https://github.com/AyemKaan/suzuki-passthru-pro`) in source files and in the Appropriate Legal Notices displayed by the web UI and console output.

**Scope & Third-Party Catalog Data (`suzuki_*.generated.h`):** The GNU GPL-3.0 license applies strictly to original code, UI, scripts, and documentation authored in this repository (`suzuki_diag_server.cpp`, `index.html`, helper headers, build scripts, and docs). The generated lookup headers (`suzuki_*.generated.h`) were originally derived from an SDT-II / NGDS2 diagnostic database export. The author does not claim copyright over third-party OEM descriptions or catalog data, nor does GPL-3.0 grant rights over that data. In a future release, these third-party catalog tables are planned to be decoupled into an optional, user-supplied external file.

---

## Engineering & Lead Developer

Developed and engineered by **[Ayem Kaan Yildirim](https://kaanyildirim.com/)**  
*Automotive Systems & Energy Storage Engineer*  
- **Website & Portfolio:** [https://kaanyildirim.com/](https://kaanyildirim.com/)
- **Focus:** Embedded Automotive Diagnostics, CAN/K-Line Protocol Engineering, Battery Management Systems (BMS), and EV Energy Storage.

---

## Disclaimer
This project is an independent open-source diagnostic tool for standard SAE J2534 PassThru and PEAK PCAN-USB hardware. It is not affiliated with, sponsored by, or endorsed by Suzuki Motor Corporation. All trademarks belong to their respective owners. Provided strictly "AS IS" under GNU GPL-3.0.
