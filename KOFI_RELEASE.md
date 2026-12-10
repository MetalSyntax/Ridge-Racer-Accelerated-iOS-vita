# Ridge Racer Accelerated · PS Vita Port (Ko-Fi Early Access)

Native port of **Ridge Racer Accelerated** (Namco Networks, iOS v1.5.1) for PlayStation Vita and PlayStation TV, powered by a custom 32-bit ARM Mach-O loader and **vitaGL**.

> **Disclaimer:** Game files are **never** distributed. You must provide your own legally obtained, decrypted iOS IPA (`cryptid 0`).

---

## 📦 Package Contents

- `ridgeracer.vpk` — PS Vita application package (`PSVRRA001`, clean LiveArea without `pic0.png`)
- `tools/stage_data.sh` — Data staging script (prepares `game_app`, `rebase.bin`, `binds.bin`, `nib.txt`, and converts music to `.ogg`)
- `tools/ios_prep.py`, `tools/nib_prep.py` — Mach-O & NIB preparation tools
- `tools/controls.example.txt` — Default button-to-touch mapping template
- `tools/deploy_data.py` — Incremental FTP uploader for `ux0:data/ridgeracer/`
- `KOFI_RELEASE.md` — This guide

---

## 📋 Prerequisites

- PS Vita / PS TV with **HENkaku / Enso**
- **`kubridge.skprx`** enabled under `*KERNEL` in `ur0:tai/config.txt`
- **`libshacccg.suprx`** in `ur0:data/` (extractable via ShaRKBR33D)
- A decrypted copy of **Ridge Racer Accelerated v1.5.1** for iOS (`*.ipa`, `cryptid == 0`)
- **`ffmpeg`** installed on your PC/Mac (optional, needed by `stage_data.sh` to convert `.m4a`/`.caf` background music to `.ogg`)

---

## 🛠️ Installation & Data Setup

1. **Install the VPK:** Copy `ridgeracer.vpk` to your PS Vita and install it via **VitaShell**.
2. **Extract your IPA:** Unzip your decrypted `.ipa` and locate `Payload/Ridge.app`.
3. **Stage the data** (on macOS/Linux):
   ```bash
   chmod +x tools/stage_data.sh
   ./tools/stage_data.sh /path/to/Payload/Ridge.app
   ```
   This generates `ux0_data/ridgeracer/` containing `game_app/`, `rebase.bin`, `binds.bin`, `nib.txt`, `nibs/`, `controls.txt`, `Documents/`, and `logs/`.
4. **Copy data to the PS Vita:**
   Transfer `ux0_data/ridgeracer/` to `ux0:data/ridgeracer/` via VitaShell USB/FTP (or `python3 -I tools/deploy_data.py`).
5. **Launch** **Ridge Racer Accelerated** from the LiveArea!

### Expected `ux0:data/ridgeracer/` layout

```text
ux0:data/ridgeracer/
├── game_app/            <- Extracted iOS bundle + converted .ogg music
├── rebase.bin           <- Generated rebase table
├── binds.bin            <- Generated import bind table
├── nib.txt / nibs/      <- Precompiled interface layouts
├── controls.txt         <- Physical button mapping (editable via FTP)
├── Documents/           <- Save data
└── logs/                <- Runtime logs (ridgeracer_NNN.log)
```

---

## 🎮 Controls

| Vita Input | Action |
| :--- | :--- |
| **Right Trigger (R)** | Accelerate (Gas) |
| **Left Trigger (L)** | Brake |
| **Cross (✕)** | Nitro |
| **Square (□)** | Brake (alternative) |
| **Circle (○)** | Accelerate (alternative) |
| **Left Analog Stick / D-Pad (◄ ►)** | Tilt steering (accelerometer emulation) |
| **Start** | Pause |
| **SELECT + START** | Open Port Extras Menu (rotation, filter, screen options) |
| **Front Touchscreen** | Menus & on-screen controls |

---

## 🐛 Reporting Issues

If you encounter a crash or graphical/audio issue, please share:
- The latest log from `ux0:data/ridgeracer/logs/ridgeracer_NNN.log`
- Any `.psp2dmp` crash dump generated in `ux0:data/`

---

## ☕ Support

Thank you for supporting on **Ko-fi** ([ko-fi.com/metalsyntax](https://ko-fi.com/metalsyntax))! Your support directly funds ongoing PS Vita ports and optimizations.
