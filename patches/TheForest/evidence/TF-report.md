# The Forest (`CUSA12398`, `01.15`) — Technical Closure Report

- **Date:** 2026-12-28
- **Environment:** PS4 Pro FW `9.00` (Neo Mode), `fpkg` backport (`SYSTEM_VER=0x5508000` / `5.50`), `EP0238-CUSA12398_00-THEFOREST0000000`
- **Engine:** Unity (IL2CPP v23), `eboot.bin` (`21,813,434 B`, SHA-256 `572073b1c1c90aee653e5920948c577f82e1e7c79b57addc46a1f90f1bf9661d`) + `Il2CppUserAssemblies.prx` (`63,849,064 B`, SHA-256 `3b9243aaedac5b64718b6ca021df98e74b94da77506ce706bab814f5a6c3df6f`)
- **Final Deliverables:**
  - `CUSA12398.xml` (`9,119 B`, SHA-256 `602885b06db89d330a4e5c9041b4ca0115a3c45334a48a24f441ecb5bcf64475`, 12 toggles / 20 lines)
  - `AJ_TheForest_VisualBoost.prx` (`54,880 B`, SHA-256 `7b6630df13ed193fa05c4ecba292ab773ccc36cbf5bfd37f25be47b71a20ddeb`, v2.0.0)

---

## 1. Baseline & Architecture
- **Native frame pacing:** PS4 Pro already calls `sceVideoOutSetFlipRate(handle, 0)` with `QualitySettings[0].vSyncCount = 0` and `targetFrameRate = -1`. No "60 FPS unlock" patch is needed.
- **Native render resolution:** `1920×1080` (`ScreenManager+0x238/+0x23c`), even when display capability (`+0x1d0/+0x1d4`) reports `3840×2160`.
- **1080p Baseline (`pid=2804`, `3 × 10 s` on `0x01916f18`):** **`49.92 FPS`** (`20.03 ms`, `TimeManager +0xa0 = 1.0004x`).
- **720p (`1280×720`) & 990p (`1760×990`) cold tests:** Both applied correctly in `ScreenManager` (`0x010f563b`), but froze on frame 1 (`0x01916f18 = 1`). Marked **NO-GO**.

---

## 2. Controlled A/B/A' Results (`eboot.bin`)

| Lever | Target | A (orig) | B (patched) | A' (revert) | Drift | Gain |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| `shadowResolution` (`1→0`) | `.text` `0x0060cc93` (`31c99090`) | `54.88` | **`56.47`** | `54.68` | `0.20` | **`+1.70 FPS`** |
| `softVegetation` (`1→0`) | 3 `.text` readers (`0x0063fcf9`, `0x00a9cd8c`, `0x00f2cbf9`) | `56.22` | `56.22` | `56.22` | `0.00` | `+0.00 FPS` |
| `shadowDistance` (`147→50`) | `.text` `0x00a6629b` (`SetShadowDistance`) | `55.47` | `54.14` | `54.15` | `1.33` | `~0.00 FPS` |
| `lodBias` (`1.0→0.5`) | Heap `Q[0]+0x6c` (XML uses `Apply` + `SetLodBias` guard) | `53.57` | `50.36` | `52.94` | `0.62` | `<= 0 FPS` |
| `VSync` (`0→1`) | `0x0111f84c` + `0x01127e3d` (`6a015890`) | `60.61` | `54.42` | `58.88` | `1.73` | No tearing (`~-5 FPS`) |

- Note: Heap writes to `QualitySettings` (`Q[0]+0x30`, `Q[0]+0x3c`) were overwritten by the game within 5 s, confirming `.text` patches are required.
- Note: `shadowCascades (+0x34)` is already `1` across `Q[0..4]`; `antiAliasing (+0x60)` and `realtimeReflectionProbes (+0x6a)` are already `0` in `Q[0]`.

---

## 3. Hybrid Post-FX Architecture (`AJ_TheForest_VisualBoost.prx` v2.0.0)
- `game_patch` has `g_PRX=false`, so Unity C# Post-FX scripts in `Il2CppUserAssemblies.prx` cannot be patched by XML alone.
- **Build toolchain (local, not committed):** OpenOrbis PS4 Toolchain `v0.5.3` (`toolchain-llvm-18`) + `GoldHEN_Plugins_SDK` (`bcea3c7ef01dac6d7f9f49ebf9e90fe66d86f5f7`), linked against `libGoldHEN_Hook.a`.
- **Safety:**
  - Restricted to `[CUSA12398]` in `/data/GoldHEN/plugins.ini`.
  - Internal `titleid == "CUSA12398"` gate before scanning modules or writing memory.
  - Exact 6-byte prologue check before every patch write.
- **XML-to-PRX Flag Protocol (5 unique 1-match NOP-padding bytes in `eboot.bin`):**
  - `ALL`: `0x005163c0` (RVA `0x01163c0`)
  - `MotionBlur`: `0x0052bb60` (RVA `0x012bb60`) -> `MotionBlurComponent::get_active` (`0x1ccd0f0` → `31c0c3`)
  - `SSAO`: `0x005580d0` (RVA `0x01580d0`) -> `AmbientOcclusionComponent::get_active` (`0x1f1e570` → `31c0c3`), `AmplifyOcclusionBase::OnEnable` (`0x1bc1690` → `c3`), `AmplifyOcclusionBase::OnPreRender` (`0x1bc2760` → `c3`)
  - `Bloom`: `0x0055af00` (RVA `0x015af00`) -> `BloomComponent::get_active` (`0x1f20700` → `31c0c3`)
  - `DepthOfField`: `0x00589c20` (RVA `0x0189c20`) -> `DepthOfFieldComponent::get_active` (`0x1f2a0d0` → `31c0c3`), `DepthOfFieldDeprecated::CheckResources` (`0x1fd3df0` → `31c0c3`)

---

## 4. Gameplay-Only FOV Code Cave (`90°` / `120°`)
- `Camera::CalculateProjectionMatrix` (`0x005746bc`) reads `[rbx + 0x140]` (`fieldOfView`).
- Patching unconditionally pulled the HUD/notifications toward screen center (captured in `evidence/fov120_hud_unfiltered.jpg`).
- **Fix:** Code cave at `.text` zero padding `0x017b4020` filters `68.0f <= fov <= 85.0f` (`0x42880000..0x42aa0000`), leaving HUD/menu cameras untouched (`evidence/fov120_hud_filtered_59fps.jpg`).

---

## 5. Final Verification Gates (F3.0)

| Gate | Description | Result |
| :--- | :--- | :---: |
| **V1** | Cold boot recommended preset (`All Post-FX + Low ShadowRes + SoftVeg + FOV 90`, `pid=3254`): 5 flags, 7 PRX, 8 active XML, inactive XML original, `3 × 10 s` = **`62.37 FPS`** (`16.04 ms`, `Time.time=1.0000x`), HUD/menus OK | **PASS** (`ALL_OK=True`) |
| **V2** | Isolation check in *Control* (`CUSA11461`, `pid=3302`): `AJ_TheForest_VisualBoost.prx` absent from `proc_maps`, no notification; `plugins.ini` intact | **PASS** (`V2_ISOLATION_OK=True`) |
| **V3** | Selective patching (`SSAO` solo, `pid=3277`): `SSAO=0x01`, others `0x90`; 3/3 SSAO points patched, 4 others original; 20/20 XML masks `count=1` | **PASS** (`V3_SSAO_SOLO_OK=True`) |
| **V4** | Mutual-exclusion Notes present (EN/ES), benign overlap behavior documented, `Enable Plugins=ON` prerequisite documented | **PASS** |

---

## 6. Reusable Methodology Lesson (for `METHODOLOGY.md`)
**Lesson — Companion `.prx` Plugin for Unity/IL2CPP Games:**
When GoldHEN `game_patch` hits its `.prx` wall (`g_PRX=false`) because game scripts reside in `Il2CppUserAssemblies.prx`, use a **single title-gated companion `.prx`** paired with XML-controlled NOP-padding flag bytes in `eboot.bin`:
1. Resolve IL2CPP RVAs from `global-metadata.dat` + `PT_DYNAMIC` `R_X86_64_RELATIVE` `methodPointers` table.
2. Gate the plugin both in `/data/GoldHEN/plugins.ini` (`[CUSAxxxxx]`) **and** internally (`titleid == "CUSAxxxxx"`).
3. Verify exact 6-byte function prologues before writing (`memcmp`).
4. Expose per-effect + master toggles as 1-match NOP-padding flag bytes in `eboot.bin` XML so users control everything in PS4 Cheats Manager without swapping plugins.
