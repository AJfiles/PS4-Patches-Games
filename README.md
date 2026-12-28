# PS4-Patches-Games

[![Platform](https://img.shields.io/badge/Platform-PS4%20(GoldHEN)-blue)](#)
[![Patch Type](https://img.shields.io/badge/Type-GoldHEN%20Mask%20XML-green)](#)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow)](LICENSE)

🌐 **Language / Idioma:** [🇬🇧 English](#-english) | [🇪🇸 Español](#-español)

---

## 🇬🇧 English

### Index
- [📋 Requirements](#-requirements)
- [💾 Installation](#-installation)
- [▶️ Activation](#️-activation)
- [🎮 Games](#-games)
- [🔬 Investigated & Discarded](#-investigated--discarded)
- [🙏 Credits](#-credits)
- [⚖️ License & Disclaimer](#️-license--disclaimer)

### 📋 Requirements
- Jailbroken PS4 with **GoldHEN**
- **PS4 Cheats Manager >= 1.0.3** (XML patch support)
- **Plugins / Patch Engine enabled** in GoldHEN settings (*GoldHEN → Plugin Settings / Enable Plugins*, required for `game_patch.prx`; *Control* requires **no** additional plugin)

### 💾 Installation
- **Method A — FTP (single XML):**
  1. Download `CUSAXXXXX.xml` from the game's Release.
  2. Upload it via FTP to `/user/data/GoldHEN/patches/xml/CUSAXXXXX.xml` (filename must match the exact TitleID).
- **Method B — USB (`patch1.zip`):**
  1. Download `patch1.zip` from the game's Release and copy it to the root of a USB drive.
  2. Open **PS4 Cheats Manager → Update → Update Cheats, Patches, Plugins (USB)** and select `patch1.zip`.
- **Method C — HDD (`patch1.zip`):**
  1. Copy `patch1.zip` via FTP to `/user/data/CheatsManager/backup/patches/patch1.zip`.
  2. Open **PS4 Cheats Manager → Update → Update Cheats, Patches, Plugins (HDD)**.

### ▶️ Activation
1. Open **PS4 Cheats Manager → Patches → [Game]**.
2. Enable the desired toggles.
3. **Close the game completely** and relaunch it (GoldHEN patches apply at cold boot).

---

### 🎮 Games

#### 1. Marvel's Spider-Man: Miles Morales (`01.14`)
- **Release:** [`mm-01.14-v1.0.2`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/mm-01.14-v1.0.2) | **Folder & Technical README:** [`patches/MarvelsSpiderManMilesMorales/`](patches/MarvelsSpiderManMilesMorales/README.md)
- **TitleIDs:** `CUSA17722` (tested), `CUSA17776`, `CUSA20177`, `CUSA17839`, `CUSA18748` (`mask`, version-agnostic)

| Toggle | What it does | What to expect | Cost / trade-off |
| :--- | :--- | :--- | :--- |
| **60 FPS Unlock** | Raises frame cap `30.0` → `60.0` | Smooth 45–60 FPS in interiors/calm areas | Louder Pro fan; open city drops to 35–40 without performance toggles |
| **Disable Motion Blur** | Sets `MotionBlurEnable = 0` | Cleaner image on camera turns | Removes intentional camera blur |
| **Reduce Draw Distance (640m)** | Lowers `HibernateInstDrawDistance` `1280m` → `640m` | Fewer streaming hitches and better stability | Distant world objects pop in closer |
| **Reduce Off-Screen Draw Distance (150m)** | Lowers `HibernateInstOffScrDrawDistance` `300m` → `150m` | Frees CPU/IO without emptying streets | Off-screen objects hibernate sooner |
| **Reduce GPU Particles** | Caps `MaxVFXGPUParticles` `32768` → `16384` | Higher FPS headroom in heavy combat | Fewer simultaneous VFX particles |
| **Reduce Ambient Animation Distance (64m)** | Lowers `AmbientAnimationFadeDistance` `128m` → `64m` | Higher city FPS (`40–50` moving, `45–60` standing) | Distant NPCs animate at shorter range |

- **📊 Measured Results (PS4 Pro, 1080p):** Open city `35–40 FPS` (60 FPS only) → **`40–50 FPS`** moving / **`45–60 FPS`** standing with all toggles; combat `35–50 FPS`; cutscenes `45–59 FPS`.
- **⚠️ Limitations:** Remaining traversal hitches are HDD streaming + Jaguar CPU limits. Occasional `30` readings are normal 60 Hz vsync misses; irregular pause-menu FPS (`30–59`) is cosmetic.
- **🧪 Tested / Needs Testers:** ✅ `CUSA17722` `01.14` (fpkg backport) on PS4 Pro FW 9.00. ❓ Base PS4, retail `01.14`, and other TitleIDs need testers.

#### 2. Jump Force (`03.03`)
- **Release:** [`jf-03.03-v1.0`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/jf-03.03-v1.0) | **Folder & Technical README:** [`patches/JumpForce/`](patches/JumpForce/README.md)
- **TitleIDs:** `CUSA11638` (EU, tested), `CUSA11625` (US, needs tester) (`mask`)

| Toggle | What it does | What to expect | Cost / trade-off |
| :--- | :--- | :--- | :--- |
| **60 FPS** *(atomic 2-line toggle)* | Forces `t.MaxFPS = 60.0` + `AJ5BattleGameSystem` `FPSMode = FPS60` | Menus, lobby, and battles at ~60 FPS with normal 1x speed, normal hit-stop/KO, and synced audio | Battle logic is frame-tied (`speed = FPS / 60`): drops below 60 FPS slow down proportionally |

- **📊 Measured Results (PS4 Pro, FW 9.00):** Canonical `FApp::DeltaTime` 30s measurements: **`0.92x–1.00x`** average depending on scene (`55.48 FPS` heavy 3v3/effects, `59.83 FPS` calmer battle), brief dips in heavy effects (min `~33 FPS` = `~0.55x`).
- **⚠️ Limitations:** Frame-tied battle logic — if FPS drops below 60, game speed scales proportionally (`FPS / 60`).
- **🧪 Tested / Needs Testers:** ✅ `CUSA11638` (EU) `03.03` (fpkg backport) on PS4 Pro FW 9.00. ❓ `CUSA11625` (US), Base PS4, and retail `03.03` need testers.

#### 3. Control (`01.12`)
- **Release:** [`control-01.12-v1.0.1`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/control-01.12-v1.0.1) | **Folder & Technical README:** [`patches/Control/`](patches/Control/README.md) | **Full Report:** [`Control-01.12-report.md`](patches/Control/Control-01.12-report.md) | **Brief Template:** [`BRIEF-TEMPLATE.md`](BRIEF-TEMPLATE.md)
- **TitleIDs:** `CUSA11461` (US, tested), `CUSA11454` (EU, untested) (`AppVer="mask"`, **verified on `01.12` only**)

| Toggle | What it does | What to expect | Cost / trade-off |
| :--- | :--- | :--- | :--- |
| **60 FPS (1x Speed / Self-Contained)** *(atomic 3-line toggle)* | Unlocks 30 Hz flip rate via hardened one-shot `eboot`→`d3d` GOT hook (no plugin needed) + semi-fixed `min(real_dt, 1/30f)` on `Timeline[1..2]` | ~35–55 FPS depending on scene on PS4 Pro at 1.00x speed (`49.00 FPS` interior, `45.77 FPS` movement); intros/menu stay at 30 Hz by design | Hardware limits keep Pro below locked 60 FPS; drops below 30 FPS slow logic proportionally (~1–3% clamp cost on hitches) |

- **📊 Measured Results (PS4 Pro, 1080p, FW 9.00):** Cold-boot interior `49.00 FPS` (`1.0004x`, `0/450 >50ms`), normal gameplay + movement `45.77 FPS` (`0.9971x`, `1/900 >50ms`, `0/900 >100ms`), app suspend + long cutscene verified (`flag=0x20`; Rest Mode unverified). Safe 30 Hz degradation: `30.00–30.15 FPS` (`0.9837–0.9938x`).
- **⚠️ Limitations:** Intro/logo videos & main menu stay at **30 Hz by design**. If `videoOut` is reopened mid-session (e.g. system video setting change), the one-shot does not re-apply. Fail-safe: if Line 3 anchor is missing on another build, `game_patch` skips Line 3 → safe 30 FPS at ~0.98x. If animations ever run at 2x, disable the toggle and report it.
- **🧪 Tested / Needs Testers:** ✅ `CUSA11461` `01.12` (fpkg backport) on PS4 Pro FW 9.00. ❓ `CUSA11454` (EU), Base PS4, and retail `01.12` need testers.

#### 4. Assassin's Creed Valhalla (`08.00`)
- **Release:** [`acv-08.00-v1.0.1`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/acv-08.00-v1.0.1) | **Folder & Technical README:** [`patches/AssassinsCreedValhalla/`](patches/AssassinsCreedValhalla/README.md) | **Full Report:** [`ACV-08.00-report.md`](patches/AssassinsCreedValhalla/ACV-08.00-report.md)
- **TitleIDs:** `CUSA18534` (EU `EP0001`, tested on dump `6295fdd4...`) (`AppVer="mask"`, **verified on `08.00` only**)

| Toggle | What it does | What to expect | Cost / trade-off |
| :--- | :--- | :--- | :--- |
| **60 FPS** *(1-line `mask`)* | Replaces `mov esi, [r13+0x18]` (`41 8b 75 18`) with `xor esi, esi; nop; nop` (`31f69090`) before `sceVideoOutSetFlipRate` (`0x04e0744a`) | Unlocks 30 Hz cap at **1x speed**; main menus `~60 FPS` (overlay-observed); gameplay `31.25–48.00 FPS` measured (`31–35` open scene, `46–48` sky) | PS4 Pro hardware limits keep open-world gameplay mostly ~31–35 FPS |

- **📊 Measured Results (PS4 Pro, 1080p, FW 9.00):**
  - Live RPC (`pid=109`): `31.25 FPS` (`20 s`, `dN=625`, `mean_dt=31.99 ms`) in scene; `46.40 FPS` (`5 s`, `dN=232`, `mean_dt=21.56 ms`) looking at sky.
  - Cold boot (`pid=150`, `"1 Patch / 1 Patch Line Applied"`, `0x04e0744a = 31f69090`): `32.47 FPS` (`15 s`, `dN=487`, `mean_dt=31.03 ms`, `dt_max=37.63 ms`, `40→31 FPS` buckets) in normal gameplay; `48.00 FPS` (`5 s`, `dN=240`, `mean_dt=20.87 ms`, `dt_max=21.78 ms`) looking at sky; **1x speed** confirmed.
- **⚠️ Limitations:** Hardware-limited in heavy open-world scenes (~31–35 FPS). `mask` is version-agnostic (`0x04e0744a` in `08.00` EU vs `0x04e0c60a` in `07.20` EU `CUSA18522`), tested only on `08.00` dump `6295fdd4...`.
- **🧪 Tested / Needs Testers:** ✅ `CUSA18534` (EU `EP0001`, `08.00`, `SYSTEM_VER 9.00`, dump `6295fdd4...`) on PS4 Pro FW 9.00. ❓ Retail `08.00`, Base PS4, and other TitleIDs/versions need testers.

#### 5. Marvel's Spider-Man (2018) (`01.19`)
- **Release:** [`sm2018-01.19-v1.0`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/sm2018-01.19-v1.0) | **Folder & Technical README:** [`patches/MarvelsSpiderMan/`](patches/MarvelsSpiderMan/README.md) | **Full Report:** [`SM2018-01.19-report.md`](patches/MarvelsSpiderMan/SM2018-01.19-report.md)
- **TitleIDs:** `CUSA02299` (US, tested on `01.19` `fpkg`), `CUSA11993`, `CUSA11994`, `CUSA11995`, `CUSA09751`, `CUSA09893` (`60 FPS` + `Debug Menu` preserved at `01.19`; 4 new toggles use `AppVer="mask"`)

| Toggle | What it does | What to expect | Cost / trade-off |
| :--- | :--- | :--- | :--- |
| **60 FPS** *(preserved from `illusion`)* | Unlocks 30 Hz cap (`0x0179f2a5` / `0x0179f30f`) | Gameplay ~40–50 FPS on PS4 Pro | Hardware/GPU-pipeline limited (`47.97 FPS` even in pause) |
| **Disable Motion Blur** | `MotionBlurEnable = 0` (`0x01a03c11`) | Clearer image in motion | Visual preference; no FPS claim alone |
| **Reduce Draw Distance (640m)** | `HibernateInstDrawDistance` `1152→640`, `Long` `3072→1536` | Part of the `+7.26 FPS` combined stack | Individual A/B `-0.03` / `-0.30 FPS`; stack all 4 for +FPS |
| **Reduce FX Particles (64m)** | `HibernateFXDrawDistance` `256→64`, `MaxCount` `3000→500` | Part of the `+7.26 FPS` combined stack | Individual A/B `+1.57 FPS`; stack all 4 for +FPS |
| **Reduce Ambient Animation Distance (64m)** | `AmbientAnimationFadeDistance` `128→64` (`0x01a03bf0`) | Part of the `+7.26 FPS` combined stack | Individual A/B `0.00 FPS`; stack all 4 for +FPS |

- **📊 Measured Results (PS4 Pro, 1080p, FW 9.00):**
  - Combined STACK (`A → B → A'`, heavy traversal, 30 s): Factory `39.98` → **STACK `46.87 FPS`** (`buckets 46..48`) → Factory `39.24 FPS` (`|A-A'|=0.74 FPS`, **`+7.26 FPS` combined**, zero objectionable pop-in).
  - Cold boot (`pid=395`, `"5 Patches / 10 Patch Lines Applied"`): all 10 lines verified byte-for-byte, `15 s` **`49.95 FPS`** (`buckets [50]×15`).
- **⚠️ Limitations:** Individual performance toggles do not reach `+3.0 FPS` alone — enable all 4 new toggles together (with `60 FPS`) for the measured `+7.26 FPS` gain.
- **🧪 Tested / Needs Testers:** ✅ `CUSA02299` `01.19` (`fpkg`, `SYSTEM_VER 7.50`, `e94c0ceb...`) on PS4 Pro FW 9.00. ❓ Retail `01.19`, Base PS4, and other TitleIDs need testers.

#### 6. The Forest (`01.15`) — *First Hybrid Pack (XML + PRX Plugin)*
- **Release:** [`tf-01.15-v1.0`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/tf-01.15-v1.0) | **Folder & Technical README:** [`patches/TheForest/`](patches/TheForest/README.md) | **Install Guide:** [`INSTALL.md`](patches/TheForest/INSTALL.md) | **Plugin:** [`patches/TheForest/plugin/`](patches/TheForest/plugin/) | **Full Report:** [`TF-report.md`](patches/TheForest/evidence/TF-report.md)
- **TitleIDs:** `CUSA12398` (EU `EP0238`, `fpkg` backport `SYSTEM_VER 5.50`, FW `9.00`) — *already unlocked natively on PS4 Pro (this is a performance/visual boost, NOT a "60 FPS unlock")*

| Toggle | Requires Plugin? | Measured Gain / Effect | Recommended |
| :--- | :---: | :--- | :---: |
| **Disable All Post-FX (Plugin)** *(7/7)* | **Yes** | Biggest FPS boost (combined preset **`62.37 FPS`** vs `49.92` baseline, `1.0000x` speed) | **ON** *(or SSAO solo)* |
| **Disable Motion Blur / SSAO / Bloom / DoF** *(1/1, 3/3, 1/1, 2/2)* | **Yes** | Individual per-effect toggles (SSAO = biggest FPS gain; do not combine with `All`) | Optional |
| **Low Shadow Resolution** | No | **`+1.70 FPS`** (`-0.55 ms`, A/B/A' `54.88 → 56.47 → 54.68`, drift `0.20`) | **ON** |
| **Reduce Shadow Distance (50m) / LOD Bias (0.5x)** | No | `~0.00` / `<=0 FPS`; can cause shadow flickering | **OFF** |
| **Disable Soft Vegetation** | No | `+0.00 FPS` (`56.22 → 56.22 → 56.22`, drift `0.00`) | Optional |
| **Enable VSync (No Tearing)** | No | Removes screen tearing (`~54.4 FPS` vs `~60.6`) | **OFF** *(optional)* |
| **FOV 90 / FOV 120** | No | Gameplay camera only (HUD/menus untouched via filtered cave `68°–85°`; do not combine) | **FOV 90** *(optional)* |

- **⚠️ Limitations & Upstream Note:** Ceiling `~60 FPS` CPU-bound (`~92%` single core). `720p`/`990p` are **NO-GO** (freeze on frame 1). Post-FX require `AJ_TheForest_VisualBoost.prx` (`[CUSA12398]` in `plugins.ini` + `Enable Plugins=ON`). Upstream PR submitted with hybrid note & link to this release (companion `.prx` required for the 5 Post-FX toggles).

> **Repository layout convention:** Every game lives under `patches/<Game>/` (with any optional companion `.prx` plugin source/binary inside `patches/<Game>/plugin/`).

### 🔬 Investigated & Discarded
- **Miles Morales:**
  - *DRS Lock (`0x0588cbdc` → `2`)*: Marginal/no difference (DRS already stays at `2304x1296` at 60 FPS).
  - *Static DRS Ladder (`1080p` / `720p`)*: Equal ladder steps break the init strictly-decreasing invariant and crash on boot (`720p` also hangs the GPU).
- **Jump Force:**
  - *Variable-framerate battle flag (`0x05a33f62` / `0x02d9d217`)*: **Not viable.** Causes double-dilation on hit-stop and KO freeze-frames (prolonged freezes while audio continues normally).
  - *`r.ScreenPercentage` (`100` → `50`)*: **Discarded.** Image becomes noticeably blurry and average gain was only `+3.65 FPS` (`55.40` → `59.05` FPS, min `21.93`), confirming Jump Force is mostly **CPU-bound** (shadow resolution CVars skipped due to expected marginal gain).
  - *Motion Blur (`r.MotionBlurQuality` / `r.DefaultFeature.MotionBlur`)*: **No toggle needed** — `r.DefaultFeature.MotionBlur = 0` by default (blur already off; `r.MotionBlur.Amount = -1` = no override; local post-process volumes in cutscenes out of scope). `r.MotionBlurQuality` is set by `sg.*` scalability from the `.pak` ini at boot, so patching its constructor default is inert (verified cold: code byte patched to `00`, live value still `4`).
- **Control:**
  - *Fixed `1/60f` timestep (Option 1)*: **Discarded.** Causes `FPS/60` slow-motion whenever FPS drops below 60 (**DERIVED** `~0.68x` at ~41 FPS; earlier `0.9549/0.9288` logs came from a misaligned struct parser); replaced by semi-fixed `min(real_dt, 1/30f)`.
  - *`fliprate_remover.prx` plugin dependency*: **Avoided.** Resolved `d3d_ps4_f.prx` GOT + `sceVideoOutSetFlipRate(handle, 0)` directly inside `eboot.bin` as a guarded one-shot hook.
  - *Pause vs Gameplay discriminant (`D1`) & calibrated present counter (`L1`)*: **CPU/simulation-bound confirmed.** Same-spot 30s calibrated check (`d3d_base+0x49aee0`, `0.00 FPS` error vs `Timeline[1]+0x28` in gameplay): Gameplay **`46.43 FPS`** (`N=1393`, `Present=1393`) vs Pause **`59.94 FPS`** (`N=0`, `Present=1799`); earlier `GameTime+4` pause comparisons reflected `Timeline[1]` gating and double-call updates (`0x009a28ce` / `0x009a28df`), not GPU headroom.
  - *`0x0244ae08` (`50 → 25`) (`D3`)*: **Discarded & reverted.** Live 30s A/B yielded `45.37 → 45.60 FPS` (`+0.23 FPS`, below the `+3.0 FPS` pre-registered threshold).
  - *`Animation Max Distance` / `Fade Distance`*: **No global togglable equivalent in Control.** `r::Reflect` metadata registration (`0x00fdd310` / `0x0120ca23`) on per-instance heap offsets (`[rbx+0x28]` / `[rbx+0xc8]`), not per-frame global scalars.
  - *`Hierarchy LOD:Distance scale` (`0x0243f358`)*: **Discarded & reverted to `1.0` (no measurable FPS effect within drift; live read-watchpoint liveness unconfirmed).** Live 30s A/B/C/A' ladder in *Zona Beta de la Cantera* (`pid=76`): `A (1.0) = 38.17`, `B (0.75) = 37.63`, `C (0.50) = 37.53`, `A' (1.0) = 37.07 FPS` (monotonic drift `-0.367 FPS/window`, `A'` stutter burst `dt_max=69.91 ms`, `9/1108 >33.33 ms`; detrended `B = -0.17 FPS`, `C = +0.10 FPS`; `0.05` visual check skipped by user; `0x00b910d5` statically verified reading `[0x0243f358]`).
  - *`Dev Menu Restore` (`CUSA11461 01.12`, fpkg backport)*: **NO-GO (zero writes performed; retail untested).** Root cause is **layout divergence** from the `CUSA11454` absolute-address patch: `(a)` `0x00a04c30` is `55 48 89 e5 41 56` (incompatible with cave re-executing `41 56 53 50 48...`) — **FAIL**, while `0x00a04823` (`call 0x1a55ef0`) & `0x009e3357` (`call 0x1a54800`) have 5 B present with semantics unverified; `(b)` `0x00b9c97b` (`cmp byte [rax+0x130], 0`) — **PASS**; `(c)` `0x01bc685c..0x01bc6a65` occupied (56 non-zero byte values + xref `0x01bc6858`) — **FAIL**; `(d)` `0x02400004` overlaps `SceKernelProcessParam` (`"ORBI"`, `0x06508001`) at `.data` start — **FAIL**. **Why our XML lists EU as untested while separating upstream `ControlUS-Orbis.xml`:** `illusion`'s entries use unguarded absolute addresses (wrong build = code corruption/crash), whereas our entry uses `mask` + signature/alignment guard (wrong build = `mask` skipped or `flag=0x40`, degrading safely to `30 FPS ~0.98x`; measured `37.07–51.27 FPS`, expected `~35–55 FPS`). **User instruction:** If you are still locked at 30 FPS after enabling the toggle, your build is unsupported: **DISABLE** the toggle to return to exact `1.00x` speed and report it.
  - *Conclusion (`L3`)*: **Closed with 1 toggle (`60 FPS`).** No togglable performance levers exist in `eboot.bin`; Northlight simulation/rendering CVars reside in `.prx` modules (`coregame`/`bonsai`/`renderer`) not patchable by GoldHEN (`g_PRX=false`).
- **Assassin's Creed Valhalla (`CUSA18534 08.00`):**
  - *Absolute `07.20` offset (`0x04e0c60a`)*: **Discarded.** Shifted to `0x04e0744a` in `08.00`; ported via 1-match anchored `mask`.
  - *Performance-lever census (`F1/F2/F2.4`, `575` unique strings across `8` large families + `13` small-family strings + `Grass`/`Tree`):* **Closed with 1 toggle (`60 FPS`, `global/per-frame = 0` in all families).** No `.prx` wall (`eboot.bin` holds the engine), but parameters live in parsers, `r::Reflect`/shader descriptors, or per-instance structs (`638` xrefs RIP-write swept; `0xe227d0`/`0xee6f35`/`0x5048948` stores name/hash metadata only).
  - *`H-AQ` (`0x07a439e8`, `0x07a439ec`, `0x05307e00`, `0x08fa1730`):* **Discarded with evidence.** `.bss` CLI slots initialized to `(-1, -1)` at `0x1683d91`; live `pid=150` has `temporalaadynamicresconservative = 0` (already off) and `adaptive = -1` (path skipped at `0x12061ac`); `0x5307e00` belongs to `r::Reflect` heap property descriptors (`0x4e373e7`). Hardware-limited (`31.25–48.00 FPS` measured).
- **Marvel's Spider-Man (2018) (`CUSA02299 01.19`):**
  - *Gameplay vs Pause (`F3.0`):* Gameplay **`49.02 FPS`** vs Pause **`47.97 FPS`** (`0x056e8914`, 30 s) — hardware/GPU-pipeline limited (`~48 FPS` even with simulation paused).
  - *Individual distance/FX A/Bs:* `#1` (`-0.03 FPS`), `#2` (`-0.30 FPS`), `#3` (`0.00 FPS`), `#5` (`+1.57 FPS`) failed `+3.0 FPS` individually; **stacking all 4 (`F3.2`)** yielded **`+7.26 FPS`** (`39.61 → 46.87 FPS`).
  - *`#4 Impostors` (`+0x20`/`+0x24`), `RenderBudgets`, `PedestrianDensity`, DRS:* **Discarded.** Impostor distances overwritten per-zone (`0x19042c1`, `0x1904c53`); `RenderBudgets` are memory sizes; crowd density is per-instance + content trade.
- **The Forest (`CUSA12398 01.15`):**
  - *`720p` (`1280×720`) / `990p` (`1760×990`) resolution patches:* **NO-GO.** Both apply in `ScreenManager` (`0x010f563b`) but freeze at frame 1 (`0x01916f18 = 1`) on PS4 Pro.
  - *Base-console 60 FPS unlock:* **NO-GO (unnecessary).** Frame rate is already unlocked natively (`sceVideoOutSetFlipRate(handle, 0)`, `vSyncCount=0`).
  - *`shadowDistance` (`147→50`), `softVegetation` (`1→0`), `lodBias` (`1.0→0.5`):* **`~0 FPS` / `<=0 FPS`** due to CPU ceiling (`~92%` single core); `shadowDistance` and `lodBias` can cause shadow flickering (recommended **OFF**).
  - *Post-FX (`MotionBlur`, `SSAO`, `Bloom`, `DoF`) XML-only:* **NO-GO without plugin.** Unity C# scripts live in `Il2CppUserAssemblies.prx` (`game_patch` has `g_PRX=false`); solved via companion `AJ_TheForest_VisualBoost.prx`.

### 🙏 Credits
- **AJ** — Porting, reverse engineering, optimization toggles, and GoldHEN XML packaging.
- **illusion** — Original `01.09` 60 FPS patch for *Miles Morales* and `PS-Game-Patch` conventions.
- **PS4 Scene** — **GoldHEN**, **PS4 Cheats Manager**, and **ps4debug-NG** (`Pharaoh2k`).
- **Upstream PRs:** [#417](https://github.com/illusionyy/PS-Game-Patch/pull/417) (*Miles Morales*, supersedes [#413](https://github.com/illusionyy/PS-Game-Patch/pull/413)), [#418](https://github.com/illusionyy/PS-Game-Patch/pull/418) (*Jump Force*, supersedes [#414](https://github.com/illusionyy/PS-Game-Patch/pull/414)), [#419](https://github.com/illusionyy/PS-Game-Patch/pull/419) (*Control*, supersedes [#415](https://github.com/illusionyy/PS-Game-Patch/pull/415)), [#420](https://github.com/illusionyy/PS-Game-Patch/pull/420) (*AC Valhalla*), [#422](https://github.com/illusionyy/PS-Game-Patch/pull/422) (*Spider-Man 2018*) — Open awaiting review (`AJfiles/PS-Game-Patch`). Canonical publication and updates: this repository.

### ⚖️ License & Disclaimer
MIT License ([LICENSE](LICENSE)). Offline, single-player use on your own copy. Provided as-is without warranty.

---

## 🇪🇸 Español

### Índice
- [📋 Requisitos](#-requisitos)
- [💾 Instalación](#-instalación)
- [▶️ Activación](#️-activación)
- [🎮 Juegos](#-juegos)
- [🔬 Investigado y Descartado](#-investigado-y-descartado)
- [🙏 Créditos](#-créditos)
- [⚖️ Licencia y Aviso](#️-licencia-y-aviso)

### 📋 Requisitos
- PS4 con jailbreak y **GoldHEN**
- **PS4 Cheats Manager >= 1.0.3** (soporte de parches XML)
- **Plugins / Patch Engine activado** en los ajustes de GoldHEN (*GoldHEN → Plugin Settings / Enable Plugins*, necesario para `game_patch.prx`; *Control* **no** requiere ningún plugin adicional)

### 💾 Instalación
- **Método A — FTP (XML suelto):**
  1. Descarga `CUSAXXXXX.xml` desde el Release del juego.
  2. Súbelo por FTP a `/user/data/GoldHEN/patches/xml/CUSAXXXXX.xml` (el nombre debe coincidir con el TitleID exacto).
- **Método B — USB (`patch1.zip`):**
  1. Descarga `patch1.zip` desde el Release del juego y cópialo en la raíz de un USB.
  2. Abre **PS4 Cheats Manager → Update → Update Cheats, Patches, Plugins (USB)** y selecciona `patch1.zip`.
- **Método C — HDD (`patch1.zip`):**
  1. Copia `patch1.zip` por FTP a `/user/data/CheatsManager/backup/patches/patch1.zip`.
  2. Abre **PS4 Cheats Manager → Update → Update Cheats, Patches, Plugins (HDD)**.

### ▶️ Activación
1. Abre **PS4 Cheats Manager → Patches → [Juego]**.
2. Marca los toggles deseados.
3. **Cierra el juego COMPLETAMENTE** y relánzalo (los parches de GoldHEN se aplican en frío).

---

### 🎮 Juegos

#### 1. Marvel's Spider-Man: Miles Morales (`01.14`)
- **Release:** [`mm-01.14-v1.0.2`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/mm-01.14-v1.0.2) | **Carpeta y README técnico:** [`patches/MarvelsSpiderManMilesMorales/`](patches/MarvelsSpiderManMilesMorales/README.md)
- **TitleIDs:** `CUSA17722` (probado), `CUSA17776`, `CUSA20177`, `CUSA17839`, `CUSA18748` (`mask`, multiversión)

| Toggle | Qué hace | Qué esperar | Coste / compromiso |
| :--- | :--- | :--- | :--- |
| **60 FPS Unlock** | Sube el límite `30.0` → `60.0` | 45–60 FPS en interiores y zonas tranquilas | Ventilador de la Pro más ruidoso; ciudad abierta baja a 35–40 sin los toggles extra |
| **Disable Motion Blur** | Fija `MotionBlurEnable = 0` | Imagen más limpia al girar la cámara | Elimina el desenfoque de movimiento |
| **Reduce Draw Distance (640m)** | Baja `HibernateInstDrawDistance` `1280m` → `640m` | Menos tirones de streaming y más estabilidad | Pop-in de objetos lejanos más cercano |
| **Reduce Off-Screen Draw Distance (150m)** | Baja `HibernateInstOffScrDrawDistance` `300m` → `150m` | Libera CPU/IO sin vaciar las calles | Objetos fuera de cámara hibernan antes |
| **Reduce GPU Particles** | Limita `MaxVFXGPUParticles` `32768` → `16384` | Más margen de FPS en combate | Menos partículas VFX simultáneas |
| **Reduce Ambient Animation Distance (64m)** | Baja `AmbientAnimationFadeDistance` `128m` → `64m` | Mejora FPS en ciudad (`40–50` moviéndose, `45–60` quieto) | NPCs lejanos animan a menor distancia |

- **📊 Resultados medidos (PS4 Pro, 1080p):** Ciudad abierta `35–40 FPS` (solo 60 FPS) → **`40–50 FPS`** en movimiento / **`45–60 FPS`** quieto con todos los toggles; combate `35–50 FPS`; cinemáticas `45–59 FPS`.
- **⚠️ Limitaciones:** Los tirones restantes al balancearse rápido son límite de HDD + CPU Jaguar. Lecturas puntuales de `30` son vsync normal a 60 Hz; FPS irregulares en menú de pausa (`30–59`) son cosméticos.
- **🧪 Probado / Sin probar:** ✅ `CUSA17722` `01.14` (fpkg backport) en PS4 Pro FW 9.00. ❓ Sin probar en PS4 base, retail `01.14` ni otras regiones.

#### 2. Jump Force (`03.03`)
- **Release:** [`jf-03.03-v1.0`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/jf-03.03-v1.0) | **Carpeta y README técnico:** [`patches/JumpForce/`](patches/JumpForce/README.md)
- **TitleIDs:** `CUSA11638` (EU, probado), `CUSA11625` (US, sin probar) (`mask`)

| Toggle | Qué hace | Qué esperar | Coste / compromiso |
| :--- | :--- | :--- | :--- |
| **60 FPS** *(toggle atómico de 2 líneas)* | Fuerza `t.MaxFPS = 60.0` + `AJ5BattleGameSystem` `FPSMode = FPS60` | Menús, lobby y batallas a ~60 FPS con velocidad 1x normal, hit-stop/KO normales y audio sincronizado | Lógica de batalla atada a frame (`velocidad = FPS / 60`): caídas bajo 60 FPS ralentizan proporcionalmente |

- **📊 Resultados medidos (PS4 Pro, FW 9.00):** Mediciones canónicas de 30 s vía `FApp::DeltaTime`: **`0.92x–1.00x`** de media según escena (`55.48 FPS` en 3v3/efectos pesados, `59.83 FPS` en combate tranquilo), con caídas breves en efectos pesados (mín `~33 FPS` = `~0.55x`).
- **⚠️ Limitaciones:** Lógica atada a frame — si los FPS caen de 60, la velocidad del combate baja proporcionalmente (`FPS / 60`).
- **🧪 Probado / Sin probar:** ✅ `CUSA11638` (EU) `03.03` (fpkg backport) en PS4 Pro FW 9.00. ❓ Sin probar en `CUSA11625` (US), PS4 base ni retail `03.03`.

#### 3. Control (`01.12`)
- **Release:** [`control-01.12-v1.0.1`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/control-01.12-v1.0.1) | **Carpeta y README técnico:** [`patches/Control/`](patches/Control/README.md) | **Informe completo:** [`Control-01.12-report.md`](patches/Control/Control-01.12-report.md) | **Plantilla de Brief:** [`BRIEF-TEMPLATE.md`](BRIEF-TEMPLATE.md)
- **TitleIDs:** `CUSA11461` (US, probado), `CUSA11454` (EU, sin probar) (`AppVer="mask"`, **verificado solo en `01.12`**)

| Toggle | Qué hace | Qué esperar | Coste / compromiso |
| :--- | :--- | :--- | :--- |
| **60 FPS (1x Speed / Self-Contained)** *(toggle atómico de 3 líneas)* | Desbloquea el flip rate de 30 Hz mediante hook one-shot endurecido `eboot`→`d3d` GOT (sin plugin) + paso semi-fijo `min(real_dt, 1/30f)` en `Timeline[1..2]` | ~35–55 FPS según escena en PS4 Pro a velocidad `1.00x` (`49.00 FPS` interior, `45.77 FPS` en movimiento); intros/menú quedan a 30 Hz por diseño | Límites de hardware mantienen la Pro bajo 60 FPS; caídas bajo 30 FPS ralentizan proporcionalmente (~1–3% de coste del clamp en tirones) |

- **📊 Resultados medidos (PS4 Pro, 1080p, FW 9.00):** Interior en frío `49.00 FPS` (`1.0004x`, `0/450 >50ms`), juego normal con movimiento `45.77 FPS` (`0.9971x`, `1/900 >50ms`, `0/900 >100ms`), suspensión de app + cinemática larga verificados (`flag=0x20`; Rest Mode sin verificar). Degradación segura a 30 Hz: `30.00–30.15 FPS` (`0.9837–0.9938x`).
- **⚠️ Limitaciones:** Intros/vídeos/menú principal quedan a **30 Hz por diseño**. Si el juego reabriera `videoOut` (cambio de ajustes de vídeo del sistema en caliente), el one-shot no se re-aplica. Fail-safe: si falta el ancla de la línea 3 en otro build, `game_patch` salta solo esa línea → 30 FPS seguros a ~0.98x. Si las animaciones fueran a 2x, desactiva el toggle y repórtalo.
- **🧪 Probado / Sin probar:** ✅ `CUSA11461` `01.12` (fpkg backport) en PS4 Pro FW 9.00. ❓ Sin probar en `CUSA11454` (EU), PS4 base ni retail `01.12`.

#### 4. Assassin's Creed Valhalla (`08.00`)
- **Release:** [`acv-08.00-v1.0.1`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/acv-08.00-v1.0.1) | **Carpeta y README técnico:** [`patches/AssassinsCreedValhalla/`](patches/AssassinsCreedValhalla/README.md) | **Informe completo:** [`ACV-08.00-report.md`](patches/AssassinsCreedValhalla/ACV-08.00-report.md)
- **TitleIDs:** `CUSA18534` (EU `EP0001`, probado en dump `6295fdd4...`) (`AppVer="mask"`, **verificado solo en `08.00`**)

| Toggle | Qué hace | Qué esperar | Coste / compromiso |
| :--- | :--- | :--- | :--- |
| **60 FPS** *(1 línea `mask`)* | Sustituye `mov esi, [r13+0x18]` (`41 8b 75 18`) por `xor esi, esi; nop; nop` (`31f69090`) antes de `sceVideoOutSetFlipRate` (`0x04e0744a`) | Desbloquea el límite de 30 Hz a **velocidad 1x**; menús principales `~60 FPS` (observado en overlay); gameplay `31.25–48.00 FPS` medido (`31–35` escena abierta, `46–48` cielo) | El hardware de PS4 Pro limita el mundo abierto a ~31–35 FPS en muchas zonas |

- **📊 Resultados medidos (PS4 Pro, 1080p, FW 9.00):**
  - En vivo por RPC (`pid=109`): `31.25 FPS` (`20 s`, `dN=625`, `mean_dt=31.99 ms`) en escena; `46.40 FPS` (`5 s`, `dN=232`, `mean_dt=21.56 ms`) mirando al cielo.
  - En frío (`pid=150`, `"1 Patch / 1 Patch Line Applied"`, `0x04e0744a = 31f69090`): `32.47 FPS` (`15 s`, `dN=487`, `mean_dt=31.03 ms`, `dt_max=37.63 ms`, buckets `40→31 FPS`) en juego normal; `48.00 FPS` (`5 s`, `dN=240`, `mean_dt=20.87 ms`, `dt_max=21.78 ms`) mirando al cielo; **velocidad 1x** confirmada.
- **⚠️ Limitaciones:** Limitado por hardware en zonas abiertas (~31–35 FPS). El `mask` es multiversión (`0x04e0744a` en `08.00` EU vs `0x04e0c60a` en `07.20` EU `CUSA18522`), probado solo en el dump `08.00` `6295fdd4...`.
- **🧪 Probado / Sin probar:** ✅ `CUSA18534` (EU `EP0001`, `08.00`, `SYSTEM_VER 9.00`, dump `6295fdd4...`) en PS4 Pro FW 9.00. ❓ Sin probar en retail `08.00`, PS4 base ni otros TitleIDs/versiones.

#### 5. Marvel's Spider-Man (2018) (`01.19`)
- **Release:** [`sm2018-01.19-v1.0`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/sm2018-01.19-v1.0) | **Carpeta y README técnico:** [`patches/MarvelsSpiderMan/`](patches/MarvelsSpiderMan/README.md) | **Informe completo:** [`SM2018-01.19-report.md`](patches/MarvelsSpiderMan/SM2018-01.19-report.md)
- **TitleIDs:** `CUSA02299` (US, probado en `01.19` `fpkg`), `CUSA11993`, `CUSA11994`, `CUSA11995`, `CUSA09751`, `CUSA09893` (`60 FPS` + `Debug Menu` conservados en `01.19`; 4 toggles nuevos en `AppVer="mask"`)

| Toggle | Qué hace | Qué esperar | Coste / compromiso |
| :--- | :--- | :--- | :--- |
| **60 FPS** *(conservado de `illusion`)* | Desbloquea límite de 30 Hz (`0x0179f2a5` / `0x0179f30f`) | Juego ~40–50 FPS en PS4 Pro | Limitado por hardware/pipeline GPU (`47.97 FPS` incluso en pausa) |
| **Disable Motion Blur / Desactivar desenfoque de movimiento** | `MotionBlurEnable = 0` (`0x01a03c11`) | Imagen más nítida en movimiento | Preferencia visual; sin promesa de FPS aislado |
| **Reduce Draw Distance (640m) / Reducir distancia de dibujado (640m)** | `HibernateInstDrawDistance` `1152→640`, `Long` `3072→1536` | Parte del stack combinado de `+7.26 FPS` | A/B individual `-0.03` / `-0.30 FPS`; combina los 4 para ganar FPS |
| **Reduce FX Particles (64m) / Reducir partículas FX (64m)** | `HibernateFXDrawDistance` `256→64`, `MaxCount` `3000→500` | Parte del stack combinado de `+7.26 FPS` | A/B individual `+1.57 FPS`; combina los 4 para ganar FPS |
| **Reduce Ambient Animation Distance (64m) / Reducir animación ambiental (64m)** | `AmbientAnimationFadeDistance` `128→64` (`0x01a03bf0`) | Parte del stack combinado de `+7.26 FPS` | A/B individual `0.00 FPS`; combina los 4 para ganar FPS |

- **📊 Resultados medidos (PS4 Pro, 1080p, FW 9.00):**
  - STACK combinado (`A → B → A'`, travesía pesada, 30 s): Fábrica `39.98` → **STACK `46.87 FPS`** (`buckets 46..48`) → Fábrica `39.24 FPS` (`|A-A'|=0.74 FPS`, **`+7.26 FPS` combinados**, sin pop-in molesto).
  - En frío (`pid=395`, `"5 Patches / 10 Patch Lines Applied"`): las 10 líneas verificadas byte a byte, `15 s` **`49.95 FPS`** (`buckets [50]×15`).
- **⚠️ Limitaciones:** Los toggles de rendimiento individuales no llegan a `+3.0 FPS` por separado — activa los 4 toggles nuevos juntos (con `60 FPS`) para obtener la ganancia medida de `+7.26 FPS`.
- **🧪 Probado / Sin probar:** ✅ `CUSA02299` `01.19` (`fpkg`, `SYSTEM_VER 7.50`, `e94c0ceb...`) en PS4 Pro FW 9.00. ❓ Sin probar en retail `01.19`, PS4 base ni otros TitleIDs.

#### 6. The Forest (`01.15`) — *Primer paquete híbrido (XML + Plugin PRX)*
- **Release:** [`tf-01.15-v1.0`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/tf-01.15-v1.0) | **Carpeta y README técnico:** [`patches/TheForest/`](patches/TheForest/README.md) | **Guía de instalación:** [`INSTALL.md`](patches/TheForest/INSTALL.md) | **Plugin:** [`patches/TheForest/plugin/`](patches/TheForest/plugin/) | **Informe completo:** [`TF-report.md`](patches/TheForest/evidence/TF-report.md)
- **TitleIDs:** `CUSA12398` (EU `EP0238`, `fpkg` backport `SYSTEM_VER 5.50`, FW `9.00`) — *ya desbloqueado de fábrica en PS4 Pro (es boost de rendimiento/visuales, NO un "unlock 60 FPS")*

| Toggle | ¿Requiere plugin? | Ganancia / Efecto medido | Recomendado |
| :--- | :---: | :--- | :---: |
| **Disable All Post-FX (Plugin)** *(7/7)* | **Sí** | Mayor salto de FPS (preset combinado **`62.37 FPS`** vs `49.92` base, velocidad `1.0000x`) | **ON** *(o solo SSAO)* |
| **Disable Motion Blur / SSAO / Bloom / DoF** *(1/1, 3/3, 1/1, 2/2)* | **Sí** | Toggles individuales por efecto (SSAO = mayor ganancia FPS; no combinar con `All`) | Opcional |
| **Low Shadow Resolution** | No | **`+1.70 FPS`** (`-0.55 ms`, A/B/A' `54.88 → 56.47 → 54.68`, deriva `0.20`) | **ON** |
| **Reduce Shadow Distance (50m) / LOD Bias (0.5x)** | No | `~0.00` / `<=0 FPS`; pueden parpadear sombras | **OFF** |
| **Disable Soft Vegetation** | No | `+0.00 FPS` (`56.22 → 56.22 → 56.22`, deriva `0.00`) | Opcional |
| **Enable VSync (No Tearing)** | No | Elimina cortes de imagen (`~54.4 FPS` vs `~60.6`) | **OFF** *(opcional)* |
| **FOV 90 / FOV 120** | No | Solo cámara de gameplay (HUD/menús intactos vía cave filtrado `68°–85°`; no combinar) | **FOV 90** *(opcional)* |

- **⚠️ Limitaciones y nota upstream:** Techo `~60 FPS` CPU-bound (`~92%` en un núcleo). `720p`/`990p` son **NO-GO** (congelan en frame 1). Post-FX requiere `AJ_TheForest_VisualBoost.prx` (`[CUSA12398]` en `plugins.ini` + `Enable Plugins=ON`). PR upstream enviado con nota híbrida y enlace a este release (el `.prx` compañero es necesario para los 5 toggles Post-FX).

> **Convención de estructura del repo:** Cada juego vive en `patches/<Juego>/` (con cualquier plugin `.prx` compañero en `patches/<Juego>/plugin/`).

### 🔬 Investigado y Descartado
- **Miles Morales:**
  - *DRS Lock (`0x0588cbdc` → `2`)*: Diferencia marginal/nula (a 60 FPS el DRS ya se mantiene en el escalón bajo `2304x1296`).
  - *Escalera DRS estática (`1080p` / `720p`)*: Igualar escalones rompe el invariante estrictamente decreciente al iniciar y crashea en el arranque (`720p` además cuelga la GPU).
- **Jump Force:**
  - *Flag de framerate variable (`0x05a33f62` / `0x02d9d217`)*: **NO viable.** Provoca doble dilatación en hit-stop y freeze-frames de KO (pausas de varios segundos mientras el audio sigue normal).
  - *`r.ScreenPercentage` (`100` → `50`)*: **Descartado.** La imagen se vuelve claramente borrosa y la ganancia media fue solo `+3.65 FPS` (`55.40` → `59.05` FPS, mín `21.93`), confirmando que Jump Force es mayormente **CPU-bound** (sombras no perseguidas por ganancia marginal esperada).
  - *Motion Blur (`r.MotionBlurQuality` / `r.DefaultFeature.MotionBlur`)*: **No necesita toggle** — `r.DefaultFeature.MotionBlur = 0` de fábrica (desenfoque ya desactivado; `r.MotionBlur.Amount = -1` = sin override; volúmenes locales en cinemáticas fuera de alcance). `r.MotionBlurQuality` se fija vía escalabilidad `sg.*` desde el ini del `.pak` al arrancar, por lo que parchear su constructor es inerte (verificado en frío: byte parcheado a `00`, valor vivo sigue en `4`).
- **Control:**
  - *Paso fijo `1/60f` (Opción 1)*: **Descartado.** Provoca cámara lenta `FPS/60` cuando los FPS bajan de 60 (cifras **DERIVADAS**: `~0.68x` a ~41 FPS; las lecturas previas `0.9549/0.9288` usaban un parser desalineado); sustituido por paso semi-fijo `min(real_dt, 1/30f)`.
  - *Dependencia del plugin `fliprate_remover.prx`*: **Evitada.** Se resuelve `d3d_ps4_f.prx` GOT + `sceVideoOutSetFlipRate(handle, 0)` directamente desde `eboot.bin` con guard de firma/alineación.
  - *Discriminante pausa vs gameplay (`D1`) y contador de presentes calibrado (`L1`)*: **Confirmado CPU/simulación-bound.** Medición calibrada en el mismo punto (`d3d_base+0x49aee0`, error `0.00 FPS` vs `Timeline[1]+0x28` en gameplay, ventanas de 30 s): Gameplay **`46.43 FPS`** (`N=1393`, `Present=1393`) vs Pausa **`59.94 FPS`** (`N=0`, `Present=1799`); las comparativas previas con `GameTime+4` en pausa reflejaban el gate de `Timeline[1]` y las llamadas dobles (`0x009a28ce` / `0x009a28df`), no margen de GPU.
  - *`0x0244ae08` (`50 → 25`) (`D3`)*: **Descartado y revertido.** El A/B en vivo de 30 s dio `45.37 → 45.60 FPS` (`+0.23 FPS`, por debajo del umbral pre-registrado de `+3.0 FPS`).
  - *`Animation Max Distance` / `Fade Distance`*: **Sin equivalente global togglable en Control.** Son registros de reflexión `r::Reflect` (`0x00fdd310` / `0x0120ca23`) sobre offsets por instancia en heap (`[rbx+0x28]` / `[rbx+0xc8]`), no escalares globales por frame.
  - *`Hierarchy LOD:Distance scale` (`0x0243f358`)*: **Descartado y revertido a `1.0` (sin efecto medible dentro de la deriva; liveness por watchpoint de lectura no confirmada).** Escalera A/B/C/A' de 30 s en vivo en *Zona Beta de la Cantera* (`pid=76`): `A (1.0) = 38.17`, `B (0.75) = 37.63`, `C (0.50) = 37.53`, `A' (1.0) = 37.07 FPS` (deriva monótona `-0.367 FPS/ventana`, brote de tirones en `A'` `dt_max=69.91 ms`, `9/1108 >33.33 ms`; descontando pendiente: `B = -0.17 FPS`, `C = +0.10 FPS`; comprobación visual `0.05` omitida por el usuario; consumidor `0x00b910d5` verificado estáticamente leyendo `[0x0243f358]`).
  - *`Dev Menu Restore` (`CUSA11461 01.12`, fpkg backport)*: **NO-GO (cero escrituras en consola; retail sin probar).** La causa raíz es **divergencia de layout** respecto al parche absoluto de `CUSA11454`: `(a)` `0x00a04c30` es `55 48 89 e5 41 56` (incompatible con el cave que re-ejecuta `41 56 53 50 48...`) — **FAIL**, y `0x00a04823` (`call 0x1a55ef0`) / `0x009e3357` (`call 0x1a54800`) tienen 5 B presentes con semántica no verificada; `(b)` `0x00b9c97b` (`cmp byte [rax+0x130], 0`) — **PASS**; `(c)` `0x01bc685c..0x01bc6a65` ocupado (56 bytes distintos no-cero + xref `0x01bc6858`) — **FAIL**; `(d)` `0x02400004` pisa `SceKernelProcessParam` (`"ORBI"`, `0x06508001`) al inicio de `.data` — **FAIL**. **Por qué nuestro XML lista EU como sin probar mientras separa `ControlUS-Orbis.xml` upstream:** las entradas de `illusion` usan direcciones absolutas sin guard (build distinto = corrupción/crash), mientras nuestra entrada usa `mask` + guard de firma/alineación (build distinto = `mask` saltado o `flag=0x40`, degradación segura a `30 FPS ~0.98x`; medido `37.07–51.27 FPS`, esperado `~35–55 FPS`). **Instrucción para el usuario:** Si tras activar el toggle sigues a 30 FPS, tu build no está soportado: **DESACTIVA** el toggle para volver a `1.00x` exacto y repórtalo.
  - *Conclusión (`L3`)*: **Cerrado con 1 toggle (`60 FPS`).** No hay palancas de rendimiento togglables en `eboot.bin`; la simulación y render de Northlight viven en módulos `.prx` (`coregame`/`bonsai`/`renderer`) no parcheables por GoldHEN (`g_PRX=false`).
- **Assassin's Creed Valhalla (`CUSA18534 08.00`):**
  - *Offset absoluto `07.20` (`0x04e0c60a`):* **Descartado.** Desplazado a `0x04e0744a` en `08.00`; portado mediante `mask` anclado de 1 coincidencia.
  - *Censo de palancas (`F1/F2/F2.4`, `575` strings únicos en `8` familias grandes + `13` pequeñas + `Grass`/`Tree`):* **Cerrado con 1 toggle (`60 FPS`, `global/per-frame = 0` en todas).** Sin muro `.prx` (`eboot.bin` contiene el motor), pero los parámetros viven en parsers, descriptores `r::Reflect`/shader o structs por instancia (barrido de escrituras RIP en `638` xrefs; `0xe227d0`/`0xee6f35`/`0x5048948` solo guarda metadata de nombre/hash).
  - *`H-AQ` (`0x07a439e8`, `0x07a439ec`, `0x05307e00`, `0x08fa1730`):* **Descartado con evidencia.** Slots CLI en `.bss` inicializados a `(-1, -1)` en `0x1683d91`; en vivo (`pid=150`) `temporalaadynamicresconservative = 0` (ya desactivado) y `adaptive = -1` (ruta omitida en `0x12061ac`); `0x5307e00` pertenece a descriptores `r::Reflect` en heap (`0x4e373e7`). Limitado por hardware (`31.25–48.00 FPS` medidos).
- **Marvel's Spider-Man (2018) (`CUSA02299 01.19`):**
  - *Gameplay vs Pausa (`F3.0`):* Gameplay **`49.02 FPS`** vs Pausa **`47.97 FPS`** (`0x056e8914`, 30 s) — limitado por hardware/pipeline GPU (`~48 FPS` incluso con simulación pausada).
  - *A/B individuales de distancia/FX:* `#1` (`-0.03 FPS`), `#2` (`-0.30 FPS`), `#3` (`0.00 FPS`), `#5` (`+1.57 FPS`) no alcanzaron `+3.0 FPS` por separado; **combinar los 4 (`F3.2`)** logró **`+7.26 FPS`** (`39.61 → 46.87 FPS`).
  - *`#4 Impostors` (`+0x20`/`+0x24`), `RenderBudgets`, `PedestrianDensity`, DRS:* **Descartados.** Distancias de impostors sobreescritas por zona (`0x19042c1`, `0x1904c53`); `RenderBudgets` son tamaños de memoria; densidad de peatones es por instancia + *content trade*.
- **The Forest (`CUSA12398 01.15`):**
  - *Parches de resolución `720p` (`1280×720`) / `990p` (`1760×990`):* **NO-GO.** Ambos aplican en `ScreenManager` (`0x010f563b`) pero congelan en el frame 1 (`0x01916f18 = 1`) en PS4 Pro.
  - *Unlock 60 FPS base:* **NO-GO (innecesario).** Ya desbloqueado de fábrica (`sceVideoOutSetFlipRate(handle, 0)`, `vSyncCount=0`).
  - *`shadowDistance` (`147→50`), `softVegetation` (`1→0`), `lodBias` (`1.0→0.5`):* **`~0 FPS` / `<=0 FPS`** por techo CPU (`~92%` en un núcleo); `shadowDistance` y `lodBias` pueden parpadear sombras (recomendados **OFF**).
  - *Post-FX (`MotionBlur`, `SSAO`, `Bloom`, `DoF`) solo XML:* **NO-GO sin plugin.** Los scripts C# de Unity viven en `Il2CppUserAssemblies.prx` (`game_patch` tiene `g_PRX=false`); resuelto mediante el plugin compañero `AJ_TheForest_VisualBoost.prx`.

### 🙏 Créditos
- **AJ** — Port, ingeniería inversa, toggles de optimización y empaquetado XML para GoldHEN.
- **illusion** — Parche base `01.09` de 60 FPS para *Miles Morales* y convenciones de `PS-Game-Patch`.
- **Escena PS4** — **GoldHEN**, **PS4 Cheats Manager** y **ps4debug-NG** (`Pharaoh2k`).
- **PRs upstream:** [#417](https://github.com/illusionyy/PS-Game-Patch/pull/417) (*Miles Morales*, sustituye a [#413](https://github.com/illusionyy/PS-Game-Patch/pull/413)), [#418](https://github.com/illusionyy/PS-Game-Patch/pull/418) (*Jump Force*, sustituye a [#414](https://github.com/illusionyy/PS-Game-Patch/pull/414)), [#419](https://github.com/illusionyy/PS-Game-Patch/pull/419) (*Control*, sustituye a [#415](https://github.com/illusionyy/PS-Game-Patch/pull/415)), [#420](https://github.com/illusionyy/PS-Game-Patch/pull/420) (*AC Valhalla*), [#422](https://github.com/illusionyy/PS-Game-Patch/pull/422) (*Spider-Man 2018*) — Abiertos pendientes de revisión (`AJfiles/PS-Game-Patch`). Publicación canónica y actualizaciones: este repositorio.

### ⚖️ Licencia y Aviso
Licencia MIT ([LICENSE](LICENSE)). Uso offline, single-player sobre tu propia copia. Sin garantía.
