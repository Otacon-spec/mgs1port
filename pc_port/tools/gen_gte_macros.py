#!/usr/bin/env python3
"""
Transpile MGS' MIPS inline-asm GTE macros into portable C that drives the
PsyCross GTE emulator (MTC2/MFC2/CTC2/CFC2/doCOP2).

The decomp keeps the PSX inline asm (it is needed for byte matching), so the
PC build never edits those bodies: this script reads them and emits
pc_port/include/gte_mgs_gen.h, which pc_port/include/inline_n.h et al. pull in.

Usage: gen_gte_macros.py <out.h> <src> [<src> ...]
Macros already provided by PsyCross inline_c.h are skipped unless listed in
FORCE. Macros writing primitive fields at hardcoded PSX offsets are listed in
MANUAL and implemented by hand (pc_port/include/gte_mgs_manual.h), since the
PsyCross primitive header is wider on 64-bit hosts.
"""
import re
import sys

MANUAL = re.compile(r'gte_(stsxy3|strgb3)_(f3|f4|ft3|ft4|g3|g4|gt3|gt4)$')

HEAD_RE = re.compile(r'#define\s+(\w+)\s*(\([^)]*\))?\s*__asm__\s+(?:volatile|__volatile__)\s*\(')


def find_macros(text):
    """Yield (name, args, asm_strings, operand_spec) for each asm macro."""
    text = text.replace('\r\n', '\n').replace('\\\n', ' ')
    for m in HEAD_RE.finditer(text):
        i = m.end()
        depth = 1
        in_str = False
        j = i
        while j < len(text) and depth:
            c = text[j]
            if in_str:
                if c == '\\':
                    j += 1
                elif c == '"':
                    in_str = False
            elif c == '"':
                in_str = True
            elif c == '(':
                depth += 1
            elif c == ')':
                depth -= 1
            j += 1
        inner = text[i:j - 1]
        # split strings part from operand part at first ':' outside strings
        in_str = False
        k = 0
        while k < len(inner):
            c = inner[k]
            if in_str:
                if c == '\\':
                    k += 1
                elif c == '"':
                    in_str = False
            elif c == '"':
                in_str = True
            elif c == ':':
                break
            k += 1
        yield m.group(1), m.group(2), inner[:k], inner[k:]


def split_operands(spec):
    spec = spec.replace('\\\n', ' ').strip()
    if not spec:
        return []
    out = []
    depth = 0
    cur = ''
    for ch in spec:
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur.strip())
            cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    res = []
    for o in out:
        m = re.match(r'"([^"]*)"\s*\((.*)\)$', o, re.S)
        if m:
            res.append((m.group(1), m.group(2).strip()))
    return res


def reg(tok):
    tok = tok.strip()
    m = re.match(r'\$(\d+)$', tok)
    if m:
        return int(m.group(1))
    names = {'zero': 0, 'at': 1, 'v0': 2, 'v1': 3, 'a0': 4, 'a1': 5, 'a2': 6, 'a3': 7,
             't0': 8, 't1': 9, 't2': 10, 't3': 11, 't4': 12, 't5': 13, 't6': 14, 't7': 15}
    m = re.match(r'\$?(\w+)$', tok)
    if m and m.group(1) in names:
        return names[m.group(1)]
    raise ValueError(tok)


def translate(name, args, asm, ops_spec):
    parts = (ops_spec + ':::').split(':')[1:4]
    parts = [p for p in parts]
    outs = split_operands(parts[0]) if len(parts) > 0 else []
    ins = split_operands(parts[1]) if len(parts) > 1 else []
    operands = outs + ins
    nout = len(outs)

    def opval(i):
        if i >= nout:
            return '((uint32_t)_op%d)' % i
        return '((uint32_t)(uintptr_t)(%s))' % operands[i][1]

    def opaddr(i):
        if i >= nout:
            return '((char *)_op%d)' % i
        return '((char *)(uintptr_t)(%s))' % operands[i][1]

    def src(tok):
        tok = tok.strip()
        m = re.match(r'%(\d+)$', tok)
        if m:
            return opval(int(m.group(1)))
        r = reg(tok)
        return '0u' if r == 0 else '_r%d' % r

    def dst(tok, val):
        tok = tok.strip()
        m = re.match(r'%(\d+)$', tok)
        if m:
            return '(%s) = %s;' % (operands[int(m.group(1))][1], val)
        r = reg(tok)
        return '' if r == 0 else '_r%d = %s;' % (r, val)

    def mem(tok, ctype):
        m = re.match(r'(-?\w+)\s*\(\s*(%\d+|\$\w+)\s*\)$', tok.strip())
        off, base = m.group(1), m.group(2)
        if base.startswith('%'):
            b = opaddr(int(base[1:]))
        else:
            b = '((char *)(uintptr_t)_r%d)' % reg(base)
        return '(*(%s *)(%s + (%s)))' % (ctype, b, off)

    asm = ''.join(re.findall(r'"((?:[^"\\]|\\.)*)"', asm))
    stmts = []
    used = set()
    for ins_txt in re.split(r'[;\n]|\\n', asm):
        ins_txt = ins_txt.strip()
        if not ins_txt or ins_txt == 'nop':
            continue
        m = re.match(r'(\w+)\s*(.*)$', ins_txt)
        op, rest = m.group(1), m.group(2)
        a = [x.strip() for x in re.split(r',(?![^()]*\))', rest)] if rest else []
        if op == 'cop2':
            stmts.append('doCOP2(%s);' % a[0])
        elif op == 'lwc2':
            stmts.append('MTC2(%s, %d);' % (mem(a[1], 'uint32_t'), reg(a[0])))
        elif op == 'swc2':
            stmts.append('%s = MFC2(%d);' % (mem(a[1], 'uint32_t'), reg(a[0])))
        elif op == 'mtc2':
            stmts.append('MTC2(%s, %d);' % (src(a[0]), reg(a[1])))
        elif op == 'ctc2':
            stmts.append('CTC2(%s, %d);' % (src(a[0]), reg(a[1])))
        elif op == 'mfc2':
            stmts.append(dst(a[0], 'MFC2(%d)' % reg(a[1])))
        elif op == 'cfc2':
            stmts.append(dst(a[0], 'CFC2(%d)' % reg(a[1])))
        elif op in ('lw', 'lh', 'lhu', 'lb', 'lbu'):
            ct = {'lw': 'uint32_t', 'lh': 'int16_t', 'lhu': 'uint16_t', 'lb': 'int8_t', 'lbu': 'uint8_t'}[op]
            stmts.append(dst(a[0], '(uint32_t)(int32_t)%s' % mem(a[1], ct) if op in ('lh', 'lb')
                             else '(uint32_t)%s' % mem(a[1], ct)))
        elif op in ('sw', 'sh', 'sb'):
            ct = {'sw': 'uint32_t', 'sh': 'uint16_t', 'sb': 'uint8_t'}[op]
            stmts.append('%s = (%s)%s;' % (mem(a[1], ct), ct, src(a[0])))
        elif op in ('sll', 'srl', 'sra'):
            sh = a[2]
            if op == 'sra':
                v = '(uint32_t)((int32_t)%s >> %s)' % (src(a[1]), sh)
            elif op == 'srl':
                v = '(%s >> %s)' % (src(a[1]), sh)
            else:
                v = '(%s << %s)' % (src(a[1]), sh)
            stmts.append(dst(a[0], v))
        elif op in ('addu', 'subu', 'or', 'and', 'xor'):
            o = {'addu': '+', 'subu': '-', 'or': '|', 'and': '&', 'xor': '^'}[op]
            stmts.append(dst(a[0], '(%s %s %s)' % (src(a[1]), o, src(a[2]))))
        elif op in ('addiu', 'addi'):
            stmts.append(dst(a[0], '(%s + (uint32_t)(%s))' % (src(a[1]), a[2])))
        elif op in ('andi', 'ori'):
            o = '&' if op == 'andi' else '|'
            stmts.append(dst(a[0], '(%s %s (uint32_t)(%s))' % (src(a[1]), o, a[2])))
        elif op == 'move':
            stmts.append(dst(a[0], src(a[1])))
        elif op == 'negu':
            stmts.append(dst(a[0], '(0u - %s)' % src(a[1])))
        else:
            raise ValueError('%s: unsupported %r' % (name, ins_txt))
    body = ' '.join(s for s in stmts if s)
    in_decls = ''.join('uintptr_t _op%d = (uintptr_t)(%s); ' % (i, operands[i][1])
                       for i in range(nout, len(operands)))
    for r in sorted(set(int(x) for x in re.findall(r'_r(\d+)', body))):
        used.add(r)
    decl = in_decls + (('uint32_t %s; ' % ', '.join('_r%d' % r for r in sorted(used))) if used else '')
    # Pure output macros (single output, no other effects) are used as
    # statements in MGS, so do/while is fine everywhere.
    return '#define %s%s do { %s%s } while (0)' % (name, args or '', decl, body)


def main():
    out = sys.argv[1]
    skip = set()
    if '--skip' in sys.argv:
        i = sys.argv.index('--skip')
        skip = set(open(sys.argv[i + 1]).read().split())
        srcs = sys.argv[2:i] + sys.argv[i + 2:]
    else:
        srcs = sys.argv[2:]
    lines = ['/* AUTO-GENERATED by pc_port/tools/gen_gte_macros.py - do not edit. */',
             '#ifndef GUARD_' + out.split('/')[-1].replace('.', '_').upper(), '#define GUARD_' + out.split('/')[-1].replace('.', '_').upper(), '#include <stdint.h>',
             '#include <inline_c.h>', '']
    seen = {}
    for path in srcs:
        text = open(path, encoding='utf-8', errors='replace').read()
        lines.append('/* from %s */' % path.split('source/')[-1])
        for name, args, asm, ops in find_macros(text):
            if name in skip or MANUAL.match(name):
                continue
            if not name.startswith('gte_'):
                continue
            body = translate(name, args, asm, ops)
            if name in seen:
                if seen[name] != body:
                    sys.stderr.write('WARNING: %s redefined differently in %s\n' % (name, path))
                continue
            seen[name] = body
            lines.append('#undef %s' % name)
            lines.append(body)
        lines.append('')
    lines.append('#endif')
    open(out, 'w').write('\n'.join(lines) + '\n')
    print('generated %d macros' % len(seen))


if __name__ == '__main__':
    main()
