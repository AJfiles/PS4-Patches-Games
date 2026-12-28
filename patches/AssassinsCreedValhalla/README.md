# Assassin's Creed Valhalla (`08.00`) — Technical Notes

- **TitleID / Region:** `CUSA18534` (EU, `EP0001-CUSA18534_00-GAME000000000000`)
- **Tested Dump:** `08.00`, `SYSTEM_VER 0x9008000` (`9.00`, possible backport), `eboot.bin` SHA-256 `6295fdd419dbdf96ca4ff2105ad69090c8c5fb084ef8cbf06cb0df3205b56853`
- **XML:** [`CUSA18534.xml`](CUSA18534.xml) (`651 B`, SHA-256 `f988fc0591a55d90e7192a3e0db300c60448ff9f989db9e319333a692a88c591`)
- **Release:** [`acv-08.00-v1.0.1`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/acv-08.00-v1.0.1) | **Full Report:** [`ACV-08.00-report.md`](ACV-08.00-report.md)

## 🇬🇧 Technical Details (EN)
Port of `Jao`'s `CUSA18522` (`07.20`) 60 FPS patch to `CUSA18534` (`08.00`) using a version-agnostic `mask` (`Author="AJ, Jao"`, `AppVer="mask"`, `AppElf="eboot.bin"`):
- **FlipRate Site (`0x04e0744a`, `1` match in `eboot.bin`):** Replaces `41 8b 75 18` (`mov esi, dword ptr [r13 + 0x18]`) with `31 f6 90 90` (`xor esi, esi; nop; nop`) immediately before `call 0x5205810` (`GOT 0x06ead490` → `sceVideoOutSetFlipRate(m_VideoOutputPort, m_PresentationInterval)`).
- **Mask (`12 B`, `Offset="0"`):** `41 8b 75 18 41 89 76 2c 41 8b 7e 18` → `31f69090`.

### Measured Results (`PS4 Pro`, `FW 9.00`, `1080p`, `0x08fa52f0` / `0x08fa5308`)
- **Live RPC (`pid=109`, `sceVideoOutSetFlipRate(0x4e110100, 0)`):** `31.25 FPS` (`20 s`, `dN=625`, `mean_dt=31.99 ms`) in scene; `46.40 FPS` (`5 s`, `dN=232`, `mean_dt=21.56 ms`) looking at sky.
- **Cold Boot (`pid=150`, `"1 Patch / 1 Patch Line Applied"`, `0x04e0744a = 31f69090`):**
  - Normal gameplay (`15 s`): `dN=487`, **`32.47 FPS`**, `mean_dt=31.03 ms`, `dt_max=37.63 ms`, buckets `[40, 37, 35, 32, 32, 31, 31, 31, 30, 32, 30, 32, 31, 32, 31]`.
  - Looking at sky (`5 s`): `dN=240`, **`48.00 FPS`**, `mean_dt=20.87 ms`, `dt_max=21.78 ms`.
  - **Game speed:** `1x` (AnvilNext 2.0 uses real delta-time; no `2x` speedup).
  - **Main menus (overlay-observed):** `~60 FPS` before loading into gameplay (measured in-game range: `31.25–48.00 FPS`).

### Limitations & Installation
- Open-world gameplay on PS4 Pro remains hardware-limited (~31–35 FPS in heavy scenes, smoother frametimes than 30 Hz lock; main menus ~60 (overlay, AJ); sky ~46–48 measured; loading not separately measured).
- **S11 Acceptance (AJ):** Cold boot (`pid=150`), main menus (`~60` overlay), open-world gameplay (`1x`), and sky (`48.00 FPS`) verified; intros, cutscenes, fast travel, and app suspend **untested**; Rest Mode omitted (console reboots on JB environment).
- **Plain-language fallback (S9):** If you are still locked at `30 FPS` after enabling the toggle, your build is unsupported: **DISABLE** the toggle to return to exact `1.00x` speed and report it.
- **Installation:** FTP `CUSA18534.xml` to `/user/data/GoldHEN/patches/xml/` (or install `patch1.zip` via PS4 Cheats Manager), enable `60 FPS`, close the game **COMPLETELY**, and relaunch.

---

## 🇪🇸 Detalles Técnicos (ES)
Port del parche de 60 FPS de `Jao` (`CUSA18522` `07.20`) a `CUSA18534` (`08.00`) mediante `mask` multiversión (`Author="AJ, Jao"`, `AppVer="mask"`, `AppElf="eboot.bin"`):
- **Sitio FlipRate (`0x04e0744a`, `1` coincidencia en `eboot.bin`):** Sustituye `41 8b 75 18` (`mov esi, dword ptr [r13 + 0x18]`) por `31 f6 90 90` (`xor esi, esi; nop; nop`) justo antes de `call 0x5205810` (`GOT 0x06ead490` → `sceVideoOutSetFlipRate`).
- **Mask (`12 B`, `Offset="0"`):** `41 8b 75 18 41 89 76 2c 41 8b 7e 18` → `31f69090`.

### Resultados Medidos (`PS4 Pro`, `FW 9.00`, `1080p`, `0x08fa52f0` / `0x08fa5308`)
- **En vivo por RPC (`pid=109`):** `31.25 FPS` (`20 s`, `dN=625`, `mean_dt=31.99 ms`) en escena; `46.40 FPS` (`5 s`, `dN=232`, `mean_dt=21.56 ms`) mirando al cielo.
- **En frío (`pid=150`, `"1 Patch / 1 Patch Line Applied"`, `0x04e0744a = 31f69090`):**
  - Juego normal (`15 s`): `dN=487`, **`32.47 FPS`**, `mean_dt=31.03 ms`, `dt_max=37.63 ms`, buckets `[40, 37, 35, 32, 32, 31, 31, 31, 30, 32, 30, 32, 31, 32, 31]`.
  - Mirando al cielo (`5 s`): `dN=240`, **`48.00 FPS`**, `mean_dt=20.87 ms`, `dt_max=21.78 ms`.
  - **Velocidad:** `1x` confirmada (AnvilNext 2.0 usa delta real).
  - **Menús principales (observado en overlay):** `~60 FPS` antes de entrar en partida (rango medido en partida: `31.25–48.00 FPS`).

### Limitaciones e Instalación
- El hardware de PS4 Pro limita el mundo abierto a ~31–35 FPS; menús principales ~60 (overlay, AJ); cielo ~46–48 medido; carga sin medir por separado.
- **Aceptación S11 (AJ):** Arranque en frío (`pid=150`), menús principales (`~60` overlay), gameplay abierto (`1x`) y cielo (`48.00 FPS`) verificados; intros, cinemáticas, viaje rápido y suspensión de app **sin probar**; Rest Mode omitido (la consola se reinicia en entorno JB).
- **Instrucción llana (S9):** Si tras activar el toggle sigues a `30 FPS`, tu build no está soportado: **DESACTIVA** el toggle para volver a `1.00x` exacto y repórtalo.
- **Instalación:** Sube `CUSA18534.xml` por FTP a `/user/data/GoldHEN/patches/xml/` (o instala `patch1.zip` vía PS4 Cheats Manager), activa `60 FPS`, cierra el juego **COMPLETAMENTE** y relánzalo.

### Tester Matrix / Matriz de Testers
| TitleID / Region | AppVer | Console | Dump Type | Status | Tester |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `CUSA18534` (EU `EP0001`) | `08.00` | PS4 Pro FW 9.00 | `6295fdd4...` (`SYSTEM_VER 9.00`) | ✅ Verified (`1x`, `32.47–48.00 FPS`) | AJ |
| `CUSA18534` / `CUSA18522` | `08.00` / Retail | Base PS4 / Pro | Retail | ❓ Needs testers | — |

### Créditos / Credits
- **AJ** — Port to `08.00`, `mask` pattern, live/cold-boot verification.
- **Jao** — Original `07.20` (`CUSA18522`) 60 FPS patch.

---

<!-- FULL_RELEASE_NOTES_F5 -->
## Full Release Notes / Notas Completas (`acv-08.00-v1.0.1`)

## 🇬🇧 English — Assassin's Creed Valhalla (`08.00`, `v1.0.1`)
- **TitleID / Region:** `CUSA18534` (EU `EP0001-CUSA18534_00-GAME000000000000`)
- **Tested Dump:** `08.00`, `SYSTEM_VER 0x9008000` (`9.00`, possible backport), `eboot.bin` SHA-256 `6295fdd419dbdf96ca4ff2105ad69090c8c5fb084ef8cbf06cb0df3205b56853` (`AppVer="mask"`, tested on this dump only)
- **What changed in `v1.0.1`:** Note-only correction: gameplay range corrected to measured `30-48`; main menus `~60` overlay-observed (AJ); patch bytes identical.
- **Measured Results (PS4 Pro, FW 9.00, 1080p):**
  - Main menus: `~60 FPS` (overlay-observed); gameplay `31.25–48.00 FPS` measured (`31.25 FPS` 20s / `46.40 FPS` sky 5s live RPC `pid=109`; `32.47 FPS` 15s / `48.00 FPS` sky 5s cold boot `pid=150`, `"1 Patch / 1 Patch Line Applied"`, **1x speed**).
- **Full Report:** [`ACV-08.00-report.md`](https://github.com/AJfiles/PS4-Patches-Games/blob/main/patches/AssassinsCreedValhalla/ACV-08.00-report.md)
- **Installation:** FTP `CUSA18534.xml` to `/user/data/GoldHEN/patches/xml/` or install `patch1.zip` via PS4 Cheats Manager, enable `60 FPS`, close the game **COMPLETELY**, and relaunch.
- **Unsupported build fallback:** If you are still locked at `30 FPS` after enabling the toggle, your build is unsupported: **DISABLE** the toggle to return to exact `1.00x` speed and report it.
- **Files & SHA-256:**
  - `CUSA18534.xml` (`651 B`): `f988fc0591a55d90e7192a3e0db300c60448ff9f989db9e319333a692a88c591`
  - `patch1.zip` (`920 B`): `53dfb292d5bb62803324f99ca61559dc6633c0b926770ad057bf60c24ddcfefc`

---

## 🇪🇸 Español — Assassin's Creed Valhalla (`08.00`, `v1.0.1`)
- **TitleID / Región:** `CUSA18534` (EU `EP0001-CUSA18534_00-GAME000000000000`)
- **Dump probado:** `08.00`, `SYSTEM_VER 0x9008000` (`9.00`, posible backport), `eboot.bin` SHA-256 `6295fdd419dbdf96ca4ff2105ad69090c8c5fb084ef8cbf06cb0df3205b56853` (`AppVer="mask"`, probado solo en este dump)
- **Cambios en `v1.0.1`:** Corrección solo de Note: rango en partida corregido al medido `30-48`; menús principales `~60` observado en overlay (AJ); bytes del parche idénticos.
- **Resultados medidos (PS4 Pro, FW 9.00, 1080p):**
  - Menús principales: `~60 FPS` (observado en overlay); en partida `31.25–48.00 FPS` medido (`31.25 FPS` 20s / `46.40 FPS` cielo 5s en vivo `pid=109`; `32.47 FPS` 15s / `48.00 FPS` cielo 5s en frío `pid=150`, `"1 Patch / 1 Patch Line Applied"`, **velocidad 1x**).
- **Informe completo:** [`ACV-08.00-report.md`](https://github.com/AJfiles/PS4-Patches-Games/blob/main/patches/AssassinsCreedValhalla/ACV-08.00-report.md)
- **Instalación:** Sube `CUSA18534.xml` por FTP a `/user/data/GoldHEN/patches/xml/` o instala `patch1.zip` vía PS4 Cheats Manager, activa `60 FPS`, cierra el juego **COMPLETAMENTE** y relánzalo.
- **Fallback en build no soportado:** Si tras activar el toggle sigues a `30 FPS`, tu build no está soportado: **DESACTIVA** el toggle para volver a `1.00x` exacto y repórtalo.
- **Archivos y SHA-256:**
  - `CUSA18534.xml` (`651 B`): `f988fc0591a55d90e7192a3e0db300c60448ff9f989db9e319333a692a88c591`
  - `patch1.zip` (`920 B`): `53dfb292d5bb62803324f99ca61559dc6633c0b926770ad057bf60c24ddcfefc`
