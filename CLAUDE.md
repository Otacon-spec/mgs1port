# CLAUDE.md

Read and follow [`AGENTS.md`](AGENTS.md) for all architecture notes, build commands, verification steps, and contribution rules in this repository.

## Quick Reminders for Claude Code

- Target branch: `pc-port`.
- Wrap **all** edits in `source/` with `#ifdef MGS_PC_PORT` / `#ifndef MGS_PC_PORT`.
- Never modify `pc_port/PsyCross/` directly without a tracked patch in `pc_port/patches/`.
- Never commit disc images, game assets, BIOS files, or PsyQ SDK files.
- After every `wasm32` build, check that static data stays under the 16 MB OT limit and verify rendered output (not just absence of runtime errors).
