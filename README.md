# mgs1port — Metal Gear Solid: Integral PC / WebAssembly Port

An open-source PC / WebAssembly port of **Metal Gear Solid: Integral** (PS1), built on top of the [FoxdieTeam/mgs_reversing](https://github.com/FoxdieTeam/mgs_reversing) decompilation (`source/`) and [PsyCross](https://github.com/SlickAmogus/PsyCross) (modelled on [sh1pc](https://github.com/SlickAmogus/sh1pc)).

> **No game data is included.** You must supply your own legally obtained disc image of *Metal Gear Solid: Integral (Japan) (Disc 1)* (`SLPM-86247`). See [`COPYRIGHT.md`](COPYRIGHT.md).

---

## Current Status: pre-alpha — boots in-game, not playable yet

> **This is an early work in progress.** The port boots from the disc image into the game at **`1280×720` HD (16:9 Hor+ widescreen, PGXP on)** in a regular browser or via the standalone desktop app launcher (`pc_port/desktop.py` / `pc_port\run.bat`); every story stage loads, the Codec, FMVs, PSX 16-bit framebuffer feedback (Stealth Camo optical refraction, 16:9 underwater tint, motion blur, Codec tint), gamepad input & DualShock vibration (Xbox / PlayStation / standard controllers), in-app Quick Options (live CRT/Scanline/Retro Post-FX shaders, PSX Dithering, Texture Filtering, Brightness, PGXP) & Dev Menu (live stage warp), and persistent memory card saves work. It has not been played through end-to-end yet, and browser audio can still glitch on busy frames (single-threaded WebAssembly; a native desktop build with a dedicated audio thread is planned). Expect bugs and crashes — it is published for developers and testers who want to follow or help.

- Full **wasm32 / Emscripten** build linking the main executable and all 92 stage overlays.
- Renders cleanly via PsyCross / WebGL2:
  - Konami logo & MGS Integral Title Screen
  - Menus (New Game, Difficulty, Memory Card dialog)
  - `d00a` 3D underwater intro cutscene & skip
  - Opening Codec call (Campbell & Snake portraits + subtitles)
  - `s00a` Dock reached in-game: Snake visible and controllable, Soliton Radar active (only lightly tested).
- Stage smoke test (debug warp `?args=-warp <stage>`): all 50 story stages (`s00a`–`s20a`) load and run for 15 s without a runtime error or broken draw list (enemies, alert mode, Codec and in-engine cutscenes show up). This only proves they start, not that they can be played through.
- All PC-specific changes in `source/` are guarded behind `#ifdef MGS_PC_PORT` so the original PSX decompilation remains 100% byte-identical (`compare.py` 93/93 OK).

---

## Building & Running (macOS, Linux & Windows)

> **Note:** The port currently runs in any modern WebGL2 browser (Chrome, Edge, Firefox, Safari) via **WebAssembly / Emscripten** on **macOS, Linux, and Windows**. Native desktop executables are planned for Milestone 3.

### 1. Install Prerequisites

#### macOS (Homebrew)
```bash
brew install git cmake ninja python3 emscripten
```

#### Linux (Ubuntu / Debian)
```bash
sudo apt update && sudo apt install -y git cmake ninja-build python3
git clone https://github.com/emscripten-core/emsdk.git ~/emsdk
cd ~/emsdk && ./emsdk install latest && ./emsdk activate latest
source ~/emsdk/emsdk_env.sh
```

#### Windows (PowerShell + emsdk, or WSL2)
- **Option A — Native PowerShell:** Install [Git](https://git-scm.com/), [CMake](https://cmake.org/download/), [Ninja](https://ninja-build.org/) (`winget install Git.Git Kitware.CMake Ninja-build.Ninja Python.Python.3.12`), then install [emsdk](https://emscripten.org/docs/getting_started/downloads.html):
  ```powershell
  git clone https://github.com/emscripten-core/emsdk.git C:\emsdk
  cd C:\emsdk
  .\emsdk install latest
  .\emsdk activate latest
  .\emsdk_env.ps1
  ```
- **Option B — WSL2 (Ubuntu):** Follow the **Linux** steps above inside WSL2; `http://127.0.0.1:8765/mgs.html` opens directly in your Windows browser.

### 2. Clone & Build
```bash
git clone --recursive https://github.com/Otacon-spec/mgs1port.git
cd mgs1port

emcmake cmake -S pc_port -B pc_port/build-wasm -G Ninja
ninja -C pc_port/build-wasm mgs
```

### 3. Add Your Disc Image
Place your own legally obtained *Metal Gear Solid: Integral (Japan) (Disc 1)* (`SLPM-86247`) `.bin` image at:
```text
pc_port/build-wasm/disc/mgs1.bin
```
Disc 2 is optional: put its image next to it as `pc_port/build-wasm/disc/mgs2.bin` and the disc change happens automatically when the game asks for it (press Start on that screen, as on the console).

> **Browser file picker:** If `disc/mgs1.bin` is not present on the local server, the page automatically shows a **drag-and-drop / file picker** so you can load your `.bin` image directly in the browser (100% local, nothing is uploaded).

### 4. Run the Game

#### Option A — Standalone Desktop App Window (macOS, Linux & Windows)
Launches **mgs1port** in a dedicated frameless desktop window (`--app`) with audio autoplay unlocked and a persistent OS-level data profile (`~/Library/Application Support/mgs1port` on macOS, `%LOCALAPPDATA%\mgs1port` on Windows, `~/.local/share/mgs1port` on Linux) so Memory Cards and Options are stored directly on disk independently of your regular browser history:
```bash
# macOS & Linux (optionally pass --disc /path/to/mgs1.bin --disc2 /path/to/mgs2.bin)
./pc_port/desktop.py
```
On **Windows** (Command Prompt, PowerShell, or double-click):
```bat
pc_port\run.bat
```

#### Option B — Regular Browser (`http://127.0.0.1:8765/mgs.html`)
```bash
# macOS & Linux (and WSL2)
./pc_port/run.sh
```
```powershell
# Windows (PowerShell)
python -m http.server 8765 --directory pc_port/build-wasm
```
Then open **`http://127.0.0.1:8765/mgs.html`** in Chrome, Edge, or Firefox.

> **In-browser toolbar (`Fullscreen` · `Options` · `Dev`):**
> - **Options**:
>   - **Live (no reload)**: **PGXP**, **Texture Filtering** (`Nearest`, `Bilinear`, `Anisotropic`), **PSX 15-bit Dithering**, **8 Post-FX presets** (`CRT`, `Scanlines`, `Vignette`, `Warm Grade`, `Film Grain`, `Sharpen`, `PSX Retro 240p`, `Cinematic`), **Brightness**, **Analog Stick Sensitivity**, and **DualShock Rumble** (all saved in `localStorage`).
>   - **Video mode (page reload)**: Aspect (`16:9 Hor+` / `4:3 Classic`) and Resolution (`Auto HD 1280`, `1920×1080`, `1280×720`, `1280×960`, `640×480`). You can also override flags via URL query args, e.g. `http://127.0.0.1:8765/mgs.html?args=-wide+0+-res+1280x960+-post+1+-dither+1`.
> - **Dev**: live **Stage Warp** (27 presets including all boss fights + custom stage input) and independent **God (HP)** and **Stealth Camo** toggles for testing.
>
> #### How to Use the Dev Menu (Stage Warp)
> 1. Boot the game normally past the Konami logo and Title Screen, and select **New Game** (or **Load Game**).
> 2. **Wait until you are in-game** (e.g., the `d00a` intro cutscene or `s00a` dock gameplay has started). *Do **not** click `Warp Now` on the Konami logo or Title Screen — the game's stage state is not initialized yet and warping there will crash or do nothing.*
> 3. Click **`Dev`** in the top-right toolbar, pick a stage from the dropdown (or type any stage code such as `s04a`, `s07c`, `brf`), optionally toggle **`God (HP)`** (full health) or **`Stealth Camo`** (invisibility), and click **`Warp Now`**.
> 4. If a Codec call is open, finish/skip it (`C` / Cross) and the stage transition will trigger right away.

### Default Controls

#### Gamepad / Controller (Browser)
Standard controllers (**Xbox**, **PlayStation / DualShock / DualSense**, and any W3C Gamepad API controller) work directly in the browser:
- Connect your controller and **press any button** once the page has loaded to activate it (the log panel will print `[MGS] Gamepad connected (Web Gamepad API)`).
- Full **DualShock analog & vibration mode** is enabled: Left & Right analog sticks, D-Pad, face buttons (A/B/X/Y ↔ Cross/Circle/Square/Triangle), bumpers/triggers (LB/RB/LT/RT ↔ L1/R1/L2/R2), L3/R3, Start/Menu, Select/View, and **dual-motor rumble** (`vibrationActuator`, toggleable live in `Options`). The Left Stick is also mirrored to the D-Pad for menus.

#### Keyboard
| PS1 Button | Key |
|---|---|
| D-Pad | Arrow Keys |
| Start | `Enter` |
| Circle (Confirm in Integral) | `V` |
| Cross (Cancel / Skip Codec) | `C` |

---

## Instructions for Your AI Agent

If you want an AI coding agent (Claude Code, Codex, OpenCode, Cursor, etc.) to install, build, and launch **mgs1port** for you, paste this prompt:

```text
Install and launch mgs1port (https://github.com/Otacon-spec/mgs1port) locally:
1. Check prerequisites: git, cmake (>= 3.16), ninja, python3, and Emscripten (emcmake / em++). If any are missing, install them (e.g. via Homebrew on macOS or emsdk on Linux/Windows).
2. Clone the repo with submodules:
   git clone --recursive https://github.com/Otacon-spec/mgs1port.git
   cd mgs1port
3. Configure and build the WebAssembly target:
   emcmake cmake -S pc_port -B pc_port/build-wasm -G Ninja
   ninja -C pc_port/build-wasm mgs
4. Ask me for the local path to my legally obtained Metal Gear Solid: Integral (Japan) Disc 1 .bin image (SLPM-86247) — and optionally Disc 2. Do NOT download any ROMs or game files from the internet.
5. Copy or symlink my Disc 1 image to pc_port/build-wasm/disc/mgs1.bin (and Disc 2, if provided, to pc_port/build-wasm/disc/mgs2.bin).
6. Launch the standalone desktop window with `python3 pc_port/desktop.py` (or `pc_port\run.bat` on Windows, or `./pc_port/run.sh` for a regular browser tab). Remind me that Xbox/PlayStation controllers work automatically once I press any button on the controller.
```

For agents contributing code to this repository, see [`AGENTS.md`](AGENTS.md) and [`CLAUDE.md`](CLAUDE.md).

---

## Roadmap

### Milestone 1 — Boot to gameplay (`wasm32` / PsyCross) ✅
- [x] Link main executable + all 92 stage overlays on `wasm32` (ILP32, PSX RAM at `0x80000000`, unified scratchpad at `0x1F800000`)
- [x] Fix 24-bit OT pointer/tag handling (`sort.c`, `divide.c`, `libdg2.c`) and double-buffer scissor (`DG_SwapFrame`)
- [x] Wire keyboard input (`PsyCross -> mts_pad`) with Port 1 keepalive
- [x] Boot through Konami logo → Title Screen → New Game → `d00a` → Codec → `s00a` dock in-game
- [x] Keep `pc_port/PsyCross` clean (tracked patch in `pc_port/patches/psycross-wasm32-bss.patch`) and all `source/` edits `#ifdef MGS_PC_PORT`-guarded

### Milestone 2 — Audio, Codec Voices & FMV
- [x] Emulate the SPU interrupt that clocks the sound driver (`pc_port/src/mts_pc.c`): sequenced BGM and sound effects play
- [x] Re-enable `sd_str.c` streaming on PsyCross's software SPU: demo soundtracks, voices and Codec play, cutscenes run on the stream clock (`?args=-stream 0` restores the old bypass)
- [ ] Listen through the audio and fix what is wrong (timing jitter of the emulated interrupt, reverb, volume), then delete the `-stream 0` bypass code
- [x] Implement MDEC / STR video decoding for FMV playback
- [x] FMV sound (XA audio sectors)
- [x] FMV picture fades

### Milestone 3 — Native Desktop Targets & Saves
- [x] Cross-platform standalone desktop launcher (`pc_port/desktop.py` / `pc_port/run.bat` on macOS, Linux, and Windows) with frameless app window and persistent OS-level Memory Card profile on disk
- [ ] Native 64-bit desktop builds for macOS, Linux, and Windows (SDL2 + OpenGL, requiring 32→64-bit `.kmd`/`.hzm`/`.sgt` asset pointer reformatters or embedded ILP32 core)
- [x] Persistent Memory Card storage in the browser (PsyCross card emulation on IndexedDB): save, reload, load tested
- [ ] Memory Card storage as local files in the native builds
- [x] Disc 1 ↔ Disc 2 swap (the web shell loads both images; the game's own disc change screen does the rest)
- [x] Gamepad / DualShock input & vibration in browser (Xbox, PlayStation & standard W3C Gamepad API controllers with `dual-rumble` haptic feedback)

### Milestone 4 — Full Playthrough & Overlay Compatibility
- [ ] Playthrough verification across Disc 1, Disc 2, all boss fights, and VR Missions
- [ ] Fix any remaining Clang UB, pointer-tag, or overlay edge cases

### Milestone 5 — PC Enhancements (sh1pc-style)
- [x] Internal HD resolution (`1280×720` 16:9 / `1280×960` 4:3, configurable via Quick Options or `-res WxH`)
- [x] PGXP (DuckStation-style shadow-memory vertex precision & perspective-correct textures)
- [x] Widescreen 16:9 Hor+ support (widened frustum culling, full-width cinema bars, underwater tint, Night Vision / Thermal Goggles, flashbang/alarm overlays, and `.sgt` first-person sights)
- [x] PSX 16-bit display-buffer framebuffer feedback (`GL_RG8` VRAM FBO + HD screen capture) for Stealth Camo optical refraction (`kogaku2.c`), motion blur, and Codec background tint
- [x] Live Post-FX shaders (CRT, Scanlines, PSX Retro 240p, Vignette, Warm Grade, Film Grain, Sharpen, Cinematic), PSX 15-bit dithering, texture filtering (Nearest / Bilinear / Anisotropic), and brightness controls
- [ ] Optional 60 fps mode
- [x] Remappable keyboard controls (live in `Options -> Keyboard Controls`, persisted in `localStorage`)

---

## Optional Mod — Twin Snakes HD Character Models (`-hd 1`)

![PS1 vs Twin Snakes HD Side-by-Side Comparison](docs/hd_models_comparison.png)

![Twin Snakes HD Models in Cutscene with PGXP Depth Occlusion](docs/hd_models_cutscene.png)

This branch includes an **opt-in sidecar WebGL2/OpenGL3 renderer** that lets you replace PS1 character models (such as Solid Snake, Wetsuit Snake, Liquid Snake, and Genome Soldiers) with high-detail character models from *Metal Gear Solid: The Twin Snakes* (GameCube) while keeping all original PS1 gameplay, animations, lighting, Stealth Camo, Thermal Goggles, and PGXP depth occlusion intact.

> **No copyrighted assets are included.** To enable this mod, you must provide **both** your own legally owned copy of *Metal Gear Solid* (PS1) **and** your own legally owned ISO / dump of *Metal Gear Solid: The Twin Snakes* (GameCube).

### How to Enable It

1. **Extract / export character glTF models** from your legally owned *The Twin Snakes* ISO.
2. **Convert them to `.mhd` sidecar packs** using `pc_port/tools/export_tts_hd.py` (which outputs `*.mhd` files and `manifest.json` into `pc_port/build-wasm/hd_models/`):
   ```bash
   # Solid Snake (0x992d)
   python3 pc_port/tools/export_tts_hd.py \
     --gltf <path/to/snake.gltf> \
     --out-dir pc_port/build-wasm/hd_models \
     --model-id 0x992d --preset snake

   # Genome Soldier (0x96b6)
   python3 pc_port/tools/export_tts_hd.py \
     --gltf <path/to/guard.gltf> \
     --out-dir pc_port/build-wasm/hd_models \
     --model-id 0x96b6 --preset guard

   # Liquid Snake (0x5c54) with hair & lower trenchcoat attachments
   python3 pc_port/tools/export_tts_hd.py \
     --gltf <path/to/liquid_body.gltf> \
     --attach <path/to/liquid_coat.gltf>:0 \
     --attach <path/to/liquid_hair.gltf>:6 \
     --out-dir pc_port/build-wasm/hd_models \
     --model-id 0x5c54 --preset snake
   ```
3. **Launch with `-hd 1`** (or toggle **`HD TTS Models`** live in the **`Dev`** menu):
   ```
   http://127.0.0.1:8767/mgs.html?args=-hd+1+-wide+1+-pgxp+1
   ```
   When disabled (default), every hook is a no-op and the game renders 100% vanilla PS1.

---

## Credits & Acknowledgments

This port would not exist without the years of reverse-engineering and engineering work by the following communities and projects:

- **[FoxdieTeam/mgs_reversing](https://github.com/FoxdieTeam/mgs_reversing)** and all of its contributors — a huge thank you to the heroes of FoxdieTeam, without whose tireless pre-AI reverse-engineering and decompilation work none of this would ever have been possible. This repository preserves the full upstream git history of `FoxdieTeam/mgs_reversing` so every contributor's work remains properly attributed.
- **[SlickAmogus/sh1pc](https://github.com/SlickAmogus/sh1pc)** & **[SlickAmogus/PsyCross](https://github.com/SlickAmogus/PsyCross)** — for the PC port architecture and the maintained PsyCross fork used as our hardware abstraction layer.
- **[OpenDriver2/PsyCross](https://github.com/OpenDriver2/PsyCross)** — for the original PsyQ SDK compatibility layer.
- **Konami** — original creators and copyright holders of *Metal Gear Solid*. This project is an unofficial, non-commercial community effort and is not affiliated with or endorsed by Konami.

> **A special thank you to Hideo Kojima and the entire original KCE Japan team** for creating this unforgettable masterpiece that has kept us company from childhood all the way to today. Across all these years, *Metal Gear Solid* has never stopped inspiring us — this port is a heartfelt tribute to you, so that your work may live on forever.
