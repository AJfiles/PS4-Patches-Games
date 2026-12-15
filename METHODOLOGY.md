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

---

## 🇪🇸 Español

1. **Buscar parches existentes antes de hacer RE:** Revisar `illusionyy/PS-Game-Patch` (incluidos issues/PRs) y foros antes de empezar desde cero.
2. **Identificar el motor ANTES de elegir el método:** UE4 (`t.MaxFPS`, `sg.*`) ≠ Insomniac (tablas `RenderPipeline`) ≠ Northlight (arquitectura propia en `.prx`/ELF).
3. **Heap vs. Estático:** Las direcciones heap **NUNCA** van al XML. Se prueban en vivo y luego se localiza el **inicializador estático o consumidor en código** con un patrón `mask` único (`1` coincidencia exacta).
4. **Readback OK ≠ Efecto:** Que el write se verifique en RAM no garantiza que el motor lo consuma cada frame (callbacks `sg.*`, copias cacheadas, resets en `BeginPlay`). Verificar xrefs y efecto funcional real.
5. **Respetar invariantes de init:** No igualar tablas estrictamente decrecientes (escaleras DRS) ni forzar valores bajo el mínimo del motor (riesgo de crash al arrancar o GPU hang).
6. **Medir, no suponer:** Usar muestreo real de `DeltaTime` (`FPS_medio = 1 / media(DeltaTime)`) para medir FPS y velocidad (`FPS/60`). Los cronómetros de UI pueden ocultarse o pausarse y no sirven como juez.
7. **Flujo disciplinado:** Una hipótesis a la vez → `write_journal.jsonl` + readback → validación en vivo → `mask` único → prueba **en frío** en solo lectura → publicar con limitaciones honestas y matriz de testers.
