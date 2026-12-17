# Control (`CUSA11461` `01.12`) — Final Technical Report / Informe Técnico Final

🌐 [🇬🇧 English](#-english) | [🇪🇸 Español](#-español)

---

## 🇬🇧 English

- **TitleID / Version:** `CUSA11461` (`01.12`, US `UP4040-CUSA11461_00-CONTROL000000000`, fpkg backport; `CUSA11454` EU untested)
- **Hardware / Firmware:** PS4 Pro, FW 9.00, GoldHEN, 1080p output
- **Engine:** Remedy Northlight (`eboot.bin` + `rl_ps4_f.prx`, `d3d_ps4_f.prx`, `coregame_ps4_f.prx`, `bonsai_ps4_f.prx`)
- **XML (`v1.0.2`):** `CUSA11461.xml` (`1502 B`, SHA-256 `3871c6a8bc970464f631f74f3f469966bee7cf3c794a7cd19601ab9b1686a414`)
- **Release:** `control-01.12-v1.0.1` (`patch1.zip` `1224 B`, SHA-256 `382e08d1eb59419fe9007cd6fc2da9fa502ffc69e2723fbe704464b1a23b1831`)

### 1. Root Cause & Clock Architecture
1. **30 Hz FlipRate (`d3d_ps4_f.prx`):** `d3d_base + 0x2c01b` unconditionally executes `mov esi, 1` before `call 0x2c026` (`sceVideoOutSetFlipRate(handle, 1)`). `eboot.bin` has no `libSceVideoOut` import, and GoldHEN `game_patch` (`g_PRX = false`) only patches `eboot.bin`.
2. **2x Speed on Unlock (`eboot.bin`):** Gameplay/physics/animations read `Timeline[1]+0x18` (`fdt`) and `Timeline[2]+0x18` (`fdt`) via `GetTimeline(1|2)` (`0x1a51130`), overwritten every frame with fixed `1/30f` (`0x3d088889`) from heap sources (`0x20c7fe248` at `0x00df8903` and `0x20b5d7550` at `0x00df8d81`).
3. **Instrumentation Bugs Resolved:**
   - **Struct padding (`cacacaca`):** `Timeline+0x18` (float 4 B) is followed by 4 B padding (`+0x1c..+0x1f`) before `Timeline+0x20` (`tot_f`, double 8 B). Initial `<fd f d` unpack read `tot_f` misaligned as `-0.00`. Fixed by reading `+0x20` directly as `<d`.
   - **CPU delta vs present-to-present:** `GameTime::Update` (`0x00ac6ef0`) has only an upper clamp at `0x00ac70d5` (`vminss`), no lower clamp, causing `~10 ms` (`~100 FPS`) CPU catch-up spikes on `GameTime+4` despite 60 Hz output. Canonical FPS metric is `N_frames / wall` (`Timeline[1]+0x28`), cross-checked against GoldHEN's FPS overlay.
   - **Sampling & `fdt` clarification:** Sample counts (`>50 ms`, `>100 ms`) are taken at `30 Hz` (`900` samples over `30 s`, ~65.5% frame coverage, duration-biased toward longer frames). Single-read `fdt` at window end (e.g. `0.026144 s`) is a point sample, NOT the frame mean (`mean_fdt = speed_fixed * wall / N = 21.79 ms` in the 30 s `pid=76` window).

### 2. Implemented Patches (3-Line Atomic `mask` Entry, `v1.0.1`)
- **Line 1 — Sitio 1 (`0x00df88dd..0x00df88fc`, 31 B, 1 match):**
  - Pattern: `c5 fa 10 43 28 c5 fa 11 85 a0 fd ff ff e8 41 88 c5 00 c5 fa 10 85 a0 fd ff ff c5 fa 59 40 34`
  - Before: `vmovss xmm0, [rbx+0x28]; vmovss [rbp-0x260], xmm0; call 0x1a51130; vmovss xmm0, [rbp-0x260]; vmulss xmm0, xmm0, [rax+0x34]`
  - After (`e84e88c500c5fa10400cc5fa5d05d15ac600c5fa594034e807532801909090`): `call 0x1a51130; vmovss xmm0, [rax+0x0c]; vminss xmm0, xmm0, [0x01a5e3c0]; vmulss xmm0, xmm0, [rax+0x34]; call 0x0207dc00; nop*3`
  - Gated by `0x00df8861`/`0x00df887d` (`je 0xdf8993`), so the one-shot only fires in active gameplay (intros/main menu/pause stay 30 Hz by design).
- **Line 2 — Sitio 2 (`0x00df8d54..0x00df8d81`, 45 B, 1 match):**
  - Pattern: `c4 c1 7a 10 4e 30 bf 02 00 00 00 c4 e1 e3 2a 00 c5 fa 11 4d c0 c5 fb 11 45 b8 e8 bd 83 c5 00 c5 fa 10 45 c0 4c 89 7d a8 c5 fa 59 40 34`
  - After (`bf02000000c4e1e32a00c5fb1145b84c897da8e8c483c500c5fa10400cc5fa5d054756c600c5fa594034909090`): `mov edi, 2; vcvtsi2sd xmm0, xmm3, [rax]; vmovsd [rbp-0x48], xmm0; mov [rbp-0x58], r15; call 0x1a51130; vmovss xmm0, [rax+0x0c]; vminss xmm0, xmm0, [0x01a5e3c0]; vmulss xmm0, xmm0, [rax+0x34]; nop*3`
- **Line 3 — Hardened One-Shot Cave (`0x0207db10`, `Offset="+240"` → `0x0207dc00`, 136 B, 1 match):**
  - Pattern (last 44 B of RX `filesz`): `4c ff ff ff b8 b9 ac ff 60 ff ff ff 08 ba ac ff 84 ff ff ff 18 ba ac ff 98 ff ff ff 28 ba ac ff ac ff ff ff d8 bb ac ff dc ff ff ff`
  - Value (`v1.0.1` published variant): `803df9cf3f0010737e488b0540ea29004885c07472482d50870200a9ff0f0000755d81b81bc00200be010000755181b81ec00200000089c77545488b8828b049004885c974388b790485ff743183ffff742c4883ec08c5fa11042431f6ff90a0192000c5fa1004244883c40885c07407fe058acf3f00c3c60582cf3f0020c3c6057acf3f0040c3c3`
  - Sentinels (`[0x0247ac00]`): `0x00` unattempted/gated | `0x01–0x0F` API retries | `0x10` exhausted (16 fails) | `0x20` success (`rax==0`) | `0x40` unsupported build.
  - Fail-safe: missing anchor in another build → `game_patch` skips Line 3 only → Lines 1+2 stay → 30 FPS at `~0.98x`.

### 3. Measurements & Validation (`PS4 Pro`, `FW 9.00`, `1080p`, `N/wall`)
- **30 Hz consistency check (3.0 s):** `N=91`, `FPS_avg=30.33`, `speed_fixed=1.0111`, `(N/wall)/30=1.0111`, `residual=0.000000` (tautological internal consistency check since `speed_fixed = Σfed/wall`; independent validation is **I1** above: `3.346 ms` loss vs `3.342 ms` clamp excess).
- **Cold-Boot Interior (`v1.0.1`, `pid=1478`, 15 s):** `N=735`, **`49.00 FPS`**, `speed_real=0.9990`, `speed_fixed=1.0004`, `dt_max=21.76 ms`, `0/450` samples `>50 ms`.
- **Post-Guards (`v1.0.1`, `pid=1478`, 10 s):** `N=437`, **`43.63 FPS`**, `speed_real=0.9975`, `speed_fixed=0.9996`, `dt_max=30.57 ms`.
- **Cold Boot After Console Reboot (`v1.0.1`, `pid=76`, 30 s):** `N=1373`, **`45.77 FPS`**, `speed_real=0.9995`, `speed_fixed=0.9971`, `dt_max=79.50 ms`, `1/900` samples `>50 ms`, `0/900` `>100 ms` (`flag=0x20`, `fliprate_remover.prx=False`). **Rest Mode:** unverified/untested (test PS4 reboots on Rest Mode).
- **~1x Speed at 3 Framerates:** `30.07 FPS` (`0.9785x`), `38.40 FPS` (`0.9956x`), `51.27 FPS` (`1.0004x`).
- **Safe 30 Hz Degradation & Framerate-Dependent Clamp Cost (`I1`):** `30.00–30.15 FPS`, `speed_fixed=0.9837–0.9938` (`~1–3%` clamp cost at `30 Hz` where `dt ≈ 33.3 ms` hits the `1/30f` threshold on nearly half of frames; `~2–3%` measured in `30 Hz` negative controls `3.1 / 3.2` under load with `dt_max=92.35–102.36 ms`). At `~40 FPS` (atomic `1201/1201` `100.00%` coverage check), clamp cost is only `0.011%` (`3.346 ms` total loss vs `3.342 ms` clamp excess, `gate_skip=0`, `[rax+0x34]=1.0`).
- **Calibrated Present Counter (`L1`, `d3d_base+0x49aee0`, *Zona Beta de la Cantera*, `pid=76`):** Gameplay 30s (`46.43 FPS` `N/wall` vs `46.43 FPS` `Present/wall`, `diff=+0.00`) vs Pause 30s (`0.00 FPS` `N/wall` vs `59.94 FPS` `Present/wall`), confirming CPU/simulation-bound limits.
- **Forced Branch (`0x0207dc4b: 74→eb`, 15 s):** `t0=0x00 → t1s=0x00 → end=0x00`, `30.00 FPS`, `0.9855x`, no crash.
- **Negative Control A (sig `0x0207dc28: be→bf`, 10 s):** `t0=0x00 → t1s=0x40 → end=0x40`, `30.00 FPS`, `0.9837x`, no crash.
- **Negative Control B (align `0x0207dc17: 50→51`, 10 s):** `t0=0x00 → t1s=0x40 → end=0x40`, `29.95 FPS`, `0.9836x`, no crash.

### 4. Investigated & Discarded
- **Option 1 (`1/60f` fixed step):** Causes slow-motion whenever FPS < 60 (**DERIVED** `~0.68x` at ~41 FPS; earlier `0.9549/0.9288` logs came from misaligned struct parser). Also showed streaming hitch (`88/900` samples `>50 ms` at 60 Hz vs `0/900` at 30 Hz, same route; not reproduced in `v1.0.1` normal movement `1/900` samples `>50 ms`).
- **`fliprate_remover.prx` in `plugins.ini`:** Avoided via self-contained `eboot`→`d3d` GOT hook.
- **Patching `d3d_ps4_f.prx` in FPKG / Live RPC:** FPKG rebuild unnecessary; live RPC is non-persistent.
- **`Streaming:Max StaticObject instantiations/frame` (`0x0244ae08`: `50 → 25`, `eboot.bin`):** **Discarded.** Pre-registered 30 s A/B (`pid=76`, same scene): A (`50`) = `45.37 FPS` (`dt_max=32.20 ms`, `0 >33.33 ms`) vs B (`25`) = `45.60 FPS` (`dt_max=28.87 ms`, `0 >33.33 ms`), delta **`+0.23 FPS`** (failed `>= +3.0 FPS` criterion; auto-reverted to `50`).
- **Coregame `.prx` streaming limits (`Max GameObject instantiations/frame`, `Max BroadPhase Objects/frame`):** Not XML-togglable (`game_patch` `g_PRX=false`).
- **`Animation Max Distance` / `Fade Distance`:** **No global togglable equivalent in Control.** `r::Reflect` metadata registration (`0x00fdd310` / `0x0120ca23`) on per-instance heap offsets (`[rbx+0x28]` / `[rbx+0xc8]`), not per-frame global scalars.
- **`Hierarchy LOD:Distance scale` (`0x0243f358`):** **Discarded & reverted to `1.0` (no measurable FPS effect within drift; live read-watchpoint liveness unconfirmed).** Live 30s A/B/C/A' ladder in *Zona Beta de la Cantera* (`pid=76`): `A (1.0) = 38.17`, `B (0.75) = 37.63`, `C (0.50) = 37.53`, `A' (1.0) = 37.07 FPS` (monotonic drift `-0.367 FPS/window`, `A'` stutter burst `dt_max=69.91 ms`, `9/1108 >33.33 ms`; detrended `B = -0.17 FPS`, `C = +0.10 FPS`; `0.05` visual check skipped by user; `0x00b910d5` statically verified reading `[0x0243f358]`).
- **`Dev Menu Restore` (`CUSA11461 01.12`, fpkg backport):** **NO-GO (zero writes performed; retail untested).** Root cause: **layout divergence** from the `CUSA11454` absolute-address patch:
  - `(a)` `0x00a04c30` = `55 48 89 e5 41 56` (incompatible with cave expecting `41 56 53 50 48...`) → **FAIL**; `0x00a04823` (`call 0x1a55ef0`) & `0x009e3357` (`call 0x1a54800`) have 5 B present, semantics unverified.
  - `(b)` `0x00b9c97b` (`cmp byte [rax+0x130], 0`, 7 B) → **PASS**.
  - `(c)` `0x01bc685c..0x01bc6a65` occupied (56 non-zero byte values + xref `0x01bc6858`) → **FAIL**.
  - `(d)` `0x02400004` overlaps `SceKernelProcessParam` (`"ORBI"`, `0x06508001`) at `.data` start → **FAIL**.
  - **EU/Retail asymmetry & user instruction:** `illusion`'s `CUSA11454` patches use unguarded absolute addresses (wrong build = crash), so PR `#419` (superseding `#415`) separates `ControlUS-Orbis.xml`; our entry uses `mask` + signature/alignment guard (`flag=0x40` → safe `30 FPS ~0.98x` fallback; measured `37.07–51.27 FPS`, expected `~35–55 FPS`), so EU can remain listed as untested. If you are still locked at 30 FPS after enabling the toggle, **DISABLE** it to return to exact `1.00x` speed and report it.
- **Conclusion (`L3`):** **Closed with 1 toggle (`60 FPS`).** No togglable performance levers exist in `eboot.bin`; Northlight simulation/rendering CVars reside in `.prx` modules (`coregame`/`bonsai`/`renderer`) not patchable by GoldHEN (`g_PRX=false`).

---

## 🇪🇸 Español

- **TitleID / Versión:** `CUSA11461` (`01.12`, US `UP4040-CUSA11461_00-CONTROL000000000`, fpkg backport; `CUSA11454` EU sin probar)
- **Hardware / Firmware:** PS4 Pro, FW 9.00, GoldHEN, salida 1080p
- **Motor:** Remedy Northlight (`eboot.bin` + `rl_ps4_f.prx`, `d3d_ps4_f.prx`, `coregame_ps4_f.prx`, `bonsai_ps4_f.prx`)
- **XML (`v1.0.2`):** `CUSA11461.xml` (`1502 B`, SHA-256 `3871c6a8bc970464f631f74f3f469966bee7cf3c794a7cd19601ab9b1686a414`)
- **Release:** `control-01.12-v1.0.1` (`patch1.zip` `1224 B`, SHA-256 `382e08d1eb59419fe9007cd6fc2da9fa502ffc69e2723fbe704464b1a23b1831`)

### 1. Causa Raíz y Arquitectura del Reloj
1. **FlipRate a 30 Hz (`d3d_ps4_f.prx`):** `d3d_base + 0x2c01b` ejecuta incondicionalmente `mov esi, 1` antes de `call 0x2c026` (`sceVideoOutSetFlipRate(handle, 1)`). `eboot.bin` no importa `libSceVideoOut` y `game_patch` de GoldHEN (`g_PRX = false`) solo parchea `eboot.bin`.
2. **Velocidad 2x al desbloquear (`eboot.bin`):** Lógica/física/animaciones leen `Timeline[1]+0x18` y `Timeline[2]+0x18` (`fdt`) vía `GetTimeline(1|2)` (`0x1a51130`), sobreescritos cada frame con `1/30f` fijo (`0x3d088889`) desde heap (`0x20c7fe248` en `0x00df8903` y `0x20b5d7550` en `0x00df8d81`).
3. **Bugs de instrumentación resueltos:**
   - **Padding del struct (`cacacaca`):** entre `+0x18` (float 4 B) y `+0x20` (`tot_f`, double 8 B) hay 4 B de padding (`+0x1c..+0x1f`). Leer `+0x20` directo como `<d`.
   - **Delta de CPU ≠ present-to-present:** `GameTime::Update` (`0x00ac6ef0`) solo tiene clamp superior en `0x00ac70d5` (`vminss`), sin clamp inferior. Métrica canónica: `N_frames / wall` (`Timeline[1]+0x28`), contrastada con el overlay de GoldHEN.
   - **Muestreo y `fdt`:** los conteos (`>50 ms`, `>100 ms`) son sobre `900` muestras a `30 Hz` (cobertura ~65.5%, sesgada por duración). El `fdt` impreso al final (ej. `0.026144 s`) es una lectura puntual, NO la media por frame (`mean_fdt = speed_fixed * wall / N = 21.79 ms` en la ventana de 30 s `pid=76`).

### 2. Parches Implementados (Entrada Atómica de 3 Líneas `mask`, `v1.0.1`)
- **Línea 1 — Sitio 1 (`0x00df88dd..0x00df88fc`, 31 B, 1 coincidencia):** sustituye el paso fijo `1/30f` en `Timeline[1]` por `min(Timeline[1]+0x0c, 1/30f) * [rax+0x34]` + `call 0x0207dc00` en los `nop` libres (`0x00df88f4`), gateado a gameplay activo por `0x00df8861`/`0x00df887d`.
- **Línea 2 — Sitio 2 (`0x00df8d54..0x00df8d81`, 45 B, 1 coincidencia):** sustituye el paso fijo `1/30f` en `Timeline[2]` por `min(Timeline[2]+0x0c, 1/30f) * [rax+0x34]`.
- **Línea 3 — Cave One-Shot Endurecido (`0x0207db10`, `Offset="+240"` → `0x0207dc00`, 136 B, 1 coincidencia):** resuelve `d3d_base` vía GOT de `eboot.bin` (`[0x0231c650] - 0x28750`), valida alineación (`low12 == 0`), firma (`base+0x2c01b == be 01 00 00 00 89 c7`), `handle != 0 && != -1`, preserva `xmm0` y pila a 16 B, y llama `sceVideoOutSetFlipRate(handle, 0)`. Centinelas `[0x0247ac00]`: `0x00` sin intentar | `0x01–0x0F` reintentos | `0x10` agotado | `0x20` éxito | `0x40` build no soportado. Fail-safe: sin ancla Línea 3 → 30 FPS a `~0.98x`.

### 3. Mediciones y Validación (`PS4 Pro`, `FW 9.00`, `1080p`, `N/wall`)
- **Comprobación de consistencia a 30 Hz (3.0 s):** `N=91`, `FPS_avg=30.33`, `speed_fixed=1.0111`, `(N/wall)/30=1.0111`, `residuo=0.000000` (verificación tautológica de consistencia interna ya que `speed_fixed = Σfed/wall`; la validación independiente real es **I1**: `3.346 ms` de pérdida vs `3.342 ms` de exceso del clamp).
- **Interior en frío (`v1.0.1`, `pid=1478`, 15 s):** `N=735`, **`49.00 FPS`**, `speed_real=0.9990`, `speed_fixed=1.0004`, `dt_max=21.76 ms`, `0/450` muestras `>50 ms`.
- **Post-guards (`v1.0.1`, `pid=1478`, 10 s):** `N=437`, **`43.63 FPS`**, `speed_real=0.9975`, `speed_fixed=0.9996`, `dt_max=30.57 ms`.
- **Arranque en frío tras reinicio de consola (`v1.0.1`, `pid=76`, 30 s):** `N=1373`, **`45.77 FPS`**, `speed_real=0.9995`, `speed_fixed=0.9971`, `dt_max=79.50 ms`, `1/900` muestras `>50 ms`, `0/900` `>100 ms` (`flag=0x20`, `fliprate_remover.prx=False`). **Rest Mode:** sin verificar/por probar (la PS4 de pruebas se reinicia al pedir Modo Reposo).
- **Velocidad ≈1x a 3 framerates:** `30.07 FPS` (`0.9785x`), `38.40 FPS` (`0.9956x`), `51.27 FPS` (`1.0004x`).
- **Degradación segura a 30 Hz y coste del clamp dependiente del framerate (`I1`):** `30.00–30.15 FPS`, `speed_fixed=0.9837–0.9938` (`~1–3%` de coste a `30 Hz` donde `dt ≈ 33.3 ms` roza el umbral `1/30f` en casi la mitad de frames; `~2–3%` medido en controles negativos a `30 Hz` `3.1 / 3.2` bajo carga con `dt_max=92.35–102.36 ms`). A `~40 FPS` (lectura atómica `1201/1201` `100.00%` cobertura), el clamp solo muerde `0.011%` (`3.346 ms` pérdida vs `3.342 ms` exceso del clamp, `gate_skip=0`, `[rax+0x34]=1.0`).
- **Contador de presentes calibrado (`L1`, `d3d_base+0x49aee0`, *Zona Beta de la Cantera*, `pid=76`):** Gameplay 30 s (`46.43 FPS` `N/wall` vs `46.43 FPS` `Present/wall`, `diff=+0.00`) vs Pausa 30 s (`0.00 FPS` `N/wall` vs `59.94 FPS` `Present/wall`), confirmando límite CPU/simulación-bound.
- **Rama forzada (`0x0207dc4b: 74→eb`, 15 s):** `t0=0x00 → t1s=0x00 → fin=0x00`, `30.00 FPS`, `0.9855x`, sin crash.
- **Control Negativo A (firma `0x0207dc28: be→bf`, 10 s):** `t0=0x00 → t1s=0x40 → fin=0x40`, `30.00 FPS`, `0.9837x`, sin crash.
- **Control Negativo B (alineación `0x0207dc17: 50→51`, 10 s):** `t0=0x00 → t1s=0x40 → fin=0x40`, `29.95 FPS`, `0.9836x`, sin crash.

### 4. Investigado y Descartado
- **Opción 1 (`1/60f` fijo):** provoca cámara lenta `FPS/60` bajo 60 FPS (cifras **DERIVADAS** `~0.68x` a ~41 FPS; las lecturas previas `0.9549/0.9288` usaban parser desalineado). Tirón de streaming en variante descartada: `88/900` muestras `>50 ms` a 60 Hz vs `0/900` a 30 Hz, misma ruta; no reproducido en `v1.0.1` movimiento normal (`1/900` muestras `>50 ms`).
- **`fliprate_remover.prx` en `plugins.ini`:** evitado con hook autocontenido `eboot`→`d3d` GOT.
- **Parchear `d3d_ps4_f.prx` en FPKG / RPC en vivo:** reconstrucción de FPKG innecesaria; RPC no persiste.
- **`Streaming:Max StaticObject instantiations/frame` (`0x0244ae08`: `50 → 25`, `eboot.bin`):** **Descartado.** A/B pre-registrado de 30 s (`pid=76`, misma escena): A (`50`) = `45.37 FPS` (`dt_max=32.20 ms`, `0 >33.33 ms`) vs B (`25`) = `45.60 FPS` (`dt_max=28.87 ms`, `0 >33.33 ms`), delta **`+0.23 FPS`** (no alcanzó el criterio `>= +3.0 FPS`; revertido automáticamente a `50`).
- **Límites de streaming en `coregame_ps4_f.prx` (`Max GameObject instantiations/frame`, `Max BroadPhase Objects/frame`):** No togglables por XML (`game_patch` `g_PRX=false`).
- **`Animation Max Distance` / `Fade Distance`:** **Sin equivalente global togglable en Control.** Son registros de reflexión `r::Reflect` (`0x00fdd310` / `0x0120ca23`) sobre offsets por instancia en heap (`[rbx+0x28]` / `[rbx+0xc8]`), no escalares globales por frame.
- **`Hierarchy LOD:Distance scale` (`0x0243f358`):** **Descartado y revertido a `1.0` (sin efecto medible dentro de la deriva; liveness por watchpoint de lectura no confirmada).** Escalera A/B/C/A' de 30 s en vivo en *Zona Beta de la Cantera* (`pid=76`): `A (1.0) = 38.17`, `B (0.75) = 37.63`, `C (0.50) = 37.53`, `A' (1.0) = 37.07 FPS` (deriva monótona `-0.367 FPS/ventana`, brote de tirones en `A'` `dt_max=69.91 ms`, `9/1108 >33.33 ms`; descontando pendiente: `B = -0.17 FPS`, `C = +0.10 FPS`; comprobación visual `0.05` omitida por el usuario; consumidor `0x00b910d5` verificado estáticamente leyendo `[0x0243f358]`).
- **`Dev Menu Restore` (`CUSA11461 01.12`, fpkg backport):** **NO-GO (cero escrituras en consola; retail sin probar).** Causa raíz: **divergencia de layout** respecto al parche absoluto de `CUSA11454`:
  - `(a)` `0x00a04c30` = `55 48 89 e5 41 56` (incompatible con el cave que espera `41 56 53 50 48...`) → **FAIL**; `0x00a04823` (`call 0x1a55ef0`) y `0x009e3357` (`call 0x1a54800`) tienen 5 B presentes con semántica no verificada.
  - `(b)` `0x00b9c97b` (`cmp byte [rax+0x130], 0`, 7 B) → **PASS**.
  - `(c)` `0x01bc685c..0x01bc6a65` ocupado (56 bytes distintos no-cero + xref `0x01bc6858`) → **FAIL**.
  - `(d)` `0x02400004` pisa `SceKernelProcessParam` (`"ORBI"`, `0x06508001`) al inicio de `.data` → **FAIL**.
  - **Asimetría EU/Retail e instrucción al usuario:** los parches de `illusion` (`CUSA11454`) usan direcciones absolutas sin guard (build distinto = crash), por eso el PR `#419` (que sustituye a `#415`) separa `ControlUS-Orbis.xml`; nuestra entrada usa `mask` + guard de firma/alineación (`flag=0x40` → fallback seguro a `30 FPS ~0.98x`; medido `37.07–51.27 FPS`, esperado `~35–55 FPS`), por lo que EU puede listarse como sin probar. Si tras activar el toggle sigues a 30 FPS, **DESACTIVA** el toggle para volver a `1.00x` exacto y repórtalo.
- **Conclusión (`L3`):** **Cerrado con 1 toggle (`60 FPS`).** No hay palancas de rendimiento togglables en `eboot.bin`; la simulación y render de Northlight viven en módulos `.prx` (`coregame`/`bonsai`/`renderer`) no parcheables por GoldHEN (`g_PRX=false`).
