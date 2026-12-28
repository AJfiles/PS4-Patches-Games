# The Forest (`CUSA12398`, `01.15`) — Hybrid Performance & Visual Pack (XML + PRX)

## 🇬🇧 English

- **TitleID:** `CUSA12398` (EU, `EP0238-CUSA12398_00-THEFOREST0000000`)
- **Tested Version:** `01.15` (`fpkg` backport, `SYSTEM_VER=5.50`), **PS4 Pro FW `9.00`** *(retail untested)*
- **Engine:** Unity (IL2CPP v23) — *frame rate is already unlocked natively on PS4 Pro (`sceVideoOutSetFlipRate(handle, 0)`, `vSyncCount=0`)*
- **Package Type:** **Hybrid (2 files)** — [CUSA12398.xml](CUSA12398.xml) (`9,119 B`) + [AJ_TheForest_VisualBoost.prx](../../plugins/AJ_TheForest_VisualBoost/AJ_TheForest_VisualBoost.prx) (`54,880 B`)
- **Install Guide:** [INSTALL.md](INSTALL.md) | **Technical Report:** [evidence/TF-report.md](evidence/TF-report.md)

### Toggles & Measured Impact (1080p native, PS4 Pro, same forest zone)

| Toggle | Requires Plugin? | Measured Gain / Effect | Default Recommendation |
| :--- | :---: | :--- | :---: |
| `Disable All Post-FX (Plugin)` | **Yes** | **`+~6–12 FPS` combined** (recommended preset reached **`62.37 FPS`** vs `49.92` baseline; `1.0000x` speed) | **ON** *(or SSAO solo)* |
| `Disable Motion Blur (Plugin)` | **Yes** | Removes camera motion blur (1/1 PRX point) | Optional *(off if All ON)* |
| `Disable SSAO (Plugin)` | **Yes** | Biggest single Post-FX FPS gain (3/3 PRX points); foliage/trees look brighter/flatter | Optional *(off if All ON)* |
| `Disable Bloom (Plugin)` | **Yes** | Removes Bloom glow (1/1 PRX point) | Optional *(off if All ON)* |
| `Disable Depth of Field (Plugin)` | **Yes** | Removes Depth of Field blur (2/2 PRX points) | Optional *(off if All ON)* |
| `Low Shadow Resolution` | No | **`+1.70 FPS`** (`-0.55 ms`, A/B/A' `54.88 → 56.47 → 54.68`, drift `0.20`) | **ON** |
| `Reduce Shadow Distance (50m)` | No | `~0.00 FPS` (`55.47 → 54.14 → 54.15`); can cause shadow flickering | **OFF** |
| `Disable Soft Vegetation` | No | `+0.00 FPS` (`56.22 → 56.22 → 56.22`, drift `0.00`) | Optional (**ON** in V1) |
| `Reduce LOD Bias (0.5x)` | No | `<= 0 FPS` (`53.57 → 50.36 → 52.94`); can cause shadow flickering | **OFF** |
| `Enable VSync (No Tearing)` | No | Eliminates screen tearing; **`~54.4 FPS`** vs `~60.6 FPS` when frames exceed `16.67 ms` | **OFF** *(optional)* |
| `FOV 90` | No | Gameplay camera FOV `90°` (`HUD/menus untouched`, filtered cave `68°–85°`) | **ON** *(optional)* |
| `FOV 120` | No | Gameplay camera FOV `120°` (`HUD/menus untouched`, strong wide-angle perspective) | **OFF** *(do not combine with FOV 90)* |

### Known Limitations
- **Already unlocked:** *The Forest* runs unlocked natively on PS4 Pro (`1920×1080`). This pack optimizes GPU/Post-FX load and adds VSync/FOV options; it is **not** a "60 FPS unlock".
- **CPU ceiling:** One CPU core sits near `~92%` in gameplay (observed in AJ's captures), limiting `shadowDistance`, `softVegetation`, and `lodBias` to `~0 FPS`.
- **Resolution patches (`720p` / `990p`) are NO-GO:** Forcing `1280×720` or `1760×990` freezes the game at frame 1 on PS4 Pro.
- **Post-FX require the plugin:** `game_patch` only patches `eboot.bin` (`g_PRX=false`). Post-FX scripts live in `Il2CppUserAssemblies.prx`, so `AJ_TheForest_VisualBoost.prx` is required for the 5 Post-FX toggles.
- **Upstream PR (`illusionyy/PS-Game-Patch`):** Not submitted because upstream is XML-only and the 5 Post-FX toggles would be inert without the companion `.prx`.

---

## 🇪🇸 Español

- **TitleID:** `CUSA12398` (EU, `EP0238-CUSA12398_00-THEFOREST0000000`)
- **Versión probada:** `01.15` (`fpkg` backport, `SYSTEM_VER=5.50`), **PS4 Pro FW `9.00`** *(retail sin probar)*
- **Motor:** Unity (IL2CPP v23) — *el framerate ya viene desbloqueado de fábrica en PS4 Pro (`sceVideoOutSetFlipRate(handle, 0)`, `vSyncCount=0`)*
- **Tipo de paquete:** **Híbrido (2 archivos)** — [CUSA12398.xml](CUSA12398.xml) (`9,119 B`) + [AJ_TheForest_VisualBoost.prx](../../plugins/AJ_TheForest_VisualBoost/AJ_TheForest_VisualBoost.prx) (`54,880 B`)
- **Guía de instalación:** [INSTALL.md](INSTALL.md) | **Informe técnico:** [evidence/TF-report.md](evidence/TF-report.md)

### Toggles e impacto medido (1080p nativo, PS4 Pro, misma zona)

| Toggle | ¿Requiere plugin? | Ganancia / Efecto medido | Recomendado |
| :--- | :---: | :--- | :---: |
| `Disable All Post-FX (Plugin)` | **Sí** | **`+~6–12 FPS` combinados** (preset recomendado alcanzó **`62.37 FPS`** vs `49.92` base; velocidad `1.0000x`) | **ON** *(o solo SSAO)* |
| `Disable Motion Blur (Plugin)` | **Sí** | Quita desenfoque de movimiento (1/1 punto PRX) | Opcional *(OFF si All ON)* |
| `Disable SSAO (Plugin)` | **Sí** | Mayor ganancia Post-FX (3/3 puntos PRX); vegetación más brillante/plana | Opcional *(OFF si All ON)* |
| `Disable Bloom (Plugin)` | **Sí** | Quita brillo Bloom (1/1 punto PRX) | Opcional *(OFF si All ON)* |
| `Disable Depth of Field (Plugin)` | **Sí** | Quita profundidad de campo (2/2 puntos PRX) | Opcional *(OFF si All ON)* |
| `Low Shadow Resolution` | No | **`+1.70 FPS`** (`-0.55 ms`, A/B/A' `54.88 → 56.47 → 54.68`, deriva `0.20`) | **ON** |
| `Reduce Shadow Distance (50m)` | No | `~0.00 FPS` (`55.47 → 54.14 → 54.15`); puede parpadear sombras | **OFF** |
| `Disable Soft Vegetation` | No | `+0.00 FPS` (`56.22 → 56.22 → 56.22`, deriva `0.00`) | Opcional (**ON** en V1) |
| `Reduce LOD Bias (0.5x)` | No | `<= 0 FPS` (`53.57 → 50.36 → 52.94`); puede parpadear sombras | **OFF** |
| `Enable VSync (No Tearing)` | No | Elimina cortes de imagen; **`~54.4 FPS`** vs `~60.6 FPS` si baja de `16.67 ms` | **OFF** *(opcional)* |
| `FOV 90` | No | FOV de gameplay `90°` (`HUD/menús intactos`, cave filtrado `68°–85°`) | **ON** *(opcional)* |
| `FOV 120` | No | FOV de gameplay `120°` (`HUD/menús intactos`, gran angular fuerte) | **OFF** *(no combinar con FOV 90)* |

### Limitaciones conocidas
- **Ya desbloqueado de fábrica:** *The Forest* corre desbloqueado en PS4 Pro (`1920×1080`). Este paquete optimiza GPU/Post-FX y añade VSync/FOV; **no** es un "unlock 60 FPS".
- **Techo CPU:** un núcleo CPU ronda `~92%` en partida (observado en las capturas de AJ), limitando `shadowDistance`, `softVegetation` y `lodBias` a `~0 FPS`.
- **Resoluciones `720p` / `990p` = NO-GO:** forzar `1280×720` o `1760×990` congela el juego en el frame 1 en PS4 Pro.
- **Post-FX requiere plugin:** `game_patch` solo parchea `eboot.bin` (`g_PRX=false`). Los scripts Post-FX viven en `Il2CppUserAssemblies.prx`, por lo que `AJ_TheForest_VisualBoost.prx` es obligatorio para los 5 toggles Post-FX.
- **PR upstream (`illusionyy/PS-Game-Patch`):** no se envía porque upstream es solo XML y los 5 toggles Post-FX quedarían inertes sin el `.prx` compañero.

## Credits / Créditos
- **AJ** — Reverse engineering, plugin development (`AJ_TheForest_VisualBoost.prx`), XML toggles, testing & verification.
- **OpenOrbis Team** (`OpenOrbis PS4 Toolchain v0.5.3`) & **GoldHEN Team** (`GoldHEN_Plugins_SDK` commit `bcea3c7ef01dac6d7f9f49ebf9e90fe66d86f5f7`, `libGoldHEN_Hook.a`).
- **Safety:** `AJ_TheForest_VisualBoost.prx` uses both a `plugins.ini` `[CUSA12398]` entry and an internal `titleid == "CUSA12398"` gate, plus exact 6-byte prologue checks that abort safely on mismatch.
- **Cold-boot verified Post-FX notifications:** `All 7/7`, `SSAO 3/3`, `Motion Blur 1/1`, `Bloom 1/1`, `Depth of Field 2/2`.
