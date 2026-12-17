# Methodology & Lessons Learned / Metodología y Lecciones Aprendidas

🌐 [🇬🇧 English](#-english) | [🇪🇸 Español](#-español)

---

## 🇬🇧 English

1. **Check existing patches first:** Before reverse-engineering from scratch, search `illusionyy/PS-Game-Patch` (including PRs/issues) and community threads for existing offsets, `mask` patterns, or dev-menu unlocks.
2. **Identify the engine first:** Engine architecture dictates the method.
   - **Unreal Engine 4** (`t.MaxFPS`, `FApp::DeltaTime`, `sg.*` scalability, game-specific `FPSMode`).
   - **Insomniac Engine** (static `RenderPipeline` float/DRS tables + runtime settings).
   - **Northlight** (Remedy's proprietary `.prx`/ELF architecture).
3. **Heap vs. Static (XML persistence):** Never put dynamic heap addresses in GoldHEN XMLs. Use live memory to discover & validate behavior, then trace back to **static initializers or code consumers** and build a **unique `mask` pattern** (`1` exact match).
4. **Readback OK ≠ Effect:** Confirming a memory write succeeded does not prove the engine reads that slot every frame (e.g., scalability `sg.*` callbacks, cached render-thread copies, or `BeginPlay` resets). Always verify **code xrefs** and **functional/visual impact**.
5. **Respect init invariants:** Never equalize strictly-decreasing tables (like DRS ladders) or set values below engine minimums (`720p` in Miles Morales) at init — this causes boot crashes or GPU hangs.
6. **Measure, don't guess:** Use real engine `DeltaTime` sampling (`FPS_mean = 1 / mean(DeltaTime)`) for objective speed/FPS ratios. In-game UI timers can hide or pause during combat/cutscenes and are unreliable judges.
7. **Disciplined workflow:** One hypothesis at a time → `write_journal.jsonl` + readback → live functional validation → unique `mask` → cold-boot read-only verification → publish with honest limitations and tester matrix.
8. **Arithmetic identity & struct padding:** Validate your speed/frame metric with an arithmetic identity (`residual ≈ 0`) before trusting it as a judge; always check real struct padding (`cacacaca` gaps) instead of assuming contiguous fields.
9. **CPU delta ≠ present-to-present & pause guard:** CPU frame-to-frame deltas can spike above refresh rate on catch-up; measure `N_frames / wall` and cross-check with GoldHEN's FPS overlay. Abort and report invalid if `N == 0` (paused/loading).
10. **Self-contained persistence & one-shot hardening:** When `eboot.bin` lacks a system import (`libSceVideoOut`), resolve the target `.prx` base dynamically via `eboot` GOT + PRX GOT (`plugins.ini` is only read at GoldHEN boot or loader toggle). Every one-shot code cave MUST:
    - Follow **SLEEP (`0x20`) → write → baseline → TRIGGER (`0x00`)** during live testing.
    - Use **distinct sentinels** (`0x00` unattempted, `0x01–0x0F` retries, `0x10` exhausted, `0x20` success, `0x40` unsupported build) so cold verification never lies.
    - Guard alignment + build signature before dereferencing, validate handles (`!= 0 && != -1`), preserve `xmm0` & 16-byte stack alignment, and pass **negative controls** + **forced latent branch** tests.
    - Gate the call site on the target state (e.g., active gameplay) to avoid firing during intro videos/menus.
    - Read timing accumulators (`Timeline[1]` `0x38` B) in a **single atomic `proc_read`** to eliminate cross-read snapshot skew, and report `±1/N` error bars.
11. **UTF-8 API publishing (never trust Windows console codepages):** Never pass non-ASCII release/PR text (`—`, `ñ`, emojis) through PowerShell arguments, here-strings, or `chcp 850` pipes (which mangle UTF-8 into `ÔÇö` or `?`). Build payloads in Python (`PYTHONUTF8=1`, `ensure_ascii=False`, `encode("utf-8")`), pipe via `gh api --input -`, run a preflight check (`assert` expected UTF-8 chars & no mojibake), and verify exact `==` equality via API readback. Keep upstream PR titles pure ASCII.
12. **Judge a lever by the metric its mechanism affects:** A streaming instantiation cap smooths hitches rather than raising average FPS: judging it by mean FPS was a category error (`dt_max`/p95 during heavy traversal was the right judge).
13. **5 replaceable bytes ≠ compatible hook site:** Always compare the stolen bytes against what the code cave re-executes. Absolute-address patches do not survive build/backport divergence; `mask` + signature guards do. When builds diverge, split the XML by region (precedent: `CrashTeamRacingEU/US`) rather than sharing `<TitleID>`.
14. **The start of the RW segment is NOT free `.bss`:** On Orbis it can hold `SceKernelProcessParam` (size `0x58`, magic `'ORBI'`, SDK version). In `CUSA11461 01.12`, RW starts at `0x02400000` (`PT_LOAD va=0x02000000` + base `0x400000`), so `0x02400004` / `0x02400014` land INSIDE the param: writing there corrupts a kernel structure. Correct contrast: our flag `0x0247ac00` sits at the END of RW (`filesz` ends at `0x0247abc4`, `.bss` aligned to `0x0247c000`), verified padding in the static ELF with zero `.text` xrefs. Rule: always place caves and flags in verified padding at the END of the segment, never at the start.
15. **`git commit != git push != remote content`:** A local SHA does not prove publication: verify with `git branch -r --contains <sha>` (or `git merge-base --is-ancestor <sha> FETCH_HEAD`) and re-read the file via the GitHub `contents` API with `?ref=main` (not CDN-cached `raw`). For releases, the response `updated_at` is the readback: if it does not change, the `PATCH` was not applied. Reporting "uploaded" without reading the remote is the same failure mode as "readback OK != effect", one level higher.
16. **GoldHEN `game_patch` internals (`main.cpp`):**
    - ON/OFF state is indexed by `hash(Title, Name, AppVer, path, AppElf)` (`patches/settings/0x%016lx.txt`): renaming a toggle **disables** it (`'0'`), while editing `Note` is free. Plan renames in one batch and warn users to reactivate.
    - `Type="mask"` runs a live `PatternScan` per `<Line>` in XML order, takes the **first match**, writes immediately (`sys_proc_rw`), and increments `patch_lines` only on successful scans. `N` identical lines whose `mask` **includes** the overwritten bytes patch the first `N` matches (each write destroys its own match — **measured** in *Miles Morales* `pid=152` before and `pid=173` cold-boot `v1.0.2` after: `0x0200ef42` & `0x0200f176` both `64.0`); if the `mask` excludes the written bytes or `Value` equals the original, the duplicate re-patches the **same** site. Convention: prefer `N` **distinct** 1-match masks for order independence. Wildcard gotcha: `'?'`/`'??'` compile to `0xff`, so a literal `0xff` byte cannot be expressed in a `mask`.
    - `game_patch` only reads `Title`/`Name`/`AppVer`/`AppElf`; `Author` and `Note` are for UI/repo only.
    - The `'N Patches / M Patch Lines Applied'` boot notification is a free verifier: count expected toggles and lines before cold-boot checks.
    - `AppElf` matters: e.g. BO2 PS4 (`CUSA57548`) uses `codzm.elf`, not `eboot.bin`.

---

## 🇪🇸 Español

1. **Buscar parches existentes antes de hacer RE:** Revisar `illusionyy/PS-Game-Patch` (incluidos issues/PRs) y foros antes de empezar desde cero.
2. **Identificar el motor ANTES de elegir el método:** UE4 (`t.MaxFPS`, `sg.*`) ≠ Insomniac (tablas `RenderPipeline`) ≠ Northlight (arquitectura propia en `.prx`/ELF).
3. **Heap vs. Estático:** Las direcciones heap **NUNCA** van al XML. Se prueban en vivo y luego se localiza el **inicializador estático o consumidor en código** con un patrón `mask` único (`1` coincidencia exacta).
4. **Readback OK ≠ Efecto:** Que el write se verifique en RAM no garantiza que el motor lo consuma cada frame (callbacks `sg.*`, copias cacheadas, resets en `BeginPlay`). Verificar xrefs y efecto funcional real.
5. **Respetar invariantes de init:** No igualar tablas estrictamente decrecientes (escaleras DRS) ni forzar valores bajo el mínimo del motor (riesgo de crash al arrancar o GPU hang).
6. **Medir, no suponer:** Usar muestreo real de `DeltaTime` (`FPS_medio = 1 / media(DeltaTime)`) para medir FPS y velocidad (`FPS/60`). Los cronómetros de UI pueden ocultarse o pausarse y no sirven como juez.
7. **Flujo disciplinado:** Una hipótesis a la vez → `write_journal.jsonl` + readback → validación en vivo → `mask` único → prueba **en frío** en solo lectura → publicar con limitaciones honestas y matriz de testers.
8. **Identidad aritmética y padding de structs:** Valida tu métrica con una identidad aritmética (`residuo ≈ 0`) antes de usarla de juez; comprueba el padding real (`cacacaca`) en lugar de asumir campos contiguos.
9. **Delta de CPU ≠ present-to-present y guard de pausa:** El delta de CPU puede superar la tasa de refresco al recuperarse; mide `N_frames / wall` y haz cross-check con el overlay de GoldHEN. Aborta si `N == 0` (pausa/carga).
10. **Persistencia autocontenida y one-shot endurecido:** Si `eboot.bin` no importa la API (`libSceVideoOut`), resuelve la base del `.prx` desde el GOT de `eboot` + GOT del `.prx` (`plugins.ini` solo se lee al iniciar GoldHEN o recargar el loader). Todo code cave one-shot DEBE:
    - Seguir el orden **DORMITAR → escribir → baseline → DISPARAR** en vivo.
    - Usar **centinelas distintos** (`0x00` sin intentar, `0x01–0x0F` reintentos, `0x10` agotado, `0x20` éxito, `0x40` build no soportado) para que la verificación en frío no mienta.
    - Incluir guard de alineación + firma antes de dereferenciar, validar handles (`!= 0 && != -1`), preservar `xmm0` y alineación de pila de 16 B, y superar **controles negativos** y **rama latente forzada**.
    - Colocar el call site gateado por estado (gameplay activo) para no disparar en vídeos de intro.
    - Leer los acumuladores de tiempo (`Timeline[1]` `0x38` B) en **una única lectura `proc_read` atómica** para eliminar sesgos entre lecturas y reportar barras de error `±1/N`.
11. **Publicación UTF-8 por API (no fiarse del codepage de consola Windows):** Nunca pases texto no-ASCII (`—`, `ñ`, emojis) por argumentos de PowerShell, here-strings o pipes `chcp 850` (corrompen UTF-8 en `ÔÇö` o `?`). Construye el payload en Python (`PYTHONUTF8=1`, `ensure_ascii=False`, `encode("utf-8")`), envíalo por `gh api --input -`, pasa un preflight (`assert` de caracteres esperados y sin mojibake) y verifica igualdad exacta `==` por readback de API. Mantén los títulos de PR upstream en ASCII puro.
12. **Juzga una palanca por la métrica que su mecanismo afecta:** El cap de streaming suaviza tirones, no sube la media: juzgarlo por FPS medios fue un error de categoría (`dt_max`/p95 en travesía era el juez correcto).
13. **Un sitio de 5 bytes sustituibles NO es un sitio compatible:** Compara siempre los bytes robados con los que el code cave re-ejecuta. Los parches de direcciones absolutas no sobreviven a divergencia de build/backport; `mask` + guard de firma sí. Cuando los builds divergen, se separa el XML por región (precedente `CrashTeamRacingEU/US`), no se comparte `<TitleID>`.
14. **El inicio del segmento RW NO es `.bss` libre:** En Orbis puede contener `SceKernelProcessParam` (size `0x58`, magic `'ORBI'`, SDK version). En `CUSA11461 01.12` el RW arranca en `0x02400000` (`PT_LOAD va=0x02000000` + base `0x400000`), y `0x02400004` / `0x02400014` caen DENTRO del param: escribir ahí corrompe una estructura del kernel. Contraste correcto: nuestro flag `0x0247ac00` va al FINAL del RW (`filesz` termina en `0x0247abc4`, `.bss` alineado a `0x0247c000`), padding verificado en el fichero estático y sin xrefs de `.text`. Regla: cave y flag siempre en padding verificado del FINAL del segmento, nunca al inicio.
15. **`git commit != git push != contenido remoto`:** Un SHA local no prueba publicación: verifica con `git branch -r --contains <sha>` (o `git merge-base --is-ancestor <sha> FETCH_HEAD`) y re-lee el archivo por la API de `contents` con `?ref=main` (no por `raw` cacheado). En releases, el `updated_at` de la respuesta es el readback: si no cambia, el `PATCH` no se aplicó. Reportar "subido" sin leer el remoto es la misma falta que "readback OK != efecto", un nivel más arriba.
16. **Internos de `game_patch` en GoldHEN (`main.cpp`):**
    - El estado ON/OFF se indexa por `hash(Title, Name, AppVer, ruta, AppElf)` (`patches/settings/0x%016lx.txt`): renombrar un toggle lo **desactiva** (`'0'`), mientras editar `Note` es gratis. Planifica los renombres en una sola tanda y avisa al usuario de que debe reactivar.
    - `Type="mask"` ejecuta un `PatternScan` en vivo por `<Line>` en orden del XML, toma la **primera coincidencia**, escribe de inmediato (`sys_proc_rw`) e incrementa `patch_lines` solo en scans exitosos. `N` líneas idénticas cuyo `mask` **incluye** los bytes sobrescritos parchean las primeras `N` coincidencias (cada escritura destruye su match — **medido** en *Miles Morales* `pid=152` antes y `pid=173` en frío `v1.0.2` después: `0x0200ef42` y `0x0200f176` ambos `64.0`); si el `mask` no incluye los bytes escritos o `Value` coincide con el original, la duplicada re-parchea el **mismo** sitio. Convención: preferir `N` `mask` **distintos** de `1` coincidencia para independencia del orden. Gotcha de wildcards: `'?'`/`'??'` compilan a `0xff`, así que un byte `0xff` literal no puede expresarse en un `mask`.
    - `game_patch` solo lee `Title`/`Name`/`AppVer`/`AppElf`; `Author` y `Note` son para la UI y el repo.
    - La notificación `'N Patches / M Patch Lines Applied'` es un verificador gratuito: cuenta toggles y líneas esperados antes de la prueba en frío.
    - `AppElf` importa: ej. BO2 PS4 (`CUSA57548`) usa `codzm.elf`, no `eboot.bin`.
