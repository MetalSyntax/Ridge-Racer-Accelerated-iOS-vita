# Ridge Racer Accelerated — Progreso del port (iOS → PS Vita)

## 2026-11-24 — Inicialización y runtime (todo offline; falta solo probar en consola)

### Hecho
- `psvita-toolkit init --ipa "IPA/RidgeRacer_1.5.1_ios_3.0.ipa" --name "Ridge Racer Accelerated" --titleid PSVRRA001 --slug ridgeracer --vita-ip 192.168.3.15` (commit del scaffold).
- Binario `Ridge`: universal armv6+armv7; staged slice **armv6** (ARM, PIC: only 8 absolute code literals) via `PORT_ARCH`; armv7 slice is Thumb-2, cryptid 0. MinimumOSVersion 3.0.
- Motor: Namco Networks in-house C++ (`Classes/*.cpp`: CarModel, BinPack, Blur, Camera...; full symbol table, 4014 symbols). ObjC: RidgeAppDelegate, EAGLView, SoundAUGraph, BgmPlayer, MoviePlayer/JMoviePlayer, GameCenterManager, StoreKitLib.
- Arranque: `MainWindow.nib` → delegate `RidgeAppDelegate`, `UIWindow` 320x480 + `EAGLView` (outlet `glView`), precompiled to `nib.txt`.
- Runtime iOS común sincronizado desde la maestra `Asphalt-Audi-RS3-iOS-vita` (`tools/sync_runtime.sh`); el boilerplate que copia el toolkit no se usa.
- `tools/ios_prep.py` → `rebase.bin` **3791** palabras, `binds.bin` **590** slots / 275 símbolos. Modo: clásico sin relocs (heurístico + estructural). Cobertura de `__text`: 93.4%; 1316 candidatos rechazados (`DUDA` en `report.txt`).
- Cobertura de imports: todos resuelven (implementación, clase vacía autogenerada, NSString sintetizada o stub `unimpl` que lo registra).
- Nuevo en la maestra para este juego: AUGraph + MultiChannelMixer (`coreaudio.c`), `AudioUnitSetParameter`, `AudioQueueEnqueueBufferWithParameters`, `bcopy`, constantes `_GK*`, `PORT_ARCH` (slice de binario universal) y conversión de `.caf` IMA4 con `pakt` vacío en `stage_data.sh`.
- Audio: SFX/voices: 139 `.caf` (IMA4, some with a 0-packet `pakt` chunk → `stage_data.sh` strips it) read with ExtAudioFile and mixed by the game through **AUGraph** (RemoteIO ← MultiChannelMixer, `-[SoundAUGraph configureAndInitializeAudioProcessingGraph]`); BGM `.caf` via `BgmPlayer` (AudioQueue/AudioFile). AUGraph + mixer added to the master `coreaudio.c` for this port.
- Video: `FIN01_2400sound48k.m4v` (ending movie) through MoviePlayer → `movie.c`.
- Controles: Touch (`-[EAGLView touchesBegan:...]`) + tilt steering (`UIAccelerometer`) → left stick (`PORT_ACCEL_FROM_STICK`); `controls.txt` to calibrate.
- Rotación del drawable: 1 (Info.plist has no orientation; game sets the status bar orientation at runtime — verify on console)
- Build OK: `psvita-toolkit build --preset debug` → `build/ridgeracer.vpk`.
- Datos: `tools/stage_data.sh` → `ux0_data/ridgeracer/`.

### Para probar en consola (Vita 192.168.3.15, VitaShell FTP 1337)
1. Instalar `build/ridgeracer.vpk`.
2. `python3 -I tools/deploy_data.py` (sube `ux0_data/ridgeracer/` → `ux0:data/ridgeracer/`).
3. Requisitos: `kubridge.skprx` en `ur0:tai/config.txt` y `libshacccg.suprx`.
4. Si se cierra o queda en negro: `python3 -I tools/deploy_data.py --logs` y leer `logs/ridgeracer_NNN.log` (+ `.psp2dmp`).
5. Rotación/filtro/pantalla: menú SELECT+START. Botones: `ux0:data/ridgeracer/controls.txt` por FTP.

### Riesgos conocidos
- AUGraph mixer does not resample: buses assumed at the output rate (44.1 kHz).
- Landscape orientation set at runtime: `PORT_ROTATION` may need changing.
- Tilt axis/sign for steering to verify.
