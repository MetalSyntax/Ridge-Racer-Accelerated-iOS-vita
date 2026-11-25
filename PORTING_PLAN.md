# Ridge Racer Accelerated (iOS) → PS Vita

> Port plan (psvita-toolkit `init --ipa`, 2026-11-24). Source: iOS IPA, 32-bit Mach-O, loaded on the Vita by
> our own Mach-O loader + Objective-C runtime shared by the iOS ports (master copy in
> `Asphalt-Audi-RS3-iOS-vita/source`, synced with `tools/sync_runtime.sh`).
>
> **For AI agents:** source of truth for this port. Tick `[x]` for console items only with evidence
> (log line, dump, commit). Never record an engine fact without symbol/disassembly evidence. Keep in English.
> This is NOT an Android port: no `.so`, no JNI. One console bug per run, guided by `logs/ridgeracer_NNN.log`.
> Never Vita3K / hosttest: real console only.

## 0. Game

| | |
|---|---|
| IPA | `RidgeRacer_1.5.1_ios_3.0.ipa` (v1.5.1, MinimumOSVersion 3.0) |
| Executable | `Ridge` — universal armv6+armv7; staged slice **armv6** (ARM, PIC: only 8 absolute code literals) via `PORT_ARCH`; armv7 slice is Thumb-2, FairPlay cryptid 0 |
| TITLEID / slug | `PSVRRA001` / `ridgeracer` |
| Engine | Namco Networks in-house C++ (`Classes/*.cpp`: CarModel, BinPack, Blur, Camera...; full symbol table, 4014 symbols). ObjC: RidgeAppDelegate, EAGLView, SoundAUGraph, BgmPlayer, MoviePlayer/JMoviePlayer, GameCenterManager, StoreKitLib. |
| Boot path | `MainWindow.nib` → delegate `RidgeAppDelegate`, `UIWindow` 320x480 + `EAGLView` (outlet `glView`), precompiled to `nib.txt`. |
| Audio | SFX/voices: 139 `.caf` (IMA4, some with a 0-packet `pakt` chunk → `stage_data.sh` strips it) read with ExtAudioFile and mixed by the game through **AUGraph** (RemoteIO ← MultiChannelMixer, `-[SoundAUGraph configureAndInitializeAudioProcessingGraph]`); BGM `.caf` via `BgmPlayer` (AudioQueue/AudioFile). AUGraph + mixer added to the master `coreaudio.c` for this port. |
| Video | `FIN01_2400sound48k.m4v` (ending movie) through MoviePlayer → `movie.c`. |
| Controls | Touch (`-[EAGLView touchesBegan:...]`) + tilt steering (`UIAccelerometer`) → left stick (`PORT_ACCEL_FROM_STICK`); `controls.txt` to calibrate. |
| Drawable rotation | 1 (Info.plist has no orientation; game sets the status bar orientation at runtime — verify on console) |

## 1. Architecture

Same runtime as the other iOS ports (see `Asphalt-Audi-RS3-iOS-vita/PORTING_PLAN.md` §1): `tools/ios_prep.py`
(Mach-O analysis → `rebase.bin` + `binds.bin`), `source/macho.c` (maps segments at `vmaddr + 0x98000000`),
`asm.S` (`call_guest*`, `objc_msgSend*`), `objc.c`, `foundation.c`, `uikit.c`, `gles.c` (GLES1/2 → vitaGL),
`openal.c`, `audio.c` (AudioFile/AudioQueue over `.ogg`), `coreaudio.c` (RemoteIO + AUGraph mixer),
`ios5.c`, `darwin.c`, `movie.c`, `options.c` (SELECT+START menu). Per-game files: `source/port_config.h`, `source/patch.c`.

## 2. Phases

### Phase 1: Repo, tools, inventory — DONE (2026-11-24)
- [x] `psvita-toolkit init --ipa` (scaffold commit), `.gitignore` anti-DMCA (+ `/decompiled/`, `binds.bin`).
- [x] Executable decrypted (cryptid 0); arch and engine identified (section 0).
- [x] `decompiled/macho/` dumps (frameworks, ObjC classes, symbols, imports).
- [x] `tools/ios_prep.py`: `rebase.bin` 3791 words, `binds.bin` 590 slots / 275 symbols (clásico sin relocs (heurístico + estructural)). `__text` coverage 93.4%, 8 code literals, 0 jump-table words, 1316 rejected candidates (`DUDA` in `report.txt`).
- [x] Import coverage: every import resolves to an implementation, an auto-generated empty class, a synthesized NSString constant, or a logged `unimpl` stub.

### Phase 2: Loader + runtime + build — DONE (2026-11-24, offline)
- [x] Runtime synced from the master; `psvita-toolkit build --preset debug` → `build/ridgeracer.vpk`.
- [x] `tools/stage_data.sh` → `ux0_data/ridgeracer/` (bundle, tables, nib, controls, music `.ogg`).
- [x] `tools/deploy_data.py` (FTP, IP 192.168.3.15) ready.

### Phase 3: First console boot (GATE: log reaches the delegate) — CONSOLE
- [ ] Install VPK + `python3 -I tools/deploy_data.py`; run; pull logs with `--logs`.
- [ ] Log shows `Mach-O: imagen ...`, `rebase`, `binds`, `objc: N clases del juego`, `inicializadores`.
- [ ] `main() del juego` → `UIApplicationMain(...)` → delegate → `applicationDidFinishLaunching: volvió`.
- [ ] Crash before that → PC − 0x98000000 in `otool -tV`; data address < 0x02000000 = **missed rebase** (section 3).

### Phase 4: Graphics (GATE: first frame) — CONSOLE
- [ ] `renderbufferStorage:fromDrawable:` and periodic `vivo: N frames` in the log.
- [ ] Orientation correct (SELECT+START menu → rotation; then hard-code `PORT_ROTATION`).
- [ ] Textures (PVRTC / PNG-CgBI) and geometry correct.

### Phase 5: Input — CONSOLE
- [ ] Touch reaches `touchesBegan/Moved/Ended`; `controls.txt` calibrated; accelerometer axis/sign if used.

### Phase 6: Audio / video — CONSOLE
- [ ] SFX and music audible and looping; intro videos skipped or played without hanging.

### Phase 7: Saves, language, stability — CONSOLE
- [ ] Saves in `ux0:data/ridgeracer/Documents` survive restarts; Vita language picked; 30-min session without crash.

### Phase 8: Release
- [ ] LiveArea assets, README (psvita-readme skill), release VPK.

## 3. Crash triage (iOS specifics)

1. `python3 -I tools/deploy_data.py --logs` → newest `logs/ridgeracer_NNN.log` (+ `.psp2dmp`).
2. PC ≥ 0x98000000 → game code at PC − 0x98000000 (`otool -tV ux0_data/ridgeracer/game_app/Ridge`).
3. Data abort at an address < 0x02000000 → pointer **not** rebased: find it in `ux0_data/ridgeracer/report.txt` (`DUDA`), fix the rule in `tools/ios_prep.py` (master first), re-run `tools/stage_data.sh`, redeploy `rebase.bin`.
4. Garbage ≈ 0x98xxxxxx where a number was expected → false-positive rebase.
5. `objc: -[X sel] sin implementar` / `unimpl: _foo` → implement in the master runtime and `tools/sync_runtime.sh`.

## 4. Known risks
- AUGraph mixer does not resample: buses assumed at the output rate (44.1 kHz).
- Landscape orientation set at runtime: `PORT_ROTATION` may need changing.
- Tilt axis/sign for steering to verify.
