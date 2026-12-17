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
- PS4 Pro GPU/CPU limits keep open-world gameplay mostly `~31–35 FPS`; menus, loading, and sky reach `~46–48+ FPS`. If still locked at `30 FPS` after enabling, **DISABLE** the toggle and report it.
- **Credits:** **AJ** (`08.00` port, `mask`, live/cold-boot verification); **Jao** (original `07.20` `CUSA18522` patch).

| TitleID / Region | AppVer | Console | Dump Type | Status | Tester |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `CUSA18534` (EU `EP0001`) | `08.00` | PS4 Pro FW 9.00 | `6295fdd4...` (`SYSTEM_VER 9.00`) | ✅ Verified (`1x`, `32.47–48.00 FPS`) | AJ |
| `CUSA18534` / `CUSA18522` | `08.00` / Retail | Base PS4 / Pro | Retail | ❓ Needs testers | — |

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
- El hardware de PS4 Pro limita el mundo abierto a `~31–35 FPS`; menús, carga y cielo alcanzan `~46–48+ FPS`. Si tras activar el toggle sigues a `30 FPS`, **DESACTIVA** el toggle y repórtalo.
- **Créditos:** **AJ** (port `08.00`, `mask`, verificación en vivo/frío); **Jao** (parche original `07.20` `CUSA18522`).

| TitleID / Región | AppVer | Consola | Tipo de Dump | Estado | Tester |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `CUSA18534` (EU `EP0001`) | `08.00` | PS4 Pro FW 9.00 | `6295fdd4...` (`SYSTEM_VER 9.00`) | ✅ Verificado (`1x`, `32.47–48.00 FPS`) | AJ |
| `CUSA18534` / `CUSA18522` | `08.00` / Retail | PS4 Base / Pro | Retail | ❓ Sin probar | — |
