# Contributing to Suzuki PassThru Pro

Thank you for helping improve **Suzuki PassThru Pro**! Contributions — bug fixes, model logs, documentation, and translations — are always welcome.

---

## 1. Reporting Bugs & Sharing Vehicle Logs

- Before opening an issue, check the [Wiki](https://github.com/AyemKaan/suzuki-passthru-pro/wiki) and existing [Issues](https://github.com/AyemKaan/suzuki-passthru-pro/issues).
- Use **`Download Log (.txt)`** (`v2.28.08-beta+`) in Tab 3, Tab 4, or Tab 5 to export your full timestamped session log (includes Tab 1 scan summary).
- Choose either the **Bug Report** or **Vehicle / ECU Support Request** template when opening an issue.

---

## 2. Building & Testing Locally (Windows MSVC x86)

Requires Visual Studio 2022 Build Tools (or Community/Pro/Enterprise) with the 32-bit `x86` C++ toolset:

```cmd
build_diag.cmd
suzuki_diag_server.exe --check-identity
```

- Keep `build_diag.cmd` compiling with **`/MD`** (dynamic Universal CRT) and `/MACHINE:X86`.
- Add regression tests to `--check-identity` in `suzuki_diag_server.cpp` whenever fixing a BCM `21 08` decoder, scaling formula, or protocol parser.
- Do not break `index.html` line 1 (`<!doctype html>`).

---

## 3. Contributing UI Translations

All dashboard strings live in the unified `dictionary` object inside `index.html` (463 keys per language across `en`, `es`, and `tr`):

1. Add a new language entry (e.g. `de`, `fr`, `it`, `pl`) to `dictionary`.
2. Add a matching `<option value="xx">Language (XX)</option>` inside `#language`.
3. Keep all API routes, DOM IDs, and license/attribution notices intact.
4. Test language switching locally (`suzuki_diag_server.exe --external-html`).

---

## 4. Pull Request & Licensing Rules

- Keep PRs focused and describe what was tested (offline `--check-identity` and/or real vehicle + adapter).
- All contributions are licensed under the **[GNU General Public License v3.0](LICENSE)** (`GPL-3.0`).
- **Mandatory Attribution (GPL-3.0 Section 7(b)):** Preserve existing copyright headers, author attributions (`Ayem Kaan Yildirim`, `https://kaanyildirim.com/`, `https://github.com/AyemKaan/suzuki-passthru-pro`), and Appropriate Legal Notices in source files, console output, and the web UI.
