# Assassin's Creed Valhalla (`CUSA18534`, `08.00`) — Reverse-Engineering & Validation Report

🌐 [🇬🇧 English](#-english) | [🇪🇸 Español](#-español)

---

## 🇬🇧 English

### 1. Summary & Environment
- **TitleID / Version:** `CUSA18534` (EU, `EP0001-CUSA18534_00-GAME000000000000`, `APP_VER 08.00`, `SYSTEM_VER 0x9008000`, possible backport; **tested on this dump only**)
- **Decrypted `eboot.bin`:** `134,812,408 B`, SHA-256 `6295fdd419dbdf96ca4ff2105ad69090c8c5fb084ef8cbf06cb0df3205b56853`
- **Hardware / Firmware:** PS4 Pro, FW `9.00`, GoldHEN, `1080p` output
- **Engine:** Ubisoft AnvilNext 2.0 (`eboot.bin` directly imports `libSceVideoOut.sprx`)
- **XML (`v1.0.1`):** [`CUSA18534.xml`](CUSA18534.xml) (`651 B`, SHA-256 `f988fc0591a55d90e7192a3e0db300c60448ff9f989db9e319333a692a88c591`)
- **Release:** [`acv-08.00-v1.0.1`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/acv-08.00-v1.0.1) (`patch1.zip` `920 B`, SHA-256 `53dfb292d5bb62803324f99ca61559dc6633c0b926770ad057bf60c24ddcfefc`)

### 2. FlipRate Site & `mask` Uniqueness
- **`07.20` (`CUSA18522`, Jao) vs. `08.00` (`CUSA18534`):** Jao's `07.20` absolute address `0x04e0c60a` shifted in `08.00` to `0x04e0744a` (same `GOT 0x06ead490` → `libSceVideoOut 0x800453de0` `sceVideoOutSetFlipRate(m_VideoOutputPort, m_PresentationInterval)`).
- **Disassembly around `0x04e0744a` (`eboot.bin`):**
```asm
0x4e07443: 7405             je 0x4e0744a
0x4e07445: e82222cbfd       call 0x2ab966c
0x4e0744a: 418b7518         mov esi, dword ptr [r13 + 0x18]  ; <-- 4B target -> 31 f6 90 90 (xor esi, esi; nop; nop)
0x4e0744e: 4189762c         mov dword ptr [r14 + 0x2c], esi
0x4e07452: 418b7e18         mov edi, dword ptr [r14 + 0x18]
0x4e07456: e8b5e33f00       call 0x5205810                    ; sceVideoOutSetFlipRate
```
- **Unique `mask` (`1` exact match in pristine `eboot.bin`):**
  - `Address="41 8b 75 18 41 89 76 2c 41 8b 7e 18"` | `Value="31f69090"` | `Offset="0"`

### 3. Live & Cold-Boot Measurements (`0x08fa52f0` frame counter / `0x08fa5308` float32 `dt`)
- **Live Code Write Test (`pid=109`, `0x04e0744a`):** Baseline `30.00 FPS` (`10 s`, `dN=300`, `mean_dt=33.36 ms`) → post-write `29.93 FPS` (`15 s`, `dN=449`, `mean_dt=33.36 ms`), confirming `sceVideoOutSetFlipRate` runs at init rather than per-frame (reverted to `418b7518`).
- **Live RPC (`pid=109`, `sceVideoOutSetFlipRate(0x4e110100, 0)` → `rax=0x0`):**
  - Open scene (`20 s`): `dN=625`, **`31.25 FPS`**, `mean_dt=31.99 ms`, `dt_max=33.81 ms`, buckets `[31, 31, 32, 31, 31, 31, 32, 31, 31, 32, 31, 31, 31, 32, 31, 31, 31, 32, 31, 31]`.
  - Looking at sky (`5 s`): `dN=232`, **`46.40 FPS`**, `mean_dt=21.56 ms` (reverted via RPC `1` → `rax=0x0`).
- **Cold Boot (`pid=150`, `"1 Patch / 1 Patch Line Applied"`, `0x04e0744a = 31f69090`):**
  - Normal gameplay (`15 s`): `dN=487`, **`32.47 FPS`**, `mean_dt=31.03 ms`, `dt_max=37.63 ms`, buckets `[40, 37, 35, 32, 32, 31, 31, 31, 30, 32, 30, 32, 31, 32, 31]`.
  - Looking at sky (`5 s`): `dN=240`, **`48.00 FPS`**, `mean_dt=20.87 ms`, `dt_max=21.78 ms`.
  - **Game speed:** `1x` confirmed (AnvilNext 2.0 uses real delta-time).
  - **Main menus (overlay-observed):** `~60 FPS` before entering gameplay (measured in-game range: `31.25–48.00 FPS`).

### 4. Limitations, Tester Matrix & Credits
- PS4 Pro hardware limits keep open-world gameplay mostly `~31–35 FPS`; main menus reach `~60` (overlay, AJ), sky `~46–48` measured (`46.40` RPC / `48.00` cold), loading not separately measured. If still locked at `30 FPS` after enabling, **DISABLE** the toggle and report it.
- **S11 Acceptance (AJ):** Cold boot (`pid=150`), main menus (`~60` overlay), open-world gameplay (`1x`), and sky (`48.00 FPS`) verified; intros, cutscenes, fast travel, and app suspend **untested**; Rest Mode omitted (console reboots on JB environment).
- **Credits:** **AJ** (`08.00` port, `mask`, live/cold-boot verification); **Jao** (original `07.20` `CUSA18522` patch).

| TitleID / Region | AppVer | Console | Dump Type | Status | Tester |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `CUSA18534` (EU `EP0001`) | `08.00` | PS4 Pro FW 9.00 | `6295fdd4...` (`SYSTEM_VER 9.00`) | ✅ Verified (`1x`, `32.47–48.00 FPS`) | AJ |
| `CUSA18534` / `CUSA18522` | `08.00` / Retail | Base PS4 / Pro | Retail | ❓ Needs testers | — |

### 5. Investigated & Discarded (F1 / F2 / F2.4)
- **Absolute `07.20` offset (`0x04e0c60a`) on `08.00`:** **Discarded.** Shifted to `0x04e0744a` in `08.00`; replaced by 1-match anchored `mask` (`AppVer="mask"`).
- **Architecture note (AnvilNext 2.0):** No `.prx` wall (`pfsmnt/sce_module/` only contains `libSceFios2.prx`, `libSceNpToolkit2.prx`, `libc.prx` — all engine code lives in `eboot.bin`). However, rendering/LOD/clutter parameters live in per-instance descriptors and shader parameter tables rather than global per-frame scalars. Open-world scenes are **hardware-limited** (`31.25–48.00 FPS` measured; `"CPU-bound"` is not claimed without a pause/gameplay discriminant).
- **Small String Families (all `13` `.rodata` hits) & Alternative Vegetation Tokens:**
  - `Crowd (3)`: `nocrowd` (`0x5321fb9`, xref `0xe1df2c`, `parser` CLI boolean), `CrowdStation` (`0x5342993`, `0x28e9268`, `reflection`), `CrowdStationDialogueStageAddon` (`0x534974d`, `0x3916d10`, `reflection` getter).
  - `Clutter (4)`: `CurrentTerrainClutterDensity` (`0x5328c80`, `0x1305be9`, `reflection` shader/terrain descriptor), `UpperTerrainScattererClutter` (`0x5328e53`, `0x13049cb`, `reflection`), `ClutterResult` (`0x5328ed3`, `0x1304522`, `reflection`), `Clutter` (`0x534bf22`, `0x3c3ef29`, `parser`/`reflection`).
  - `Budget (3)`: `soundmemorybudget` (`0x5321bd9`, `0xe1cb50`, `parser`), `tsmmemorybudgetadjustment` (`0x53229cf`, `0xe21696`, `parser`), `pdr_memory_budget_advisor_state` (`0x5334242`, `0` xrefs, `profiler` label).
  - `Adaptive (3)`: `ADAPTIVE` (`0x527fd70`, `0` xrefs, `reflection` table), `adaptive` (`0x5321aa1`, `0xe1c119`, `parser` -> `0x07a439ec`, live `-1`), `AdaptiveQuality` (`0x534bef8`, `0x3c3ee57`, `parser`/`reflection`).
  - Vegetation (`Vegetation=0`): `Foliage=0`; `Grass=21` (`grasshopper-*` crypto + `GrassForce*` GPU grass-force physics/shader params); `Tree=292` (Havok `hkcd*Tree`/`hkp*TreeShape` BVH structures & assertions) — `0` global foliage/LOD scalars.
- **Large-Family Consumer Census (`620` family hits / `575` unique `.rodata` strings, `global/per-frame = 0` in all `8`):**

| Family | Total | `parser` | `reflection` | `profiler` | `init` | `global/per-frame` |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| `Distance` | 104 | 2 | 83 | 11 | 8 | **0** |
| `LOD` | 62 | 3 | 50 | 5 | 4 | **0** |
| `Streaming` | 36 | 7 | 24 | 1 | 4 | **0** |
| `Shadow` | 159 | 3 | 97 | 11 | 48 | **0** |
| `Quality` | 52 | 5 | 41 | 2 | 4 | **0** |
| `Volumetric` | 48 | 1 | 20 | 5 | 22 | **0** |
| `Density` | 40 | 1 | 32 | 3 | 4 | **0** |
| `Cloud` | 119 | 2 | 70 | 7 | 40 | **0** |

  *(F1→F2 reconciliation: `LOD` `61→62` from 3-char `'LOD'` at `0x522eb5d` excluded by `len>=4`; `Distance` `102→104` and `Cloud` `118→119` from expanded `rodata` string bounds; `45` strings match multiple tokens.)*
- **F2.4 Closure Gate:**
  - *RIP-write sweep:* Scanned all `638` `.text` xrefs across the `620 + 13` strings (`140` non-guard writes → `93` unique targets: C++ static descriptor/pass inits, string-hash caches, CLI slots, and `8` out-of-cluster targets for Havok debug `0x754e970`, shadow-sync `0x78da9b0`/`0x78da9f0`, DOF hash IDs `0x7bb4584`/`0x7bb45a0`, and cloud-save ops `0x8f79778+` — **0** per-frame render-scalar readers).
  - *Registration triple (`0xe227d0` + `0xee6f35` + `0x5048948`):* Disassembly at `0x3c3ee57` (`AdaptiveQuality`), `0x3c3ef29` (`Clutter`), and `0x5048948` confirms `0x5048948` only copies interned name strings (`0xe227d0`) and localized hash IDs (`0xee6f35`) into stack metadata (`0x2d` B) — **0** pointers to static scalar values.
- **H-AQ (`0x07a439e8`, `0x07a439ec`, `0x05307e00`, `0x08fa1730`):** **Discarded with evidence.**
  - `.bss` init-runtime: static constructor `0x1683bb4` + `0x1683d91` initializes `0x7a439e8` & `0x7a439ec` to `(-1, -1)`; CLI parser `0xe1c055` sets `temporalaadynamicresconservative` (`0x7a439e8`) default to `0`. Live `pid=150`: `0x7a439e8 = 0` (already off), `0x7a439ec = -1`, `0x7a439f0 = -1` → `0x12061ac` (`js skip`) skips the `adaptive` path on console.
  - `0x5307e00` (`1/30f, 1.0, 0.0, 0.1`) is copied by `0x4e373e7` into `0x28`-byte `r::Reflect` heap property descriptors (vtable `0x6d69198`), and `0x08fa1730` (`515` xrefs, live `0x40042200000`) is the `r::Reflect` type registry.
- **Conclusion:** **Closed with 1 toggle (`60 FPS`).**

---

## 🇪🇸 Español

### 1. Resumen y Entorno
- **TitleID / Versión:** `CUSA18534` (EU, `EP0001-CUSA18534_00-GAME000000000000`, `APP_VER 08.00`, `SYSTEM_VER 0x9008000`, posible backport; **probado solo en este dump**)
- **`eboot.bin` descifrado:** `134,812,408 B`, SHA-256 `6295fdd419dbdf96ca4ff2105ad69090c8c5fb084ef8cbf06cb0df3205b56853`
- **Hardware / Firmware:** PS4 Pro, FW `9.00`, GoldHEN, salida `1080p`
- **Motor:** Ubisoft AnvilNext 2.0 (`eboot.bin` importa directamente `libSceVideoOut.sprx`)
- **XML (`v1.0.1`):** [`CUSA18534.xml`](CUSA18534.xml) (`651 B`, SHA-256 `f988fc0591a55d90e7192a3e0db300c60448ff9f989db9e319333a692a88c591`)
- **Release:** [`acv-08.00-v1.0.1`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/acv-08.00-v1.0.1) (`patch1.zip` `920 B`, SHA-256 `53dfb292d5bb62803324f99ca61559dc6633c0b926770ad057bf60c24ddcfefc`)

### 2. Sitio FlipRate y Unicidad del `mask`
- **`07.20` (`CUSA18522`, Jao) vs. `08.00` (`CUSA18534`):** La dirección absoluta `0x04e0c60a` de `07.20` se desplazó en `08.00` a `0x04e0744a` (mismo `GOT 0x06ead490` → `sceVideoOutSetFlipRate`).
- **Patrón único (`1` coincidencia exacta en `eboot.bin` prístino):** `41 8b 75 18 41 89 76 2c 41 8b 7e 18` → `31f69090` (`Offset="0"`).

### 3. Mediciones en Vivo y en Frío (`0x08fa52f0` / `0x08fa5308`)
- **Prueba en vivo (`pid=109`, write `0x04e0744a`):** `30.00 FPS` → `29.93 FPS` (init-only; revertido a `418b7518`).
- **RPC en vivo (`pid=109`, `sceVideoOutSetFlipRate(0x4e110100, 0)` → `rax=0x0`):** `31.25 FPS` (`20 s`, `dN=625`, `mean_dt=31.99 ms`) en escena; `46.40 FPS` (`5 s`, `dN=232`, `mean_dt=21.56 ms`) mirando al cielo (revertido con `1`).
- **En frío (`pid=150`, `"1 Patch / 1 Patch Line Applied"`, `0x04e0744a = 31f69090`):**
  - Juego normal (`15 s`): `dN=487`, **`32.47 FPS`**, `mean_dt=31.03 ms`, `dt_max=37.63 ms`, buckets `[40, 37, 35, 32, 32, 31, 31, 31, 30, 32, 30, 32, 31, 32, 31]`.
  - Mirando al cielo (`5 s`): `dN=240`, **`48.00 FPS`**, `mean_dt=20.87 ms`, `dt_max=21.78 ms`.
  - **Velocidad:** `1x` confirmada (AnvilNext 2.0 usa delta real).
  - **Menús principales (observado en overlay):** `~60 FPS` antes de entrar en partida (rango medido en partida: `31.25–48.00 FPS`).

### 4. Limitaciones, Matriz de Testers y Créditos
- El hardware de PS4 Pro limita el mundo abierto a `~31–35 FPS`; menús principales `~60` (overlay, AJ), cielo `~46–48` medido (`46.40` RPC / `48.00` frío), carga sin medir por separado. Si tras activar el toggle sigues a `30 FPS`, **DESACTIVA** el toggle y repórtalo.
- **Aceptación S11 (AJ):** Arranque en frío (`pid=150`), menús principales (`~60` overlay), gameplay abierto (`1x`) y cielo (`48.00 FPS`) verificados; intros, cinemáticas, viaje rápido y suspensión de app **sin probar**; Rest Mode omitido (la consola se reinicia en entorno JB).
- **Créditos:** **AJ** (port `08.00`, `mask`, verificación en vivo/frío); **Jao** (parche original `07.20` `CUSA18522`).

| TitleID / Región | AppVer | Consola | Tipo de Dump | Estado | Tester |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `CUSA18534` (EU `EP0001`) | `08.00` | PS4 Pro FW 9.00 | `6295fdd4...` (`SYSTEM_VER 9.00`) | ✅ Verificado (`1x`, `32.47–48.00 FPS`) | AJ |
| `CUSA18534` / `CUSA18522` | `08.00` / Retail | PS4 Base / Pro | Retail | ❓ Sin probar | — |

### 5. Investigado y Descartado (F1 / F2 / F2.4)
- **Offset absoluto de `07.20` (`0x04e0c60a`) en `08.00`:** **Descartado.** Desplazado a `0x04e0744a` en `08.00`; sustituido por `mask` anclado de 1 coincidencia (`AppVer="mask"`).
- **Nota de arquitectura (AnvilNext 2.0):** Sin muro `.prx` (`pfsmnt/sce_module/` solo contiene `libSceFios2.prx`, `libSceNpToolkit2.prx`, `libc.prx` — todo el motor vive en `eboot.bin`). Sin embargo, los parámetros de render/LOD/clutter viven en descriptores por instancia y tablas de shader, no en escalares globales por frame. Las escenas abiertas están **limitadas por hardware** (`31.25–48.00 FPS` medidos; no se afirma `"CPU-bound"` sin discriminante pausa/gameplay).
- **Familias pequeñas completas (`13` strings) y tokens alternativos de vegetación:**
  - `Crowd (3)`: `nocrowd` (`0x5321fb9`, xref `0xe1df2c`, `parser` CLI booleano), `CrowdStation` (`0x5342993`, `0x28e9268`, `reflection`), `CrowdStationDialogueStageAddon` (`0x534974d`, `0x3916d10`, `reflection` getter).
  - `Clutter (4)`: `CurrentTerrainClutterDensity` (`0x5328c80`, `0x1305be9`, `reflection` descriptor shader/terreno), `UpperTerrainScattererClutter` (`0x5328e53`, `0x13049cb`, `reflection`), `ClutterResult` (`0x5328ed3`, `0x1304522`, `reflection`), `Clutter` (`0x534bf22`, `0x3c3ef29`, `parser`/`reflection`).
  - `Budget (3)`: `soundmemorybudget` (`0x5321bd9`, `0xe1cb50`, `parser`), `tsmmemorybudgetadjustment` (`0x53229cf`, `0xe21696`, `parser`), `pdr_memory_budget_advisor_state` (`0x5334242`, `0` xrefs, etiqueta `profiler`).
  - `Adaptive (3)`: `ADAPTIVE` (`0x527fd70`, `0` xrefs, tabla `reflection`), `adaptive` (`0x5321aa1`, `0xe1c119`, `parser` -> `0x07a439ec`, vivo `-1`), `AdaptiveQuality` (`0x534bef8`, `0x3c3ee57`, `parser`/`reflection`).
  - Vegetación (`Vegetation=0`): `Foliage=0`; `Grass=21` (cifrado `grasshopper-*` + parámetros shader/física `GrassForce*`); `Tree=292` (estructuras BVH Havok `hkcd*Tree`/`hkp*TreeShape` y aserciones) — `0` escalares globales de follaje/LOD.
- **Censo de consumidores de familias grandes (`620` hits / `575` strings únicos en `.rodata`, `global/per-frame = 0` en las `8`):**

| Familia | Total | `parser` | `reflection` | `profiler` | `init` | `global/per-frame` |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| `Distance` | 104 | 2 | 83 | 11 | 8 | **0** |
| `LOD` | 62 | 3 | 50 | 5 | 4 | **0** |
| `Streaming` | 36 | 7 | 24 | 1 | 4 | **0** |
| `Shadow` | 159 | 3 | 97 | 11 | 48 | **0** |
| `Quality` | 52 | 5 | 41 | 2 | 4 | **0** |
| `Volumetric` | 48 | 1 | 20 | 5 | 22 | **0** |
| `Density` | 40 | 1 | 32 | 3 | 4 | **0** |
| `Cloud` | 119 | 2 | 70 | 7 | 40 | **0** |

  *(Reconciliación F1→F2: `LOD` `61→62` por `'LOD'` de 3 bytes en `0x522eb5d` excluido con `len>=4`; `Distance` `102→104` y `Cloud` `118→119` por rango ampliado de `.rodata`; `45` strings comparten varios tokens.)*
- **Puerta de cierre F2.4:**
  - *Barrido de escrituras RIP:* Cubrió las `638` xrefs en `.text` de los `620 + 13` strings (`140` escrituras no-guard → `93` destinos únicos: inits estáticos de descriptores/pases, cachés de hash, slots CLI y `8` destinos fuera de clúster para debug Havok `0x754e970`, shadow-sync `0x78da9b0`/`0x78da9f0`, IDs hash DOF `0x7bb4584`/`0x7bb45a0` y cloud-save `0x8f79778+` — **0** lectores por frame de escalares de render).
  - *Triple de registro (`0xe227d0` + `0xee6f35` + `0x5048948`):* Desensamblado en `0x3c3ee57` (`AdaptiveQuality`), `0x3c3ef29` (`Clutter`) y `0x5048948` confirma que `0x5048948` solo copia nombres internados (`0xe227d0`) e IDs de hash (`0xee6f35`) a metadata en pila (`0x2d` B) — **0** punteros a valores escalares estáticos.
- **H-AQ (`0x07a439e8`, `0x07a439ec`, `0x05307e00`, `0x08fa1730`):** **Descartado con evidencia.**
  - `.bss` init-runtime: el constructor estático `0x1683bb4` + `0x1683d91` inicializa `0x7a439e8` y `0x7a439ec` a `(-1, -1)`; el parser CLI `0xe1c055` fija `temporalaadynamicresconservative` (`0x7a439e8`) a `0` por defecto. En vivo (`pid=150`): `0x7a439e8 = 0` (ya desactivado), `0x7a439ec = -1`, `0x7a439f0 = -1` → `0x12061ac` (`js skip`) omite la ruta `adaptive` en consola.
  - `0x5307e00` (`1/30f, 1.0, 0.0, 0.1`) se copia en `0x4e373e7` a descriptores de propiedad `r::Reflect` de `0x28` B en heap (vtable `0x6d69198`), y `0x08fa1730` (`515` xrefs, vivo `0x40042200000`) es el registro de tipos `r::Reflect`.
- **Conclusión:** **Cerrado con 1 toggle (`60 FPS`).**
