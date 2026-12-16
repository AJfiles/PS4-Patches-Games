# Reusable PS4 Patch Porting & Reverse-Engineering Brief Template

## Environment
- Console: PS4 Pro jailbroken (GoldHEN), FW `9.00`, IP `192.168.20.39`, FTP `2121`, BinLoader `9090`, `ps4debug-NG` `744`.
- Target Game: `<TITLE>`, `<CUSAXXXXX>`, `<APP_VER>` (confirm via `0xBDDD0006` + `param.sfo`).
- Mode: Offline, single-player, user-owned copy.

## Phase 0 — Preparation (Read-Only)
1. Check existing patches (`illusionyy/PS-Game-Patch`, issues/PRs, forums).
2. Confirm `CMD_VERSION`, `CMD_FW_VERSION` (`900`), and `0xBDDD0006` (`pid`, `TitleID`, `app_ver`).
3. Obtain decrypted ELF (`eboot.bin` + any `.prx` engine modules from `/mnt/sandbox/pfsmnt/<TitleID>-app0-patch0-union/`), record SHA-256 & size, and check `param.sfo` (`APP_VER`, `SYSTEM_VER`).
4. Identify the **engine** before choosing a method (UE4 ≠ Insomniac ≠ Northlight ≠ Unity).

## Phase 1 — Time / Frame Architecture (Read-Only)
1. Locate strings, CVars, config tables, and time constants (`30.0f`, `60.0f`, `1/30`, `1/60`) in the **main loop** (filter out irrelevant subsystems).
2. Identify the mechanism:
   - **H1:** Logic uses real delta → only render cap needed.
   - **H2:** Fixed step per frame (`1/30`) → update that step.
   - **H3:** Internal mode/enum (`FPS30`/`FPS60`) → switch to native 60 FPS mode.
3. Use short-lived `DR0–DR3` read watchpoints only in calm/paused scenes (`attach → set → 1-3 hits → clear → detach`).
4. Locate the engine's real frame delta variable for objective `FPS_mean = 1/mean(DeltaTime)` measurement.

## Phase 2 — Live Validation (One Hypothesis at a Time)
- Announce every write beforehand; record in `write_journal.jsonl` with readback.
- Verify: `1x` speed (animations, physics, hit-stop/KO, audio sync), HUD/menus, and objective 30s `@ 10 Hz` FPS measurements.
- Never stack blind compensating writes; revert on regression.

## Phase 3 — Persistence & Publication
- Never put heap addresses in XML; patch static initializers or code consumers with **unique** `mask` patterns (`1` match).
- Atomic multi-line toggles when required together; independent toggles for optional extras.
- Cold-boot verify with read-only RAM checks (`0xBDDD0006` + code bytes + runtime values).
- Publish to `AJfiles/PS4-Patches-Games` (per-game folder, release with loose XML + `patch1.zip` in `illusion` layout, bilingual EN/ES README & release notes, honest limitations & tester matrix).


### Code Cave Robustness Checklist (if using an eboot -> PRX GOT one-shot)
- Verify free padding in the **static ELF file** (`p_filesz`..`aligned_end` for RX cave, `.bss` end for flag) with zero `.text` xrefs.
- **Distinct sentinels:** `0x00` unattempted / `0x01–0x0F` API retries / `0x10` exhausted / `0x20` success (`rax==0`) / `0x40` unsupported build.
- **Guards before dereferencing:** check page alignment (`low12 == 0`) + PRX build signature bytes; reject to `0x40` fail-safe (never call API, never mark `0x20`).
- **ABI & handle safety:** validate `handle != 0 && != -1`, preserve `xmm0` + callee-saved regs + 16-byte stack alignment at `call`.
- **Live proof:** test in **SLEEP (`0x20`) → write → baseline → TRIGGER (`0x00`)** order, plus **negative controls** (mutate signature & alignment) and **forced latent branch** test, with `N > 0` pause guard.
