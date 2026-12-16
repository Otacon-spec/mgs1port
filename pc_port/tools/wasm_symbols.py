#!/usr/bin/env python3
"""Defined extern symbols of a wasm relocatable object, via llvm-readobj.

llvm-nm 7.0.5 (emscripten) crashes on some overlay TUs; llvm-readobj does not.
A symbol is extern-defined when it is not UNDEFINED, not BINDING_LOCAL and not
a SECTION symbol. BINDING_COMMON (-fcommon) counts as defined.
"""
import os
import re
import subprocess
import sys

READOBJ = os.environ.get('LLVM_READOBJ', '/opt/homebrew/opt/emscripten/libexec/llvm/bin/llvm-readobj')


def defined_extern_symbols(path):
    out = subprocess.run([READOBJ, '--symbols', path], capture_output=True, text=True, check=True).stdout
    names = set()
    for block in out.split('Symbol {')[1:]:
        name = re.search(r'Name: (\S+)', block)
        typ = re.search(r'Type: (\w+)', block)
        flags = block.split('Flags [', 1)[1].split(']', 1)[0] if 'Flags [' in block else ''
        if not name or (typ and typ.group(1) == 'SECTION'):
            continue
        if 'UNDEFINED' in flags or 'BINDING_LOCAL' in flags:
            continue
        names.add(name.group(1))
    return names


if __name__ == '__main__':
    for p in sys.argv[1:]:
        for n in sorted(defined_extern_symbols(p)):
            print(n)
