#!/usr/bin/env python3
"""
Wrap local `#define gte_xxx(...) __asm__ volatile (...)` macro definitions in
`#ifndef MGS_PC_PORT` guards so the PC build uses the C translations generated
by gen_gte_macros.py (pc_port/include/gte_mgs_local.h). Idempotent. The PSX
build is unaffected (MGS_PC_PORT is never defined there).

Usage: guard_asm_macros.py <file.c> [...]
"""
import re
import sys

HEAD_RE = re.compile(r'^#define\s+gte_\w+\s*(\([^)]*\))?\s*__asm__', re.M)

for path in sys.argv[1:]:
    raw = open(path, 'rb').read()
    crlf = b'\r\n' in raw
    text = raw.decode('utf-8').replace('\r\n', '\n')
    lines = text.split('\n')
    out = []
    i = 0
    changed = False
    while i < len(lines):
        line = lines[i]
        if HEAD_RE.match(line) and not (out and out[-1].strip() == '#ifndef MGS_PC_PORT /* asm GTE macro: see pc_port/include/gte_mgs_local.h */'):
            block = [line]
            while block[-1].rstrip().endswith('\\') and i + 1 < len(lines):
                i += 1
                block.append(lines[i])
            out.append('#ifndef MGS_PC_PORT /* asm GTE macro: see pc_port/include/gte_mgs_local.h */')
            out.extend(block)
            out.append('#endif')
            changed = True
        else:
            out.append(line)
        i += 1
    if changed:
        new = '\n'.join(out)
        if crlf:
            new = new.replace('\n', '\r\n')
        open(path, 'wb').write(new.encode('utf-8'))
        print('guarded', path)
