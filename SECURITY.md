# Security Policy

## Supported Versions

| Version | Supported |
| :--- | :--- |
| `v2.28.x-beta` (Latest) | ✅ Yes |
| Older releases | ❌ No (please upgrade to the latest release) |

---

## Reporting a Vulnerability

If you discover a security vulnerability, unintended unsafe ECU command path, or local web-server issue in **Suzuki PassThru Pro**, please **do not** open a public issue with exploit details.

Instead, report it privately via:
- **GitHub Security Advisories:** [Report a vulnerability](https://github.com/AyemKaan/suzuki-passthru-pro/security/advisories/new)
- **Direct Contact:** [https://kaanyildirim.com/](https://kaanyildirim.com/)

Please include steps to reproduce, the release version, and any relevant log output (with personal data/VIN removed if desired).

---

## Vehicle Safety & Binary Integrity

- **Verify downloads:** Every official release on [GitHub Releases](https://github.com/AyemKaan/suzuki-passthru-pro/releases/latest) includes SHA-256 checksums for `suzuki_diag_server.exe` and the `.zip` package. You can also build from source with `build_diag.cmd` (`/MD` Universal CRT) or inspect the public GitHub Actions CI build.
- **Safety guards:** Calibration, BCM coding, and EEPROM write routines fail closed when the vehicle profile is `auto` / unidentified. Standard DTC clear (`0x14` / `0x04`) remains allowed after detection.
- **Power & ignition:** Keep **Ignition ON** (engine stopped) and ensure stable battery voltage (`>12.0 V`) before running any write, calibration, or immobilizer procedure.
- **Localhost binding:** The embedded HTTP dashboard binds only to `127.0.0.1:8890` by default.

---

*Copyright (C) 2026 Ayem Kaan Yildirim ([kaanyildirim.com](https://kaanyildirim.com/)) · GNU GPL-3.0 (Section 7(b) attribution applies).*
