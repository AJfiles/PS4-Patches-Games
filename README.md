# PS4-Patches-Games

[![Platform](https://img.shields.io/badge/Platform-PS4%20(GoldHEN)-blue)](#)
[![Patch Type](https://img.shields.io/badge/Type-GoldHEN%20Mask%20XML-green)](#)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow)](LICENSE)

🌐 **Language / Idioma:** [🇬🇧 English](#-english) | [🇪🇸 Español](#-español)

---

## 🇬🇧 English

### Index
- [📋 Requirements](#-requirements)
- [💾 Installation](#-installation)
- [▶️ Activation](#️-activation)
- [🎮 Games](#-games)
- [🔬 Investigated & Discarded](#-investigated--discarded)
- [🙏 Credits](#-credits)
- [⚖️ License & Disclaimer](#️-license--disclaimer)

### 📋 Requirements
- Jailbroken PS4 with **GoldHEN**
- **PS4 Cheats Manager >= 1.0.3** (XML patch support)
- **Plugins / Patch Engine enabled** in GoldHEN settings (*GoldHEN → Plugin Settings / Enable Plugins*, required for `game_patch.prx` and *The Forest*'s companion plugin; *Control* requires **no** additional plugin)

### 💾 Installation
- **Method A — FTP (single XML):** Upload `CUSAXXXXX.xml` from the game's Release to `/user/data/GoldHEN/patches/xml/CUSAXXXXX.xml`.
- **Method B — USB (`patch1.zip`):** Copy `patch1.zip` to a USB root → **PS4 Cheats Manager → Update → Update Cheats, Patches, Plugins (USB)**.
- **Method C — HDD (`patch1.zip`):** Copy `patch1.zip` via FTP to `/user/data/CheatsManager/backup/patches/patch1.zip` → **Update (HDD)**.
- *Hybrid games (e.g., **The Forest**):* Also copy the `.prx` to `/data/GoldHEN/plugins/` and add its `[TitleID]` block to `/data/GoldHEN/plugins.ini` (see game README).

### ▶️ Activation
1. Open **PS4 Cheats Manager → Patches → [Game]**.
2. Enable the desired toggles.
3. **Close the game completely** and relaunch it (GoldHEN patches apply at cold boot).

---

### 🎮 Games

> **Repository layout convention:** Every game lives under `patches/<Game>/` (with any optional companion `.prx` plugin inside `patches/<Game>/plugin/`). Full toggle tables, measured numbers, limitations, and asset hashes live inside each game's `README.md`.

1. **Marvel's Spider-Man: Miles Morales (`01.14`, `CUSA17722`)** — 60 FPS unlock + 5 independent performance/visual toggles (`35–40` → `40–50` moving / `45–60` standing on PS4 Pro).  
   [`patches/MarvelsSpiderManMilesMorales/`](patches/MarvelsSpiderManMilesMorales/README.md) · [`mm-01.14-v1.0.2`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/mm-01.14-v1.0.2)
2. **Jump Force (`03.03`, `CUSA11638`)** — Atomic 2-line 60 FPS unlock (`t.MaxFPS` + `FPSMode=FPS60`, `0.92x–1.00x` speed on PS4 Pro).  
   [`patches/JumpForce/`](patches/JumpForce/README.md) · [`jf-03.03-v1.0`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/jf-03.03-v1.0)
3. **Control (`01.12`, `CUSA11461`)** — Self-contained 3-line 60 FPS unlock at 1x speed (no extra plugin needed, `~35–55 FPS` on PS4 Pro).  
   [`patches/Control/`](patches/Control/README.md) · [`control-01.12-v1.0.1`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/control-01.12-v1.0.1)
4. **Assassin's Creed Valhalla (`08.00`, `CUSA18534`)** — 1-line `mask` 60 FPS unlock at 1x speed (`~60` menus, `32.47–48.00 FPS` measured gameplay on PS4 Pro).  
   [`patches/AssassinsCreedValhalla/`](patches/AssassinsCreedValhalla/README.md) · [`acv-08.00-v1.0.1`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/acv-08.00-v1.0.1)
5. **Marvel's Spider-Man (2018) (`01.19`, `CUSA02299`)** — `illusion`'s 60 FPS + Debug Menu preserved, plus 4 `mask` toggles (`+7.26 FPS` stacked, `49.95 FPS` cold boot on PS4 Pro).  
   [`patches/MarvelsSpiderMan/`](patches/MarvelsSpiderMan/README.md) · [`sm2018-01.19-v1.0`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/sm2018-01.19-v1.0)
6. **The Forest (`01.15`, `CUSA12398`)** — *Hybrid XML + PRX:* already unlocked natively; 12 toggles including Post-FX (`All`/`MB`/`SSAO`/`Bloom`/`DoF` via companion `.prx`), Low ShadowRes, VSync, and HUD-safe FOV `90°/120°` (`49.92 → 62.37 FPS` on PS4 Pro).  
   [`patches/TheForest/`](patches/TheForest/README.md) · [`tf-01.15-v1.0`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/tf-01.15-v1.0)

### 🔬 Investigated & Discarded
- **Miles Morales:** *DRS Lock (`0x0588cbdc` → `2`)* marginal/no difference; *Static DRS Ladder (`1080p`/`720p`)* breaks strictly-decreasing init invariant and crashes (`720p` hangs GPU).
- **Jump Force:** *Variable-framerate battle flag* causes double-dilation on hit-stop/KO; *`r.ScreenPercentage 50`* blurry with only `+3.65 FPS` (CPU-bound); *`r.MotionBlurQuality`* overridden by `sg.*` (`r.DefaultFeature.MotionBlur=0` already).
- **Control:** *Fixed `1/60f` timestep* causes `FPS/60` slow-mo; *`fliprate_remover.prx`* avoided via GOT hook; *Pause vs Gameplay (`D1`/`L1`)* confirmed CPU-bound (`46.43` vs `59.94 FPS`); *`0x0244ae08`* (`+0.23 FPS`), *`Hierarchy LOD`* (`0x0243f358`, null after detrend), *`Animation`/`Fade`* (per-instance `r::Reflect`), *Dev Menu Restore* (NO-GO, layout divergence + `SceKernelProcessParam` overlap). CVars live in `.prx` modules (`g_PRX=false`).
- **AC Valhalla (`CUSA18534 08.00`):** *`07.20` offset `0x04e0c60a`* shifted to `0x04e0744a`; *`F1–F2.4` census (`575` unique strings, `638` xrefs)* = parsers/`r::Reflect`/profiler (`global/per-frame=0`); *`H-AQ`* (`conservative=0`, `adaptive=-1`). Hardware-limited (`31.25–48.00 FPS`).
- **Spider-Man (2018) (`CUSA02299 01.19`):** *Pause vs Gameplay (`F3.0`)* `47.97` vs `49.02 FPS` (hardware/GPU-pipeline limited); individual A/Bs `-0.30..+1.57 FPS` (stacking all 4 yields `+7.26 FPS`); *`#4 Impostors`* overwritten per-zone; *`RenderBudgets`* = memory sizes; crowd = content trade.
- **The Forest (`CUSA12398 01.15`):** *`720p`/`990p`* freeze on frame 1 (NO-GO); *base 60 FPS unlock* unnecessary (already native); *`shadowDistance`/`softVegetation`/`lodBias`* `~0 FPS` (`shadowDistance`/`lodBias` can flicker shadows); *Post-FX XML-only* blocked by `game_patch` `.prx` wall (solved with `AJ_TheForest_VisualBoost.prx`).

### 🙏 Credits
- **AJ** — Porting, reverse engineering, optimization toggles, companion `.prx` plugins, and packaging.
- **illusion** — Original `01.09` 60 FPS patch for *Miles Morales* and `PS-Game-Patch` conventions.
- **PS4 Scene** — **GoldHEN**, **PS4 Cheats Manager**, **ps4debug-NG** (`Pharaoh2k`), **OpenOrbis PS4 Toolchain**, **GoldHEN Plugins SDK**.
- **Upstream PRs:** [#417](https://github.com/illusionyy/PS-Game-Patch/pull/417) (*MM*), [#418](https://github.com/illusionyy/PS-Game-Patch/pull/418) (*JF*), [#419](https://github.com/illusionyy/PS-Game-Patch/pull/419) (*Control*), [#420](https://github.com/illusionyy/PS-Game-Patch/pull/420) (*ACV*), [#422](https://github.com/illusionyy/PS-Game-Patch/pull/422) (*SM2018*), [#427](https://github.com/illusionyy/PS-Game-Patch/pull/427) (*The Forest* hybrid notice) — Open awaiting review. Canonical publication: this repository.

### ⚖️ License & Disclaimer
MIT License ([LICENSE](LICENSE)). Offline, single-player use on your own copy. Provided as-is without warranty.

---

## 🇪🇸 Español

### Índice
- [📋 Requisitos](#-requisitos)
- [💾 Instalación](#-instalación)
- [▶️ Activación](#️-activación)
- [🎮 Juegos](#-juegos)
- [🔬 Investigado y Descartado](#-investigado-y-descartado)
- [🙏 Créditos](#-créditos)
- [⚖️ Licencia y Aviso](#️-licencia-y-aviso)

### 📋 Requisitos
- PS4 con jailbreak y **GoldHEN**
- **PS4 Cheats Manager >= 1.0.3** (soporte de parches XML)
- **Plugins / Patch Engine activado** en los ajustes de GoldHEN (*GoldHEN → Plugin Settings / Enable Plugins*, necesario para `game_patch.prx` y el plugin compañero de *The Forest*; *Control* **no** requiere plugin adicional)

### 💾 Instalación
- **Método A — FTP (XML suelto):** Sube `CUSAXXXXX.xml` desde el Release del juego a `/user/data/GoldHEN/patches/xml/CUSAXXXXX.xml`.
- **Método B — USB (`patch1.zip`):** Copia `patch1.zip` a la raíz de un USB → **PS4 Cheats Manager → Update → Update Cheats, Patches, Plugins (USB)**.
- **Método C — HDD (`patch1.zip`):** Copia `patch1.zip` por FTP a `/user/data/CheatsManager/backup/patches/patch1.zip` → **Update (HDD)**.
- *Juegos híbridos (ej. **The Forest**):* Copia además el `.prx` a `/data/GoldHEN/plugins/` y añade su bloque `[TitleID]` en `/data/GoldHEN/plugins.ini` (ver README del juego).

### ▶️ Activación
1. Abre **PS4 Cheats Manager → Patches → [Juego]**.
2. Marca los toggles deseados.
3. **Cierra el juego COMPLETAMENTE** y relánzalo (los parches de GoldHEN se aplican en frío).

---

### 🎮 Juegos

> **Convención de estructura:** Cada juego vive bajo `patches/<Juego>/` (con cualquier plugin `.prx` compañero dentro de `patches/<Juego>/plugin/`). Las tablas completas de toggles, números medidos, limitaciones y hashes viven en el `README.md` de cada juego.

1. **Marvel's Spider-Man: Miles Morales (`01.14`, `CUSA17722`)** — Unlock 60 FPS + 5 toggles de rendimiento/visuales (`35–40` → `40–50` moviéndose / `45–60` quieto en PS4 Pro).  
   [`patches/MarvelsSpiderManMilesMorales/`](patches/MarvelsSpiderManMilesMorales/README.md) · [`mm-01.14-v1.0.2`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/mm-01.14-v1.0.2)
2. **Jump Force (`03.03`, `CUSA11638`)** — Unlock atómico de 2 líneas a 60 FPS (`t.MaxFPS` + `FPSMode=FPS60`, velocidad `0.92x–1.00x` en PS4 Pro).  
   [`patches/JumpForce/`](patches/JumpForce/README.md) · [`jf-03.03-v1.0`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/jf-03.03-v1.0)
3. **Control (`01.12`, `CUSA11461`)** — Unlock autocontenido de 3 líneas a 60 FPS y velocidad 1x (sin plugin extra, `~35–55 FPS` en PS4 Pro).  
   [`patches/Control/`](patches/Control/README.md) · [`control-01.12-v1.0.1`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/control-01.12-v1.0.1)
4. **Assassin's Creed Valhalla (`08.00`, `CUSA18534`)** — Unlock `mask` de 1 línea a 60 FPS y velocidad 1x (`~60` en menús, `32.47–48.00 FPS` medidos en gameplay en PS4 Pro).  
   [`patches/AssassinsCreedValhalla/`](patches/AssassinsCreedValhalla/README.md) · [`acv-08.00-v1.0.1`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/acv-08.00-v1.0.1)
5. **Marvel's Spider-Man (2018) (`01.19`, `CUSA02299`)** — `60 FPS` + `Debug Menu` de `illusion` conservados, más 4 toggles `mask` (`+7.26 FPS` combinados, `49.95 FPS` en frío en PS4 Pro).  
   [`patches/MarvelsSpiderMan/`](patches/MarvelsSpiderMan/README.md) · [`sm2018-01.19-v1.0`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/sm2018-01.19-v1.0)
6. **The Forest (`01.15`, `CUSA12398`)** — *Híbrido XML + PRX:* ya desbloqueado de fábrica; 12 toggles con Post-FX (`All`/`MB`/`SSAO`/`Bloom`/`DoF` vía `.prx`), Low ShadowRes, VSync y FOV `90°/120°` sin afectar HUD (`49.92 → 62.37 FPS` en PS4 Pro).  
   [`patches/TheForest/`](patches/TheForest/README.md) · [`tf-01.15-v1.0`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/tf-01.15-v1.0)

### 🔬 Investigado y Descartado
- **Miles Morales:** *DRS Lock (`0x0588cbdc` → `2`)* marginal/nulo; *Escalera DRS estática (`1080p`/`720p`)* rompe invariante decreciente y crashea (`720p` cuelga GPU).
- **Jump Force:** *Flag de framerate variable* causa doble dilatación en hit-stop/KO; *`r.ScreenPercentage 50`* borroso con solo `+3.65 FPS` (CPU-bound); *`r.MotionBlurQuality`* pisado por `sg.*` (`r.DefaultFeature.MotionBlur=0` de fábrica).
- **Control:** *Paso fijo `1/60f`* provoca cámara lenta `FPS/60`; *`fliprate_remover.prx`* evitado vía GOT; *Pausa vs Gameplay (`D1`/`L1`)* confirmado CPU-bound (`46.43` vs `59.94 FPS`); *`0x0244ae08`* (`+0.23 FPS`), *`Hierarchy LOD`* (`0x0243f358`, nulo tras detrend), *`Animation`/`Fade`* (`r::Reflect` por instancia), *Dev Menu Restore* (NO-GO, divergencia de layout + `SceKernelProcessParam`). Los CVars viven en `.prx` (`g_PRX=false`).
- **AC Valhalla (`CUSA18534 08.00`):** *Offset `07.20` `0x04e0c60a`* desplazado a `0x04e0744a`; *censo `F1–F2.4` (`575` strings únicos, `638` xrefs)* = parsers/`r::Reflect`/profiler (`global/per-frame=0`); *`H-AQ`* (`conservative=0`, `adaptive=-1`). Limitado por hardware (`31.25–48.00 FPS`).
- **Spider-Man (2018) (`CUSA02299 01.19`):** *Pausa vs Gameplay (`F3.0`)* `47.97` vs `49.02 FPS` (limitado por hardware/GPU); A/B individuales `-0.30..+1.57 FPS` (combinados `+7.26 FPS`); *`#4 Impostors`* sobreescrito por zona; *`RenderBudgets`* = tamaños de memoria; crowd = *content trade*.
- **The Forest (`CUSA12398 01.15`):** *`720p`/`990p`* congelan en frame 1 (NO-GO); *unlock 60 FPS base* innecesario (ya nativo); *`shadowDistance`/`softVegetation`/`lodBias`* `~0 FPS` (`shadowDistance`/`lodBias` pueden parpadear sombras); *Post-FX solo XML* bloqueado por muro `.prx` de `game_patch` (resuelto con `AJ_TheForest_VisualBoost.prx`).

### 🙏 Créditos
- **AJ** — Port, ingeniería inversa, toggles de optimización, plugins `.prx` compañeros y empaquetado.
- **illusion** — Parche base `01.09` de 60 FPS para *Miles Morales* y convenciones de `PS-Game-Patch`.
- **Escena PS4** — **GoldHEN**, **PS4 Cheats Manager**, **ps4debug-NG** (`Pharaoh2k`), **OpenOrbis PS4 Toolchain**, **GoldHEN Plugins SDK**.
- **PRs upstream:** [#417](https://github.com/illusionyy/PS-Game-Patch/pull/417) (*MM*), [#418](https://github.com/illusionyy/PS-Game-Patch/pull/418) (*JF*), [#419](https://github.com/illusionyy/PS-Game-Patch/pull/419) (*Control*), [#420](https://github.com/illusionyy/PS-Game-Patch/pull/420) (*ACV*), [#422](https://github.com/illusionyy/PS-Game-Patch/pull/422) (*SM2018*), [#427](https://github.com/illusionyy/PS-Game-Patch/pull/427) (*The Forest* nota híbrida) — Abiertos pendientes de revisión. Publicación canónica: este repositorio.

### ⚖️ Licencia y Aviso
Licencia MIT ([LICENSE](LICENSE)). Uso offline, single-player sobre tu propia copia. Sin garantía.
