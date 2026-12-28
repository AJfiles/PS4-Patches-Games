# The Forest (`CUSA12398`, `01.15`) — Hybrid Performance & Visual Pack (XML + PRX)

## 🇬🇧 English

- **TitleID:** `CUSA12398` (EU, `EP0238-CUSA12398_00-THEFOREST0000000`)
- **Tested Version:** `01.15` (`fpkg` backport, `SYSTEM_VER=5.50`), **PS4 Pro FW `9.00`** *(retail untested)*
- **Engine:** Unity (IL2CPP v23) — *frame rate is already unlocked natively on PS4 Pro (`sceVideoOutSetFlipRate(handle, 0)`, `vSyncCount=0`)*
- **Package Type:** **Hybrid (2 files)** — [CUSA12398.xml](CUSA12398.xml) (`9,119 B`) + [AJ_TheForest_VisualBoost.prx](plugin/AJ_TheForest_VisualBoost.prx) (`54,880 B`)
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
- **Tipo de paquete:** **Híbrido (2 archivos)** — [CUSA12398.xml](CUSA12398.xml) (`9,119 B`) + [AJ_TheForest_VisualBoost.prx](plugin/AJ_TheForest_VisualBoost.prx) (`54,880 B`)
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

---

<!-- FULL_RELEASE_NOTES_F5 -->
## Full Release Notes / Notas Completas (`tf-01.15-v1.0`)

## English — The Forest (01.15, v1.0)

- **TitleIDs:** `CUSA12398` (EU `EP0238-CUSA12398_00-THEFOREST0000000`, tested) | Other regions / retail: untested
- **Tested Build:** `01.15` (`fpkg` backport, `SYSTEM_VER 5.50`), PS4 Pro FW `9.00` (`eboot.bin` SHA-256 `572073b1c1c90aee653e5920948c577f82e1e7c79b57addc46a1f90f1bf9661d`, `AppVer="mask"`, tested on this dump only)
- **Requirements:** GoldHEN + **PS4 Cheats Manager >= 1.0.3** + **Enable Plugins = ON** (`game_patch.prx` for XML + `AJ_TheForest_VisualBoost.prx` for the 5 Post-FX toggles)
- **Technical README:** [`patches/TheForest/README.md`](https://github.com/AJfiles/PS4-Patches-Games/blob/main/patches/TheForest/README.md) | **Full Report:** [`patches/TheForest/evidence/TF-report.md`](https://github.com/AJfiles/PS4-Patches-Games/blob/main/patches/TheForest/evidence/TF-report.md)

> **Note:** *The Forest* is **already unlocked natively** on PS4 Pro (`sceVideoOutSetFlipRate(handle, 0)`, `vSyncCount=0`). This pack is a **performance / visual boost**, NOT a "60 FPS unlock".

### Toggles (12 independent toggles / 20 patch lines)

| Toggle | What it does | What to expect | Cost / trade-off | Plugin? |
| :--- | :--- | :--- | :--- | :---: |
| **Disable All Post-FX (Plugin)** | Disables MotionBlur, SSAO, Bloom & DoF (`7/7`) | Biggest FPS boost (preset **`62.37 FPS`** vs `49.92` baseline) | Do not combine with individual Post-FX toggles | **Yes** |
| **Disable Motion Blur (Plugin)** | Disables camera motion blur (`1/1`) | Clearer image in motion | Do not combine with `All` | **Yes** |
| **Disable SSAO (Plugin)** | Disables Ambient Occlusion (`3/3`) | Biggest single Post-FX FPS gain | Foliage/trees look brighter/flatter; do not combine with `All` | **Yes** |
| **Disable Bloom (Plugin)** | Disables Bloom glow (`1/1`) | Cleaner highlights | Do not combine with `All` | **Yes** |
| **Disable Depth of Field (Plugin)** | Disables Depth of Field blur (`2/2`) | Sharper distant scenes | Do not combine with `All` | **Yes** |
| **Low Shadow Resolution** | Forces `shadowResolution = 0` (Low) | **`+1.70 FPS`** (`-0.55 ms`, A/B/A' `54.88 → 56.47 → 54.68`) | Lower shadow sharpness | No |
| **Reduce Shadow Distance (50m)** | Caps `shadowDistance` `147m → 50m` | `~0.00 FPS` (`55.47 → 54.14 → 54.15`) | Can flicker shadows — **OFF recommended** | No |
| **Disable Soft Vegetation** | Forces `softVegetation = 0` | `+0.00 FPS` (`56.22 → 56.22 → 56.22`) | Optional | No |
| **Reduce LOD Bias (0.5x)** | Halves `lodBias` `1.0 → 0.5` | `<=0 FPS` (`53.57 → 50.36 → 52.94`) | Can flicker shadows — **OFF recommended** | No |
| **Enable VSync (No Tearing)** | Forces `vSyncCount = 1` | Eliminates screen tearing | `~54.4 FPS` vs `~60.6` when frames > `16.67 ms` | No |
| **FOV 90** | Gameplay camera FOV `90°` (cave `68°–85°`) | Balanced wider view, HUD/menus untouched | Do not combine with `FOV 120` | No |
| **FOV 120** | Gameplay camera FOV `120°` (cave `68°–85°`) | Strong wide-angle, HUD/menus untouched | Hands/items appear closer; do not combine with `FOV 90` | No |

### Measured Results (PS4 Pro, 1080p native, FW 9.00, same forest zone, cold boot `3×10 s`)
- **Stock baseline:** **`49.92 FPS`** (`20.03 ms`, `1.0004x` real-time)
- **Recommended preset** (`Disable All Post-FX` + `Low Shadow Resolution` + `Disable Soft Vegetation` + `FOV 90`): **`62.37 FPS`** (`16.04 ms`, `Time.time = 1.0000x`, `~60 FPS` CPU-bound ceiling with one core ~92%)
- **Verified Post-FX boot notifications:** `All 7/7`, `SSAO 3/3`, `Motion Blur 1/1`, `Bloom 1/1`, `Depth of Field 2/2`

### Limitations
- **720p / 990p = NO-GO:** Forcing `1280×720` or `1760×990` freezes the game at frame 1 on PS4 Pro.
- **Post-FX require plugin:** `game_patch` has `g_PRX=false`; without `AJ_TheForest_VisualBoost.prx` the 5 Post-FX toggles are inert (no crash). The 7 direct toggles work with XML alone.
- **CPU-bound ceiling (~60 FPS):** `shadowDistance`, `softVegetation`, and `lodBias` give ~0 FPS.
- **Mutual exclusions:** Do not combine `Disable All Post-FX` with individual Post-FX toggles; do not combine `FOV 90` with `FOV 120`.

### Installation (2-file hybrid)
1. **File 1 (XML):** Upload `CUSA12398.xml` via FTP (`2121`) to `/user/data/GoldHEN/patches/xml/CUSA12398.xml` — *or import `patch1.zip` (XML-only) in PS4 Cheats Manager (USB/HDD)*.
2. **File 2 (Plugin — required for Post-FX only):** Upload `AJ_TheForest_VisualBoost.prx` via FTP to `/data/GoldHEN/plugins/AJ_TheForest_VisualBoost.prx` and add this exact block to `/data/GoldHEN/plugins.ini`:
```ini
[CUSA12398]
/data/GoldHEN/plugins/AJ_TheForest_VisualBoost.prx
```
3. Ensure GoldHEN **Enable Plugins = ON**.
4. Select desired toggles in **PS4 Cheats Manager → Patches → The Forest**.
5. **Fully close and relaunch the game** (cold boot required).

### Tested / Needs Testers
- ✅ `CUSA12398` (EU) `01.15` (`fpkg` backport, `SYSTEM_VER 5.50`) on PS4 Pro FW `9.00` — **AJ**
- ❓ Retail `01.15`, Base PS4, and other regions need testers.

### Credits
- **AJ** — Reverse engineering, plugin development (`AJ_TheForest_VisualBoost.prx`), XML toggles & verification.
- **PS4 Scene** — **GoldHEN**, **PS4 Cheats Manager**, **ps4debug-NG** (`Pharaoh2k`), **OpenOrbis PS4 Toolchain** (`v0.5.3`), **GoldHEN Plugins SDK** (`bcea3c7e...`).

### Asset Hashes
| Asset | Size | SHA-256 |
| :--- | :---: | :--- |
| `CUSA12398.xml` | `9,119 B` | `602885b06db89d330a4e5c9041b4ca0115a3c45334a48a24f441ecb5bcf64475` |
| `AJ_TheForest_VisualBoost.prx` | `54,880 B` | `7b6630df13ed193fa05c4ecba292ab773ccc36cbf5bfd37f25be47b71a20ddeb` |
| `patch1.zip` *(XML-only; inner XML = `602885b0...`)* | `2,547 B` | `70458d5182ff1434aac59954ff4597b072006a407737872cd52fa3dfef9db70f` |

---

## Español — The Forest (01.15, v1.0)

- **TitleIDs:** `CUSA12398` (EU `EP0238-CUSA12398_00-THEFOREST0000000`, probado) | Otras regiones / retail: sin probar
- **Build probado:** `01.15` (`fpkg` backport, `SYSTEM_VER 5.50`), PS4 Pro FW `9.00` (`eboot.bin` SHA-256 `572073b1c1c90aee653e5920948c577f82e1e7c79b57addc46a1f90f1bf9661d`, `AppVer="mask"`, probado solo en este dump)
- **Requisitos:** GoldHEN + **PS4 Cheats Manager >= 1.0.3** + **Enable Plugins = ON** (`game_patch.prx` para XML + `AJ_TheForest_VisualBoost.prx` para los 5 toggles Post-FX)
- **README técnico:** [`patches/TheForest/README.md`](https://github.com/AJfiles/PS4-Patches-Games/blob/main/patches/TheForest/README.md) | **Informe completo:** [`patches/TheForest/evidence/TF-report.md`](https://github.com/AJfiles/PS4-Patches-Games/blob/main/patches/TheForest/evidence/TF-report.md)

> **Nota:** *The Forest* **ya viene desbloqueado de fábrica** en PS4 Pro (`sceVideoOutSetFlipRate(handle, 0)`, `vSyncCount=0`). Este paquete es un **boost de rendimiento / visuales**, NO un "unlock 60 FPS".

### Toggles (12 toggles independientes / 20 líneas)

| Toggle | Qué hace | Qué esperar | Coste / compromiso | ¿Plugin? |
| :--- | :--- | :--- | :--- | :---: |
| **Disable All Post-FX (Plugin)** | Desactiva MotionBlur, SSAO, Bloom y DoF (`7/7`) | Mayor salto de FPS (preset **`62.37 FPS`** vs `49.92` base) | No combinar con los individuales | **Sí** |
| **Disable Motion Blur (Plugin)** | Apaga desenfoque de movimiento (`1/1`) | Imagen más limpia al girar | No combinar con `All` | **Sí** |
| **Disable SSAO (Plugin)** | Apaga oclusión ambiental (`3/3`) | Mayor ganancia Post-FX individual | Vegetación más brillante/plana; no combinar con `All` | **Sí** |
| **Disable Bloom (Plugin)** | Apaga brillo Bloom (`1/1`) | Luces más limpias | No combinar con `All` | **Sí** |
| **Disable Depth of Field (Plugin)** | Apaga profundidad de campo (`2/2`) | Fondo más nítido | No combinar con `All` | **Sí** |
| **Low Shadow Resolution** | Fuerza `shadowResolution = 0` (Low) | **`+1.70 FPS`** (`-0.55 ms`, A/B/A' `54.88 → 56.47 → 54.68`) | Sombras menos nítidas | No |
| **Reduce Shadow Distance (50m)** | Limita `shadowDistance` `147m → 50m` | `~0.00 FPS` (`55.47 → 54.14 → 54.15`) | Puede parpadear sombras — **OFF recomendado** | No |
| **Disable Soft Vegetation** | Fuerza `softVegetation = 0` | `+0.00 FPS` (`56.22 → 56.22 → 56.22`) | Opcional | No |
| **Reduce LOD Bias (0.5x)** | Divide `lodBias` `1.0 → 0.5` | `<=0 FPS` (`53.57 → 50.36 → 52.94`) | Puede parpadear sombras — **OFF recomendado** | No |
| **Enable VSync (No Tearing)** | Fuerza `vSyncCount = 1` | Elimina cortes de imagen (*tearing*) | `~54.4 FPS` vs `~60.6` si baja de `16.67 ms` | No |
| **FOV 90** | FOV de juego `90°` (cave `68°–85°`) | Vista equilibrada, HUD/menús intactos | No combinar con `FOV 120` | No |
| **FOV 120** | FOV de juego `120°` (cave `68°–85°`) | Gran angular fuerte, HUD/menús intactos | Manos/objetos se ven más cerca; no combinar con `FOV 90` | No |

### Resultados medidos (PS4 Pro, 1080p nativo, FW 9.00, misma zona, frío `3×10 s`)
- **Base de fábrica:** **`49.92 FPS`** (`20.03 ms`, `1.0004x` real)
- **Preset recomendado** (`Disable All Post-FX` + `Low Shadow Resolution` + `Disable Soft Vegetation` + `FOV 90`): **`62.37 FPS`** (`16.04 ms`, `Time.time = 1.0000x`, techo `~60 FPS` CPU-bound con un núcleo ~92%)
- **Notificaciones Post-FX verificadas en frío:** `All 7/7`, `SSAO 3/3`, `Motion Blur 1/1`, `Bloom 1/1`, `Depth of Field 2/2`

### Limitaciones
- **720p / 990p = NO-GO:** Forzar `1280×720` o `1760×990` congela el juego en el frame 1 en PS4 Pro.
- **Post-FX requieren plugin:** `game_patch` tiene `g_PRX=false`; sin `AJ_TheForest_VisualBoost.prx` los 5 toggles Post-FX quedan inertes (sin crash). Los 7 directos funcionan solo con el XML.
- **Techo CPU (~60 FPS):** `shadowDistance`, `softVegetation` y `lodBias` dan ~0 FPS.
- **Exclusiones mutuas:** No combinar `Disable All Post-FX` con los individuales; no combinar `FOV 90` con `FOV 120`.

### Instalación (híbrida de 2 archivos)
1. **Archivo 1 (XML):** Sube `CUSA12398.xml` por FTP (`2121`) a `/user/data/GoldHEN/patches/xml/CUSA12398.xml` — *o importa `patch1.zip` (solo XML) en PS4 Cheats Manager (USB/HDD)*.
2. **Archivo 2 (Plugin — solo necesario para Post-FX):** Sube `AJ_TheForest_VisualBoost.prx` por FTP a `/data/GoldHEN/plugins/AJ_TheForest_VisualBoost.prx` y añade este bloque exacto en `/data/GoldHEN/plugins.ini`:
```ini
[CUSA12398]
/data/GoldHEN/plugins/AJ_TheForest_VisualBoost.prx
```
3. Activa **Enable Plugins = ON** en GoldHEN.
4. Marca los toggles deseados en **PS4 Cheats Manager → Patches → The Forest**.
5. **Cierra el juego por completo y relánzalo** (arranque en frío obligatorio).

### Probado / Sin probar
- ✅ `CUSA12398` (EU) `01.15` (`fpkg` backport, `SYSTEM_VER 5.50`) en PS4 Pro FW `9.00` — **AJ**
- ❓ Retail `01.15`, PS4 base y otras regiones necesitan testers.

### Créditos
- **AJ** — Ingeniería inversa, desarrollo del plugin (`AJ_TheForest_VisualBoost.prx`), toggles XML y verificación.
- **Escena PS4** — **GoldHEN**, **PS4 Cheats Manager**, **ps4debug-NG** (`Pharaoh2k`), **OpenOrbis PS4 Toolchain** (`v0.5.3`), **GoldHEN Plugins SDK** (`bcea3c7e...`).

### Hashes de assets
| Asset | Tamaño | SHA-256 |
| :--- | :---: | :--- |
| `CUSA12398.xml` | `9,119 B` | `602885b06db89d330a4e5c9041b4ca0115a3c45334a48a24f441ecb5bcf64475` |
| `AJ_TheForest_VisualBoost.prx` | `54,880 B` | `7b6630df13ed193fa05c4ecba292ab773ccc36cbf5bfd37f25be47b71a20ddeb` |
| `patch1.zip` *(solo XML; XML interno = `602885b0...`)* | `2,547 B` | `70458d5182ff1434aac59954ff4597b072006a407737872cd52fa3dfef9db70f` |
