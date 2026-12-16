# Control (`CUSA11461` `01.12`) — Final Technical Report / Informe Técnico Final

- **TitleID / Version:** `CUSA11461` (`01.12`, US `UP4040-CUSA11461_00-CONTROL000000000`, fpkg backport; `CUSA11454` EU untested)
- **Hardware / Firmware:** PS4 Pro, FW 9.00, GoldHEN, 1080p output
- **Engine:** Remedy Northlight (`eboot.bin` + `rl_ps4_f.prx`, `d3d_ps4_f.prx`, `coregame_ps4_f.prx`, `bonsai_ps4_f.prx`)
- **XML (`v1.0.1`):** `out/CUSA11461.xml` (`1896 B`, SHA-256 `31504fae41bae2efca710d8f752aac5d70d6b5592fd9760af79430a52e17a88f`)
- **Release:** `control-01.12-v1.0.1` (`patch1.zip` `1471 B`)

---

## 1. Root Cause & Clock Architecture
1. **30 Hz FlipRate (`d3d_ps4_f.prx`):** `d3d_base + 0x2c01b` unconditionally executes `mov esi, 1` before `call 0x2c026` (`sceVideoOutSetFlipRate(handle, 1)`). `eboot.bin` has no `libSceVideoOut` import, and GoldHEN `game_patch` (`g_PRX = false`) only patches `eboot.bin`.
2. **2x Speed on Unlock (`eboot.bin`):** Gameplay/physics/animations read `Timeline[1]+0x18` (`fdt`) and `Timeline[2]+0x18` (`fdt`) via `GetTimeline(1|2)` (`0x1a51130`), overwritten every frame with fixed `1/30f` (`0x3d088889`) from heap sources (`0x20c7fe248` at `0x00df8903` and `0x20b5d7550` at `0x00df8d81`).
3. **Instrumentation Bugs Resolved:**
   - **Struct padding (`cacacaca`):** `Timeline+0x18` (float 4 B) is followed by 4 B padding (`+0x1c..+0x1f`) before `Timeline+0x20` (`tot_f`, double 8 B). Initial `<fd f d` unpack read `tot_f` misaligned as `-0.00`. Fixed by reading `+0x20` directly as `<d`.
   - **CPU delta vs present-to-present:** `GameTime::Update` (`0x00ac6ef0`) has only an upper clamp at `0x00ac70d5` (`vminss`), no lower clamp, causing `~10 ms` (`~100 FPS`) CPU catch-up spikes on `GameTime+4` despite 60 Hz output. Canonical FPS metric is `N_frames / wall` (`Timeline[1]+0x28`), cross-checked against GoldHEN's FPS overlay.

---

## 2. Implemented Patches (3-Line Atomic `mask` Entry, `v1.0.1`)

### Line 1 — Sitio 1 (`0x00df88dd..0x00df88fc`, 31 B, 1 match)
- **Before:**
  - `0x00df88dd`: `vmovss xmm0, [rbx+0x28]` (`c5fa104328`)
  - `0x00df88e2`: `vmovss [rbp-0x260], xmm0` (`c5fa1185a0fdffff`)
  - `0x00df88ea`: `call 0x1a51130` (`e84188c500`)
  - `0x00df88ef`: `vmovss xmm0, [rbp-0x260]` (`c5fa1085a0fdffff`)
  - `0x00df88f7`: `vmulss xmm0, xmm0, [rax+0x34]` (`c5fa594034`)
- **After:** `e84e88c500c5fa10400cc5fa5d05d15ac600c5fa594034e807532801909090`
  - `call 0x1a51130` → `vmovss xmm0, [rax+0x0c]` → `vminss xmm0, xmm0, [0x01a5e3c0]` (`1/30f` `.rodata`) → `vmulss xmm0, xmm0, [rax+0x34]` → `call 0x0207dc00; nop*3`.
  - Gated by `0x00df8861`/`0x00df887d` (`je 0xdf8993`), so the one-shot only fires in active gameplay (intros/main menu/pause stay 30 Hz by design).

### Line 2 — Sitio 2 (`0x00df8d54..0x00df8d81`, 45 B, 1 match)
- **Before:** `c4c17a104e30bf02000000c4e1e32a00c5fa114dc0c5fb1145b8e8bd83c500c5fa1045c04c897da8c5fa594034`
- **After:** `bf02000000c4e1e32a00c5fb1145b84c897da8e8c483c500c5fa10400cc5fa5d054756c600c5fa594034909090`
  - `mov edi, 2` → `call 0x1a51130` → `vmovss xmm0, [rax+0x0c]` → `vminss xmm0, xmm0, [0x01a5e3c0]` → `vmulss xmm0, xmm0, [rax+0x34]` → `nop*3`.

### Line 3 — Hardened One-Shot Cave (`0x0207db10`, `Offset="+240"` → `0x0207dc00`, 136 B, 1 match)
- Anchored to the last 44 B of RX `filesz` (`0x0207db10..0x0207db3c`, 1 match); writes 136 B into RX page padding (`0x0207dc00..0x02080000`). Flag at `0x0247ac00` in `.bss` page padding (`0x0247abc4..0x0247c000`).
- **Hex (`v1.0.1` published variant):**
  `803df9cf3f0010737e488b0540ea29004885c07472482d50870200a9ff0f0000755d81b81bc00200be010000755181b81ec00200000089c77545488b8828b049004885c974388b790485ff743183ffff742c4883ec08c5fa11042431f6ff90a0192000c5fa1004244883c40885c07407fe058acf3f00c3c60582cf3f0020c3c6057acf3f0040c3c3`
  *(Note: differs from contrast hex in 3 displacement bytes `+0x45`, `+0x4c`, `+0x51` targeting `0x0207dc7e` independent `c3` `ret` instead of `0x0207dc87` `ret`; verified functionally identical via forced branch `0x0207dc4b: 74→eb`)*
- **Sentinel Table (`[0x0247ac00]`):** `0x00` unattempted/gated | `0x01–0x0F` API retries | `0x10` exhausted (16 fails) | `0x20` success (`rax==0`) | `0x40` unsupported build (alignment/signature).
- **Fail-safe:** Missing anchor in another build → `game_patch` skips Line 3 only → Lines 1+2 stay → 30 FPS at `~0.98x`.

---

## 3. Measurements & Validation (`PS4 Pro`, `FW 9.00`, `1080p`, `N/wall`)
- **A2 Identity Check (30 Hz, 3.0 s):** `N=91`, `FPS_avg=30.33`, `speed_fixed=1.0111`, `(N/wall)/30=1.0111`, `residual=0.000000`.
- **Cold-Boot Interior (`v1.0.1`, `pid=1478`, 15 s):** `N=735`, **`49.00 FPS`**, `speed_real=0.9990`, `speed_fixed=1.0004`, `dt_max=21.76 ms`, `0/450 >50 ms`.
- **Post-Guards (`v1.0.1`, 10 s):** `N=437`, **`43.63 FPS`**, `speed_real=0.9975`, `speed_fixed=0.9996`, `dt_max=30.57 ms`.
- **Normal Gameplay + Movement (`v1.0.1`, post-Rest Mode, `pid=76`, 30 s):** `N=1373`, **`45.77 FPS`**, `speed_real=0.9995`, `speed_fixed=0.9971`, `dt_max=79.50 ms`, `1/900 >50 ms`, `0/900 >100 ms` (`flag=0x20`, `fliprate_remover.prx=False`).
- **1x at 3 Framerates:** `30.07 FPS` (`0.9785x`), `38.40 FPS` (`0.9956x`), `51.27 FPS` (`1.0004x`).
- **Safe 30 Hz Degradation:** `30.00–30.15 FPS`, `speed_fixed=0.9837–0.9938` (~1–2% clamp/CPU cost; ~2–3% on `92–102 ms` hitches).
- **Forced Branch (`0x0207dc4b: 74→eb`, 15 s):** `t0=0x00 → t1s=0x00 → end=0x00`, `30.00 FPS`, `0.9855x`, no crash.
- **Negative Control A (sig `0x0207dc28: be→bf`, 10 s):** `t0=0x00 → t1s=0x40 → end=0x40`, `30.00 FPS`, `0.9837x`, no crash.
- **Negative Control B (align `0x0207dc17: 50→51`, 10 s):** `t0=0x00 → t1s=0x40 → end=0x40`, `29.95 FPS`, `0.9836x`, no crash.

---

## 4. Investigated & Discarded
- **Option 1 (`1/60f` fixed step):** Causes slow-motion whenever FPS < 60 (**DERIVED** `~0.68x` at ~41 FPS; earlier `0.9549/0.9288` logs came from misaligned struct parser). Also showed streaming hitch (`88/900 >50 ms` at 60 Hz vs `0/900` at 30 Hz, same route; not reproduced in `v1.0.1` normal movement `1/900 >50 ms`).
- **`fliprate_remover.prx` in `plugins.ini`:** Avoided via self-contained `eboot`→`d3d` GOT hook.
- **Patching `d3d_ps4_f.prx` in FPKG / Live RPC:** FPKG rebuild unnecessary; live RPC is non-persistent.
