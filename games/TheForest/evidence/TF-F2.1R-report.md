# The Forest (CUSA12398, v01.15) — F2.1R Report: Resolution Truth, 1080p Re-Baseline, 720p Viability & GPU Consumer Gates

- **Date:** 2026-12-28
- **Environment:** PS4 Pro FW `9.00`, `192.168.20.39`, `ps4debug-NG`, `pid=2804` (`CUSA12398`, `EP0238-CUSA12398_00-THEFOREST0000000`, `app_ver=01.15`, `fpkg` backport `SYSTEM_VER=0x5508000` / `5.50`).
- **Mode:** **READ-ONLY** (zero writes to console memory, XML, or GitHub).

---

## Step 0 — Resolution Truth & 1080p Re-Baseline

### 0a. Live Resolution Truth (`pid=2804`)
| Metric | Address / Source | Observed Value | Meaning |
| :--- | :--- | :--- | :--- |
| `ScreenManager*` | `[0x0187fbf8]` | `0x200711d30` (vtable `0x017e4330`) | `ScreenManagerPS4` instance |
| Display capability (`+0x1d0 / +0x1d4`) | `sm + 0x1d0` (`sceVideoOutGetDeviceCapabilityInfo` at `0x010f5577`) | **`3840 × 2160`** | Connected TV/display reports 4K capability |
| Render width / height (`+0x238 / +0x23c`) | `Screen::get_width` (`0x0113e030`) / `get_height` (`0x0113e040`) | **`1920 × 1080`** | Active internal render resolution |
| Current resolution (`+0x244 / +0x248`) | `Screen::get_currentResolution` (`0x006fdfc0`) | **`1920 × 1080`** | Active framebuffer/swapchain resolution |

### 0b. 1080p Re-Baseline (`3 × 10 s` on `0x01916f18`, `pid=2804`)
| Window | `dN` | `wall (s)` | `N/wall (FPS)` | `mean_ft (ms)` | `TimeManager +0xa0 (rt)` | Per-second buckets |
| :--- | :---: | :---: | :---: | :---: | :---: | :--- |
| **W1** | 500 | 10.016 | **49.92** (±0.10) | 20.03 | 1.0005x | `[51, 49, 50, 50, 50, 50, 50, 50, 50, 50]` |
| **W2** | 500 | 10.015 | **49.93** (±0.10) | 20.03 | 1.0002x | `[50, 50, 50, 50, 50, 50, 50, 50, 50, 50]` |
| **W3** | 500 | 10.016 | **49.92** (±0.10) | 20.03 | 1.0004x | `[50, 50, 50, 50, 50, 50, 50, 50, 50, 50]` |
| **Mean** | **1500** | **30.047** | **49.92 FPS** | **20.03 ms** | **1.0004x** | — |

### 0c. Boot Resolution Init Path (`0x010f5607..0x010f5679` -> `0x0113cca0`)
1. `0x010f5607`: loads `[0x017f23d8]` (`0x835640c0` in `Il2CppUserAssemblies.prx` `.data` = **`1920` / `0x780`**) into `ebx` and `[0x017f23e0]` (`0x835640c4` = **`1760` / `0x6e0`**) into `ecx`.
2. `0x010f5612`: calls `sceKernelIsNeoMode()` (`0x01591bd0`):
   - On **PS4 Pro** (`eax=1`): selects `r14d = 1920`, computes `height = 1920 * 9 / 16 = 1080`, calls `ScreenManagerPS4::SetResolution(1920, 1080, true, 0)` (`0x010f5679` -> `vtable+0x20` -> `0x0113cca0`).
   - On **Base PS4** (`eax=0`): `1760 % 32 == 0` and `1280 <= 1760 < 1920`, so it selects **`1760 × 990`**.
3. `0x0113cca0` (`ScreenManagerPS4::SetResolution`):
   - Clamps/validates `width >= 1280` (`0x0113ccea: cmp esi, 0x500; jl 0x113cdec`), `height == width * 9 / 16` (`0x0113cd46..0x0113cd59`), and checks `sceVideoOutGetResolutionStatus` (`0x0113cd7d`).
   - `0x0113deb0` (`ScreenManagerPS4::GetResolutions`, `vtable+0x28`) enumerates `1280×720` up to `1920×1080` (Base) or `3840×2160` (Neo) in `+32×18` steps.

---

## Step 1 — 1080p Toggle & 720p Viability

### 1080p Toggle: **REDUNDANT / NOT NEEDED on PS4 Pro**
- *The Forest* (`01.15`) **already renders natively at `1920×1080` on PS4 Pro**, even when the PS4/TV output is 4K (`ScreenManager+0x1d0 = 3840×2160`, `+0x238 = 1920×1080` confirmed in `pid=2804`).
- Note on `0x0113cccf..0x0113cd06`: `SetResolution` only clamps `width` against `[r12+0x1d4] > 1080 ? 3840 : 1920` when debug flag `test byte ptr [rax], 2` (`0x0113cd01`) is set; otherwise `0x0113cd06` uses `esi` directly (`1920` from `0x010f5607`). So a 1080p patch on Pro would be a no-op.

### 720p (`1280×720`) Toggle: **SUPPORTED & VIABLE (Static Cold-Boot Patch)**
- **Explicit engine support confirmed:**
  - `GetResolutions` (`0x0113deb0`) starts at **`0x500 × 0x2d0` (`1280×720`)**.
  - `SetResolution` (`0x0113cca0`) accepts `width >= 0x500` (`1280`) with `16:9` aspect (`1280 * 9 / 16 = 720`).
  - Boot caller `0x010f563b` (`cmp ecx, 0x4ff`) accepts `>= 1280`.
- **Static XML Patch Design (1-match `mask` in `eboot.elf`):**
  - Anchor (34 B from `0x010f5630`, file offset `0x00cf9630`):
    `89 ca 83 e2 1f 09 c2 44 0f 44 f1 81 f9 ff 04 00 00 44 0f 4e f3 41 3b 0c 24 b9 01 00 00 00 44 0f 4d f3`
  - **Uniqueness:** **1 exact match** in `work/TheForest/eboot.elf`.
  - **Patch target:** `0x010f563b` (`Offset="+11"`, 13 bytes):
    `41 be 00 05 00 00` (`mov r14d, 0x500`) + `b9 01 00 00 00` (`mov ecx, 1`) + `eb 0a` (`jmp 0x010f5652`) -> `41be00050000b901000000eb0a` (leaves `0x010f5652` to compute `720` and call `SetResolution(1280, 720, true, 0)`).
  - **Cold-test requirement:** Resolution is initialized once at boot; must be tested via cold boot (XML or pre-init), never live heap target writes.

---

## Step 2 — GPU Consumer Gates (`QualitySettings` `[0x01864548]`)

- **Init source:** `QualitySettings* = 0x20010fa90`, `m_CurrentQuality (+0x54) = 0`, `m_QualitySettings (+0x38) = 0x200724f50`. Presets `Q[0..4]` are **deserialized at boot from Unity `globalgamemanagers`** (not static in `eboot.elf`; `147.0f` has `0` hits in `eboot.elf`).

| Knob | `Q[0]` Live Value | `.text` Consumers | Frequency | Live A/B Target | XML-Togglable? |
| :--- | :---: | :--- | :--- | :--- | :--- |
| `shadowResolution` (`+0x30`) | `1` (Medium) | `0x0060cc7d` (`+0x30` at `0x0060cc93`), `0x00813ba8`, `0x00a662c0` (getter) | **Per-frame** (`0x0060cc93`) | `Q[0]+0x30` (`0x200724f80`): `1 -> 0` | **Yes** (`0x0060cc93`: `xor ecx, ecx; nop; nop`) |
| `shadowDistance` (`+0x3c`) | `147.0` | 6 direct render readers (`0x00581fde`, `0x005dabb4`, `0x005db468`, `0x0060a08d`, `0x0063f3b0`, `0x0064176e`) + getter/setters | **Per-frame** | `Q[0]+0x3c`: `147.0 -> 80.0 / 60.0` | **Yes** (multi-site mask or setter hook) |
| `softVegetation` (`+0x69`) | `1` (ON) | 3 direct readers (`0x0063fce3`, `0x00a9cd73`, `0x00f2cbe0`) + getter/setter | **Per-frame** | `Q[0]+0x69`: `1 -> 0` | **Yes** (3-site mask) |
| `lodBias` (`+0x6c`) | `1.00` | Only icalls (`0x00a665c0` get, `0x00a665ea` set) via `QualitySettings*` | **Needs further trace** (icall/renderer cache) | `Q[0]+0x6c` (if live-read) | Needs trace before XML |
| `pixelLightCount` (`+0x28`) | `10` | Only icalls (`0x00a66130`, `0x00a77060`) via `QualitySettings*` | **Needs further trace** | `Q[0]+0x28` (if live-read) | Needs trace before XML |

---

## Next Action (Waiting for AJ's Choice)
Choose one of:
- **(A) 720p (`1280×720`) cold test** (recommended if testing resolution scaling — `1080p` is already native on PS4 Pro!), or
- **(B) First GPU A/B: `shadowResolution` (`1 -> 0`)** live test on `Q[0]+0x30` (`49.92 FPS` 1080p baseline).
