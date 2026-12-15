# PS4-Patches-Games

GoldHEN (`mask`-based, version-agnostic) XML patches for PS4 games, developed and tested on PS4 Pro (FW 9.00).

## Index / Índice
- [Requirements & Installation / Requisitos e Instalación](#requirements--installation--requisitos-e-instalación)
- [Marvel's Spider-Man: Miles Morales (01.14)](#marvels-spider-man-miles-morales-0114)
- [Jump Force (03.03)](#jump-force-0303)
- [Credits / Créditos](#credits--créditos)

---

## Requirements & Installation / Requisitos e Instalación

**Requirements / Requisitos:**
- Jailbroken PS4 with **GoldHEN**
- **PS4 Cheats Manager >= 1.0.3** (XML patch support)
- **Plugins / Patch Engine enabled** in GoldHEN settings (*GoldHEN → Plugin Settings / Enable Plugins*)

**Method A — FTP (Single XML / XML suelto):**
1. Download `CUSAXXXXX.xml` from the game's Release.
2. Upload it via FTP to `/user/data/GoldHEN/patches/xml/CUSAXXXXX.xml` (filename must match the exact TitleID).

**Method B — USB (`patch1.zip`):**
1. Download `patch1.zip` from the game's Release and copy it to the root of a USB drive.
2. Open **PS4 Cheats Manager → Update → Update Cheats, Patches, Plugins (USB)** and select `patch1.zip`.

**Method C — HDD (`patch1.zip`):**
1. Copy `patch1.zip` via FTP to `/user/data/CheatsManager/backup/patches/patch1.zip`.
2. Open **PS4 Cheats Manager → Update → Update Cheats, Patches, Plugins (HDD)**.

**Activation / Activación:**
1. Open **PS4 Cheats Manager → Patches → [Game]**.
2. Enable the desired toggles.
3. **Close the game completely** and relaunch it (GoldHEN patches apply at cold boot).

> **Disclaimer / Aviso:** Offline, single-player use on your own copy. Provided as-is under the [MIT License](LICENSE), without warranty. / Uso offline, single-player sobre tu propia copia. Sin garantía.

---

## Marvel's Spider-Man: Miles Morales (01.14)

- **Release:** [`mm-01.14-v1.0`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/mm-01.14-v1.0) (`CUSA17722.xml`, `patch1.zip`)
- **TitleIDs:** `CUSA17722` (tested), `CUSA17776`, `CUSA20177`, `CUSA17839`, `CUSA18748`
- **Tested Version:** `01.14` (`mask`-based, version-agnostic)

### Technical Summary / Resumen Técnico
- **60 FPS Unlock** (`Author="AJ, illusion"`): Port of `illusion`'s `01.09` patch to `01.14` using a unique `mask` on `RenderPipeline::WaitFor` + float table (`Offset +36` → `0x039b6804`, `30.0f` → `60.0f`).
- **Performance Toggles** (`Author="AJ"`): 5 independent `mask` patches targeting Insomniac's runtime settings/initializers in `.rodata`/`.text` so they persist across scene loads.

### Toggles
1. **60 FPS Unlock**: Unlocks framerate to 60 FPS.
2. **Disable Motion Blur**: Disables motion blur (`MotionBlurEnable = 0`) for a cleaner image during camera movement.
3. **Reduce Draw Distance (640m)**: Lowers `HibernateInstDrawDistance` and `60Hz` variant (`1280m` → `640m`) to reduce CPU & streaming load.
4. **Reduce Off-Screen Draw Distance (150m)**: Lowers `HibernateInstOffScrDrawDistance` and `60Hz` variant (`300m` → `150m`) to free CPU/IO without affecting on-screen density.
5. **Reduce GPU Particles**: Caps `MaxVFXGPUParticles` (`32768` → `16384`) for better headroom in combat.
6. **Reduce Ambient Animation Distance (64m)**: Lowers `AmbientAnimationFadeDistance` (`128m` → `64m`) to ease CPU load from distant NPCs.

### Measured Results & Limitations / Resultados y Limitaciones
- **PS4 Pro (1080p, 60 FPS + all toggles):**
  - Open city (baseline 60 FPS only): `35–40 FPS` → with toggles: **`40–50 FPS`**
  - Standing in traffic: **`45–60 FPS`**
  - Combat / action: **`35–50 FPS`** (much more stable)
  - Cutscenes: much more stable (`45–59 FPS`), short cutscene verified with synced audio
- **Known Limitations:**
  - Remaining hitches during fast traversal are HDD streaming + Jaguar CPU limits (cannot be eliminated by software).
  - Occasional `30` readings in the FPS counter are normal 60 Hz vsync misses; pause menu irregular FPS (`30–59`) is cosmetic.
- **Tester Matrix:**
  - ✅ Tested: `CUSA17722` `01.14` (fpkg backport) on PS4 Pro FW 9.00.
  - ❓ Needs testers: Base PS4, retail `01.14` (`eboot.bin`), and other TitleIDs (`CUSA17776`, `CUSA20177`, `CUSA17839`, `CUSA18748`).

---

## Jump Force (03.03)

- **Release:** [`jf-03.03-v1.0`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/jf-03.03-v1.0) (`CUSA11638.xml`, `patch1.zip`)
- **TitleIDs:** `CUSA11638` (EU, tested), `CUSA11625` (US, needs tester)
- **Tested Version:** `03.03` (`mask`-based)

### Technical Summary / Resumen Técnico
Jump Force (`Author="AJ"`) uses a **single atomic 2-line `60 FPS` toggle** (do not separate the two lines — unlocking `t.MaxFPS` alone runs battle at 2x speed):
1. **`UEngine::GetMaxFPS` (`0x021d0a27`, `Offset="+11"`)**: Forces `*t.MaxFPS = 60.0f` and returns `60.0f` (menus, lobby, and battle).
2. **`AJ5BattleGameSystem::BeginPlay` (`0x02d9c5ca`, `Offset="+17"`)**: `mov al, 1; nop*5` forces `FPSMode = 1` (`EJ5FPSMode::FPS60`) instead of `0` (`Default` → `FPS30`). With `FPS30`, the battle loop runs 2 sub-steps of `1/60s` per rendered frame (120 ticks/s = 2x speed at 60 FPS); with `FPS60`, it runs 1 step of `1/60s` per frame (60 ticks/s = **1x speed**).

### Measured Results & Limitations / Resultados y Limitaciones
- **PS4 Pro (FW 9.00, `CUSA11638` `03.03`):**
  - Menus, lobby, and battles run at **~60 FPS** with normal 1x speed, normal hit-stop, normal KO pauses, and synced audio.
  - Canonical `FApp::DeltaTime` 30s measurements (`FPS_mean / 60`): **`0.92x–1.00x`** average depending on scene (`55.48 FPS` in heavy battle, `59.83 FPS` in calmer battle), with brief dips during heavy effects (min `~33 FPS` = `~0.55x`).
- **Known Limitations:**
  - **Frame-tied battle logic:** Game speed in battle = `FPS / 60`. If FPS drops below 60, the battle slows down proportionally. (Enabling UE4's variable-delta battle flag `0x05a33f62` was tested and rejected: it causes double-dilation on hit-stop and KO freeze-frames).
- **Tester Matrix:**
  - ✅ Tested: `CUSA11638` (EU) `03.03` (fpkg backport) on PS4 Pro FW 9.00.
  - ❓ Needs testers: `CUSA11625` (US), Base PS4, and retail `03.03`.

---

## Investigated & Discarded / Investigado y Descartado

- **Marvel's Spider-Man: Miles Morales (`01.14`):**
  - **DRS Lock (`0x0588cbdc` override → `2`):** Marginal/no perceptible difference — with 60 FPS unlocked, DRS already stays on the lowest Pro step (`2304x1296`).
  - **Static DRS Ladder Resolution Patch (`1080p` / `720p`):** Equalizing all 3 ladder steps breaks the engine's strictly-decreasing invariant at init and crashes on boot (`720p` also hangs the GPU below the engine minimum).
- **Jump Force (`03.03`):**
  - **Variable-framerate battle path (`0x05a33f62` / `0x02d9d217`):** **Not viable.** While it scales battle movement to real `DeltaTime`, UE4's `UWorld::Tick` passes `DeltaSeconds * CustomTimeDilation` into `AJ5BattleGameSystem::Tick`, causing **double-dilation** on hit-stop and KO freeze-frames (prolonged multi-second freezes). The shipping fixed `1/60s` step path with `FPSMode=FPS60` is required (`speed = FPS / 60`, `0.92x–1.00x` measured).

---

## Credits / Créditos
- **AJ** — Porting, reverse engineering, optimization toggles, and GoldHEN XML packaging.
- **illusion** — Original `01.09` 60 FPS patch for *Marvel's Spider-Man: Miles Morales* and `PS-Game-Patch` XML/release conventions.
- **PS4 Scene** — **GoldHEN** (patch engine), **PS4 Cheats Manager**, and **ps4debug-NG** (`Pharaoh2k`).
