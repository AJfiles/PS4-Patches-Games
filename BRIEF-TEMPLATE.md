# Reusable PS4 Patch Porting & Reverse-Engineering Brief Template / Plantilla Reutilizable de Brief (RE y Parches PS4)

🌐 [🇬🇧 English](#-english) | [🇪🇸 Español](#-español)

> **Reference:** Core principles (Lessons 1–16) live in [`METHODOLOGY.md`](METHODOLOGY.md) — not duplicated here. Per-game data lives in [`patches/`](patches/).

---

## 🇬🇧 English

### Environment & Quick-Start Card
- Console: PS4 Pro jailbroken (GoldHEN), FW `9.00`, IP `192.168.20.39`, FTP `2121`, BinLoader `9090`, `ps4debug-NG` `744`.
- Target Game: `<TITLE>` | `<CUSAXXXXX>` (`US`/`EU`/`JP`) | `APP_VER <XX.XX>` | `SYSTEM_VER <X.XX>` (confirm via `0xBDDD0006` + `param.sfo`).
- Dump Source: `pfsmnt` FTP / `pkg` | Engine: `<UE4 / Insomniac / Northlight / Unity / Other>` | Mode: Offline, single-player, user-owned copy.
- Pre-Flight Safety: verify `ps4debug-NG` (`CMD_VERSION`) + `write_journal.jsonl` path, and stage the exact **revert bytes** before every live write.

### S6 — Non-Negotiable Rules
- **NEVER** publish a patch that leaves the game at `2x` or in slow motion.
- **NEVER** trade visible image quality for marginal FPS gains (precedents: JF `ScreenPercentage` `100→50` = blurry image for `+3.65 FPS`; MM DRS marginal). Close with **fewer toggles** and honest limitations rather than degrading visuals.
- **Resolution & mip bias:** ruled out upfront as a first option.
- **One hypothesis at a time:** announce every write beforehand → `write_journal.jsonl` + readback (Lessons 4, 7).
- **Bounded feasibility studies:** fixed time budget with hard abort (e.g. Dev Menu: 30 min max).
- **No risky end-of-project `ptrace`/attach:** never risk hanging the process for a cosmetic confirmation at closure.

### Phase 0 — Preparation & S8 Shortcuts (Read-Only)
1. Check existing patches (`illusionyy/PS-Game-Patch`, issues/PRs, forums).
2. Confirm `CMD_VERSION`, `CMD_FW_VERSION` (`900`), and `0xBDDD0006` (`pid`, `TitleID`, `app_ver`). Note: `foreground-app` can return a **homebrew** (`LAPY20009` = Itemzflow) — always verify `TitleID`, not just `pid`.
3. Obtain **already-decrypted ELF** (`eboot.bin` + `.prx` modules) via GoldHEN FTP from `/mnt/sandbox/pfsmnt/<TitleID>-app0-patch0-union/` (**primary path**; LibOrbisPkg / Itemzflow only as fallback). Ghidra base `0x00400000` (no ASLR).
4. **PowerShell globbing trap:** `.pkg` filenames with `[brackets]` or `(parens)` break PowerShell globbing — copy to a simple filename before extracting, and verify the `.pkg` hash before trusting patterns.
5. Record ELF SHA-256 & size, and check real `param.sfo` (`APP_VER`, `SYSTEM_VER` — e.g. MM was `7.50`, not the `5.05` web tag).
6. **Rest Mode caveat:** jailbroken consoles may reboot on Rest Mode (environment limit, not the patch). Discriminant is `pid_before == pid_after`; a success flag alone cannot distinguish resume from cold boot.
7. Identify the **engine** before choosing a method (Lesson 2).

### S1 — Lever Triage Table (Classify Before Any A/B)
Mandatory map columns: `address | value | consumer RIP | per-frame? | class`.

| Class | Real Example | XML-togglable? |
| :--- | :--- | :--- |
| Global scalar in `eboot.bin` read every frame | MM: `HibernateInstDrawDistance` `1280→640 m`, `HibernateInstOffScrDrawDistance` `300→150 m`, `MaxVFXGPUParticles` `32768→16384`, `AmbientAnimationFadeDistance` `128→64 m`, `MotionBlurEnable=0`. Control: `Streaming:Max StaticObject instantiations/frame` `0x0244ae08=50` (RIP `0x00a7a815`), `Hierarchy LOD:Distance scale` `0x0243f358=1.0` (RIP `0x00b910d5`). | **YES** |
| Per-instance heap offset (`[rbx+0x28]`, `[rbx+0xc8]`) | Control: `Animation Max Distance` / `Fade Distance`. | **NO** |
| Reflection registration (`r::Reflect` `0x00fdd310` / `0x0120ca23`) | Control: metadata registration, NOT a per-frame consumer. | **NO** (discard immediately) |
| Value inside `.prx` module (`g_PRX=false` in `game_patch`) | Control: `coregame` / `bonsai` / `renderer` `.prx` limits. **Structural wall**, not lack of searching. | **NO** |
| CVar overwritten by scalability (`sg.*` from `.pak` ini) | JF `r.MotionBlurQuality`: cold constructor patched to `00`, live value still `4` (inert). | **NO** |

### S2 — String Sweep Rules
- Search real **engine naming families** (substrings `"Streaming:"`, `"/frame"`, `"Max "`, case-insensitive) and **single tokens** (`"Animation"`, `"LOD"`, `"Update"`, `"Fade"`, `"Distance"`, `"Budget"`, `"Tick"`).
- **Forbidden:** invented compound names (`"AnimationFade"`, `"UpdateBudget"`). `0` matches on invented names proves nothing.

### S3 — Engine Playbooks
- **UE4 (JF):** UTF-16LE `"t.MaxFPS"` → CVar global pointer → `UEngine::GetMaxFPS` → force `60.0` (reusable across 30-capped UE4 titles). Also check internal enum (`AJ5BattleGameSystem::BeginPlay` `FPSMode=FPS60`) — keep **atomic** with the cap. Canonical judge: `FApp::DeltaTime`. Check if logic is frame-tied (`speed = FPS/60`). Always check CVar **defaults** before building a toggle (`r.DefaultFeature.MotionBlur=0` out of the box).
- **Insomniac (MM / SM2018):** Float cap in `eboot` (`01.14` at same address as `01.09`, `0x039b6804`; SM2018 `01.19` at `0x0179f2a5` — port by semantics, never assume offset). Static `RenderSettings`/`RenderPipeline` + DRS tables: DRS ladder MUST be **strictly decreasing** (equalizing steps crashes at init; `720p` hangs GPU; DRS lock marginal because 60 FPS already sits on `2304x1296`). In SM2018, individual distance/FX toggles stay below `+3.0 FPS` alone (`-0.30..+1.57 FPS`) but **stacking all 4 yields `+7.26 FPS`**. In `game_patch` `<Line Type="mask">`, always use `Offset="+N"` (omitting `+` writes at offset `0`).
- **Northlight (Control):** Cap is NOT in `eboot` — flip rate lives in `d3d_ps4_f.prx` (`d3d_base+0x2c01b`, `mov esi, 1`). Two Timelines with fixed `1/30` at `+0x18`. Solution: guarded one-shot hook from `eboot` via GOT (`[0x0231c650]-0x28750`) + semi-fixed `min(real_dt, 1/30f)`.
- **AnvilNext 2.0 (AC Valhalla):** Flip-rate interval loaded right before `sceVideoOutSetFlipRate` in `eboot.bin` (`mov esi, [r13+0x18]` → `xor esi, esi; nop; nop`). Uses real delta-time (`1x` speed natively); port absolute patches across `AppVer` by anchoring a 1-match `mask` around the call site. No `.prx` wall, but render/LOD/clutter settings live in per-instance descriptors and shader tables (`r::Reflect`) rather than global per-frame scalars (`0` global levers found).
- **Unity / Others:** No precedent yet — declare `"no precedent"` and apply **S1/S2**.

### Phase 1 — Time / Frame Architecture & S4 Measurement Instruments (Read-Only)
1. Locate strings, CVars, config tables, and time constants (`30.0f`, `60.0f`, `1/30`, `1/60`) in the **main loop**.
2. Determine mechanism: **H1** real delta (render cap only) | **H2** fixed step `1/30` (or semi-fixed `min(real_dt, 1/30f)`) | **H3** internal `FPS30`/`FPS60` mode.
3. **S4 — Measurement Instruments (by state):**
   - **Gameplay:** `N_frames / wall` from engine frame counter + **single atomic `proc_read`** of the entire struct (never separate reads; cross-read skew fakes ~1 frame loss; Lesson 8).
   - **Pause:** engine counter may be **gated** (Control `Timeline[1]+0x28` → `dN=0`). Use an un-gated **present counter** (Control `d3d_base+0x49aee0`), **calibrated** against `N/wall` in gameplay (`±1 FPS`) first.
   - **Forbidden as judge:** `1/mean(CPU delta)`. Control `GameTime::Update` has no lower clamp (`2.18 ms = 459 FPS` catch-up) and runs twice per tick (Lesson 9).
   - **Mandatory error bar:** `±1 frame/wall`. Any loss smaller than this bar is **indistinguishable from zero**.
   - **1 s bucket guard (`dN > 0`):** a global `N > 0` guard misses mid-window pauses (`914` frames in `30 s` = `~20 s` active + `~10 s` paused).
   - **Sampling:** counts are over **samples**, not frames; report rate, coverage (`900/1373 = 65.5%`), and duration bias. Any frame **longer** than the poll interval cannot be missed (long-frame census is complete).
   - **Tautology vs real validation:** `residual = 0.000000` is tautological (`speed = Σfed/wall`). Real validation is the **loss budget**: `Σ max(0, dt - clamp) ≈ (speed_real - speed_fixed) × wall`.
   - **Framerate-dependent clamp cost:** `~0.011%` at `40 FPS` vs `1–3%` at `30 Hz` (`dt ≈ 33.3 ms` hits threshold on nearly half of frames).

### Phase 2 — Live Validation & S5 A/B Protocol
- **S5 — Pre-Registered A/B Protocol:**
  - Use a scene that **exercises** the lever (a static interior does not test streaming or LOD).
  - Run an `A → B → C → A'` ladder with drift control: if `|A - A'| > 1.5 FPS`, window is invalid. If the series is **monotonic**, detrend the slope before attributing effect (Control: `A 38.17 / B 37.63 / C 37.53 / A' 37.07` → detrended `B -0.17`, `C +0.10 FPS`).
  - Pre-registered PASS criteria (set **before** looking): `>= +3 FPS` mean AND `dt_max`/buckets not worse AND zero pop-in/missing floor. Fail any → revert and document with numbers.
  - **Judge by the metric the mechanism affects:** a streaming cap smooths hitches (`dt_max`/p95 during traversal), not mean FPS (Lesson 12).
  - Verify functionally that the write is **live** before accepting a null result (JF: user-confirmed blurry image). If unverified, write `"liveness not confirmed"`, not `"discarded"`.

### Phase 3, S7 Cross-Build Portability & S9 Publication
- **S7 — Cross-Build Portability:**
  - `5` replaceable bytes ≠ compatible hook site: compare **stolen bytes** against what the code cave **re-executes** (Control `0x00a04c30`: `55 48 89 e5 41 56` vs cave expecting `41 56 53 50 48` → FAIL; Lesson 13).
  - RW segment start can hold `SceKernelProcessParam` (`"ORBI"`, `0x58`). Place caves & flags in verified padding at the **END** of the segment (Lesson 14).
  - Unguarded absolutes on a different build = code corruption/crash; `mask` + signature guard = **safe** degradation (`flag=0x40` → `30 FPS ~0.98x`). Split XML by region when builds diverge (`CrashTeamRacingEU-Orbis.xml` / `CrashTeamRacingUS-Orbis.xml`).
  - `fpkg backport != retail`: layouts can diverge.
- **S9 — Publication Checklist (see Lessons 11, 15 & 16):**
  - XML: lowercase hex, uppercase `TitleID`, `bytes` without spaces, `mask` with spaces (live `PatternScan` per `<Line>`, writes immediately to first match — prefer `N` distinct 1-match masks; `'?'`/`'??'` compile to `0xff`, so literal `0xff` cannot be expressed in a `mask`), explicit `Offset`, correct `AppElf` (e.g. `codzm.elf` for BO2 `CUSA57548`, not `eboot.bin`).
  - UI metadata (T6 / U4): `Name = "English / Español"`, short, plain text without internal `"/"` (neutral names like `60 FPS` not duplicated); `Note` = 1 user-friendly sentence per language (<= ~160 chars total; `\n` line break confirmed in **GoldHEN Patch Menu**, unconfirmed in PS4 Cheats Manager; emojis like `🎮` render in **GoldHEN Patch Menu** but were not rendered in **PS4 Cheats Manager** (observed), so keep `Name` plain text and all published XMLs (repo + upstream PRs) emoji-free; emojis are fine in GitHub READMEs/releases); `Author` mandatory on every `<Metadata>` (crediting base patch author). Note: renaming `Name` resets ON/OFF state (`hash(Title, Name, AppVer, path, AppElf)`), whereas editing `Note` is free; metadata updates require an identical-bytes gate + hash cascade + console check (`'N Patches / M Patch Lines Applied'`).
  - `patch1.zip`: copy exact `illusion` layout (`patches/build.txt`, `patches/misc/patch_ver.txt`, `patches/patch_built.md`, `patches/xml/CUSAXXXXX.xml`), **zero** game binaries.
  - Release & Repo: UTF-8 API + preflight + exact readback, ASCII titles, verify response `updated_at`, verify remote via `contents API?ref=main` & `git branch -r --contains <sha>` (never trust CDN-cached `raw`).
  - Label every figure `MEASURED` / `DERIVED` / `EXPECTED`, separate measured vs expected range (Control: measured `37.07–51.27` vs expected `~35–55`), and include plain-language fallback: *"if still at 30 FPS after enabling, your build is unsupported: DISABLE the toggle and report it."*
  - Upstream PRs: minimal diff, leave other entries untouched, exact filename (`MarvelsSpider-ManMilesMorales-Orbis.xml`), credits, honest limitations, tester matrix.
  - Upstream forks are optional infrastructure: a fork is only needed to open/update PRs to `illusionyy/PS-Game-Patch`. Deleting a fork auto-closes its open PRs (observed 2026-12-17: `#413–#415`); commits survive in upstream `refs/pull/N`. Keep the fork while PRs are open. Reopen after fork deletion is impossible (`HTTP 422`, measured 2026-12-17): recovery = re-fork + fetch `refs/pull/N/head` (exact SHAs) + new PRs superseding the closed ones (`#417–#419`).

### Code Cave Robustness Checklist (if using an `eboot` → PRX GOT one-shot)
- Verify free padding in the **static ELF file** (`p_filesz`..`aligned_end` for RX cave, `.bss` end for flag) with zero `.text` xrefs.
- **Distinct sentinels:** `0x00` unattempted/gated / `0x01–0x0F` API retries / `0x10` exhausted / `0x20` success (`rax==0`) / `0x40` unsupported build.
- **Guards before dereferencing:** check page alignment (`low12 == 0`) + PRX build signature bytes; reject to `0x40` fail-safe (never call API, never mark `0x20`).
- **ABI & handle safety:** validate `handle != 0 && != -1`, preserve `xmm0` + callee-saved regs + 16-byte stack alignment at `call`.
- **Gate the call site:** place the hook inside the target state (e.g. active gameplay) so intro videos/menus remain untouched.
- **Live proof:** test in **SLEEP (`0x20`) → write → baseline → TRIGGER (`0x00`)** order, plus **negative controls** (mutate signature & alignment) and **forced latent branch** test, with `N > 0` pause guard.

### S10 — Dead-End Catalog
| Game | Discarded Path | Evidence / Root Cause | Report |
| :--- | :--- | :--- | :--- |
| **MM** | DRS lock / static ladder edit / `720p` | Marginal gain (`60 FPS` already on `2304x1296`); equalizing ladder crashes init; `720p` GPU hang. | [`MM-01.14-report.md`](patches/MarvelsSpiderManMilesMorales/MM-01.14-report.md) |
| **JF** | Variable delta flag / `ScreenPercentage 50` / `MotionBlur` | Double dilation on hit-stop/KO; blurry `+3.65 FPS`; `DefaultFeature=0` + `sg.*` overwrites constructor. | [`JF-03.03-report.md`](patches/JumpForce/JF-03.03-report.md) |
| **Control** | Fixed `1/60` / `fliprate_remover.prx` / FPKG / RPC / `0x0244ae08` / `0x0243f358` / `Anim`/`Fade` / Dev Menu | `FPS/60` slow-mo; avoided via GOT; unnecessary/non-persistent; `+0.23 FPS`; null after detrend; per-instance `r::Reflect`; layout divergence NO-GO. | [`Control-01.12-report.md`](patches/Control/Control-01.12-report.md) |
| **AC Valhalla** | `07.20` absolute `0x04e0c60a` / `F1–F2.4` perf-lever census / `H-AQ` (`0x07a439e8`) | Offsets do not port across `AppVer` (`08.00` `0x04e0744a`); `575` unique strings (`638` xrefs) = parsers/`r::Reflect`/profiler only (`global/per-frame=0`); `H-AQ` `conservative=0` default & `adaptive=-1` live. | [`ACV-08.00-report.md`](patches/AssassinsCreedValhalla/ACV-08.00-report.md) |
| **SM2018** | Individual distance/FX A/Bs / `#4 Impostors` / `RenderBudgets` / `Crowd` | Individual A/Bs `-0.30..+1.57 FPS` (need combined stack for `+7.26 FPS`); Impostors overwritten per-zone (`0x19042c1`); `RenderBudgets` = memory sizes; crowd = content trade. | [`SM2018-01.19-report.md`](patches/MarvelsSpiderMan/SM2018-01.19-report.md) |

### S11 — Genre Acceptance Tests
- **Fighting (JF):** full battle ending in KO, normal hit-stop & freeze-frames, synced audio.
- **Action (MM / Control / ACV):** fast traversal, heavy combat, long cutscene, intros/main menu, app suspend (ACV tested by AJ: cold boot, main menus `~60` overlay, gameplay `1x`, sky `48.00 FPS`; intros/cutscenes/fast travel/app suspend untested).
- **Always:** HUD/menus & `~1x` game speed.

### S12 — Deliverables & Real-Cases Annex
Deliverables: cold-verified XML, per-game report, root `README.md` entry (EN+ES) with `Investigated & Discarded`, GitHub release + `patch1.zip`, optional upstream PR.

| Game | Engine | Mechanism | Key Addresses | What Worked | What Didn't | Links |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **Miles Morales** (`CUSA17722 01.14`) | Insomniac | Float cap + `RenderPipeline` | `0x039b6804`, `RenderPipeline` | `60 FPS` + 5 perf toggles | DRS static ladder / `720p` | [README](patches/MarvelsSpiderManMilesMorales/README.md) · [Report](patches/MarvelsSpiderManMilesMorales/MM-01.14-report.md) |
| **Jump Force** (`CUSA11638 03.03`) | UE4 | `t.MaxFPS` + `FPSMode` | `0x021d0a32`, `0x02d9c5db` | Atomic 2-line `60 FPS` (`1x`) | Variable delta / `ScreenPercentage` / `MotionBlur` | [README](patches/JumpForce/README.md) · [Report](patches/JumpForce/JF-03.03-report.md) |
| **Control** (`CUSA11461 01.12`) | Northlight | `eboot→d3d` GOT + `min(dt,1/30)` | `0x00df88dd`, `0x00df8d54`, `0x0207dc00`, `0x0247ac00` | Self-contained 3-line `60 FPS` (`1x`) | Fixed `1/60` / `.prx` CVars / `LOD` / Dev Menu | [README](patches/Control/README.md) · [Report](patches/Control/Control-01.12-report.md) |
| **AC Valhalla** (`CUSA18534 08.00`) | AnvilNext 2.0 | `sceVideoOutSetFlipRate` arg `0` (`mask`) | `0x04e0744a`, `0x08fa52f0` | 1-line `60 FPS` (`1x`, `32.47–48.00 FPS`) | `07.20` `0x04e0c60a` / parsers, `r::Reflect`, profiler, `DRS-TAA` (no global scalars) | [README](patches/AssassinsCreedValhalla/README.md) · [Report](patches/AssassinsCreedValhalla/ACV-08.00-report.md) |
| **SM2018** (`CUSA02299 01.19`) | Insomniac | `RenderSettings` (`0x059dde10`) + `60 FPS` (`illusion`) | `0x01a03be8..c11`, `0x03135af0`, `0x056e8914` | 4 stacked `mask` toggles (`+7.26 FPS`) + `60 FPS` | Individual A/Bs (`-0.30..+1.57`) / `#4 Impostors` / `RenderBudgets` | [README](patches/MarvelsSpiderMan/README.md) · [Report](patches/MarvelsSpiderMan/SM2018-01.19-report.md) |
| **The Forest** (`CUSA12398 01.15`) | Unity IL2CPP v23 | Hybrid XML + `AJ_TheForest_VisualBoost.prx` (`eboot` NOP-pad flags + PRX prologue-checked writes) + filtered FOV cave | `0x0060cc93`, `0x005746bc`, `0x017b4020`, `0x005163c0..0x00589c20` | Post-FX (`All`/`MB`/`SSAO`/`Bloom`/`DoF`) + `Low ShadowRes` (`+1.70`) + `FOV 90/120` (`49.92 → 62.37 FPS`, `1.0000x`) | `720p`/`990p` (freeze frame 1) / `shadowDist` / `softVeg` / `lodBias` (`~0 FPS`) | [README](patches/TheForest/README.md) · [Report](patches/TheForest/evidence/TF-report.md) |

**Tester Matrix Template (copy into each game README & release):**
`| TitleID / Region | AppVer | Console | Dump Type | Status | Tester |`

### S13 — Maintenance & Future Updates
- **Repository layout convention:** Every game lives under **`patches/<Game>/`** (with its XML, README, INSTALL, manifest, and `evidence/`). Optional companion `.prx` plugin source & binary live inside **`patches/<Game>/plugin/`**. Never create top-level `games/` or `plugins/` folders.
- **Release assets rule (minimal):** Upload **only** `CUSAXXXXX.xml` (+ `<Plugin>.prx` if hybrid) + `patch1.zip` (XML-only `illusion` layout for PS4 Cheats Manager). Keep docs (`README.md`, `INSTALL.md`, snippets) in the repo and inline the install block inside the release body.
- **Release notes standard (short bilingual EN/ES, ASCII title):** ~5–7 lines per language: what it does (+ headline FPS), requirements, 3-line install (include `plugins.ini` block if hybrid), 1-line fallback (for unlocks: if still at 30 FPS, disable and report), and an **absolute URL** to `https://github.com/AJfiles/PS4-Patches-Games/blob/main/patches/<Game>/README.md`. Put full toggle tables, measured logs, limitations, credits, and asset hashes in `patches/<Game>/README.md` (not duplicated in the release body; GitHub shows SHA-256 per asset).
- **Root `README.md` standard:** Short 1–2 line summary per game + relative link to `patches/<Game>/README.md` + release link (keep Requirements/Install/Activation, Investigated & Discarded, Credits, License).
- **New `AppVer` / Region:** re-verify `1` exact `mask` match on the new decrypted ELF (never assume offsets). If builds diverge, split XML by region (S7).
- **Release bump:** increment `PatchVer` (`1.0 → 1.0.1`), regenerate `patch1.zip` (`illusion` layout), update full SHA-256s in `patches/<Game>/README.md` only. Keep the release body short (summary + absolute link); GitHub shows per-asset SHA-256 automatically (UTF-8 API + `updated_at` check, Lessons 11 & 15), and mark prior release superseded if applicable.
- **New game closure:** add **1 row** to **S10** and **S12** linking to `patches/<Game>/` (single source of truth).

---

## 🇪🇸 Español

> **Referencia:** Los principios base (Lecciones 1–16) viven en [`METHODOLOGY.md`](METHODOLOGY.md) — no se duplican aquí. Los datos por juego viven en [`patches/`](patches/).

### Entorno y Ficha Rápida
- Consola: PS4 Pro con jailbreak (GoldHEN), FW `9.00`, IP `192.168.20.39`, FTP `2121`, BinLoader `9090`, `ps4debug-NG` `744`.
- Juego objetivo: `<TÍTULO>` | `<CUSAXXXXX>` (`US`/`EU`/`JP`) | `APP_VER <XX.XX>` | `SYSTEM_VER <X.XX>` (confirmar vía `0xBDDD0006` + `param.sfo`).
- Origen del dump: `pfsmnt` FTP / `pkg` | Motor: `<UE4 / Insomniac / Northlight / Unity / Otro>` | Modo: Offline, single-player, copia propia.
- Pre-flight: verificar `ps4debug-NG` (`CMD_VERSION`) + ruta `write_journal.jsonl` y tener listos los **bytes de reversión** antes de cada escritura en vivo.

### S6 — Reglas No Negociables
- **NUNCA** publicar un parche que deje el juego a `2x` o en cámara lenta.
- **NUNCA** cambiar calidad visible por ganancias marginales (precedentes: JF `ScreenPercentage` `100→50` = imagen borrosa por `+3.65 FPS`; MM DRS marginal). Se cierra con **menos toggles** y limitaciones honestas antes que degradar imagen.
- **Resolución y mip bias:** descartados de entrada como primera opción.
- **Una hipótesis a la vez:** aviso antes de cada escritura → `write_journal.jsonl` + readback (Lecciones 4, 7).
- **Estudios de viabilidad acotados:** presupuesto fijo con aborto duro (ej. Dev Menu: 30 min máx).
- **Sin `ptrace`/attach arriesgado al cierre:** no arriesgar colgar el proceso al final por una confirmación cosmética.

### Fase 0 — Preparación y Atajos S8 (Solo Lectura)
1. Revisar parches existentes (`illusionyy/PS-Game-Patch`, issues/PRs, foros).
2. Confirmar `CMD_VERSION`, `CMD_FW_VERSION` (`900`) y `0xBDDD0006` (`pid`, `TitleID`, `app_ver`). Ojo: `foreground-app` puede devolver un **homebrew** (`LAPY20009` = Itemzflow) — verificar siempre `TitleID`, no solo `pid`.
3. Obtener **ELF ya descifrado** (`eboot.bin` + `.prx`) por FTP de GoldHEN en `/mnt/sandbox/pfsmnt/<TitleID>-app0-patch0-union/` (**ruta primaria**; LibOrbisPkg / Itemzflow solo si falla). Base Ghidra `0x00400000` (sin ASLR).
4. **Trampa de PowerShell:** nombres `.pkg` con `[corchetes]` o `(paréntesis)` rompen el globbing — copiar a nombre simple antes de extraer y verificar el hash del `.pkg` antes de confiar en patrones.
5. Registrar SHA-256/tamaño y revisar `param.sfo` real (`APP_VER`, `SYSTEM_VER` — en MM era `7.50`, no el `5.05` de la etiqueta web).
6. **Nota de Modo Reposo:** en entorno jailbreak puede reiniciar la consola (limitación de entorno, no del parche). El discriminante es `pid_before == pid_after`; un flag de éxito no distingue reanudación de arranque en frío.
7. Identificar el **motor** antes de elegir el método (Lección 2).

### S1 — Tabla de Triaje de Palancas (Clasificar Antes de Cualquier A/B)
Columnas obligatorias en el mapa: `dirección | valor | RIP consumidor | ¿cada frame? | clase`.

| Clase | Ejemplo Real | ¿XML-togglable? |
| :--- | :--- | :--- |
| Escalar global en `eboot.bin` consumido cada frame | MM: `HibernateInstDrawDistance` `1280→640 m`, `HibernateInstOffScrDrawDistance` `300→150 m`, `MaxVFXGPUParticles` `32768→16384`, `AmbientAnimationFadeDistance` `128→64 m`, `MotionBlurEnable=0`. Control: `Streaming:Max StaticObject instantiations/frame` `0x0244ae08=50` (RIP `0x00a7a815`), `Hierarchy LOD:Distance scale` `0x0243f358=1.0` (RIP `0x00b910d5`). | **SÍ** |
| Offset por instancia en heap (`[rbx+0x28]`, `[rbx+0xc8]`) | Control: `Animation Max Distance` / `Fade Distance`. | **NO** |
| Registro de reflexión (`r::Reflect` `0x00fdd310` / `0x0120ca23`) | Control: metadata de reflexión, NO consumidor por frame. | **NO** (descartar de entrada) |
| Valor en módulo `.prx` (`g_PRX=false` en `game_patch`) | Control: límites en `coregame` / `bonsai` / `renderer`. **Muro estructural**, no falta de búsqueda. | **NO** |
| CVar pisado por escalabilidad (`sg.*` desde ini del `.pak`) | JF `r.MotionBlurQuality`: constructor en frío a `00`, valor vivo sigue en `4` (inerte). | **NO** |

### S2 — Barrido de Strings Correcto
- Buscar la **familia de nomenclatura real** del motor (subcadenas `"Streaming:"`, `"/frame"`, `"Max "`, case-insensitive) y **tokens sueltos** (`"Animation"`, `"LOD"`, `"Update"`, `"Fade"`, `"Distance"`, `"Budget"`, `"Tick"`).
- **Prohibido:** buscar nombres compuestos inventados (`"AnimationFade"`, `"UpdateBudget"`). `0` coincidencias con nombres inventados no descarta nada.

### S3 — Playbooks por Motor
- **UE4 (JF):** string UTF-16LE `"t.MaxFPS"` → puntero global del CVar → `UEngine::GetMaxFPS` → forzar `60.0` (reutilizable en cualquier UE4 capado a 30). Buscar enum interno (`AJ5BattleGameSystem::BeginPlay` `FPSMode=FPS60`) y hacerlo **atómico** con el cap. Juez canónico: `FApp::DeltaTime`. Comprobar si la lógica va atada a frame (`speed = FPS/60`). Verificar **defaults** antes de hacer toggle (`r.DefaultFeature.MotionBlur=0` de fábrica).
- **Insomniac (MM / SM2018):** cap float en `eboot` (`01.14` en la misma dirección que `01.09`, `0x039b6804`; SM2018 `01.19` en `0x0179f2a5` — portar por semántica, no asumir offset). Tablas estáticas `RenderSettings`/`RenderPipeline` + DRS: la escalera DRS debe ser **estrictamente decreciente** (igualar escalones crashea en init; `720p` cuelga la GPU; DRS lock marginal porque a 60 FPS ya está en `2304x1296`). En SM2018, los toggles de distancia/FX individuales no llegan a `+3.0 FPS` (`-0.30..+1.57 FPS`), pero **combinar los 4 logra `+7.26 FPS`**. En `game_patch` `<Line Type="mask">`, usar siempre `Offset="+N"` (omitir `+` escribe en offset `0`).
- **Northlight (Control):** el cap NO está en `eboot` — el flip rate vive en `d3d_ps4_f.prx` (`d3d_base+0x2c01b`, `mov esi, 1`). Dos Timelines con paso fijo `1/30` en `+0x18`. Solución: hook one-shot desde `eboot` vía GOT (`[0x0231c650]-0x28750`) + paso semi-fijo `min(real_dt, 1/30f)`.
- **AnvilNext 2.0 (AC Valhalla):** intervalo de flip rate cargado justo antes de `sceVideoOutSetFlipRate` en `eboot.bin` (`mov esi, [r13+0x18]` → `xor esi, esi; nop; nop`). Usa delta real (velocidad `1x` nativa); portar parches absolutos entre `AppVer` anclando un `mask` de 1 coincidencia. Sin muro `.prx`, pero los ajustes de render/LOD/clutter viven en descriptores por instancia y tablas de shader (`r::Reflect`), no en escalares globales por frame (`0` palancas globales).
- **Unity / Otros:** sin caso propio todavía — declarar `"sin precedente"` y aplicar **S1/S2**.

### Fase 1 — Arquitectura de Tiempo y S4 Instrumentos de Medida (Solo Lectura)
1. Localizar strings, CVars, tablas de config y constantes de tiempo (`30.0f`, `60.0f`, `1/30`, `1/60`) en el **bucle principal**.
2. Determinar mecanismo: **H1** delta real (solo cap de render) | **H2** paso fijo `1/30` (o semi-fijo `min(real_dt, 1/30f)`) | **H3** modo interno `FPS30`/`FPS60`.
3. **S4 — Instrumentos de Medida (según estado):**
   - **Gameplay:** `N_frames / wall` del contador de frames del motor + **una lectura `proc_read` atómica** del struct completo (nunca campos sueltos; el desfase simula pérdidas de ~1 frame; Lección 8).
   - **Pausa:** el contador del motor puede **gatearse** (Control `Timeline[1]+0x28` → `dN=0`). Usar un contador de **presentes** no gateado (Control `d3d_base+0x49aee0`), **calibrado** antes contra `N/wall` en gameplay (`±1 FPS`).
   - **Prohibido como juez:** `1/mean(delta de CPU)`. Control `GameTime::Update` sin clamp inferior (`2.18 ms = 459 FPS` catch-up) y llamado 2 veces por tick (Lección 9).
   - **Barra de error obligatoria:** `±1 frame/wall`. Una pérdida menor es **indistinguible de cero**.
   - **Guard por buckets de 1 s (`dN > 0`):** el guard global `N > 0` no detecta pausas a mitad de ventana (`914` frames en `30 s` = `~20 s` activos + `~10 s` en pausa).
   - **Muestreo:** los counts son sobre **muestras**, no frames; declarar tasa, cobertura (`900/1373 = 65.5%`) y sesgo por duración. Un frame **más largo** que el intervalo de poll no puede perderse (censo completo de frames largos).
   - **Tautología vs validación real:** `residuo = 0.000000` es tautológico (`speed = Σfed/wall`). La validación real es el **presupuesto de pérdida**: `Σ max(0, dt - clamp) ≈ (speed_real - speed_fixed) × wall`.
   - **Coste del clamp dependiente del framerate:** `~0.011%` a `40 FPS` vs `1–3%` a `30 Hz` (`dt ≈ 33.3 ms` roza el umbral en casi la mitad de los frames).

### Fase 2 — Validación en Vivo y S5 Protocolo A/B
- **S5 — Protocolo A/B Pre-Registrado:**
  - Escena que **ejercite** la palanca (un interior quieto no prueba streaming ni LOD).
  - Escalera `A → B → C → A'` con control de deriva: si `|A - A'| > 1.5 FPS`, inválido. Si la serie es **monótona**, descontar la pendiente antes de atribuir efecto (Control: `A 38.17 / B 37.63 / C 37.53 / A' 37.07` → `B -0.17`, `C +0.10 FPS` tras detrend).
  - Criterio fijado **antes** de mirar: `>= +3 FPS` de media Y sin empeorar `dt_max`/buckets Y sin pop-in/suelo ausente. Fallo en uno → revertir y documentar con números.
  - **Juzgar por la métrica que el mecanismo afecta:** un cap de streaming suaviza tirones (`dt_max`/p95 en travesía), no sube la media (Lección 12).
  - Verificar funcionalmente que el write está **vivo** antes de aceptar un nulo (JF: imagen borrosa confirmada por el usuario). Si no se confirma, escribir `"liveness no confirmada"`, no `"descartado"`.

### Fase 3, S7 Portabilidad entre Builds y S9 Publicación
- **S7 — Portabilidad entre Builds:**
  - `5` bytes sustituibles ≠ sitio compatible: comparar bytes **robados** con los que el cave **re-ejecuta** (Control `0x00a04c30`: `55 48 89 e5 41 56` vs cave `41 56 53 50 48` → FAIL; Lección 13).
  - El inicio del RW puede ser `SceKernelProcessParam` (`"ORBI"`, `0x58`). Cave y flag **siempre** en padding verificado del **final** del segmento (Lección 14).
  - Absolutos sin guard en build distinto = corrupción/crash; `mask` + guard de firma = degradación **segura** (`flag=0x40` → `30 FPS ~0.98x`). Separar XML por región cuando divergen (`CrashTeamRacingEU-Orbis.xml` / `CrashTeamRacingUS-Orbis.xml`).
  - `fpkg backport != retail`: el layout puede diferir.
- **S9 — Checklist de Publicación (ver Lecciones 11, 15 y 16):**
  - XML: hex minúsculas, `TitleID` mayúsculas, `bytes` sin espacios, `mask` con espacios (`PatternScan` en vivo por `<Line>`, escribe al instante en la primera coincidencia — preferir `N` masks distintos de `1` coincidencia; `'?'`/`'??'` compilan a `0xff`, un `0xff` literal no puede expresarse en un `mask`), `Offset` definido, `AppElf` correcto (ej. `codzm.elf` en BO2 `CUSA57548`, no `eboot.bin`).
  - Metadatos UI (T6 / U4): `Name = "English / Español"`, corto, texto plano sin `"/"` interno (neutros como `60 FPS` no se duplican); `Note` = 1 frase llana por idioma (<= ~160 caracteres totales; salto de línea `\n` confirmado en **GoldHEN Patch Menu**, sin confirmar en PS4 Cheats Manager; emojis como `🎮` se ven en **GoldHEN Patch Menu** pero no se vieron en **PS4 Cheats Manager** (observado), así que mantener `Name` en texto plano y todos los XML publicados (repo + PRs upstream) sin emojis; los emojis sí valen en READMEs/releases de GitHub); `Author` obligatorio en cada `<Metadata>` (con crédito al autor base). Nota: renombrar `Name` resetea el estado ON/OFF (`hash(Title, Name, AppVer, ruta, AppElf)`), mientras editar `Note` es gratis; los cambios de metadatos requieren puerta de bytes idénticos + cascada de hashes + check en consola (`'N Patches / M Patch Lines Applied'`).
  - `patch1.zip`: copiar layout real de `illusion` (`patches/build.txt`, `patches/misc/patch_ver.txt`, `patches/patch_built.md`, `patches/xml/CUSAXXXXX.xml`), **cero** binarios del juego.
  - Release y Repo: API UTF-8 + preflight + readback exacto, títulos en ASCII, verificar `updated_at` de respuesta, verificar remoto vía `contents API?ref=main` y `git branch -r --contains <sha>` (nunca fiarse de `raw` cacheado).
  - Etiquetar cada cifra `MEDIDO` / `DERIVADO` / `ESPERADO`, separar rango medido vs esperado (Control: medido `37.07–51.27` vs esperado `~35–55`), e incluir instrucción llana: *"si tras activar sigues a 30 FPS, tu build no está soportado: DESACTIVA el toggle y repórtalo."*
  - PRs upstream: diff mínimo, entradas ajenas intactas, nombre exacto (`MarvelsSpider-ManMilesMorales-Orbis.xml`), créditos, limitaciones honestas, matriz de testers.
  - Los forks upstream son infraestructura opcional: solo hacen falta para abrir/actualizar PRs a `illusionyy/PS-Game-Patch`. Eliminar un fork cierra automáticamente sus PRs abiertos (observado 2026-12-17: `#413–#415`); los commits sobreviven en `refs/pull/N` del upstream. Mantén el fork mientras haya PRs abiertos. Reabrir tras borrar el fork es imposible (`HTTP 422`, medido 2026-12-17): recuperación = re-fork + fetch `refs/pull/N/head` (SHAs exactos) + PRs nuevos que sustituyan a los cerrados (`#417–#419`).

### Checklist de Robustez para Code Caves (`eboot` → PRX GOT one-shot)
- Verificar padding libre en el **fichero ELF estático** (`p_filesz`..`aligned_end` para cave RX, fin de `.bss` para el flag) sin xrefs desde `.text`.
- **Centinelas distintos:** `0x00` sin intentar/gateado / `0x01–0x0F` reintentos API / `0x10` agotado / `0x20` éxito (`rax==0`) / `0x40` build no soportado.
- **Guards antes de dereferenciar:** alineación a página (`low12 == 0`) + firma de build del PRX; rechazar a `0x40` fail-safe (nunca llamar API ni marcar `0x20`).
- **Seguridad ABI y handle:** validar `handle != 0 && != -1`, preservar `xmm0`, registros callee-saved y alineación de pila de 16 B en el `call`.
- **Gatear el call site:** colocar el hook en el estado objetivo (gameplay activo) para no disparar en intros/menús.
- **Prueba en vivo:** orden **DORMITAR (`0x20`) → escribir → baseline → DISPARAR (`0x00`)**, más **controles negativos** (mutar firma y alineación) y **prueba de rama latente forzada**, con guard de pausa `N > 0`.

### S10 — Catálogo de Caminos Muertos
| Juego | Camino Descartado | Evidencia / Causa Raíz | Informe |
| :--- | :--- | :--- | :--- |
| **MM** | DRS lock / escalera estática / `720p` | Ganancia marginal (`60 FPS` ya en `2304x1296`); igualar escalera crashea init; `720p` cuelga GPU. | [`MM-01.14-report.md`](patches/MarvelsSpiderManMilesMorales/MM-01.14-report.md) |
| **JF** | Flag delta variable / `ScreenPercentage 50` / `MotionBlur` | Doble dilatación hit-stop/KO; borroso `+3.65 FPS`; `DefaultFeature=0` + `sg.*` pisa constructor. | [`JF-03.03-report.md`](patches/JumpForce/JF-03.03-report.md) |
| **Control** | Paso `1/60` / `fliprate_remover.prx` / FPKG / RPC / `0x0244ae08` / `0x0243f358` / `Anim`/`Fade` / Dev Menu | Cámara lenta `FPS/60`; evitado vía GOT; innecesario/no persiste; `+0.23 FPS`; nulo tras detrend; `r::Reflect` por instancia; NO-GO por divergencia de layout. | [`Control-01.12-report.md`](patches/Control/Control-01.12-report.md) |
| **AC Valhalla** | Absoluto `07.20` `0x04e0c60a` / censo `F1–F2.4` / `H-AQ` (`0x07a439e8`) | Los offsets no portan entre `AppVer` (`08.00` `0x04e0744a`); `575` strings únicos (`638` xrefs) = parsers/`r::Reflect`/profiler (`global/per-frame=0`); `H-AQ` `conservative=0` y `adaptive=-1` en vivo. | [`ACV-08.00-report.md`](patches/AssassinsCreedValhalla/ACV-08.00-report.md) |
| **SM2018** | A/B individuales / `#4 Impostors` / `RenderBudgets` / `Crowd` | A/B individuales `-0.30..+1.57 FPS` (requiere stack de los 4 para `+7.26 FPS`); Impostors sobreescritos por zona (`0x19042c1`); `RenderBudgets` = tamaños de memoria; crowd = *content trade*. | [`SM2018-01.19-report.md`](patches/MarvelsSpiderMan/SM2018-01.19-report.md) |

### S11 — Tests de Aceptación por Género
- **Lucha (JF):** batalla completa terminada por KO, hit-stop y freeze-frames normales, audio sincronizado.
- **Acción (MM / Control / ACV):** travesía rápida, combate, cinemática larga, intros/menú principal, suspensión de app (ACV probado por AJ: frío, menús principales `~60` overlay, gameplay `1x`, cielo `48.00 FPS`; intros/cinemáticas/viaje rápido/suspensión sin probar).
- **Siempre:** HUD/menús y velocidad `~1x`.

### S12 — Entregables y Anexo de Casos Reales
Entregables: XML verificado en frío, informe por juego, entrada en `README.md` raíz (EN+ES) con `Investigado y Descartado`, release + `patch1.zip`, PR upstream opcional.

| Juego | Motor | Mecanismo | Direcciones Clave | Qué Funcionó | Qué No | Enlaces |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **Miles Morales** (`CUSA17722 01.14`) | Insomniac | Cap float + `RenderPipeline` | `0x039b6804`, `RenderPipeline` | `60 FPS` + 5 toggles perf | Escalera DRS / `720p` | [README](patches/MarvelsSpiderManMilesMorales/README.md) · [Informe](patches/MarvelsSpiderManMilesMorales/MM-01.14-report.md) |
| **Jump Force** (`CUSA11638 03.03`) | UE4 | `t.MaxFPS` + `FPSMode` | `0x021d0a32`, `0x02d9c5db` | Atómico 2 líneas `60 FPS` (`1x`) | Delta variable / `ScreenPercentage` / `MotionBlur` | [README](patches/JumpForce/README.md) · [Informe](patches/JumpForce/JF-03.03-report.md) |
| **Control** (`CUSA11461 01.12`) | Northlight | `eboot→d3d` GOT + `min(dt,1/30)` | `0x00df88dd`, `0x00df8d54`, `0x0207dc00`, `0x0247ac00` | Autocontenido 3 líneas `60 FPS` (`1x`) | Paso `1/60` / CVars `.prx` / `LOD` / Dev Menu | [README](patches/Control/README.md) · [Informe](patches/Control/Control-01.12-report.md) |
| **AC Valhalla** (`CUSA18534 08.00`) | AnvilNext 2.0 | `sceVideoOutSetFlipRate` arg `0` (`mask`) | `0x04e0744a`, `0x08fa52f0` | 1 línea `60 FPS` (`1x`, `32.47–48.00 FPS`) | Absoluto `07.20` `0x04e0c60a` / parsers, `r::Reflect`, profiler, `DRS-TAA` (sin escalares globales) | [README](patches/AssassinsCreedValhalla/README.md) · [Informe](patches/AssassinsCreedValhalla/ACV-08.00-report.md) |
| **SM2018** (`CUSA02299 01.19`) | Insomniac | `RenderSettings` (`0x059dde10`) + `60 FPS` (`illusion`) | `0x01a03be8..c11`, `0x03135af0`, `0x056e8914` | 4 toggles `mask` combinados (`+7.26 FPS`) + `60 FPS` | A/B individuales (`-0.30..+1.57`) / `#4 Impostors` / `RenderBudgets` | [README](patches/MarvelsSpiderMan/README.md) · [Informe](patches/MarvelsSpiderMan/SM2018-01.19-report.md) |
| **The Forest** (`CUSA12398 01.15`) | Unity IL2CPP v23 | Híbrido XML + `AJ_TheForest_VisualBoost.prx` (flags NOP-pad + prólogos) + cave FOV filtrado | `0x0060cc93`, `0x005746bc`, `0x017b4020`, `0x005163c0..0x00589c20` | Post-FX (`All`/`MB`/`SSAO`/`Bloom`/`DoF`) + `Low ShadowRes` (`+1.70`) + `FOV 90/120` (`49.92 → 62.37 FPS`, `1.0000x`) | `720p`/`990p` (congelan frame 1) / `shadowDist` / `softVeg` / `lodBias` (`~0 FPS`) | [README](patches/TheForest/README.md) · [Informe](patches/TheForest/evidence/TF-report.md) |

**Plantilla de Matriz de Testers (copiar en cada README y release):**
`| TitleID / Región | AppVer | Consola | Tipo de Dump | Estado | Tester |`

### S13 — Mantenimiento y Actualizaciones Futuras
- **Convención de estructura del repo:** Cada juego vive bajo **`patches/<Juego>/`** (XML, README, INSTALL, manifest y `evidence/`). Si tiene plugin `.prx` compañero, su código y binario viven en **`patches/<Juego>/plugin/`**. No crear carpetas raíz `games/` ni `plugins/`.
- **Regla de assets de release (mínimos):** Subir **solo** `CUSAXXXXX.xml` (+ `<Plugin>.prx` si es híbrido) + `patch1.zip` (solo XML con layout `illusion` para Cheats Manager). La documentación (`README.md`, `INSTALL.md`, snippets) queda en el repo y las instrucciones van inline en el cuerpo del release.
- **Estándar de release notes (resumen corto EN/ES, título ASCII):** ~5–7 líneas por idioma: qué hace (+ FPS principal), requisitos, instalación en 3 líneas (bloque `plugins.ini` si es híbrido), fallback de 1 línea (para unlocks: si sigue a 30 FPS, desactiva y reporta) y **URL absoluta** a `https://github.com/AJfiles/PS4-Patches-Games/blob/main/patches/<Juego>/README.md`. Las tablas completas, mediciones, limitaciones, créditos y hashes van en `patches/<Juego>/README.md` (no duplicarlos en el release; GitHub ya muestra SHA-256 por asset).
- **Estándar de `README.md` raíz:** Resumen corto de 1–2 líneas por juego + enlace relativo a `patches/<Juego>/README.md` + enlace al release (mantener Requisitos/Instalación/Activación, Investigado y Descartado, Créditos y Licencia).
- **Nuevo `AppVer` / Región:** re-verificar `1` coincidencia exacta del `mask` en el nuevo ELF descifrado (nunca asumir offsets). Si los builds divergen, separar XML por región (S7).
- **Nueva versión de release:** subir `PatchVer` (`1.0 → 1.0.1`), regenerar `patch1.zip` (layout `illusion`), actualiza los SHA-256 completos solo en `patches/<Juego>/README.md`. Mantén el cuerpo del release corto (resumen + enlace absoluto); GitHub muestra el SHA-256 de cada asset automáticamente (API UTF-8 + check `updated_at`, Lecciones 11 y 15), y marca el release previo como *superseded* si aplica.
- **Cierre de nuevo juego:** añadir **1 fila** en **S10** y **S12** enlazando a `patches/<Juego>/` (fuente única de verdad).
