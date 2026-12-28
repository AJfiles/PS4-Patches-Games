# The Forest (CUSA12398, v01.15) — F2.2 Report: 720p Cold Test, Static GPU XML Targets & Post-FX Probe

- **Date:** 2026-12-28
- **Environment:** PS4 Pro FW `9.00`, `192.168.20.39`, `ps4debug-NG`, `fpkg` backport (`SYSTEM_VER=5.50`).
- **Baseline Reference:** `49.92 FPS` (`20.03 ms`, `1920×1080` native on PS4 Pro, `pid=2804`).

---

## Step 1 — 720p (`1280×720`) Cold Boot Test -> **NO-GO (Freeze at Frame 1)**

1. **First attempt (`pid=2829`):** Concatenated hex in `Address` (`89ca...` without spaces) was not applied by GoldHEN (`0x010f563b` remained `81f9ff040000440f4ef3413b0c`, render `1920×1080`); stopped without measuring.
2. **Second attempt (`pid=2854`, space-separated `Address` bytes, `543 B`, SHA-256 `a943aa7dbe03f56accdda9a74875cc484f803a9e1ba1d7610982e93f534a59e9`):**
   - **Patched bytes verified in RAM (`0x010f5630..0x010f5652`):**
     `89ca83e21f09c2440f44f141be00050000b901000000eb0a24b901000000440f4df3` (`0x010f563b` = `41be00050000b901000000eb0a`).
   - **Render resolution verified in `ScreenManager*` (`0x200711d30`):**
     `+0x238/+0x23c = 1280×720`, `+0x244/+0x248 = 1280×720`, `+0x24c = 120` (`0x78`), `+0x250 = 1`.
   - **Outcome:** Game froze on **frame 1** (`0x01916f18 = 1` static over `1.5 s`, `TimeManager +0xa0 = 0.6868 s`, GoldHEN FPS overlay frozen).
   - **Rollback:** Deleted `/user/data/GoldHEN/patches/xml/CUSA12398.xml` via FTP (logged in `journals/tf_write_journal.jsonl`).
3. **Verdict:** **`1280×720` (`720p`) is NO-GO** on this build (same safety outcome as MM: `ScreenManagerPS4::SetResolution` accepts `1280×720`, but the game hangs at frame 1). Note: Base PS4 uses **`1760×990`** (`[0x017f23e0] = 0x6e0`), which remains untested if a milder resolution reduction is ever desired, though **GPU vs CPU diagnosis remains open** until we run the first GPU A/B (`shadowResolution 1 -> 0`).

---

## Step 2 — Static GPU XML Targets (`eboot.elf` 1-Match Masks, Ready for A/B)

Live A/B preview writes target `QualitySettings` `Q[0]` heap (`[0x01864548] -> 0x20010fa90`, `m_QualitySettings (+0x38) = 0x200724f50`); final XML targets static `eboot.bin` instructions (`Offset="+N"`).

| Lever | `Q[0]` Live Value | Static XML Target (1 match in `eboot.elf`) | `Offset` | Proposed Value / Effect | Status |
| :--- | :---: | :--- | :---: | :--- | :--- |
| `shadowResolution` (`+0x30`) | `1` (Medium) | `0x0060cc84`: `48635154488b49384869d2880000008b4c1130ba0300000029ca` (26 B) | `"+15"` (`0x0060cc93`) | `31c99090` (`xor ecx, ecx; nop; nop` -> `0` Low) | **Ready for A/B** |
| `shadowDistance` (`+0x3c`) | `147.0` | `0x006e4e16` (`QualitySettings::Apply` clamp/init): `488d1430c5f82e0c30490f47d18b0a890c30` (18 B) | `"+4"` (`0x006e4e1a`) | Force lower float in `Apply` or patch per-frame readers (6 sites) | **Ready for A/B** |
| `softVegetation` (`+0x69`) | `1` (ON) | 3 per-frame readers (`0x0063fcea` 20 B, `0x00a9cd7d` 21 B, `0x00f2cbea` 20 B; all 1 match) | `"+15"` (all 3) | Force `0` at all 3 readers | **Ready for A/B** |
| `lodBias` (`+0x6c`) | `1.00` | `0x006e4eca` (`QualitySettings::Apply` clamp/init): `488d4c3030c5fa105c3030c5f82eda490f46cb8b09894c3030` (25 B) | `"+5"` (`0x006e4ecf`) | Needs trace of renderer cache vs `Apply` | Needs trace |
| `pixelLightCount` (`+0x28`) | `10` | Only icalls (`0x00a66130`, `0x00a77060`) + `0x010f51e2` | — | No single clean static reader | Low priority |

---

## Step 3 — Post-FX & `shadowCascades` Probe (Read-Only)

- **Post-FX (`MotionBlur`, `SSAO`/`AmplifyOcclusion`, `Bloom`, `DepthOfField`):**
  - `global-metadata.dat` confirms all post-processing components are C# `ImageEffect` / `OnRenderImage` scripts compiled into **`Il2CppUserAssemblies.prx`** (`MotionBlur`: 13, `SSAO`: 11, `AmplifyOcclusion`: 11, `Bloom`: 17, `DepthOfField`: 10, `PostProcess`: 22, `ImageEffect`: 20).
  - In `eboot.elf`, `OnRenderImage` (`0x004fa117`) and `ImageEffect` (`0x005b0b16..0x005b11a1`) are generic Unity callback dispatchers, not per-effect toggles.
  - **Verdict:** **NO-GO without a plugin** (structural `.prx` wall, same as Control — `game_patch` has `g_PRX=false`).
- **`shadowCascades` (`+0x34`):**
  - Read live across all presets `Q[0..4]` in `pid=2804`: **already `1`** (single cascade, minimum) in every preset (`Q[0..4].shadowCascades = 1`). **Nothing to lower.**

---

## Next Step (Waiting for AJ)
1. **Close the frozen game** and relaunch clean (the temporary `CUSA12398.xml` has already been removed from `/user/data/GoldHEN/patches/xml/CUSA12398.xml`).
2. Choose next action:
   - **(A) First GPU A/B: `shadowResolution` (`1 -> 0`)** live on `Q[0]+0x30` (`49.92 FPS` baseline) — this will also tell us whether the scene is GPU-bound or CPU-bound, OR
   - **(B) Test Base PS4 resolution `1760×990`** (`0x6e0 × 0x3de`, `84%` pixels of 1080p) in cold boot, OR
   - **(C) Pivot directly to CPU scouting**.
