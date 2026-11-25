<h1 align="center">
  <img src="extras/livearea/pic0.png" alt="Ridge Racer Accelerated PS Vita Banner" width="700"><br>
  Ridge Racer Accelerated · PS Vita Port
</h1>

<p align="center">
  <b>Native port of Ridge Racer Accelerated (Namco Networks, iOS) for PlayStation Vita and PlayStation TV.</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-PS%20Vita%20%7C%20PS%20TV-003791.svg?style=flat-square&logo=playstation" alt="Platform" />
  <img src="https://img.shields.io/badge/Origin-iOS-000000.svg?style=flat-square&logo=apple" alt="Origin" />
  <img src="https://img.shields.io/badge/Title%20ID-PSVRRA001-ff69b4.svg?style=flat-square" alt="Title ID" />
  <img src="https://img.shields.io/badge/Engine-Namco%20Networks%20in--house-brightgreen.svg?style=flat-square" alt="Engine" />
  <img src="https://img.shields.io/badge/Renderer-vitaGL%20%28GLES%201.1%20%2F%202.0%29-orange.svg?style=flat-square" alt="Renderer" />
  <img src="https://img.shields.io/badge/Status-Untested%20on%20console-lightgrey.svg?style=flat-square" alt="Status" />
</p>

<p align="center">
  <a href="#-description">Description</a> •
  <a href="#-features">Features</a> •
  <a href="#-controls">Controls</a> •
  <a href="#-installation">Installation</a> •
  <a href="#-known-issues">Known Issues</a> •
  <a href="#-building-from-source">Build</a> •
  <a href="#-credits">Credits</a>
</p>

---

## 📖 Description

**Ridge Racer Accelerated** is the iOS version of the Ridge Racer arcade racer (IPA `RidgeRacer_1.5.1_ios_3.0.ipa`,
version 1.5.1, minimum iOS 3.0). The game is written in C++ on an in-house Namco Networks engine (`CarModel`, `BinPack`,
`Blur`, `Camera` and others), with Objective-C for the app shell, OpenAL / AudioUnit audio, and StoreKit and GameCenter classes.

This port runs the game's own Mach-O binary on the PS Vita through a custom **iOS Mach-O loader**. The loader maps the
32-bit ARM executable at a fixed base address (`MACHO_SLIDE = 0x98000000`), applies the rebase table, and binds the imports
to native shims: Darwin libc and pthreads, an Objective-C / UIKit mini-runtime, OpenGL ES on [vitaGL](https://github.com/Rinnegatamante/vitaGL)
(`SOFTFP_ABI=1`), AudioUnit / AudioQueue on `sceAudioOut`, and touch and accelerometer input. The universal binary is staged
with its **armv6** slice (`PORT_ARCH`); the armv7 (Thumb-2) slice is present in the IPA.

---

## 🎮 Status & Playability

**Status: Untested on console.** The initialisation, the runtime and the build are done offline. The first console run is pending.

- [ ] **Loader and runtime**: the Mach-O is parsed, rebased and bound (`rebase.bin` 3791 words, `binds.bin` 590 slots / 275 symbols,
  about 93.4 % of `__text` covered). Every import resolves to an implementation, an empty generated class, a synthesised
  `NSString`, or an `unimpl` stub that logs its call. *Not verified on console.*
- [ ] **Build**: `psvita-toolkit build --preset debug` produces `build/ridgeracer.vpk`. *Compiles; not run on hardware.*
- [ ] **Graphics**: the `EAGLView` drawable is mapped to vitaGL. Landscape rotation is set at runtime; verify on console.
- [ ] **Audio**: sound effects and voices (139 IMA4 `.caf` files) mix through an AUGraph (RemoteIO ← MultiChannelMixer); background
  music plays through `BgmPlayer` (AudioQueue / AudioFile). *Not verified on console.*
- [ ] **Video**: the ending movie (`FIN01_2400sound48k.m4v`) plays through `MoviePlayer` → `movie.c`. *Not verified on console.*
- [ ] **Controls**: touch input and tilt steering are mapped; calibrate with `controls.txt`. *Not verified on console.*

### Known risks noted during development

- The AUGraph mixer does not resample: the buses are assumed to run at the output rate (44.1 kHz).
- Landscape orientation is set by the game at runtime; `PORT_ROTATION` may need changing once tested. The drawable rotation is set to `1`,
  because `Info.plist` has no orientation.
- The tilt axis and sign for steering still need checking on the console.

---

## ✨ Features

| Feature | Status | Notes |
| :--- | :---: | :--- |
| Boots to gameplay | 🧪 | Startup chain (`MainWindow.nib` → `RidgeAppDelegate` → `EAGLView`) is implemented; not run on the console |
| Graphics / renderer | 🧪 | GLES on vitaGL (softfp). The runtime defaults to GLES 1.1 and uses GLES 2 when the game asks for it. 320x480 `UIWindow` with `EAGLView` mapped to the Vita screen. Rotation to verify |
| Audio & music | 🧪 | AUGraph mixer for SFX / voices, `BgmPlayer` for music, output at 44.1 kHz; no resampling |
| Video / cutscenes | 🧪 | Ending movie through `MoviePlayer` → `movie.c`; not tested |
| Physical buttons | 🧪 | Buttons are remapped through `ux0:data/ridgeracer/controls.txt` (button names: CROSS, CIRCLE, SQUARE, TRIANGLE, LTRIGGER, RTRIGGER, START, SELECT, UP, DOWN, LEFT, RIGHT) |
| Analog sticks / camera | 🧪 | The left stick and D-Pad left/right emulate the accelerometer (tilt steering) through `PORT_ACCEL_FROM_STICK` |
| Touch screen | 🧪 | `touchesBegan` / `Moved` / `Ended` in `EAGLView` mapped to the Vita front touch |
| Button remapping / port menu | 🧪 | SELECT + START opens the port menu (rotation, filter, screen). Buttons are set in `controls.txt` |
| Save data | 🧪 | Not documented in the port notes <!-- TODO: confirm save path and behaviour --> |
| Native trophies | ➖ | Not started |
| Languages | 🧪 | Not documented <!-- TODO: confirm --> |
| Performance | 🧪 | No FPS measured yet |
| Online / IAP / ads | 🧪 | GameCenter and StoreKit classes exist in the binary; stub behaviour not documented <!-- TODO: confirm --> |
| PS TV | 🧪 | Not tested |

Legend: `✅ Working (verified on console) · 🧪 Implemented, not yet verified on console · 🟡 Partial · ❌ Not working · ➖ Not applicable · ❔ Not documented yet`

---

## 🎯 Controls

Default layout is set in `ux0:data/ridgeracer/controls.txt`, which you edit over FTP. An example file is in
[`tools/controls.example.txt`](tools/controls.example.txt). The coordinates are for the on-screen layout (480x320, landscape).

| Vita input | Action |
| :--- | :--- |
| **Right trigger (R)** | Gas (right pedal) |
| **Left trigger (L)** | Brake (left pedal) |
| **Cross (✕)** | Nitro |
| **Square (■)** | Brake (alternative) |
| **Circle (●)** | Gas (alternative) |
| **Start** | Pause |
| **Left stick / D-Pad left-right** | Tilt steering (accelerometer emulation) |
| **Front touchscreen** | On-screen buttons and menus |
| **SELECT + START** | Port menu (rotation, filter, screen) |

---

## 📋 Prerequisites

- A PS Vita or PS TV with Custom Firmware (HENkaku / Enso).
- `kubridge.skprx` loaded under `*KERNEL` in `ur0:tai/config.txt`.
- `libshacccg.suprx` in `ur0:data/`.
- Your own legal copy of **Ridge Racer Accelerated** for iOS (IPA, version 1.5.1). The IPA is not part of this repository.
  The port uses the Mach-O with `cryptid 0` (decrypted).

---

## 📦 Installation

> The IPA and the extracted game data are not distributed. Stage them from your own copy on your computer.

1. Install `ridgeracer.vpk` on the Vita with VitaShell (from `build/`, see below).
2. On your computer, stage the game data from your IPA with `tools/stage_data.sh`, which writes `ux0_data/ridgeracer/`.
3. Copy the staged data to the console with `python3 -I tools/deploy_data.py` (it uploads `ux0_data/ridgeracer/` to `ux0:data/ridgeracer/`).
4. Launch **Ridge Racer Accelerated** from the LiveArea. Read the newest log if it closes or stays black (see Known Issues).

### Final file layout in `ux0:data/ridgeracer/`

```text
ux0:data/ridgeracer/
├── rebase.bin        <- rebase table generated by tools/ios_prep.py
├── binds.bin         <- import bind table generated by tools/ios_prep.py
├── controls.txt      <- button bindings (edit over FTP; see Controls)
└── logs/             <- runtime logs (ridgeracer_NNN.log)
    <!-- TODO: confirm the full layout produced by stage_data.sh, including the game bundle folder -->
```

---

## 🐛 Known Issues

- **Not run on a real console yet.** The first run is pending: install the VPK, deploy the data, then run the game.
- **If it closes or stays on a black screen**: fetch the logs with `python3 -I tools/deploy_data.py --logs` and read
  `logs/ridgeracer_NNN.log`. Attach the matching `.psp2dmp` crash dump from `ux0:data/` when you report a crash.
- **Audio resampling**: the AUGraph mixer does not resample (see Status).
- **Orientation**: the landscape setting may need `PORT_ROTATION` adjusted after the first run.
- **Tilt steering**: the axis and sign still need calibration (`controls.txt`).

---

## 🔨 Building from Source

### Prerequisites

- [VitaSDK](https://vitasdk.org/) with `kubridge`, `pthread` and the other libraries listed by the toolkit.
- [psvita-port-toolkit](https://github.com/MetalSyntax/psvita-port-toolkit), which initialises ports, builds the VPK and deploys the data.
- A decrypted IPA, kept outside the repository (`*.ipa` is git-ignored).

### Commands

```bash
# Initialise from an IPA (already done for this repository; shown for reference)
psvita-toolkit init --ipa "IPA/RidgeRacer_1.5.1_ios_3.0.ipa" --name "Ridge Racer Accelerated" --titleid PSVRRA001 --slug ridgeracer

# Build the VPK (output: build/ridgeracer.vpk)
psvita-toolkit build --preset debug

# Stage the game data from the IPA (output: ux0_data/ridgeracer/)
bash tools/stage_data.sh

# Deploy the data to the console and fetch the logs
python3 -I tools/deploy_data.py
python3 -I tools/deploy_data.py --logs
```

The runtime shared with the other iOS ports is synced from the master iOS runtime with `tools/sync_runtime.sh`. The generic
boilerplate that the toolkit copies is not used by this port.

---

## 📁 Project Structure

- `source/`: the Mach-O loader and runtime. `macho.c` (loader), `asm.S` (guest-call trampolines), `darwin.c` / `darwin_printf.c`
  (libc, pthreads, printf), `objc.c`, `foundation.c`, `uikit.c` (mini-runtime), `gles.c` and `vitagl_no_splash.c` (GLES on vitaGL),
  `coreaudio.c`, `audio.c`, `openal.c` (audio), `movie.c` / `movie.h` (video), `input.c` (touch, buttons, tilt), `options.c` (port menu),
  `patch.c` (game-specific hooks), `cgbi.c` (CgBI PNG), `coretext.c` / `font8x8.c` (text), `cxx_imports.c` (C++ bindings), `ios5.c`, `log.c`.
- `tools/`: `ios_prep.py` (rebase and bind tables), `macho_prep.py`, `annotate.py`, `nib_prep.py` (nib to `nib.txt`), `stage_data.sh`,
  `deploy_data.py`, `sync_runtime.sh`, `gen_cxx.py`, `printf_check.py`, `cgbi_check.py`, `controls.example.txt`.
- `vendor/vitaGL/`: vitaGL built with the softfp ABI (`./build_vitagl.sh`).
- `extras/livearea/`: LiveArea assets (`icon0.png`, `pic0.png`, `bg0.png`, `startup.png`, `template.xml`).
- `docs/macho_report.txt`: Mach-O analysis report.
- `game_app`: symlink to the extracted game bundle (local only, git-ignored).
- `PORTING_PLAN.md`: porting plan. `port_progress.md`: progress log.

### Runtime notes

1. **`r9` as a scratch register**: Darwin's ARMv6/v7 ABI treats `r9` as scratch; AAPCS does not. The loader is compiled with `-ffixed-r9`,
   and every transfer into the game binary goes through `call_guest` / `call_guest6` in `source/asm.S`.
2. **SoftFP calling convention**: iOS passes floats in integer registers, so vitaGL is built with `SOFTFP_ABI=1`.
3. **4-byte stack alignment**: iOS code aligns the stack to 4 bytes, newlib expects 8; C callbacks enter through `ml_align_call`.
4. **FairPlay DRM**: the Mach-O must be fully decrypted (`cryptid = 0`), or it crashes with a Data Abort on load.

---

## 📜 Disclaimer

**Ridge Racer** is a trademark of its owners (Namco / Bandai Namco). This project is unofficial and is not produced, endorsed or
sanctioned by them.

This repository does not contain the game's IPA, decrypted binaries, assets or other proprietary files. To run the port, you must
provide your own legally obtained copy of the game.

---

## ☕ Support My Work

This project is **free** and will stay free. If you enjoy it, a tip from **$1** helps me keep porting games to the PS Vita:

<p align="center">
  <a href="https://ko-fi.com/metalsyntax"><img src="https://ko-fi.com/img/githubbutton_sm.svg" alt="Support me on Ko-fi"></a>
</p>

- **Ko-fi:** [ko-fi.com/metalsyntax](https://ko-fi.com/metalsyntax)
- **PayPal:** [paypal.me/MetalSyntax](https://paypal.me/MetalSyntax)
- **Bitcoin (BTC):** `133HdCsaWxdjTfmwpgGVykByhNBV338uRc`

**Ko-fi supporters get:**
- **Early access** to new ports before their public release (test builds of upcoming projects).
- **Data preparation scripts and step-by-step guides** to set up your own game files for each new port.
- A say in which games I port next.

> Game files are never distributed. You always need your own legally obtained copy of the game.

---

## 👥 Credits

- **Namco Networks**: original developer of *Ridge Racer Accelerated*.
- **MetalSyntax**: this port and the iOS Mach-O loader.
- **Rinnegatamante**: [vitaGL](https://github.com/Rinnegatamante/vitaGL) and the [`soloader-boilerplate`](https://github.com/Rinnegatamante/soloader-boilerplate) the loader series is based on.
- **TheFloW**: `kubridge` and the foundational Vita loading techniques.
- **Vita community**: to all developers and enthusiasts in the PS Vita homebrew community.

---

## 📄 License

No `LICENSE` file is included in this repository. <!-- TODO: choose and add a license, with the copyright holder and year. -->
