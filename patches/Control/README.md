# Control (`01.12`) — Technical Notes

- **TitleID:** `CUSA11461` (US, tested) — `CUSA11454` (EU, untested)
- **Tested Version:** `01.12` only (`AppVer="mask"`)
- **XML:** [`CUSA11461.xml`](CUSA11461.xml) (`1502 B`, SHA-256 `3871c6a8bc970464f631f74f3f469966bee7cf3c794a7cd19601ab9b1686a414`)
- **Release:** [`control-01.12-v1.0.1`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/control-01.12-v1.0.1)

## 🇬🇧 Technical Details (EN)
Control v1.0.1 provides **1 atomic 3-line `60 FPS (1x Speed / Self-Contained)` toggle** (`Author="AJ"`, `AppVer="mask"`, **no `fliprate_remover.prx` or `plugins.ini` entry required**):
1. **Sitio 1 (`0x00df88dd`, 31 B, 1 match):** Replaces the fixed `1/30f` step on `Timeline[1]` with semi-fixed `min(Timeline[1]+0x0c, 1/30f) * [rax+0x34]` (using existing `.rodata` `1/30f` at `0x01a5e3c0`) and calls the one-shot FlipRate routine from the freed `nop` padding at `0x00df88f4`.
2. **Sitio 2 (`0x00df8d54`, 45 B, 1 match):** Replaces the fixed `1/30f` step on `Timeline[2]` with `min(Timeline[2]+0x0c, 1/30f) * [rax+0x34]`.
3. **Hardened One-Shot FlipRate Hook (`0x0207db10`, `Offset="+240"` → `0x0207dc00`, 136 B, 1 match):** Dynamically resolves `d3d_ps4_f.prx` base via `eboot.bin` GOT (`[0x0231c650] - 0x28750`), validates page alignment (`low12 == 0`) and build signature (`base+0x2c01b == be 01 00 00 00 89 c7`), checks `handle != 0 && handle != -1`, preserves `xmm0` and 16-byte stack alignment, and calls `sceVideoOutSetFlipRate(handle, 0)`.

### Sentinel Table (`[0x0247ac00]`)
- `0x00`: unattempted / gated (intro, pause, loading)
- `0x01–0x0F`: API failure retries (up to 16 attempts)
- `0x10`: exhausted (16 failures, permanent)
- `0x20`: success (`rax == 0`, permanent)
- `0x40`: unsupported build (alignment or signature guard failed, permanent; stays at safe 30 FPS)

### Measured Results (`v1.0.1`, PS4 Pro, FW 9.00, 1080p, fpkg backport)
- **FPS range:** ~35–55 FPS depending on scene (not locked 60 FPS).
- **Cold-boot interior (`15 s`):** `N=735`, **`49.00 FPS`**, `speed_fixed = 1.0004`, `dt_max = 21.76 ms`, `0/450 >50 ms`.
- **Post-guards (`10 s`):** `N=437`, **`43.63 FPS`**, `speed_fixed = 0.9996`, `dt_max = 30.57 ms`.
- **Cold boot after console reboot (`pid=76`, `30 s`):** `N=1373`, **`45.77 FPS`**, `speed_real = 0.9995`, `speed_fixed = 0.9971`, `dt_max = 79.50 ms`, `1/900` samples `>50 ms` (30 Hz sampling, ~65.5% coverage), `0/900` `>100 ms` (`flag = 0x20`, `fliprate_remover.prx` absent).
- **~1x speed (`0.9785x–1.0004x`) measured at three framerates:** `30.07 FPS` (`0.9785x`), `38.40 FPS` (`0.9956x`), `51.27 FPS` (`1.0004x`).
- **Safe 30 Hz degradation:** `30.00–30.15 FPS`, `speed_fixed = 0.9837–0.9938` (~1–2% clamp/CPU delta cost under load; ~2–3% measured in `30 Hz` negative controls `3.1 / 3.2` under load with `dt_max = 92.35–102.36 ms`).
- **Streaming hitch note:** Streaming hitch observed in the **discarded** fixed `1/60f` + plugin variant (`88/900` samples `>50 ms` at 60 Hz vs `0/900` at 30 Hz, same route). In `v1.0.1` (self-contained semi-fixed), normal gameplay with movement measured **`1/900 >50 ms`**, `0/900 >100 ms`, `dt_max = 79.50 ms` (original hitch did not reproduce; exact route was not re-tested).
- **Tested functional cases:** Intro/logo videos & main menu (`30 Hz` by design, normal speed/audio), PS4 menu app suspend + resume (`flag = 0x20`, `>30 FPS`), long cutscene + return (`>30 FPS`, 1x speed, limited cutscene sample). **Rest Mode:** unverified/untested (test PS4 rebooted on Rest Mode instead of suspending).

### Limitations & Fail-Safe
- Intro videos, main menu, and loading remain at **30 Hz by design** (call site gated to active gameplay; keeps video/audio normal).
- Below 30 FPS, logic slows proportionally (`min(real_dt, 1/30f)`), same as the unpatched game.
- If the game reopens `videoOut` (e.g., system video output settings changed while running), the one-shot does not re-apply because `flag` is already `0x20`.
- **Fail-safe:** If Line 3's anchor does not match on another build, `game_patch` `continue`s and skips only Line 3 → Lines 1+2 remain → 30 FPS at `~0.98x`.
- **Tester warning:** If animations ever run at **2x speed** (improbable case of Lines 1+2 skipped while Line 3 applied), disable the toggle immediately and report it.
- **Tested / Needs Testers:** ✅ `CUSA11461` `01.12` (fpkg backport) on PS4 Pro FW 9.00. ❓ `CUSA11454` (EU), Base PS4, and retail `01.12` untested.

### Investigated & Discarded
- **Fixed `1/60f` timestep (Option 1):** Discarded; causes `FPS/60` slow-motion whenever FPS < 60 (**DERIVED** `~0.68x` at ~41 FPS; earlier `0.9549/0.9288` logs came from a misaligned struct parser).
- **`fliprate_remover.prx` plugin dependency:** Avoided via self-contained `eboot`→`d3d` GOT one-shot hook.
- **Patching `d3d_ps4_f.prx` in FPKG / live RPC:** FPKG rebuild avoided; live RPC is non-persistent.

---

## 🇪🇸 Detalles Técnicos (ES)
Control v1.0.1 incluye **1 toggle atómico de 3 líneas `"60 FPS (1x Speed / Self-Contained)"`** (`Author="AJ"`, `AppVer="mask"`, **sin `fliprate_remover.prx` ni `plugins.ini`**):
1. **Sitio 1 (`0x00df88dd`, 31 B, 1 coincidencia):** sustituye el paso fijo `1/30f` en `Timeline[1]` por `min(Timeline[1]+0x0c, 1/30f) * [rax+0x34]` y llama al one-shot desde los `nop` libres (`0x00df88f4`).
2. **Sitio 2 (`0x00df8d54`, 45 B, 1 coincidencia):** sustituye el paso fijo `1/30f` en `Timeline[2]` por `min(Timeline[2]+0x0c, 1/30f) * [rax+0x34]`.
3. **Hook One-Shot Endurecido (`0x0207db10`, `Offset="+240"` → `0x0207dc00`, 136 B, 1 coincidencia):** resuelve `d3d_base` vía GOT de `eboot.bin` (`[0x0231c650] - 0x28750`), valida alineación (`low12 == 0`), firma de build (`base+0x2c01b == be 01 00 00 00 89 c7`), `handle != 0 && != -1`, preserva `xmm0` y alineación de pila de 16 B, y llama `sceVideoOutSetFlipRate(handle, 0)`.

### Tabla de Centinelas (`[0x0247ac00]`)
- `0x00`: sin intentar / gateado (intro, pausa, carga)
- `0x01–0x0F`: reintentos tras fallo de API (máx. 16)
- `0x10`: agotado (16 fallos, permanente)
- `0x20`: éxito (`rax == 0`, permanente)
- `0x40`: build no soportado (fallo de alineación o firma, permanente; queda seguro a 30 FPS)

### Resultados Medidos (`v1.0.1`, PS4 Pro, FW 9.00, 1080p, fpkg backport)
- **Rango de FPS:** ~35–55 FPS según escena (no 60 estables).
- **Arranque en frío, interior (`15 s`):** `N=735`, **`49.00 FPS`**, `speed_fixed = 1.0004`, `dt_max = 21.76 ms`, `0/450 >50 ms`.
- **Post-guards (`10 s`):** `N=437`, **`43.63 FPS`**, `speed_fixed = 0.9996`, `dt_max = 30.57 ms`.
- **Arranque en frío tras reinicio de consola (`pid=76`, `30 s`):** `N=1373`, **`45.77 FPS`**, `speed_real = 0.9995`, `speed_fixed = 0.9971`, `dt_max = 79.50 ms`, `1/900` muestras `>50 ms` (muestreo a 30 Hz, ~65.5% cobertura), `0/900` `>100 ms` (`flag = 0x20`, sin `fliprate_remover.prx`).
- **Velocidad ≈1x (`0.9785x–1.0004x`) medida a tres framerates:** `30.07 FPS` (`0.9785x`), `38.40 FPS` (`0.9956x`), `51.27 FPS` (`1.0004x`).
- **Degradación segura a 30 Hz:** `30.00–30.15 FPS`, `speed_fixed = 0.9837–0.9938` (~1–2% de coste del clamp/delta CPU bajo carga; ~2–3% medido en los controles negativos a `30 Hz` `3.1 / 3.2` bajo carga con `dt_max = 92.35–102.36 ms`).
- **Tirón de streaming:** Tirón de streaming observado en la variante **DESCARTADA** de paso fijo `1/60` + plugin (`88/900` muestras `>50 ms` a 60 Hz vs `0/900` a 30 Hz, misma ruta). En `v1.0.1` (paso semi-fijo autocontenido), juego normal con movimiento: **`1/900 >50 ms`**, `0/900 >100 ms`, `dt_max = 79.50 ms`. No se reprodujo el tirón original; no se reprobó la ruta exacta.
- **Casos funcionales probados:** Intros/vídeos/menú principal (`30 Hz` por diseño, velocidad y audio normales), suspensión de app en menú PS4 (`flag = 0x20`, `>30 FPS`), cinemática larga + vuelta (`>30 FPS`, velocidad 1x, muestra limitada de cinemáticas). **Rest Mode:** sin verificar/por probar (la PS4 de pruebas se reinició al intentar Modo Reposo).

### Limitaciones y Fail-Safe
- Intros, vídeos de logo, menú principal y carga permanecen a **30 Hz por diseño**.
- Por debajo de 30 FPS la lógica se ralentiza proporcionalmente (`min(real_dt, 1/30f)`), igual que el juego original.
- Si el juego reabriera `videoOut` (cambio de ajustes de vídeo del sistema con el juego abierto), el one-shot no se re-aplica porque el flag ya es `0x20`.
- **Fail-safe:** si el ancla de la línea 3 no aparece en otro build, `game_patch` hace `continue` y salta solo esa línea → quedan 1+2 → 30 FPS a `~0.98x`.
- **Aviso al tester:** si las animaciones van a **2x**, desactiva el toggle inmediatamente y repórtalo.
- **Probado / Sin probar:** ✅ `CUSA11461` `01.12` (fpkg backport) en PS4 Pro FW 9.00. ❓ `CUSA11454` (EU), PS4 base y retail `01.12` sin probar.

### Investigado y Descartado
- **Paso fijo `1/60f` (Opción 1):** Descartado; provoca cámara lenta `FPS/60` cuando FPS < 60 (cifras **DERIVADAS**: `~0.68x` a ~41 FPS; las lecturas previas `0.9549/0.9288` usaban un parser desalineado).
- **Dependencia de `fliprate_remover.prx`:** Evitada con el hook one-shot `eboot`→`d3d` GOT.
- **Parchear `d3d_ps4_f.prx` en FPKG / RPC en vivo:** Evitada reconstrucción de FPKG; RPC en vivo no persiste.

---

<!-- FULL_RELEASE_NOTES_F5 -->
## Full Release Notes / Notas Completas (`control-01.12-v1.0.1`)

## 🇬🇧 English — Control (01.12)
- **TitleIDs:** `CUSA11461` (US, tested), `CUSA11454` (EU, untested)
- **Tested Version:** `01.12` only (`AppVer="mask"`)
- **Requirements:** GoldHEN + PS4 Cheats Manager >= 1.0.3 + Enable Plugins (for `game_patch.prx`). **No** additional plugin (`fliprate_remover.prx` not needed).
- **Technical README & Sentinel Table:** [`patches/Control/README.md`](https://github.com/AJfiles/PS4-Patches-Games/blob/main/patches/Control/README.md)

| Toggle | What it does | What to expect | Cost / trade-off |
| :--- | :--- | :--- | :--- |
| **60 FPS (1x Speed / Self-Contained)** *(atomic 3-line toggle)* | Unlocks 30 Hz flip rate via hardened one-shot `eboot`→`d3d` GOT hook + semi-fixed `min(real_dt, 1/30f)` | ~35–55 FPS depending on scene at ~1x speed; intros/main menu stay at 30 Hz by design | Hardware keeps Pro below 60 FPS; <30 FPS slows logic proportionally |

- **Measured Results (PS4 Pro, FW 9.00, 1080p):**
  - Cold-boot interior (15 s): `N=735`, **`49.00 FPS`**, `speed_fixed=1.0004`, `dt_max=21.76 ms`, `0/450` samples `>50 ms` (30 Hz sampling).
  - Post-guards (10 s): `N=437`, **`43.63 FPS`**, `speed_fixed=0.9996`, `dt_max=30.57 ms`.
  - Cold boot after console reboot (`pid=76`, 30 s): `N=1373`, **`45.77 FPS`**, `speed_fixed=0.9971`, `dt_max=79.50 ms`, `1/900` samples `>50 ms` (30 Hz sampling, ~65.5% coverage), `0/900` `>100 ms`.
  - Safe 30 Hz degradation: `30.00–30.15 FPS` (`speed_fixed=0.9837–0.9938`).
  - Streaming hitch note: observed in discarded fixed `1/60` + plugin build (`88/900` samples `>50 ms` at 60 Hz vs `0/900` at 30 Hz, same route); in `v1.0.1` normal movement measured `1/900` samples `>50 ms` (original hitch did not reproduce; exact route not re-tested).
  - Sentinels (`[0x0247ac00]`): `0x00` unattempted/gated | `0x01–0x0F` retries | `0x10` exhausted | `0x20` success | `0x40` unsupported build.
  - Functional cases: intros/menu `30 Hz` by design, PS4 menu app suspend + resume (`flag=0x20`), long cutscene + return. **Rest Mode:** unverified/untested (test PS4 reboots on Rest Mode).
- **Limitations:** Intros/videos/main menu remain 30 Hz by design. If `videoOut` is reopened mid-session, one-shot does not re-apply. Fail-safe: missing Line 3 anchor → 30 FPS at `~0.98x`. Tester warning: if animations run at 2x, disable toggle and report.
- **Installation:** FTP `CUSA11461.xml` to `/user/data/GoldHEN/patches/xml/` or USB/HDD `patch1.zip` via PS4 Cheats Manager.
- **Tested / Needs Testers:** ✅ `CUSA11461` `01.12` (PS4 Pro FW 9.00 fpkg backport). ❓ `CUSA11454` (EU), Base PS4, retail `01.12`, Rest Mode.
- **Credits:** AJ, GoldHEN, PS4 Cheats Manager, ps4debug-NG (Pharaoh2k).

---

- **Unsupported build fallback:** If you are still locked at 30 FPS after enabling the toggle, your build is unsupported: **DISABLE** the toggle to return to exact `1.00x` speed and report it.

## 🇪🇸 Español
- **TitleIDs:** `CUSA11461` (US, probado), `CUSA11454` (EU, sin probar)
- **Versión probada:** solo `01.12` (`AppVer="mask"`)
- **Requisitos:** GoldHEN + PS4 Cheats Manager >= 1.0.3 + Enable Plugins (para `game_patch.prx`). **Sin** plugins adicionales.
- **README técnico y tabla de centinelas:** [`patches/Control/README.md`](https://github.com/AJfiles/PS4-Patches-Games/blob/main/patches/Control/README.md)

| Toggle | Qué hace | Qué esperar | Coste / compromiso |
| :--- | :--- | :--- | :--- |
| **60 FPS (1x Speed / Self-Contained)** *(toggle atómico de 3 líneas)* | Desbloquea flip rate de 30 Hz vía hook one-shot endurecido `eboot`→`d3d` GOT + paso semi-fijo `min(real_dt, 1/30f)` | ~35–55 FPS según escena a velocidad ~1x; intros/menú quedan a 30 Hz por diseño | Hardware mantiene Pro bajo 60 FPS; <30 FPS ralentiza proporcionalmente |

- **Resultados medidos (PS4 Pro, FW 9.00, 1080p):**
  - Interior en frío (15 s): `N=735`, **`49.00 FPS`**, `speed_fixed=1.0004`, `dt_max=21.76 ms`, `0/450` muestras `>50 ms` (muestreo a 30 Hz).
  - Post-guards (10 s): `N=437`, **`43.63 FPS`**, `speed_fixed=0.9996`, `dt_max=30.57 ms`.
  - Arranque en frío tras reinicio de consola (`pid=76`, 30 s): `N=1373`, **`45.77 FPS`**, `speed_fixed=0.9971`, `dt_max=79.50 ms`, `1/900` muestras `>50 ms` (muestreo 30 Hz, ~65.5% cobertura), `0/900` `>100 ms`.
  - Degradación segura a 30 Hz: `30.00–30.15 FPS` (`speed_fixed=0.9837–0.9938`).
  - Tirón de streaming: observado en variante descartada paso fijo `1/60` + plugin (`88/900` muestras `>50 ms` a 60 Hz vs `0/900` a 30 Hz, misma ruta); en `v1.0.1` movimiento normal midió `1/900` muestras `>50 ms` (no se reprodujo; no se reprobó ruta exacta).
  - Centinelas (`[0x0247ac00]`): `0x00` sin intentar/gateado | `0x01–0x0F` reintentos | `0x10` agotado | `0x20` éxito | `0x40` build no soportado.
  - Casos funcionales: intros/menú `30 Hz` por diseño, suspensión de app en menú PS4 (`flag=0x20`), cinemática larga + vuelta. **Rest Mode:** sin verificar (la PS4 de pruebas se reinicia al usar Modo Reposo).
- **Limitaciones:** Intros/vídeos/menú principal quedan a 30 Hz por diseño. Si `videoOut` se reabre en caliente, el one-shot no se re-aplica. Fail-safe: sin ancla Línea 3 → 30 FPS a `~0.98x`. Aviso al tester: si las animaciones van a 2x, desactiva el toggle y repórtalo.
- **Instalación:** FTP `CUSA11461.xml` a `/user/data/GoldHEN/patches/xml/` o USB/HDD `patch1.zip` en PS4 Cheats Manager.
- **Probado / Sin probar:** ✅ `CUSA11461` `01.12` (PS4 Pro FW 9.00 fpkg backport). ❓ `CUSA11454` (EU), PS4 base, retail `01.12`, Rest Mode.
- **Créditos:** AJ, GoldHEN, PS4 Cheats Manager, ps4debug-NG (Pharaoh2k).

### Asset Hashes (SHA-256)
- `CUSA11461.xml` (1502 B): `3871c6a8bc970464f631f74f3f469966bee7cf3c794a7cd19601ab9b1686a414`
- `patch1.zip` (1224 B, contains `patches/xml/CUSA11461.xml` = `3871c6a8bc970464f631f74f3f469966bee7cf3c794a7cd19601ab9b1686a414`): `382e08d1eb59419fe9007cd6fc2da9fa502ffc69e2723fbe704464b1a23b1831`
- **Fallback en build no soportado:** Si tras activar el toggle sigues a 30 FPS, tu build no está soportado: **DESACTIVA** el toggle para volver a `1.00x` exacto y repórtalo.

> **Metadata-only update:** bilingual toggle names + shorter notes. Patch bytes unchanged (verified line-by-line). / **Actualización solo de metadatos:** nombres bilingües y notas más cortas. Bytes del parche sin cambios (verificado línea por línea).
