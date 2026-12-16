#!/usr/bin/env python3
"""
Generate pc_port/gen/data_fixups.c.

Overlay data that has not been given types yet is kept as plain words:

    int s11e_dword_800C369C = 0x800D7CAC;

Where such a word is the PSX address of a function or of another object, the
PC build needs the native address instead. This resolves each one through the
overlay's PSX linker map (obj/asm_<ov>_lhs.map) and writes a table
{ &variable, native address } that overlay_pc.c applies once at start-up.

Only words whose value is exactly the address of a global symbol are touched.
Words that point at something the PC link cannot name (a static, the middle
of an object) are listed on stderr and left alone.

Needs a PSX build (for the maps); the output is checked in.

Usage: gen_data_fixups.py [extra-psx-obj-dir ...]
"""
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
GEN = os.path.join(ROOT, 'pc_port', 'gen')
SRC = os.path.join(ROOT, 'source')
OBJS = [os.path.join(ROOT, 'obj')] + sys.argv[1:]

word_re = re.compile(r'^(?:unsigned\s+)?(?:int|long|u_long|u_int)\s+(\w+)\s*=\s*0x(800[0-9A-Fa-f]{5})\s*;', re.M)
map_re = re.compile(r'^\s*([0-9A-F]{8})\s+(\w+)\s*$')
sect_re = re.compile(r'^\s*([0-9A-F]{8})\s+([0-9A-F]{8})\s+[0-9A-F]{8}\s+[0-9A-F]{8}\s+\w+\s+(\S+)\s*$')

# Symbols the PSX map names but the PC link does not have (statics, symbols
# from files the PC build replaces). Filled in from the link errors.
SKIP = set(open(os.path.join(os.path.dirname(__file__), 'data_fixups_skip.txt')).read().split()) \
    if os.path.exists(os.path.join(os.path.dirname(__file__), 'data_fixups_skip.txt')) else set()

# every such word in the tree: name -> [(dir, value)]
words = {}
for dirpath, _, files in os.walk(SRC):
    for fn in files:
        if fn.endswith('.c'):
            for name, val in word_re.findall(open(os.path.join(dirpath, fn), errors='replace').read()):
                words.setdefault(name, []).append((dirpath, int(val, 16)))

# flat arrays of words or pointers: name -> [(dir, [(index, value)])]
array_re = re.compile(r'(\w+)\s*\[\s*\w*\s*\]\s*=\s*\{([^{};]*)\}\s*;')
elem_re = re.compile(r'(?:\([^()]*\)\s*)?0x(800[0-9A-Fa-f]{5})$')
arrays = {}
for dirpath, _, files in os.walk(SRC):
    for fn in files:
        if fn.endswith('.c'):
            for name, body in array_re.findall(open(os.path.join(dirpath, fn), errors='replace').read()):
                body = re.sub(r'/\*.*?\*/|//[^\n]*', '', body, flags=re.S)
                hits = [(i, int(m.group(1), 16)) for i, e in enumerate(body.split(','))
                        for m in [elem_re.match(e.strip())] if m]
                if hits:
                    arrays.setdefault(name, []).append((dirpath, hits))

funcs, datas, tables = set(), set(), []
unresolved = 0
for hdr in sorted(os.listdir(GEN)):
    m = re.match(r'ovl_(\w+)\.h$', hdr)
    if not m:
        continue
    ov = m.group(1)
    mp = next((p for p in (os.path.join(d, 'asm_%s_lhs.map' % ov) for d in OBJS) if os.path.exists(p)), '')
    if not mp:
        continue
    renames = dict(re.findall(r'^#define (\w+) (\w+)$', open(os.path.join(GEN, hdr)).read(), re.M))
    addr2sym, text = {}, []
    for line in open(mp, errors='replace'):
        s = sect_re.match(line)
        if s:
            if s.group(3).endswith('.text'):
                text.append((int(s.group(1), 16), int(s.group(2), 16)))
            continue
        a = map_re.match(line)
        if a:
            addr2sym.setdefault(int(a.group(1), 16), a.group(2))
    rows = []
    for name in sorted(renames):
        if name not in words:
            continue
        cands = words[name]
        # a variant overlay (s08br) builds the base overlay's sources
        pick = [v for d, v in cands if os.sep + ov + os.sep in d + os.sep] or \
               [v for d, v in cands if os.sep + ov.rstrip('r') + os.sep in d + os.sep] or [v for d, v in cands]
        val = pick[0]
        if addr2sym.get(val) == name:
            continue  # a word that happens to hold its own address: not a pointer
        sym = addr2sym.get(val)
        if not sym or sym in SKIP or renames.get(sym, sym) in SKIP:
            sys.stderr.write('%s: %s = %08X: %s\n' % (ov, name, val, 'skipped ' + sym if sym else 'no symbol'))
            unresolved += 1
            continue
        tgt = renames.get(sym, sym)
        if any(lo <= val <= hi for lo, hi in text):
            funcs.add(tgt)
        else:
            datas.add(tgt)
        datas.add(renames[name])
        rows.append('    { %s, (void *)%s },' % (renames[name], tgt))
    for name in sorted(renames):
        if name not in arrays:
            continue
        cands = arrays[name]
        pick = [h for d, h in cands if os.sep + ov + os.sep in d + os.sep] or \
               [h for d, h in cands if os.sep + ov.rstrip('r') + os.sep in d + os.sep] or [h for d, h in cands]
        for idx, val in pick[0]:
            sym = addr2sym.get(val)
            if not sym or sym in SKIP or renames.get(sym, sym) in SKIP:
                sys.stderr.write('%s: %s[%d] = %08X: %s\n' % (ov, name, idx, val, 'skipped ' + sym if sym else 'no symbol'))
                unresolved += 1
                continue
            tgt = renames.get(sym, sym)
            if any(lo <= val <= hi for lo, hi in text):
                funcs.add(tgt)
            else:
                datas.add(tgt)
            datas.add(renames[name])
            rows.append('    { %s + %d, (void *)%s },' % (renames[name], idx * 4, tgt))
    if rows:
        tables.append((ov, rows))

out = ['/* AUTO-GENERATED by pc_port/tools/gen_data_fixups.py - do not edit. */',
       '#include "mgs_pc.h"', '',
       '/* Only addresses are taken, so the declarations carry no real types. */']
out += ['extern void %s();' % s for s in sorted(funcs)]
out += ['extern char %s[];' % s for s in sorted(datas - funcs)]
out.append('')
out.append('const MgsDataFixup mgs_data_fixups[] = {')
for ov, rows in tables:
    out.append('    /* %s */' % ov)
    out.extend(rows)
out.append('    { 0, 0 }')
out.append('};')
open(os.path.join(GEN, 'data_fixups.c'), 'w').write('\n'.join(out) + '\n')
print('%d overlays, %d words, %d left alone' % (len(tables), sum(len(r) for _, r in tables), unresolved))
