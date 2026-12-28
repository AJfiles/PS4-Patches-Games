# The Forest (`CUSA12398`, `01.15`) — F0 + F1 Read-Only Probe Report

## F0 — Baseline & Ground Truth (Read-Only)

### 0.1–0.2 Environment & Cause of `>30 FPS`
- **ps4debug-NG:** Loaded via BinLoader `9090` (`version=1.3`, `fw=900`).
- **Live Process (`0xBDDD0006`):** `pid=2740`, `TitleID=CUSA12398`, `CONTENT_ID=EP0238-CUSA12398_00-THEFOREST0000000`, `app_ver=01.15`.
- **GoldHEN XML / Settings Check (FTP):** `0` XMLs matching `CUSA12398` or `TheForest` in `/user/data/GoldHEN/patches/xml/`. `illusionyy/PS-Game-Patch` `patches_old/xml` returned HTTP `404` (and `patches/xml` has no The Forest entry).
- **Conclusion on `>30 FPS`:** **Native PS4 Pro Performance Mode**, NOT a GoldHEN patch. Confirmed in engine:
  - `eboot.bin` calls `sceVideoOutSetFlipRate(m_Handle, 0)` (`0x0113daa1`: `xor esi, esi; call 0x1592170`).
  - `QualitySettings[0].vSyncCount` = `0`.
  - `Application.targetFrameRate` (`0x01803a50`) = `-1` (uncapped).
  - *(Pending AJ confirmation: verify in-game Options → Performance Mode = ON.)*

### 0.3–0.4 Modules, Motor & Fresh FTP Dumps (`work/TheForest/`)
- **Engine:** **Unity (IL2CPP)** (`Media/globalgamemanagers`, `Media/Metadata/global-metadata.dat`, `Media/Modules/Il2CppUserAssemblies.prx`).
- **`.prx` Wall Check (Control Lesson):**
  - `Il2CppUserAssemblies.prx` (`0x8029c000..0x83294000`, `63,849,064 B`) holds compiled C# gameplay and Post-Processing scripts (`MotionBlurComponent`, `AmbientOcclusionComponent`, `SSAO`, `BloomComponent`, `DepthOfFieldComponent`, `PerformanceMode`). GoldHEN `game_patch.prx` (`g_PRX=false`) **cannot** patch `.prx` modules directly.
  - `eboot.bin` (`21,813,434 B`) holds the native Unity C++ engine (`QualitySettings`, `Application.targetFrameRate`, `Screen.SetResolution`, `GfxDevicePS4`, `sceVideoOutSetFlipRate`, frame counter) — **directly patchable** via XML `mask`.
- **Dumped Files (read-only, not for repo):**
  - `work/TheForest/eboot.elf`: `21,813,434 B`, SHA-256 `572073b1c1c90aee653e5920948c577f82e1e7c79b57addc46a1f90f1bf9661d` (`PT_LOAD[0]` `0x00400000..0x017b5a08`, `PT_LOAD[1]` `0x017f4000..0x01978160`).
  - `work/TheForest/param.sfo`: `1,896 B`, SHA-256 `866339556c1d82c15e00fb3f69eec6bdba8ee89bb91a36725cd51e4477c3d51f` (`APP_VER=01.00`, `VERSION=01.15`, `SYSTEM_VER=0x5508000` (`5.50`), `ATTRIBUTE=0x800002`).
  - `work/TheForest/Il2CppUserAssemblies.prx`: `63,849,064 B`, SHA-256 `3b9243aaedac5b64718b6ca021df98e74b94da77506ce706bab814f5a6c3df6f`.
  - `work/TheForest/global-metadata.dat`: `15,400,780 B`, SHA-256 `238c400de31e28ed4f7f14e7781ea3b33de0d0bd6964ded680d78fce1d85a6c3`.

### 0.5 Baseline (`pid=2740`, `0x01916f18` monotonic `uint64` frame counter, `3 × 10 s`)
- Incremented once per frame at `0x01124546`: `inc qword ptr [rip + 0x7f29cb]` (`0x01916f18`).
- **Window 1:** `dN=535`, `wall=10.031s` → **`53.33 FPS` (`±0.10`)**, `mean_ft=18.75 ms`, `min=53`, `max=54`, buckets `[54, 53, 54, 53, 54, 53, 54, 53, 54, 53]`.
- **Window 2:** `dN=535`, `wall=10.016s` → **`53.41 FPS` (`±0.10`)**, `mean_ft=18.72 ms`, `min=53`, `max=54`, buckets `[54, 53, 54, 53, 54, 53, 54, 53, 53, 54]`.
- **Window 3:** `dN=535`, `wall=10.031s` → **`53.33 FPS` (`±0.10`)**, `mean_ft=18.75 ms`, `min=53`, `max=55`, buckets `[53, 54, 53, 54, 53, 53, 55, 54, 53, 53]`.
- **Mean Baseline:** **`53.36 FPS`** (`18.74 ms` frametime).

---

## F1 — Candidate Probe (`QualitySettings` `[0x1864548]` & Native Consumers)

Live `QualitySettings*` (`[0x1864548] = 0x20010fa90`, `m_CurrentQuality = 0`, `Q[0]` heap `0x200724f50`):
- `pixelLightCount = 10`, `shadows = 2 (All)`, `shadowResolution = 1 (Medium)`, `shadowCascades = 2`, `shadowDistance = 147.0`, `masterTextureLimit = 0`, `antiAliasing = 0`, `vSyncCount = 0`, `softVegetation = 1`, `realtimeReflectionProbes = 0`, `lodBias = 1.00`.

### Candidate Matrix

| Candidate | Location (Static `eboot.elf` / `.prx`) | Current Live Value | Expected Effect | Risk | Reversible A/B Plan | Verdict |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **`QualitySettings.shadowResolution`** | `eboot.elf` `0x0060cc93` (`mov ecx, [rcx+rdx+0x30]`) + `0x00a662c0` | `1` (Medium) | GPU savings on shadow map pass (`1 → 0` Low) | Lower shadow sharpness | Patch `0x0060cc93` → `xor ecx, ecx; nop; nop` (`31 c9 90 90`), rollback `8b 4c 11 30` | **MOVIBLE** |
| **`QualitySettings.shadowDistance`** | `eboot.elf` `0x005dabdc`, `0x0063f3c8`, `0x00581ff8`, `0x0060a0a7`, `0x00641796` | `147.0` (`0x43130000`) | GPU/CPU shadow cull savings (`147 → 75` m) | Closer shadow fade-out | Write `75.0f` in `Q[0]+0x3c` for live A/B; if PASS, patch static consumers/setter | **MOVIBLE** |
| **`QualitySettings.lodBias`** | `eboot.elf` `0x00a665c0` (`get_lodBias` `+0x6c`) | `1.00` (`0x3f800000`) | Earlier LOD switching (`1.0 → 0.7`) | Pop-in if too low | Live A/B on `Q[0]+0x6c`; if PASS, patch `get_lodBias` / static default | **MOVIBLE** |
| **`QualitySettings.softVegetation`** | `eboot.elf` `0x0063fcf9` (`mov r14b, [rax+rcx+0x69]`) | `1` (ON) | Cheaper alpha-blended foliage | Harsher foliage edges | Live A/B on `Q[0]+0x69` (`1 → 0`) | **MOVIBLE** |
| **`QualitySettings.pixelLightCount`** | `eboot.elf` `0x00a66130` (`+0x28`) | `10` | GPU lighting savings in caves/torches (`10 → 4`) | Fewer dynamic lights | Live A/B on `Q[0]+0x28` (`10 → 4`) | **MOVIBLE** |
| **`vSyncCount` / `sceVideoOutSetFlipRate`** | `eboot.elf` `0x0113daa1` (`xor esi, esi`) + `0x0111f84c` | `0` (unlocked, tearing) | Eliminates tearing if `1` | **HIGH:** may re-cap to 30 Hz whenever `<60 FPS` | Only test if AJ wants VSync A/B (`0 → 1`) with `0x01916f18` judge | **NECESITA MAS DATOS** |
| **`MotionBlur` / `SSAO` / `Bloom` / `DepthOfField`** | `Il2CppUserAssemblies.prx` (`MotionBlurComponent`, `AmbientOcclusionComponent`, `SSAO`, `BloomComponent`, `DepthOfFieldComponent`) | Active in C# PostFX | Clearer image (`MotionBlur=0`) / GPU savings (`SSAO=0`) | **`.prx` wall:** `game_patch` does NOT patch `.prx` | Would require `eboot → prx` GOT/il2cpp hook (complex) or live-only; **not** direct `eboot` XML `mask` | **NO MOVIBLE (direct XML) / NECESITA MAS DATOS** |

---

## Proposed F2 Plan (Awaiting AJ's Approval — ZERO writes executed yet)
1. **AJ confirms:** (a) Performance Mode is ON in game Options, (b) whether this `01.15` dump (`SYSTEM_VER 5.50`) is `fpkg` or `retail`, (c) whether to keep testing in the current `53.36 FPS` spot or move to a heavier forest/combat scene (`<50 FPS`) where GPU savings are more visible.
2. **A/B Order (one hypothesis at a time, `A → B → A'` on `0x01916f18`, `write_journal.jsonl` + readback + revert):**
   - **Step 1:** `QualitySettings.shadowResolution` (`1 → 0` Low) or `shadowDistance` (`147 → 75 m`).
   - **Step 2:** `QualitySettings.softVegetation` (`1 → 0`) / `lodBias` (`1.0 → 0.7`).
   - **Optional (only if AJ requests):** `vSyncCount` (`0 → 1`) to evaluate tearing vs 30 Hz drop risk.
