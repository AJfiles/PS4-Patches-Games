# The Forest (`CUSA12398`, `01.15`) — F2.0 Base vs Pro (Neo) Map

## (a) `param.sfo` & `0xBDDD0006` Verification
- **`0xBDDD0006` (`foreground_app`):** `pid=2740`, `TitleID=CUSA12398`, `CONTENT_ID=EP0238-CUSA12398_00-THEFOREST0000000`, `app_ver=01.15`.
- **`/system_data/priv/appmeta/CUSA12398/param.sfo` (`1,896 B`):**
  - `TITLE_ID="CUSA12398"`, `APP_VER="01.00"`, `VERSION="01.15"`, `SYSTEM_VER=0x5508000` (`5.50`), `ATTRIBUTE=0x800002`, `PUBTOOLINFO="c_date=20210706,sdk_ver=04500000..."`.
  - Note: In this fpkg backport `param.sfo`, the update version (`01.15`) is stored in `VERSION` while `APP_VER="01.00"` (and `0xBDDD0006` reports `app_ver="01.15"`). Any future XML for this build should note both (`AppVer="mask"` or `01.15`, **tested on this dump only**).
- **`/mnt/sandbox/pfsmnt/CUSA12398-app0-patch0-union/sce_sys/param.sfo`:** FTP `550` (not exposed via sandbox union mount).

## (b) `sceKernelIsNeoMode` (`0x01591bd0`) & `get_neoMode()` Consumers
`UnityEngine.PS4.Utility::get_neoMode` (`0x010c05b0`) calls `0x01591bd0` (`sceKernelIsNeoMode`), returning `eax == 1`. All `12` calls + `1` JMP in `eboot.elf` and all `get_neoMode()` sites in `Il2CppUserAssemblies.prx` were disassembled:

| Module & Address | Purpose | Decides Timing? | Decides Quality / Resolution / Memory? |
| :--- | :--- | :---: | :--- |
| `eboot.elf` `0x010c05b4` | `Utility::get_neoMode()` wrapper for C# | No | Exposes boolean to `Il2CppUserAssemblies.prx` |
| `eboot.elf` `0x0113dee8` | Selects `3840` (`0xf00`) vs `1920` (`0x780`) | No | **Resolution** |
| `eboot.elf` `0x010f541a` | Selects `"PS4 Pro"` vs `"PS4"` string | No | Device profile string |
| `eboot.elf` `0x010f5612` | Selects GPU/RT limit (`0x4ff`) | No | Render target / memory |
| `eboot.elf` `0x011326b4` | Sets `[0x19171c4/c5/c8]` capability flags | No | System flags |
| `eboot.elf` `0x0041d47e`..`0x0041d63e` | Sets `[0x18138d0]` in timer/init helpers | No | Init flag |
| `Il2CppUserAssemblies.prx` `0x20d19a0` / `0x20d20f0` | Quality preset (`3` vs `1` / `4` vs `2`) | No | **Quality level** |
| `Il2CppUserAssemblies.prx` `0x20d2788` | `QualitySettings.set_shadowCascades` (`2` vs `4`) | No | **Shadow cascades** |
| `Il2CppUserAssemblies.prx` `0x20d52b0` | Neo visual flag check | No | **Visuals** |
| `Il2CppUserAssemblies.prx` `0x14aee40` / `0x14af470` | Memory budget (`0x99c00000 + 0xe400000` vs `0x99c00000`) | No | **Memory budget** |

## (c)–(d) `sceVideoOutSetFlipRate` Call Sites & Base vs Pro Timing Table
Only **2** call sites exist in `eboot.elf` for `sceVideoOutSetFlipRate` (`0x01592170`):
1. **`0x0113daa3`** (video init): `xor esi, esi; call 0x1592170` → unconditionally passes **`0` (60 Hz)** with **no** Neo check.
2. **`0x0112435c`** (`Flip()`): reads cached `vSyncCount` (`[0x01916f10]`):
   - `vSyncCount == 0` → skips `sceVideoOutSetFlipRate` (stays `0`, unlocked).
   - `vSyncCount == 1` → passes `esi = 0` (60 Hz).
   - `vSyncCount >= 2` → passes `esi = 1` (30 Hz).
3. In `Il2CppUserAssemblies.prx`, `0x015e789d` / `0x015e794c` sets `Application.targetFrameRate = -1` and `QualitySettings.vSyncCount = 0` unconditionally (and `0x01949754` / `0x01949761` sets `targetFrameRate = 60`, `vSyncCount = 0`).

| Parameter | Base PS4 (from binary) | PS4 Pro / Neo (live `pid=2740`) |
| :--- | :--- | :--- |
| `sceVideoOutSetFlipRate` init (`0x0113daa1`) | `0` (60 Hz, unconditional) | `0` (60 Hz) |
| `QualitySettings.vSyncCount` (`[0x01916f10]`) | `0` (no Neo branch sets `2`) | `0` |
| `Application.targetFrameRate` (`[0x01803a50]`) | `-1` (or `60` in `0x01949754`, no Neo branch) | `-1` |
| Quality / Shadow Cascades (`PRX`) | Lower preset (`1`/`2`), `2` cascades | Higher preset (`3`/`4`), `4` cascades |
| Resolution (`0x0113dee8`) | `1920x1080` | `3840x2160` (downsampled/checkerboard) |

## (f) Game Clock (`TimeManager`)
- `TimeManager*` (`[0x01864528] = 0x200731bc0`):
  - `+0x70` / `+0xa0` (`float64`): real unscaled/realtime clock (`2069.6200 → 2071.6104`, `dGame=1.9903s` over `dWall=2.015s`).
  - `+0x90` (`float64`, `Time.time` via `0x00ab52e0`): scaled gameplay time.

## (g)–(i) Verdict: **NO-GO for Base-Console Unlock Patch → Pivot to F1 GPU Toggles**
- **Reason:** Both Base PS4 and PS4 Pro already run unlocked (`FlipRate = 0`, `vSyncCount = 0`, `targetFrameRate = -1`) out of the box in `01.15`; `sceKernelIsNeoMode` only scales **resolution, quality preset, shadow cascades, and memory budget**, never framerate/fliprate. Inventing a "base unlock" patch would add zero value.
- **Next Step (awaiting AJ's OK):** Pivot to **F1 GPU optimization toggles** in `eboot.elf` (`QualitySettings` `[0x1864548]`):
  1. `QualitySettings.shadowResolution` (`1 → 0` Low, static `0x0060cc93`)
  2. `QualitySettings.shadowDistance` (`147.0 → 75.0 m`, live A/B on `Q[0]+0x3c`, then static)
  3. `QualitySettings.softVegetation` (`1 → 0`, static `0x0063fcf9`)
  4. `QualitySettings.lodBias` (`1.0 → 0.7`, live A/B on `Q[0]+0x6c`, then static)
