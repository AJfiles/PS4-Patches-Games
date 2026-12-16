# Control (`01.12`) — Technical Notes

- **TitleID:** `CUSA11461` (US, tested) — `CUSA11454` (EU, untested)
- **XML:** [`CUSA11461.xml`](CUSA11461.xml)
- **Release:** [`control-01.12-v1.0`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/control-01.12-v1.0)

## Technical Details (EN)
Control v1.0 provides **1 atomic 3-line `60 FPS (1x Speed / Self-Contained)` toggle** (`Author="AJ"`, `AppVer="mask"`, no `fliprate_remover.prx` or `plugins.ini` required):
1. **Sitio 1 (`0x00df88dd`, 31B):** Replaces the fixed `1/30f` step on `Timeline[1]` with semi-fixed `min(Timeline[1]+0x0c, 1/30f) * [rax+0x34]` (using existing `.rodata` `1/30f` at `0x01a5e3c0`) and calls the one-shot FlipRate routine from the freed `nop` padding at `0x00df88f4`.
2. **Sitio 2 (`0x00df8d54`, 45B):** Replaces the fixed `1/30f` step on `Timeline[2]` with `min(Timeline[2]+0x0c, 1/30f) * [rax+0x34]`.
3. **One-Shot FlipRate Hook (`0x0207db10`, `Offset="+240"` → `0x0207dc00`, 80B):** Dynamically resolves `d3d_ps4_f.prx` base via `eboot.bin`'s GOT (`[0x0231c650] - 0x28750`), reads the `sceVideoOut` handle (`[[d3d_base+0x49b028]+4]`), sets a one-shot guard byte at `0x0247ac00`, preserves `xmm0`, and calls `sceVideoOutSetFlipRate(handle, 0)`.

### Measured Results & Limitations (PS4 Pro, FW 9.00, 1080p, fpkg backport)
- **Cold-boot verified (`fliprate_remover.prx` disabled):** `44.13 FPS` average, `speed_fixed = 0.9977` (1.00x).
- **30s Scene Measurements (`Timeline[1]`):**
  - Quiet Interior: `40.63 FPS` avg (`speed = 0.9981x`), GoldHEN overlay `40–45 FPS`.
  - Heavy Combat: `40.77 FPS` avg (`speed = 0.9932x`).
  - Fast Traversal: `41.73 FPS` avg (`speed = 0.9955x`, `>50ms = 1/900`).
- **30 Hz Safety:** Verified at `FlipRate=1` (`30.00 FPS`, `speed = 0.9825x`) — safe even if FlipRate remains 30 Hz.
- **Limitations:** PS4 Pro GPU/CPU limits keep gameplay around ~40–50 FPS rather than locked 60 FPS; drops below 30 FPS will slow logic proportionally (`min(real_dt, 1/30f)`).
- **Tested / Needs Testers:** ✅ `CUSA11461` `01.12` (fpkg backport) on PS4 Pro FW 9.00. ❓ `CUSA11454` (EU), Base PS4, and retail untested.

### Investigated & Discarded
- **Fixed `1/60f` timestep (Option 1):** Causes `FPS/60` slow-motion whenever FPS drops below 60 (`~0.68x` at 41 FPS); replaced by semi-fixed `min(real_dt, 1/30f)`.
- **`fliprate_remover.prx` plugin dependency:** Eliminated by resolving `d3d_ps4_f.prx` GOT + `sceVideoOutSetFlipRate` directly from `eboot.bin`.

---

## Detalles Técnicos (ES)
Control v1.0 incluye **1 toggle atómico de 3 líneas `"60 FPS (1x Speed / Self-Contained)"`** (`Author="AJ"`, `AppVer="mask"`, sin necesidad de `fliprate_remover.prx` ni `plugins.ini`):
1. **Sitio 1 (`0x00df88dd`, 31B):** sustituye el paso fijo `1/30f` en `Timeline[1]` por `min(real_dt, 1/30f)` y llama una sola vez a la rutina de FlipRate desde los `nop` libres.
2. **Sitio 2 (`0x00df8d54`, 45B):** sustituye el paso fijo `1/30f` en `Timeline[2]` por `min(real_dt, 1/30f)`.
3. **Rutina One-Shot FlipRate (`0x0207dc00`, 80B):** resuelve dinámicamente la base de `d3d_ps4_f.prx` desde el GOT de `eboot.bin` y llama una única vez a `sceVideoOutSetFlipRate(handle, 0)`.
- **Probado en:** `CUSA11461` (US) `01.12` (fpkg backport) en PS4 Pro FW 9.00 (~40–45 FPS reales a velocidad `1.00x`). **Sin probar:** `CUSA11454` (EU), PS4 base y retail.
