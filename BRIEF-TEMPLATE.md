# Reusable PS4 Patch Porting & Reverse-Engineering Brief Template / Plantilla Reutilizable de Brief (RE y Parches PS4)

🌐 [🇬🇧 English](#-english) | [🇪🇸 Español](#-español)

---

## 🇬🇧 English

### Environment
- Console: PS4 Pro jailbroken (GoldHEN), FW `9.00`, IP `192.168.20.39`, FTP `2121`, BinLoader `9090`, `ps4debug-NG` `744`.
- Target Game: `<TITLE>`, `<CUSAXXXXX>`, `<APP_VER>` (confirm via `0xBDDD0006` + `param.sfo`).
- Mode: Offline, single-player, user-owned copy.

### Phase 0 — Preparation (Read-Only)
1. Check existing patches (`illusionyy/PS-Game-Patch`, issues/PRs, forums).
2. Confirm `CMD_VERSION`, `CMD_FW_VERSION` (`900`), and `0xBDDD0006` (`pid`, `TitleID`, `app_ver`).
3. Obtain decrypted ELF (`eboot.bin` + any `.prx` engine modules from `/mnt/sandbox/pfsmnt/<TitleID>-app0-patch0-union/`), record SHA-256 & size, and check `param.sfo` (`APP_VER`, `SYSTEM_VER`).
4. Identify the **engine** before choosing a method (UE4 ≠ Insomniac ≠ Northlight ≠ Unity).

### Phase 1 — Time / Frame Architecture (Read-Only)
1. Locate strings, CVars, config tables, and time constants (`30.0f`, `60.0f`, `1/30`, `1/60`) in the **main loop** (filter out irrelevant subsystems).
2. Identify the mechanism:
   - **H1:** Logic uses real delta → only render cap needed.
   - **H2:** Fixed step per frame (`1/30`) → update that step (or semi-fixed `min(real_dt, 1/30f)`).
   - **H3:** Internal mode/enum (`FPS30`/`FPS60`) → switch to native 60 FPS mode.
3. Use short-lived `DR0–DR3` read watchpoints only in calm/paused scenes (`attach → set → 1-3 hits → clear → detach`).
4. Locate the engine's real frame delta & frame-counter struct: inspect **actual struct padding** (`cacacaca` gaps), validate the metric with an **arithmetic identity** / loss-budget check, measure `N_frames / wall` (CPU delta ≠ present-to-present), cross-check with GoldHEN's FPS overlay, and **abort if `N == 0`** (paused/loading).

### Phase 2 — Live Validation (One Hypothesis at a Time)
- Announce every write beforehand; record in `write_journal.jsonl` with readback.
- Verify: `~1x` speed (animations, physics, hit-stop/KO, audio sync), HUD/menus, and objective 30s measurements (explicitly note sampling rate & duration bias).
- Never stack blind compensating writes; revert on regression.

### Phase 3 — Persistence & Publication
- Never put heap addresses in XML; patch static initializers or code consumers with **unique** `mask` patterns (`1` match).
- If `eboot.bin` lacks a system import (e.g. `libSceVideoOut`), resolve the `.prx` base dynamically via `eboot` GOT + PRX GOT (`plugins.ini` is only read at GoldHEN boot or loader toggle).
- Atomic multi-line toggles when required together; independent toggles for optional extras.
- Cold-boot verify with read-only RAM checks (`0xBDDD0006` + code bytes + runtime/sentinel values).
- Publish to `AJfiles/PS4-Patches-Games` (per-game folder, release with loose XML + `patch1.zip` in `illusion` layout, full bilingual EN/ES README & release notes, honest limitations & tester matrix).

### Code Cave Robustness Checklist (if using an `eboot` → PRX GOT one-shot)
- Verify free padding in the **static ELF file** (`p_filesz`..`aligned_end` for RX cave, `.bss` end for flag) with zero `.text` xrefs.
- **Distinct sentinels:** `0x00` unattempted/gated / `0x01–0x0F` API retries / `0x10` exhausted / `0x20` success (`rax==0`) / `0x40` unsupported build.
- **Guards before dereferencing:** check page alignment (`low12 == 0`) + PRX build signature bytes; reject to `0x40` fail-safe (never call API, never mark `0x20`).
- **ABI & handle safety:** validate `handle != 0 && != -1`, preserve `xmm0` + callee-saved regs + 16-byte stack alignment at `call`.
- **Gate the call site:** place the hook inside the target state (e.g. active gameplay) so intro videos/menus remain untouched.
- **Live proof:** test in **SLEEP (`0x20`) → write → baseline → TRIGGER (`0x00`)** order, plus **negative controls** (mutate signature & alignment) and **forced latent branch** test, with `N > 0` pause guard.

---

## 🇪🇸 Español

### Entorno
- Consola: PS4 Pro con jailbreak (GoldHEN), FW `9.00`, IP `192.168.20.39`, FTP `2121`, BinLoader `9090`, `ps4debug-NG` `744`.
- Juego objetivo: `<TÍTULO>`, `<CUSAXXXXX>`, `<APP_VER>` (confirmar vía `0xBDDD0006` + `param.sfo`).
- Modo: Offline, single-player, sobre copia propia.

### Fase 0 — Preparación (Solo Lectura)
1. Revisar parches existentes (`illusionyy/PS-Game-Patch`, issues/PRs, foros).
2. Confirmar `CMD_VERSION`, `CMD_FW_VERSION` (`900`) y `0xBDDD0006` (`pid`, `TitleID`, `app_ver`).
3. Obtener ELF descifrado (`eboot.bin` + módulos `.prx` desde `/mnt/sandbox/pfsmnt/<TitleID>-app0-patch0-union/`), registrar SHA-256/tamaño y revisar `param.sfo` (`APP_VER`, `SYSTEM_VER`).
4. Identificar el **motor** antes de elegir el método (UE4 ≠ Insomniac ≠ Northlight ≠ Unity).

### Fase 1 — Arquitectura de Tiempo / Frames (Solo Lectura)
1. Localizar strings, CVars, tablas de config y constantes de tiempo (`30.0f`, `60.0f`, `1/30`, `1/60`) en el **bucle principal** (filtrar subsistemas irrelevantes).
2. Determinar el mecanismo:
   - **H1:** Lógica con delta real → solo falta cap de render.
   - **H2:** Paso fijo por frame (`1/30`) → actualizar ese paso (o semi-fijo `min(real_dt, 1/30f)`).
   - **H3:** Modo/enum interno (`FPS30`/`FPS60`) → activar el camino nativo de 60 FPS.
3. Watchpoints de lectura `DR0–DR3` solo en escena tranquila/pausa (`attach → set → 1-3 hits → limpiar → detach`).
4. Localizar el delta real y contador de frames: comprobar el **padding real del struct** (`cacacaca`), validar la métrica con **identidad aritmética / presupuesto de pérdida**, medir `N_frames / wall` (delta CPU ≠ present-to-present), hacer cross-check con el overlay de GoldHEN y **abortar si `N == 0`** (pausa/carga).

### Fase 2 — Validación en Vivo (Una Hipótesis a la Vez)
- Aviso previo antes de cada escritura; registrar en `write_journal.jsonl` con readback.
- Verificar: velocidad `~1x` (animaciones, físicas, hit-stop/KO, audio), HUD/menús y ventanas objetivas de 30 s (anotando tasa de muestreo y sesgo por duración).
- Nunca apilar escrituras ciegas para compensar; revertir ante regresiones.

### Fase 3 — Persistencia y Publicación
- Nunca poner direcciones heap en el XML; parchear inicializadores estáticos o consumidores con patrones `mask` **únicos** (`1` coincidencia).
- Si `eboot.bin` no importa la API del sistema (ej. `libSceVideoOut`), resolver la base del `.prx` vía GOT de `eboot` + GOT del `.prx` (`plugins.ini` solo se lee al iniciar GoldHEN o recargar el loader).
- Toggles atómicos multilínea cuando dependan entre sí; toggles independientes para extras.
- Verificación en frío solo lectura (`0xBDDD0006` + bytes de código + valores/centinelas en RAM).
- Publicar en `AJfiles/PS4-Patches-Games` (carpeta por juego, release con XML + `patch1.zip` layout `illusion`, README y notas bilingües ES/EN completas, limitaciones honestas y matriz de testers).

### Checklist de Robustez para Code Caves (`eboot` → PRX GOT one-shot)
- Verificar padding libre en el **fichero ELF estático** (`p_filesz`..`aligned_end` para cave RX, fin de `.bss` para el flag) sin xrefs desde `.text`.
- **Centinelas distintos:** `0x00` sin intentar/gateado / `0x01–0x0F` reintentos API / `0x10` agotado / `0x20` éxito (`rax==0`) / `0x40` build no soportado.
- **Guards antes de dereferenciar:** alineación a página (`low12 == 0`) + firma de build del PRX; rechazar a `0x40` fail-safe (nunca llamar API ni marcar `0x20`).
- **Seguridad ABI y handle:** validar `handle != 0 && != -1`, preservar `xmm0`, registros callee-saved y alineación de pila de 16 B en el `call`.
- **Gatear el call site:** colocar el hook en el estado objetivo (gameplay activo) para no disparar en intros/menús.
- **Prueba en vivo:** orden **DORMITAR (`0x20`) → escribir → baseline → DISPARAR (`0x00`)**, más **controles negativos** (mutar firma y alineación) y **prueba de rama latente forzada**, con guard de pausa `N > 0`.
