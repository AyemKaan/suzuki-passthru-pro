# Code Signing Policy — Suzuki PassThru Pro

Free code signing for this open-source project is provided by [SignPath.io](https://signpath.io), with certificates issued by the [SignPath Foundation](https://signpath.org).

## Scope

This policy covers official Windows binary releases built from the public repository [`AyemKaan/suzuki-passthru-pro`](https://github.com/AyemKaan/suzuki-passthru-pro) under the **GNU General Public License v3.0 (`GPL-3.0`)**:

- **Signed artifact:** `suzuki_diag_server.exe` (32-bit Windows x86 native executable, compiled with MSVC `/MD` Universal CRT)
- **Release package:** `Suzuki_PassThru_Pro_<tag>.zip` containing `suzuki_diag_server.exe`, `index.html`, `README.md`, `LICENSE`, and `NOTICE`

## Team Roles

- **Committers, Reviewers, and Approvers:** [Ayem Kaan Yildirim (`@AyemKaan`)](https://github.com/AyemKaan) — sole maintainer and lead author.

## Build & Release Provenance

1. All signed binaries are built exclusively from publicly visible source code on **GitHub-hosted `windows-latest` runners** via [`.github/workflows/release-sign.yml`](.github/workflows/release-sign.yml).
2. Automated offline self-tests (`suzuki_diag_server.exe --check-identity`) must pass before an unsigned artifact is submitted for signing.
3. GitHub Actions attaches cryptographically verifiable **GitHub Build Provenance Attestations** (`actions/attest-build-provenance@v2`) and `SHA256SUMS.txt` to CI release artifacts (`suzuki_diag_server.exe` and `Suzuki_PassThru_Pro_<tag>.zip`).
4. No local or third-party prebuilt binaries are submitted to SignPath.
5. Release signing requests are approved explicitly by the project maintainer on SignPath.io.

## Privacy Policy

This program runs exclusively on `127.0.0.1` (localhost) to communicate with locally attached SAE J2534 PassThru or PEAK PCAN-USB diagnostic hardware. It does **not** transmit telemetry, analytics, vehicle identifiers (`VIN`), or user data to any remote server.

## Verification

You can verify the digital signature, SHA-256 hash, and GitHub CI build provenance of any released artifact:

```powershell
# SHA-256 integrity
Get-FileHash .\Suzuki_PassThru_Pro_<tag>.zip -Algorithm SHA256
Get-FileHash .\suzuki_diag_server.exe -Algorithm SHA256

# GitHub Build Provenance Attestation (CI releases)
gh attestation verify .\Suzuki_PassThru_Pro_<tag>.zip --owner AyemKaan

# Authenticode digital signature (once SignPath Foundation signing is active)
Get-AuthenticodeSignature .\suzuki_diag_server.exe | Format-List Status, SignerCertificate
```
