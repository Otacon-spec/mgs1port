# AGENTS.md — Contributing to mgs1port

This file gives AI coding agents (Claude Code, Codex, OpenCode, Antigravity, etc.) the rules and workflows needed to contribute safely to **mgs1port**.

## Project Layout

- `source/` — Decompiled C source of *Metal Gear Solid: Integral* (PS1), based on [FoxdieTeam/mgs_reversing](https://github.com/FoxdieTeam/mgs_reversing).
- `pc_port/` — PC / WebAssembly port code (GPL-3.0-or-later):
  - `pc_port/src/` — Platform glue (`main_pc.c`, `mts_pc.c`, `mts_glue.c`, `cd_pc.c`, `fmv_pc.c`, `present.c`, etc.)
  - `pc_port/include/` — GTE macro wrappers and PC headers
  - `pc_port/web/` — Browser shell (`shell.html`)
  - `pc_port/gen/` & `pc_port/tools/` — Overlay symbol renaming, signature thunks, data fixups, and `webrun.js` headless smoke tester
  - `pc_port/patches/` — Tracked patches applied to `PsyCross` during CMake configure
  - `pc_port/PsyCross/` — Git submodule (`SlickAmogus/PsyCross` fork)
- `asm/`, `build/`, `um/` — Upstream PSX decompilation build/verification assets (do not modify unless syncing upstream).

## Hard Rules

1. **Zero copyrighted assets under any circumstances.** Never add, commit, bundle in releases, embed in source/data tables, download, or redistribute **any** copyrighted game assets for any reason — including Konami / Silicon Knights / Nintendo / Sony disc images (`.bin`, `.cue`, `.iso`, `.gcm`, `.dol`), extracted models/meshes/skeletons (`.kmd`, `.mhd`, `.gltf`, `.glb`), textures/sprites (`.tim`, `.png`, `.dds`), audio/music/voices (`.vag`, `.xa`, `.wav`, `.mp3`), FMVs, PlayStation BIOS files, or Sony PsyQ SDK binaries/headers. **Mods integrated into `mgs1port` must consist strictly of original source code** (loaders, gameplay/QoL hooks, shaders, offline converter scripts); all game data and asset packs must be supplied externally by the user from their own legally owned copies.
2. **Guard every edit under `source/`.** Any PC-port change in `source/` **must** be wrapped in `#ifdef MGS_PC_PORT` / `#ifndef MGS_PC_PORT` so the original PSX decompilation remains 100% byte-identical.
3. **Keep `pc_port/PsyCross` clean.** Do not commit dirty changes inside the `pc_port/PsyCross` submodule. If PsyCross needs a fix, prefer configuring its exported globals from `pc_port/src/main_pc.c`, or add a minimal tracked patch in `pc_port/patches/` wired through `pc_port/CMakeLists.txt`.
4. **Stay under the 16 MB static data limit (`wasm32`).** PSX Ordering Table (OT) links use 24-bit addresses (`0x00FFFFFF`). If static data crosses 16 MB, OT tags break and the canvas renders black. Always check the startup log line:
   `[MGS] static data ends at 00xxxxxx (... KB below the 16 MB limit)`.
5. **No private paths or local machine assumptions.** Never commit absolute local paths, hostnames, credentials, or personal notes.
6. **Keep `pc_port/build-wasm/` untracked.** Build outputs and user-supplied disc images (`pc_port/build-wasm/disc/`) must stay ignored by `.gitignore`.

## Build & Verification

### Build (WebAssembly / Emscripten)
```bash
git submodule update --init --recursive
emcmake cmake -S pc_port -B pc_port/build-wasm -G Ninja
ninja -C pc_port/build-wasm mgs
```

### Run locally
Place a legally obtained *Metal Gear Solid: Integral (Japan) (Disc 1)* (`SLPM-86247`) `.bin` image at `pc_port/build-wasm/disc/mgs1.bin` (and optionally Disc 2 at `pc_port/build-wasm/disc/mgs2.bin`), then run:
```bash
pc_port/run.sh
```

### Headless Smoke Test (`webrun.js`)
With a local HTTP server serving `pc_port/build-wasm` (for example on port `8765` or `8766`):
```bash
node pc_port/tools/webrun/webrun.js \
  --url 'http://127.0.0.1:8765/mgs.html?args=-stream+0' \
  --seconds 30 --shots 10,20,28 --out /tmp/mgs_smoke \
  --keys '8:Enter,12:Enter,14:V,16:V,18:V'
```
Verify:
- Zero runtime exceptions and zero `[OT] bad nextPtr` errors in `console.log`.
- Static data ends below the 16 MB limit.
- Captured screenshots are non-black and free of visual corruption.

## Pull Requests & Commits

- Target the `pc-port` branch.
- Keep commits focused and descriptive; if AI-assisted, include a `Generated-with:` or `Co-Authored-By:` trailer for transparency.
- Respect [`COPYRIGHT.md`](COPYRIGHT.md): port code in `pc_port/` and `MGS_PC_PORT` blocks is GPL-3.0-or-later; decompiled game code in `source/` originates from `FoxdieTeam/mgs_reversing`.
