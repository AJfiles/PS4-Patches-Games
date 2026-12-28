# Marvel's Spider-Man (2018) (`01.19`) — Technical Notes

- **TitleID / Region:** `CUSA02299` (US, `UP9000-CUSA02299_00-MARVELSSPIDERMAN`; XML also lists `CUSA11993`, `CUSA11994`, `CUSA11995`, `CUSA09751`, `CUSA09893`)
- **Tested Dump:** `01.19`, `SYSTEM_VER 0x7500000` (`7.50`), `fpkg`, **tested on this dump only** (`eboot.bin` `97,246,956 B`, SHA-256 `e94c0ceba4f3320639bf0e6629ec26cd9afaec7b9d46645802a9f35066432b50`)
- **XML (`v1.0`):** [`CUSA02299.xml`](CUSA02299.xml) (`3968 B`, SHA-256 `f0429095e197ac30b11fb794d6097f00f27ef934ef41162cca75f50c398c5e40`)
- **Release:** [`sm2018-01.19-v1.0`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/sm2018-01.19-v1.0) (`patch1.zip` `1622 B`, SHA-256 `3eb13f39fad573c95867ebafe959a63c55ed4290d85ed3d880f24e25709db4b2`) | **Full Report:** [`SM2018-01.19-report.md`](SM2018-01.19-report.md)

## 🇬🇧 Technical Details (EN)
Preserves `illusion`'s `01.19` `60 FPS` and `Debug Menu` entries (`AppVer="01.19"`, `Author="illusion"`) intact and adds **4 independent `AppVer="mask"` toggles** (`Author="AJ"`) targeting static `.rodata` / `RenderSettingsUser` constructor (`0x01a03bd0`) sources (`1` exact non-overlapping match per `<Line>`):

| Toggle | Static Source → Value | Live `.bss` (`0x059dde10`) | Notes / Trade-off |
| :--- | :--- | :--- | :--- |
| **60 FPS** (`illusion`) | `0x0179f2a5` / `0x0179f30f` (`1.0f` cap) | Unlocks 30 Hz cap | Preserved intact (`AppVer="01.19"`). |
| **Disable Motion Blur** | `0x01a03c11` (`01` → `00`, `Offset="+21"`) | `MotionBlurEnable` (`+0x03`): `1 → 0` | Visual preference; clearer image in motion. |
| **Reduce Draw Distance (640m)** | `0x03135af0..0x03135af8` (`Offset="+16"`) | `HibernateInstLongDrawDistance` (`3072 → 1536 m`), `HibernateInstDrawDistance` (`1152 → 640 m`) | Individual A/B `-0.03` / `-0.30 FPS`; **stack all 4 for +FPS**. |
| **Reduce FX Particles (64m)** | `0x03135af8` (`Offset="0"`) + `0x01a03bea` (`Offset="+12"`) | `HibernateFXDrawDistance` (`256 → 64 m`), `HibernateFXMaxCount` (`3000 → 500`) | Individual A/B `+1.57 FPS`; **stack all 4 for +FPS**. |
| **Reduce Ambient Animation Distance (64m)** | `0x01a03bf0` (`00 43` → `80 42`, `Offset="+2"`) | `AmbientAnimationFadeDistance` (`128 → 64 m`) | Individual A/B `0.00 FPS`; **stack all 4 for +FPS**. |

### Measured Results (`PS4 Pro`, `FW 9.00`, `1080p`, `0x056e8914` frame counter)
- **Gameplay vs Pause Discriminant (`F3.0`, same spot/camera, 30 s):** Gameplay **`49.02 FPS`** (`dN=1482`, `wall=30.234s`) vs Pause **`47.97 FPS`** (`dN=1442`, `wall=30.062s`) — hardware/GPU-pipeline limited (`48 FPS` even with simulation paused).
- **Individual A/B Ladders (30 s `A → B → A'`, S5 `>= +3.0 FPS` threshold):**
  - `#1 HibernateInstDrawDistance` (`1152 → 640`): `41.20 → 41.11 → 41.08 FPS` (`-0.03 FPS`).
  - `#2 HibernateInstLongDrawDistance` (`3072 → 1536`, fixed spot): `43.69 → 42.99 → 42.90 FPS` (`-0.30 FPS`).
  - `#3 AmbientAnimationFadeDistance` (`128 → 64`): `42.90 → 43.74 → 44.58 FPS` (`0.00 FPS` detrended).
  - `#5 HibernateFXDrawDistance / MaxCount` (`256/3000 → 64/500`): `45.70 → 47.35 → 45.86 FPS` (`+1.57 FPS`).
- **Combined STACK (`F3.2`, heavy traversal `A → B → A'`, 30 s):** Factory `39.98` → **STACK `46.87 FPS`** (`buckets 46..48`) → Factory `39.24 FPS` (`|A-A'|=0.74 FPS`, **`+7.26 FPS` combined**, zero objectionable pop-in reported by AJ).
- **Cold Boot Verification (`pid=395`, `"5 Patches / 10 Patch Lines Applied"`):** All 5 toggles (10 lines) verified byte-for-byte in `.text`/`.rodata`/`.bss` (`MotionBlurEnable=0`, `Long=1536.0`, `Inst=640.0`, `FXDist=64.0`, `FXMax=500`, `Amb=64.0`), `15 s` window **`49.95 FPS`** (`dN=750`, `wall=15.016s`, buckets `[50]×15`).
- **S11 Acceptance (AJ):** Cold boot (`pid=395`), heavy city traversal (`+7.26 FPS` stacked, `0` pop-in), and pause verified; cutscenes, fast travel, and app suspend **untested**; Rest Mode omitted (console reboots on JB environment).

### Limitations & Installation
- Individual performance toggles do **not** hit `+3.0 FPS` alone; enable all 4 new toggles together (alongside `60 FPS`) for the measured `+7.26 FPS` gain.
- `Offset="+N"` prefix is required in `game_patch` `<Line Type="mask">` (omitting `+` writes at offset `0`).
- **Plain-language fallback (S9):** If you are still locked at `30 FPS` or experience issues on another build, **DISABLE** the toggles and report it.
- **Installation:** FTP `CUSA02299.xml` to `/user/data/GoldHEN/patches/xml/` (or install `patch1.zip` via PS4 Cheats Manager), enable `60 FPS` + desired toggles, close the game **COMPLETELY**, and relaunch.

---

## 🇪🇸 Detalles Técnicos (ES)
Conserva intactas las entradas `60 FPS` y `Debug Menu` de `illusion` (`AppVer="01.19"`, `Author="illusion"`) y añade **4 toggles independientes `AppVer="mask"`** (`Author="AJ"`) sobre las fuentes estáticas en `.rodata` / constructor `RenderSettingsUser` (`0x01a03bd0`) (`1` coincidencia exacta y sin solapamiento por `<Line>`):

| Toggle | Fuente Estática → Valor | `.bss` en vivo (`0x059dde10`) | Notas / Compromiso |
| :--- | :--- | :--- | :--- |
| **60 FPS** (`illusion`) | `0x0179f2a5` / `0x0179f30f` (cap `1.0f`) | Desbloquea límite 30 Hz | Conservado intacto (`AppVer="01.19"`). |
| **Disable Motion Blur / Desactivar desenfoque de movimiento** | `0x01a03c11` (`01` → `00`, `Offset="+21"`) | `MotionBlurEnable` (`+0x03`): `1 → 0` | Preferencia visual; imagen más nítida en movimiento. |
| **Reduce Draw Distance (640m) / Reducir distancia de dibujado (640m)** | `0x03135af0..0x03135af8` (`Offset="+16"`) | `HibernateInstLongDrawDistance` (`3072 → 1536 m`), `HibernateInstDrawDistance` (`1152 → 640 m`) | A/B individual `-0.03` / `-0.30 FPS`; **combina los 4 para ganar FPS**. |
| **Reduce FX Particles (64m) / Reducir partículas FX (64m)** | `0x03135af8` (`Offset="0"`) + `0x01a03bea` (`Offset="+12"`) | `HibernateFXDrawDistance` (`256 → 64 m`), `HibernateFXMaxCount` (`3000 → 500`) | A/B individual `+1.57 FPS`; **combina los 4 para ganar FPS**. |
| **Reduce Ambient Animation Distance (64m) / Reducir animación ambiental (64m)** | `0x01a03bf0` (`00 43` → `80 42`, `Offset="+2"`) | `AmbientAnimationFadeDistance` (`128 → 64 m`) | A/B individual `0.00 FPS`; **combina los 4 para ganar FPS**. |

### Resultados Medidos (`PS4 Pro`, `FW 9.00`, `1080p`, contador `0x056e8914`)
- **Discriminante Gameplay vs Pausa (`F3.0`, mismo punto/cámara, 30 s):** Gameplay **`49.02 FPS`** (`dN=1482`) vs Pausa **`47.97 FPS`** (`dN=1442`) — limitado por hardware/pipeline GPU (`48 FPS` incluso con simulación pausada).
- **Escaleras A/B individuales (30 s `A → B → A'`, umbral S5 `>= +3.0 FPS`):**
  - `#1 HibernateInstDrawDistance` (`1152 → 640`): `41.20 → 41.11 → 41.08 FPS` (`-0.03 FPS`).
  - `#2 HibernateInstLongDrawDistance` (`3072 → 1536`, punto fijo): `43.69 → 42.99 → 42.90 FPS` (`-0.30 FPS`).
  - `#3 AmbientAnimationFadeDistance` (`128 → 64`): `42.90 → 43.74 → 44.58 FPS` (`0.00 FPS` descontando deriva).
  - `#5 HibernateFXDrawDistance / MaxCount` (`256/3000 → 64/500`): `45.70 → 47.35 → 45.86 FPS` (`+1.57 FPS`).
- **STACK combinado (`F3.2`, travesía pesada `A → B → A'`, 30 s):** Fábrica `39.98` → **STACK `46.87 FPS`** (`buckets 46..48`) → Fábrica `39.24 FPS` (`|A-A'|=0.74 FPS`, **`+7.26 FPS` combinados**, sin pop-in molesto reportado por AJ).
- **Verificación en frío (`pid=395`, `"5 Patches / 10 Patch Lines Applied"`):** Los 5 toggles (10 líneas) verificados byte a byte en `.text`/`.rodata`/`.bss` (`MotionBlurEnable=0`, `Long=1536.0`, `Inst=640.0`, `FXDist=64.0`, `FXMax=500`, `Amb=64.0`), ventana `15 s` **`49.95 FPS`** (`dN=750`, `wall=15.016s`, buckets `[50]×15`).
- **Aceptación S11 (AJ):** Arranque en frío (`pid=395`), travesía pesada (`+7.26 FPS` combinados, `0` pop-in) y pausa verificados; cinemáticas, viaje rápido y suspensión de app **sin probar**; Rest Mode omitido (la consola se reinicia en entorno JB).

### Limitaciones e Instalación
- Los toggles individuales **no** alcanzan `+3.0 FPS` por separado; activa los 4 toggles nuevos juntos (junto con `60 FPS`) para obtener la ganancia medida de `+7.26 FPS`.
- En `game_patch`, `<Line Type="mask">` requiere prefijo `+` en `Offset` (`Offset="+N"`); omitirlo escribe en offset `0`.
- **Instrucción llana (S9):** Si sigues a `30 FPS` o notas fallos en otro build, **DESACTIVA** los toggles y repórtalo.
- **Instalación:** Sube `CUSA02299.xml` por FTP a `/user/data/GoldHEN/patches/xml/` (o instala `patch1.zip` vía PS4 Cheats Manager), activa `60 FPS` + los toggles deseados, cierra el juego **COMPLETAMENTE** y relánzalo.

### Tester Matrix / Matriz de Testers
| TitleID / Region | AppVer | Console | Dump Type | Status | Tester |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `CUSA02299` (US `UP9000`) | `01.19` | PS4 Pro FW 9.00 | `fpkg` (`SYSTEM_VER 7.50`, `e94c0ceb...`) | ✅ Verified (`5 Patches / 10 Lines`, `+7.26 FPS` stacked) | AJ |
| `CUSA02299` / `CUSA11993–11995` / `CUSA09751` / `CUSA09893` | `01.19` / Retail | Base PS4 / Pro | Retail / Other | ❓ Needs testers | — |

### Créditos / Credits
- **AJ** — Reverse engineering, live A/B & stack validation, 4 `mask` toggles, cold-boot verification.
- **illusion** — Original `01.19` `60 FPS` and `Debug Menu` patches.

---

<!-- FULL_RELEASE_NOTES_F5 -->
## Full Release Notes / Notas Completas (`sm2018-01.19-v1.0`)

🇬🇧 English — Marvel's Spider-Man (2018) (`01.19`, `v1.0`)

- **TitleIDs:** `CUSA02299` (tested on `01.19` `fpkg`, `SYSTEM_VER 7.50`), `CUSA11993`, `CUSA11994`, `CUSA11995`, `CUSA09751`, `CUSA09893`
- **Requirements:** GoldHEN + PS4 Cheats Manager >= 1.0.3 + Enable Plugins (`game_patch.prx`)
- **Technical README:** `patches/MarvelsSpiderMan/README.md` | **Full Report:** `patches/MarvelsSpiderMan/SM2018-01.19-report.md`

### Toggles
Preserves `illusion`'s `60 FPS` and `Debug Menu` (`AppVer="01.19"`) intact and adds 4 independent `AppVer="mask"` toggles (`Author="AJ"`):
| Toggle | What it does | Notes |
| :- | :- | :- |
| **60 FPS** (`illusion`) | Unlocks 30 Hz cap (`0x0179f2a5` / `0x0179f30f`) | Preserved intact |
| **Disable Motion Blur** | `MotionBlurEnable = 0` (`0x01a03c11`) | Visual preference; clearer image in motion |
| **Reduce Draw Distance (640m)** | `HibernateInstDrawDistance` `1152→640`, `Long` `3072→1536` | Stack all 4 toggles for `+FPS` |
| **Reduce FX Particles (64m)** | `HibernateFXDrawDistance` `256→64`, `MaxCount` `3000→500` | Stack all 4 toggles for `+FPS` |
| **Reduce Ambient Animation Distance (64m)** | `AmbientAnimationFadeDistance` `128→64` (`0x01a03bf0`) | Stack all 4 toggles for `+FPS` |

- **Measured (PS4 Pro, FW 9.00, 1080p):** Individual toggles do not reach `+3.0 FPS` alone (`-0.30..+1.57 FPS`), but **stacking all 4** yielded **`+7.26 FPS`** (`39.98 → 46.87 → 39.24 FPS`, `|A-A'|=0.74 FPS`, zero objectionable pop-in). Cold boot (`pid=395`, `"5 Patches / 10 Patch Lines Applied"`): **`49.95 FPS`** (`15 s`).
- **Fallback:** If still locked at `30 FPS` or experiencing issues on another build, **DISABLE** the toggles and report it.
- **Files & SHA-256:**
  - `CUSA02299.xml` (`3968 B`): `f0429095e197ac30b11fb794d6097f00f27ef934ef41162cca75f50c398c5e40`
  - `patch1.zip` (`1622 B`): `3eb13f39fad573c95867ebafe959a63c55ed4290d85ed3d880f24e25709db4b2`

---

🇪🇸 Español — Marvel's Spider-Man (2018) (`01.19`, `v1.0`)

- **TitleIDs:** `CUSA02299` (probado en `01.19` `fpkg`, `SYSTEM_VER 7.50`), `CUSA11993`, `CUSA11994`, `CUSA11995`, `CUSA09751`, `CUSA09893`
- **Requisitos:** GoldHEN + PS4 Cheats Manager >= 1.0.3 + Enable Plugins (`game_patch.prx`)
- **README técnico:** `patches/MarvelsSpiderMan/README.md` | **Informe completo:** `patches/MarvelsSpiderMan/SM2018-01.19-report.md`

- **Medido (PS4 Pro, FW 9.00, 1080p):** Los toggles individuales no llegan a `+3.0 FPS` por separado (`-0.30..+1.57 FPS`), pero **combinar los 4** logró **`+7.26 FPS`** (`39.98 → 46.87 → 39.24 FPS`, `|A-A'|=0.74 FPS`, sin pop-in molesto). En frío (`pid=395`, `"5 Patches / 10 Patch Lines Applied"`): **`49.95 FPS`** (`15 s`).
- **Si sigues a 30 FPS** o notas fallos en otro build, **DESACTIVA** los toggles y repórtalo.
