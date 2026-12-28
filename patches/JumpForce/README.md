# Jump Force (`03.03`) — Technical Notes

- **TitleIDs:** `CUSA11638` (EU, tested), `CUSA11625` (US, needs tester)
- **XML:** [`CUSA11638.xml`](CUSA11638.xml) (`919 B`, SHA-256 `f2c10ba4ca61240db9da19611e937e2339fd17d32391ed2520a9946251efd7af`)
- **Release:** [`jf-03.03-v1.0`](https://github.com/AJfiles/PS4-Patches-Games/releases/tag/jf-03.03-v1.0)

## Technical Details (EN)
Jump Force v1.0 provides **1 atomic 2-line `60 FPS` toggle** (`Author="AJ"`). Both lines must stay together:
1. **`UEngine::GetMaxFPS` (`0x021d0a27`, `Offset="+11"`)**: Replaces the `t.MaxFPS <= 0` check/read with `mov dword ptr [rax], 0x42700000; vmovss xmm3, dword ptr [rax]; nop*4`, setting `*t.MaxFPS = 60.0f` and returning `60.0f` across menus, lobby, and battle.
2. **`AJ5BattleGameSystem::BeginPlay` (`0x02d9c5ca`, `Offset="+17"`)**: Replaces `mov al, byte ptr [r14 + 0xe9]` with `mov al, 1; nop*5`, forcing `FPSMode = 1` (`EJ5FPSMode::FPS60`) instead of `0` (`Default` → `FPS30`).
   - Why: With `FPSMode = FPS30`, the battle loop executes 2 sub-steps of `1/60s` per rendered frame (which at 60 FPS produces 120 ticks/s = 2x speed). With `FPSMode = FPS60`, it executes 1 step of `1/60s` per frame (60 ticks/s = **1x speed**).

### Measured Results & Limitations (PS4 Pro, FW 9.00, fpkg backport)
- Menus, lobby, and battles run at ~60 FPS with normal 1x speed, normal hit-stop, normal KO pauses, and synced audio.
- Canonical `FApp::DeltaTime` 30s measurements (`FPS_mean / 60`): **`0.92x–1.00x`** average depending on scene (`55.48 FPS` in heavy 3v3/effects, `59.83 FPS` in calmer battle), with brief dips during heavy effects (min `~33 FPS` = `~0.55x`).
- **Frame-tied limitation:** Battle logic is frame-tied (`speed = FPS / 60`). Drops below 60 FPS slow down the battle proportionally.

### Investigated & Discarded
- **Variable-framerate battle flag (`0x05a33f62` / `0x02d9d217`):** **Not viable.** UE4's `UWorld::Tick` multiplies `DeltaSeconds * CustomTimeDilation` before calling `AJ5BattleGameSystem::Tick`. Enabling real `DeltaTime` causes **double-dilation** during hit-stop and KO freeze-frames (multi-second freezes while audio continues normally).
- **`r.ScreenPercentage` (`100` → `50`):** **Discarded.** Image becomes noticeably blurry and average gain was only `+3.65 FPS` (`55.40` → `59.05` FPS, min `21.93`), confirming the game is mostly **CPU-bound** (shadow resolution CVars not pursued due to expected marginal gain).
- **Motion Blur (`r.MotionBlurQuality` / `r.DefaultFeature.MotionBlur`):** **No toggle needed** — `r.DefaultFeature.MotionBlur = 0` by default (blur already off; `r.MotionBlur.Amount = -1` = no override; local post-process volumes in cutscenes out of scope). `r.MotionBlurQuality` is set by `sg.*` scalability from the `.pak` ini at boot, so patching its constructor default is inert (verified cold: code byte patched to `00`, live value still `4`).

---

## Detalles Técnicos (ES)
Jump Force v1.0 incluye **1 toggle atómico de 2 líneas `"60 FPS"`** (`Author="AJ"`):
1. **`UEngine::GetMaxFPS` (`0x021d0a27`, `Offset="+11"`)**: fija `*t.MaxFPS = 60.0f` en menús, lobby y batalla.
2. **`AJ5BattleGameSystem::BeginPlay` (`0x02d9c5ca`, `Offset="+17"`)**: fuerza `FPSMode = 1` (`EJ5FPSMode::FPS60`) para que el bucle de batalla ejecute 1 paso de `1/60s` por frame (velocidad 1x) en lugar de 2 sub-pasos (velocidad 2x).
- **Probado en:** `CUSA11638` (EU) `03.03` (fpkg backport) en PS4 Pro FW 9.00. **Sin probar:** `CUSA11625` (US), PS4 base y retail.

---

<!-- FULL_RELEASE_NOTES_F5 -->
## Full Release Notes / Notas Completas (`jf-03.03-v1.0`)

## 🇬🇧 English

**Jump Force (`03.03`) — 60 FPS (`v1.0`)**

- **TitleIDs:** `CUSA11638` (EU, tested), `CUSA11625` (US, needs tester)
- **Tested Version:** `03.03` (`mask`-based)
- **Toggles (1 atomic 2-line toggle):**

| Toggle | What it does | What to expect | Cost / trade-off |
| :--- | :--- | :--- | :--- |
| **60 FPS** *(atomic 2-line)* | Forces `t.MaxFPS = 60.0` + `AJ5BattleGameSystem` `FPSMode = FPS60` | Menus, lobby, and battles at ~60 FPS with normal 1x speed, normal hit-stop/KO, and synced audio | Battle logic is frame-tied (`game speed = FPS / 60`): drops below 60 FPS slow down proportionally |

- **Measured Results (PS4 Pro, FW 9.00):** Canonical `FApp::DeltaTime` 30s measurements: **`0.92x–1.00x`** average depending on scene (`55.48 FPS` heavy 3v3/effects, `59.83 FPS` calmer battle), with brief dips during heavy effects (min `~33 FPS` = `~0.55x`).
- **Limitations:** Game speed in battle = `FPS / 60`.
- **Installation:** Upload `CUSA11638.xml` via FTP to `/user/data/GoldHEN/patches/xml/`, or use `patch1.zip` via Cheats Manager USB/HDD Update. Close the game completely and relaunch. See [README](https://github.com/AJfiles/PS4-Patches-Games#readme).
- **Tested / Needs Testers:** ✅ `CUSA11638` (EU) `03.03` (fpkg backport) on PS4 Pro FW 9.00. ❓ `CUSA11625` (US), Base PS4, and retail `03.03` need testers.
- **Credits:** **AJ**, **GoldHEN**, **PS4 Cheats Manager**, **ps4debug-NG**.

---

## 🇪🇸 Español

**Jump Force (`03.03`) — 60 FPS (`v1.0`)**

- **TitleIDs:** `CUSA11638` (EU, probado), `CUSA11625` (US, sin probar)
- **Versión probada:** `03.03` (`mask`)
- **Toggles (1 toggle atómico de 2 líneas):**

| Toggle | Qué hace | Qué esperar | Coste / compromiso |
| :--- | :--- | :--- | :--- |
| **60 FPS** *(atómico, 2 líneas)* | Fuerza `t.MaxFPS = 60.0` + `AJ5BattleGameSystem` `FPSMode = FPS60` | Menús, lobby y batallas a ~60 FPS con velocidad 1x normal, hit-stop/KO normales y audio sincronizado | Lógica de batalla atada a frame (`velocidad = FPS / 60`): caídas bajo 60 FPS ralentizan proporcionalmente |

- **Resultados medidos (PS4 Pro, FW 9.00):** Mediciones canónicas de 30 s vía `FApp::DeltaTime`: **`0.92x–1.00x`** de media según escena (`55.48 FPS` en 3v3/efectos pesados, `59.83 FPS` en combate tranquilo), con caídas breves en efectos pesados (mín `~33 FPS` = `~0.55x`).
- **Limitaciones:** Velocidad en combate = `FPS / 60`.
- **Instalación:** Sube `CUSA11638.xml` por FTP a `/user/data/GoldHEN/patches/xml/` o usa `patch1.zip` vía USB/HDD en Cheats Manager. Cierra el juego por completo y relanza. Ver [README](https://github.com/AJfiles/PS4-Patches-Games#readme).
- **Probado / Sin probar:** ✅ `CUSA11638` (EU) `03.03` (fpkg backport) en PS4 Pro FW 9.00. ❓ Sin probar en `CUSA11625` (US), PS4 base ni retail `03.03`.
- **Créditos:** **AJ**, **GoldHEN**, **PS4 Cheats Manager**, **ps4debug-NG**.

> **Metadata-only update:** bilingual toggle names + shorter notes. Patch bytes unchanged (verified line-by-line). / **Actualización solo de metadatos:** nombres bilingües y notas más cortas. Bytes del parche sin cambios (verificado línea por línea).
