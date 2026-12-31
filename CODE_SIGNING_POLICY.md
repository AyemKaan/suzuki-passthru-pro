# Code Signing Policy — Suzuki PassThru Pro

Free code signing for this open-source project is provided by [SignPath.io](https://signpath.io), with certificates issued by the [SignPath Foundation](https://signpath.org).

## Scope

This policy covers official Windows binary releases built from the public repository [`AyemKaan/suzuki-passthru-pro`](https://github.com/AyemKaan/suzuki-passthru-pro) under the **GNU General Public License v3.0 (`GPL-3.0`)**:

- **Signed artifact:** `suzuki_diag_server.exe` (32-bit Windows x86 native executable, compiled with MSVC `/MD` Universal CRT)
- **Release package:** `Suzuki_PassThru_Pro_<tag>.zip` containing the signed `suzuki_diag_server.exe`, `README.md`, and `LICENSE`

## Team Roles

- **Committers, Reviewers, and Approvers:** [Ayem Kaan Yildirim (`@AyemKaan`)](https://github.com/AyemKaan) — sole maintainer and lead author.

## Build & Release Provenance

1. All signed binaries are built exclusively from publicly visible source code on **GitHub-hosted `windows-latest` runners** via [`.github/workflows/release-sign.yml`](.github/workflows/release-sign.yml).
2. Automated offline self-tests (`suzuki_diag_server.exe --check-identity`) must pass before an unsigned artifact is submitted for signing.
3. No local or third-party prebuilt binaries are submitted to SignPath.
4. Release signing requests are approved explicitly by the project maintainer on SignPath.io.

## Privacy Policy

This program runs exclusively on `127.0.0.1` (localhost) to communicate with locally attached SAE J2534 PassThru or PEAK PCAN-USB diagnostic hardware. It does **not** transmit telemetry, analytics, vehicle identifiers (`VIN`), or user data to any remote server.

## Verification

You can verify the digital signature of any released executable in PowerShell:

```powershell
Get-AuthenticodeSignature .\suzuki_diag_server.exe | Format-List Status, SignerCertificate
```
