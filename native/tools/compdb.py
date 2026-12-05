#!/usr/bin/env python3
"""
Writes compile_commands.json for editors (clangd) from ninja's compile database.
Run from native/, after configuring (see the VS Code tasks):

    tools/compdb.py --game <oot|mm>

The games are compiled with mips64-ultra-elf-gcc; its commands are rewritten for
clang, which clangd runs:
  - target 32-bit big-endian MIPS, as the game, and define _LANGUAGE_C, which
    the MIPS toolchain predefines and PR/ultratypes.h needs for its types
  - drop the GCC-only flags (-m*, -fexec-charset, -fno-toplevel-reorder, deps)
  - point the files re-encoded before compiling (build/<game>/....enc.c) back
    to their sources
Shared code (src/z64/) is compiled once per game: --game picks whose flags it
gets. Run it again to switch games, or after adding source files.
"""
from __future__ import annotations

import argparse
import json
import re
import shlex
import subprocess

CLANG = ['clang', '--target=mips-unknown-elf', '-mabi=32', '-D_LANGUAGE_C']

# Flags followed by a value to drop
DROP_WITH_VALUE = {'-G', '-MF', '-MT', '-o'}
DROP = {'-MMD', '-fno-toplevel-reorder'}
DROP_PREFIX = ('-m', '-fexec-charset=')

ENCODED = re.compile(r'build/(oot|mm)/(.*)\.enc\.c')


def convert(entry: dict) -> dict:
    file = entry['file']
    m = ENCODED.fullmatch(file)
    if m:
        file = f'src/{m[1]}/{m[2]}.c'

    args = shlex.split(entry['command'])
    out = list(CLANG)
    it = iter(args[1:])
    for arg in it:
        if arg in DROP_WITH_VALUE:
            next(it, None)
        elif arg in DROP or arg.startswith(DROP_PREFIX):
            pass
        else:
            out.append(file if arg == entry['file'] else arg)
    return {'directory': entry['directory'], 'file': file, 'arguments': out}


def game_of(entry: dict) -> str | None:
    m = re.match(r'build/(oot|mm)/', entry['output'])
    return m[1] if m else None


def main() -> None:
    parser = argparse.ArgumentParser(description='compile_commands.json for clangd, from ninja -t compdb')
    parser.add_argument('--game', required=True, choices=['oot', 'mm'], help='Whose flags the shared code gets')
    args = parser.parse_args()

    # File -> entry; for a file compiled by both games, the chosen game's
    entries: dict[str, dict] = {}
    ninja = subprocess.run(['ninja', '-t', 'compdb', 'cc'], check=True, capture_output=True, text=True)
    for entry in json.loads(ninja.stdout):
        converted = convert(entry)
        file = converted['file']
        if file not in entries or game_of(entry) == args.game:
            entries[file] = converted
    with open('compile_commands.json', 'w') as f:
        json.dump(list(entries.values()), f, indent=1)
        f.write('\n')
    print(f'compile_commands.json: {len(entries)} files, shared code as {args.game}')


if __name__ == '__main__':
    main()
