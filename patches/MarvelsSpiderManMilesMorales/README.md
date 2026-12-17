# Marvel's Spider-Man: Miles Morales (`01.14`) — Technical Notes

- **TitleIDs:** `CUSA17722` (tested), `CUSA17776`, `CUSA20177`, `CUSA17839`, `CUSA18748`
- **XML:** [`CUSA17722.xml`](CUSA17722.xml) (`4796 B`, SHA-256 `8ab170160817e019740e10c5726154a5b42f64d482cc462644cd7535cb345cef`)
- **Release:** [`mm-01.14-v1.0.2`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/mm-01.14-v1.0.2) (`PatchVer="1.0.2"`)

## Technical Details (EN)
All 6 toggles use version-agnostic `mask` patterns in `eboot.bin`:
1. **60 FPS Unlock** (`Author="AJ, illusion"`): Port of `illusion`'s `01.09` patch. Matches `RenderPipeline::WaitFor` + float table (`Offset +36` → `0x039b6804`, `30.0f` → `60.0f`).
2. **Disable Motion Blur**: Patches `MotionBlurEnable` (`0x06907533`) initializers (`1` → `0`).
3. **Reduce Draw Distance (640m)**: Patches `HibernateInstDrawDistance` (`0x06907564`) and `60Hz` variant (`0x06907568`) from `1280.0f` → `640.0f`.
4. **Reduce Off-Screen Draw Distance (150m)**: Patches `HibernateInstOffScrDrawDistance` (`0x0690756c`) and `60Hz` variant (`0x06907570`) from `300.0f` → `150.0f`.
5. **Reduce GPU Particles**: Caps `MaxVFXGPUParticles` (`0x069075ec`) from `32768` → `16384`.
6. **Reduce Ambient Animation Distance (64m)**: Lowers `AmbientAnimationFadeDistance` (`0x06907594`, plus two code-embedded `128.0f` sites at `0x0200ef42` and `0x0200f176`) from `128.0f` → `64.0f`.
   - **v1.0.2 (`PatchVer="1.0.2"`):** Replaced duplicate Line 2 with an explicit 1-match `mask` for `0x0200f176` (`file 0x1c1316c`, `Offset="+10"`, order-independent; functionally identical — both sites verified `00008042` = `64.0` in `pid=152` before and `pid=173` cold-boot after, alongside `0x039b6804 = 00007042` `60.0` and `"6 Patches / 14 Patch Lines Applied"`).

### Measured Results (PS4 Pro, 1080p, FW 9.00, fpkg backport)
- Baseline (60 FPS only, open city): `35–40 FPS`
- With all 6 toggles: open city `40–50 FPS`, standing in traffic `45–60 FPS`, combat `35–50 FPS` (stable), cutscenes `45–59 FPS`.

### Investigated & Discarded
- **DRS Lock (`0x0588cbdc` → `2`)**: Marginal/no visual or FPS difference (DRS already stays on the lowest Pro step `2304x1296` at 60 FPS).
- **Static DRS Ladder Resolution Patch (`1080p` / `720p`)**: Equalizing all 3 ladder steps breaks the engine's strictly-decreasing invariant at init and crashes on boot (`720p` also hangs the GPU below the engine minimum).

---

## Detalles Técnicos (ES)
Los 6 toggles usan patrones `mask` multiversión sobre `eboot.bin`:
- **60 FPS Unlock** (`AJ, illusion`): Port del parche `01.09` de `illusion` (`0x039b6804`, `30.0f` → `60.0f`).
- **5 toggles de rendimiento** (`AJ`): `MotionBlurEnable = 0`, `HibernateInstDrawDistance = 640m`, `HibernateInstOffScrDrawDistance = 150m`, `MaxVFXGPUParticles = 16384`, `AmbientAnimationFadeDistance = 64m` (`v1.0.2`: `Line 2` duplicada reemplazada por `mask` único explícito para `0x0200f176`; funcionalmente idéntico, medido en `pid=152` y en frío `pid=173` con `0x0200ef42 = 0x0200f176 = 00008042` `64.0`, `0x039b6804 = 00007042` `60.0` y `"6 Patches / 14 Patch Lines Applied"`).
- **Probado en:** `CUSA17722` `01.14` (fpkg backport) en PS4 Pro FW 9.00. **Sin probar:** PS4 base, retail y otras regiones.
