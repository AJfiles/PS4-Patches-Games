# The Forest (CUSA12398, v01.15) — Installation Guide / Guía de Instalación

## 🇬🇧 English — Hybrid Package (XML + PRX Plugin)

This release contains **2 files** that work together. You only install the plugin **once**; afterwards you enable/disable individual options from **PS4 Cheats Manager**.

### Prerequisites
- GoldHEN with **Enable Plugins = ON** (required for Post-FX toggles to work).
- PS4 Cheats Manager >= 1.0.3 (or FTP on port `2121`).
- Tested on **The Forest `CUSA12398` v01.15** (EU, `EP0238-CUSA12398_00-THEFOREST0000000`, `fpkg` backport `SYSTEM_VER 5.50`) on **PS4 Pro FW 9.00**. Retail builds are untested.

### File 1 — Patch XML
Copy `CUSA12398.xml` to:
```
/user/data/GoldHEN/patches/xml/CUSA12398.xml
```
*(You can upload via FTP port `2121` or install via PS4 Cheats Manager.)*

### File 2 — Companion Plugin (Required for Post-FX toggles only)
Copy `AJ_TheForest_VisualBoost.prx` to:
```
/data/GoldHEN/plugins/AJ_TheForest_VisualBoost.prx
```
Add these exact lines to `/data/GoldHEN/plugins.ini` (do **not** put it under `[default]`):
```ini
[CUSA12398]
/data/GoldHEN/plugins/AJ_TheForest_VisualBoost.prx
```
*(Because it is placed under `[CUSA12398]` and checks `titleid == "CUSA12398"` internally, it never loads or affects any other game.)*

### Important Notes & Exclusions
- **Cold boot required:** fully close and relaunch the game after changing toggles.
- **Post-FX dependency:** the 5 Post-FX toggles (`Disable All Post-FX`, `Motion Blur`, `SSAO`, `Bloom`, `Depth of Field`) **require** `AJ_TheForest_VisualBoost.prx`. Without the plugin they are inert (no crash, flags are written but nothing patches `Il2CppUserAssemblies.prx`). The other 7 toggles (`shadowResolution`, `shadowDistance`, `softVegetation`, `lodBias`, `VSync`, `FOV 90`, `FOV 120`) work with the XML alone.
- **Do not combine:**
  - `Disable All Post-FX (Plugin)` + individual Post-FX toggles (if combined, `All` takes precedence cleanly without crashing).
  - `FOV 90` + `FOV 120` (if combined, last line written wins without crashing; enable only one).
- **Expected notifications on boot:**
  1. `X Patches / Y Patch Lines Applied` (GoldHEN `game_patch`)
  2. `AJ | The Forest VisualBoost: N/7 Post-FX OFF` (or `Ready (0 Post-FX selected in XML)` if none enabled)

### Recommended Preset (~59–61 FPS, minimal visual artifacts)
- `Disable All Post-FX (Plugin)` *(or only `Disable SSAO (Plugin)` if you want to keep Bloom/DoF)*
- `Low Shadow Resolution`
- `Disable Soft Vegetation`
- `FOV 90` *(optional; HUD/menus remain untouched)*
- Leave `Reduce Shadow Distance (50m)` and `Reduce LOD Bias (0.5x)` **OFF** (0 FPS gain, can cause shadow flickering).
- Leave `Enable VSync (No Tearing)` **OFF** for max FPS (~59–61), or turn **ON** to remove screen tearing (~54.4 FPS).

---

## 🇪🇸 Español — Paquete Híbrido (XML + Plugin PRX)

Esta versión contiene **2 archivos** que trabajan juntos. El plugin se instala **una sola vez**; después activas o desactivas cada opción desde **PS4 Cheats Manager**.

### Requisitos
- GoldHEN con **Enable Plugins = ON** (obligatorio para que funcionen los toggles Post-FX).
- PS4 Cheats Manager >= 1.0.3 (o FTP en el puerto `2121`).
- Probado en **The Forest `CUSA12398` v01.15** (EU, `EP0238-CUSA12398_00-THEFOREST0000000`, `fpkg` backport `SYSTEM_VER 5.50`) en **PS4 Pro FW 9.00**. Versión retail sin probar.

### Archivo 1 — XML de parches
Copia `CUSA12398.xml` en:
```
/user/data/GoldHEN/patches/xml/CUSA12398.xml
```
*(Puedes subirlo por FTP en el puerto `2121` o instalarlo con PS4 Cheats Manager.)*

### Archivo 2 — Plugin compañero (solo necesario para los toggles Post-FX)
Copia `AJ_TheForest_VisualBoost.prx` en:
```
/data/GoldHEN/plugins/AJ_TheForest_VisualBoost.prx
```
Añade estas líneas exactas en `/data/GoldHEN/plugins.ini` (**no** lo pongas bajo `[default]`):
```ini
[CUSA12398]
/data/GoldHEN/plugins/AJ_TheForest_VisualBoost.prx
```
*(Al estar bajo `[CUSA12398]` y comprobar `titleid == "CUSA12398"`, nunca se carga ni afecta a otros juegos.)*

### Notas importantes y exclusiones
- **Arranque en frío obligatorio:** cierra el juego por completo y relánzalo tras cambiar toggles.
- **Dependencia Post-FX:** los 5 toggles Post-FX (`Disable All Post-FX`, `Motion Blur`, `SSAO`, `Bloom`, `Depth of Field`) **requieren** `AJ_TheForest_VisualBoost.prx`. Sin el plugin quedan inertes (sin crash: los flags se escriben pero nada parchea `Il2CppUserAssemblies.prx`). Los otros 7 toggles funcionan solo con el XML.
- **No combinar:**
  - `Disable All Post-FX (Plugin)` + toggles Post-FX individuales (si se combinan, `All` domina sin crash).
  - `FOV 90` + `FOV 120` (si se combinan, gana el último sin crash; activa solo uno).
- **Notificaciones esperadas al arrancar:**
  1. `X Patches / Y Patch Lines Applied` (GoldHEN `game_patch`)
  2. `AJ | The Forest VisualBoost: N/7 Post-FX OFF` (o `Ready (0 Post-FX selected in XML)` si no hay ninguno activo)

### Preset recomendado (~59–61 FPS, sin parpadeo)
- `Disable All Post-FX (Plugin)` *(o solo `Disable SSAO (Plugin)` si quieres conservar Bloom/DoF)*
- `Low Shadow Resolution`
- `Disable Soft Vegetation`
- `FOV 90` *(opcional; el HUD/menús se mantienen intactos)*
- Dejar `Reduce Shadow Distance (50m)` y `Reduce LOD Bias (0.5x)` **OFF** (0 FPS de ganancia y pueden causar parpadeo de sombras).
- Dejar `Enable VSync (No Tearing)` **OFF** para máximos FPS (~59–61), o **ON** para quitar el corte de imagen (~54.4 FPS).
