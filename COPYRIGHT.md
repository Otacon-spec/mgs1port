# Copyright and Licensing

This repository contains work from several sources under different terms.

**Short version:** the PC port code is **GPL-3.0-or-later**. The decompiled
game source is not ours to license. **No Konami game data, assets, disc images,
or Sony PsyQ SDK files are included or distributed.**

---

## 1. The PC Port — GPL-3.0-or-later

Covered paths:

- `pc_port/` (excluding the `pc_port/PsyCross/` submodule)
- Every `#ifdef MGS_PC_PORT` / `#ifndef MGS_PC_PORT` block in `source/`

This work is free software: you may redistribute it and/or modify it under the
terms of the GNU General Public License as published by the Free Software
Foundation, either version 3 of the License, or (at your option) any later
version. See [`LICENSE`](LICENSE) for the full text.

It is distributed in the hope that it will be useful, but **WITHOUT ANY
WARRANTY**; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
A PARTICULAR PURPOSE.

---

## 2. The Decompilation — No License Claimed

`source/` (excluding the `MGS_PC_PORT` blocks noted above) is a decompilation of
**Metal Gear Solid: Integral** (PS1), originally developed and published by
**Konami**.

- Metal Gear Solid and all original game code, characters, scripts, and
  audiovisual content are © Konami. Konami is not affiliated with this project
  and has not endorsed it.
- The decompiled sources originate from the
  [FoxdieTeam/mgs_reversing](https://github.com/FoxdieTeam/mgs_reversing)
  community decompilation project and its contributors, whose work is gratefully
  acknowledged.
- **This project asserts no copyright over, and grants no license to, the
  decompiled material.**

---

## 3. Third-Party Components

| Component | Location | License |
|---|---|---|
| PsyCross (sh1pc fork) | `pc_port/PsyCross/` (git submodule) | See [SlickAmogus/PsyCross](https://github.com/SlickAmogus/PsyCross) |

---

## 4. Game Data

**No retail game data is included in this repository.** To run the port, you
must supply your own legally obtained disc image of **Metal Gear Solid: Integral
(Japan) (Disc 1)** (`SLPM-86247`).
