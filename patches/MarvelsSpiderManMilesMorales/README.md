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

---

<!-- FULL_RELEASE_NOTES_F5 -->
## Full Release Notes / Notas Completas (`mm-01.14-v1.0.2`)

🇬🇧 English — Marvel's Spider-Man: Miles Morales (01.14, v1.0.2)

TitleIDs: CUSA17722 (tested), CUSA17776, CUSA20177, CUSA17839, CUSA18748 (mask, version-agnostic)
Tested Version: 01.14 (AppVer="mask")
Requirements: GoldHEN + PS4 Cheats Manager >= 1.0.3 + Enable Plugins (for game_patch.prx). No additional plugins.
Technical README: patches/MarvelsSpiderManMilesMorales/README.md

What changed in v1.0.2 (PatchVer="1.0.2"): Replaced the duplicate Line 2 of Reduce Ambient Animation Distance (64m) with an explicit 1-match mask for site 2 (0x0200f176, file 0x1c1316c, Offset="+10"). Functionally identical and order-independent — both sites verified 00008042 (64.0) on cold boot (pid=173, "6 Patches / 14 Patch Lines Applied"). Toggle names unchanged: your ON/OFF state is preserved.

Toggles (6 independent toggles / 14 patch lines — enable only what you want):
| Toggle | What it does | What to expect | Cost / trade-off |
| :- | :- | :- | :- |
| 60 FPS | Raises the FPS cap 30.0→60.0 (mask) | Gameplay at ~60 FPS; main menu stays 30 Hz (separate code path, not patched) | Higher CPU/GPU load; may dip in heavy scenes |
| Disable Motion Blur | MotionBlurEnable = 0 | Motion blur off, clearer image in motion | Visual preference; no FPS claim |
| Reduce Hibernate Draw Distance (640m) | HibernateInstDrawDistance 1280→640 m | Fewer distant instances drawn; CPU/GPU savings | Possible pop-in at distance |
| Reduce Off-Screen Draw Distance (150m) | HibernateInstOffScrDrawDistance 300→150 m | Less off-screen draw/streaming work | Possible pop-in when turning fast |
| Reduce GPU Particles | MaxVFXGPUParticles 32768→16384 | Helps sustained FPS in heavy VFX scenes | Lower particle density |
| Reduce Ambient Animation Distance (64m) | AmbientAnimationFadeDistance 128→64 m (both code sites since v1.0.2) | Cheaper ambient/crowd animations | Ambient animations fade closer |

Measured Results (PS4 Pro, FW 9.00, 1080p):
- Gameplay: 60 FPS via GoldHEN FPS counter with the 60 FPS toggle.
- Cold-boot RAM verification (v1.0.2, pid=173): "6 Patches / 14 Patch Lines Applied"; FPS cap 0x039b6804 = 60.0; both ambient-animation sites 0x0200ef42 & 0x0200f176 = 64.0.
- Earlier cold boot (pid=222): Motion Blur = 0, Hibernate Draw Distance = 640.0, GPU Particles = 16384.
- Pause menu: the FPS counter may fluctuate while paused — cosmetic (the engine presents UI frames on demand), not a patch defect.

Limitations: Main menu remains 30 Hz by design (separate code path). Distance/particle toggles trade visual density for performance. Mask is version-agnostic but only tested on 01.14. Toggles are independent; combine freely.
Installation: FTP CUSA17722.xml to /user/data/GoldHEN/patches/xml/ or USB/HDD patch1.zip via PS4 Cheats Manager. Activate toggles in Cheats Manager → Patches, close the game COMPLETELY and relaunch (GoldHEN applies at cold boot).
Tested / Needs Testers: ✅ CUSA17722 01.14 (PS4 Pro FW 9.00). ❓ CUSA17776 / CUSA20177 / CUSA17839 / CUSA18748, Base PS4, other game versions.
Credits: AJ; illusion (base 60 FPS patch); GoldHEN; PS4 Cheats Manager; ps4debug-NG (Pharaoh2k).

🇪🇸 Español — Marvel's Spider-Man: Miles Morales (01.14, v1.0.2)

TitleIDs: CUSA17722 (probado), CUSA17776, CUSA20177, CUSA17839, CUSA18748 (mask, multiversión)
Versión probada: 01.14 (AppVer="mask")
Requisitos: GoldHEN + PS4 Cheats Manager >= 1.0.3 + Enable Plugins (para game_patch.prx). Sin plugins adicionales.
README técnico: patches/MarvelsSpiderManMilesMorales/README.md

Cambios en v1.0.2 (PatchVer="1.0.2"): Se sustituye la Line 2 duplicada de Reduce Ambient Animation Distance (64m) por un mask único explícito de 1 coincidencia para el sitio 2 (0x0200f176, file 0x1c1316c, Offset="+10"). Funcionalmente idéntico e independiente del orden — ambos sitios verificados 00008042 (64.0) en frío (pid=173, "6 Patches / 14 Patch Lines Applied"). Nombres de toggles sin cambios: tu estado ON/OFF se conserva.

Toggles (6 toggles independientes / 14 líneas — activa solo lo que quieras):
| Toggle | Qué hace | Qué esperar | Coste / compromiso |
| :- | :- | :- | :- |
| 60 FPS | Sube el cap de FPS 30.0→60.0 (mask) | Gameplay a ~60 FPS; el menú principal sigue a 30 Hz (ruta de código aparte, no parcheada) | Más carga de CPU/GPU; puede caer en escenas pesadas |
| Desactivar desenfoque de movimiento | MotionBlurEnable = 0 | Sin motion blur, imagen más nítida en movimiento | Preferencia visual; sin promesa de FPS |
| Reducir distancia de dibujado hibernate (640m) | HibernateInstDrawDistance 1280→640 m | Menos instancias lejanas dibujadas; ahorro CPU/GPU | Posible pop-in a distancia |
| Reducir distancia de dibujado fuera de pantalla (150m) | HibernateInstOffScrDrawDistance 300→150 m | Menos trabajo de dibujado/streaming fuera de pantalla | Posible pop-in al girar rápido |
| Reducir partículas GPU | MaxVFXGPUParticles 32768→16384 | Ayuda a sostener FPS en escenas con muchos efectos | Menor densidad de partículas |
| Reducir distancia de animación ambiental (64m) | AmbientAnimationFadeDistance 128→64 m (ambos sitios desde v1.0.2) | Animaciones ambientales/multitudes más baratas | Las animaciones ambientales se desvanecen más cerca |

Resultados medidos (PS4 Pro, FW 9.00, 1080p):
- Gameplay: 60 FPS con el contador de GoldHEN y el toggle 60 FPS.
- Verificación en frío (v1.0.2, pid=173): "6 Patches / 14 Patch Lines Applied"; cap 0x039b6804 = 60.0; ambos sitios de animación ambiental 0x0200ef42 y 0x0200f176 = 64.0.
- Frío anterior (pid=222): Motion Blur = 0, Hibernate Draw Distance = 640.0, Partículas GPU = 16384.
- Menú de pausa: el contador puede fluctuar en pausa — cosmético (el motor presenta frames de UI bajo demanda), no es defecto del parche.

Limitaciones: El menú principal queda a 30 Hz por diseño (ruta aparte). Los toggles de distancia/partículas cambian densidad visual por rendimiento. El mask es multiversión pero solo se probó en 01.14. Toggles independientes; combínalos libremente.
Instalación: FTP CUSA17722.xml a /user/data/GoldHEN/patches/xml/ o USB/HDD patch1.zip vía PS4 Cheats Manager. Activa los toggles en Cheats Manager → Patches, cierra el juego COMPLETAMENTE y relánzalo (GoldHEN aplica en frío).
Probado / Sin probar: ✅ CUSA17722 01.14 (PS4 Pro FW 9.00). ❓ CUSA17776 / CUSA20177 / CUSA17839 / CUSA18748, PS4 base, otras versiones.
Créditos: AJ; illusion (parche base 60 FPS); GoldHEN; PS4 Cheats Manager; ps4debug-NG (Pharaoh2k).

Asset Hashes (SHA-256)
CUSA17722.xml (4796 B): 8ab170160817e019740e10c5726154a5b42f64d482cc462644cd7535cb345cef
patch1.zip (1613 B, contains patches/xml/CUSA17722.xml = 8ab170160817e019740e10c5726154a5b42f64d482cc462644cd7535cb345cef): d7f29d3302cfa8449c604ec7ea7b6037aedf0ec27aa5bb1d4dd3dbed06943e0a
