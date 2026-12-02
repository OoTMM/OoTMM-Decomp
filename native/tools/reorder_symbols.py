#!/usr/bin/env python3
"""
Moves some definitions of an extracted C file to its top, in the listed order.
Everything else keeps its order. Safe to run again on its own output.

    reorder_symbols.py <symbols.txt> <file.c>

symbols.txt: one symbol per line; blank lines and # comments are ignored.
"""
from __future__ import annotations

import argparse
import re
from pathlib import Path

# "Type name[N] = {" ... "};" at the start of a line, as ZAPD writes them
DEFINITION = re.compile(r'^[A-Za-z_][\w \t*]*?\b(?P<name>\w+)(?:\[[^\]\n]*\])*[ \t]*=[ \t]*\{.*?^\};[ \t]*\n\n*', re.M | re.S)


def read_symbols(path: Path) -> list[str]:
    lines = (line.split('#')[0].strip() for line in path.read_text().splitlines())
    symbols = [line for line in lines if line]
    duplicates = sorted({s for s in symbols if symbols.count(s) > 1})
    if duplicates:
        raise SystemExit(f'{path}: listed more than once: {", ".join(duplicates)}')
    return symbols


def reorder(text: str, symbols: list[str]) -> str:
    definitions = {m['name']: m for m in DEFINITION.finditer(text)}
    missing = [s for s in symbols if s not in definitions]
    if missing:
        raise ValueError(f'not defined: {", ".join(missing)}')
    if not symbols:
        return text

    top = min(m.start() for m in definitions.values())
    moved = [definitions[s] for s in symbols]
    rest = text[top:]
    for m in sorted(moved, key=lambda m: m.start(), reverse=True):
        rest = rest[:m.start() - top] + rest[m.end() - top:]
    return text[:top] + ''.join(m[0].rstrip('\n') + '\n\n' for m in moved) + rest


def main() -> None:
    parser = argparse.ArgumentParser(description='Move definitions to the top of a C file')
    parser.add_argument('symbols', type=Path)
    parser.add_argument('source', type=Path)
    args = parser.parse_args()

    text = args.source.read_text()
    try:
        result = reorder(text, read_symbols(args.symbols))
    except ValueError as e:
        raise SystemExit(f'{args.source}: {e}')
    # Untouched when already in order, so that it isn't rebuilt
    if result != text:
        args.source.write_text(result)


if __name__ == '__main__':
    main()
