"""
The loader: the code IPL3 boots into, shared by both games. It loads a game,
and switches between them. Linked once; the games import its symbols.
"""
from __future__ import annotations

import re
from dataclasses import dataclass

from .flags import ARCH_FLAGS
from .ninja import NinjaWriter
from .steps.compile import compile_asm, compile_c
from .steps.link import elf_to_binary, export_symbols, link
from .util import BUILD_DIR, join, walk

# The loader owns RAM from 0x80000400 up to this address; games start here
LOADER_RAM_END = 0x80010000

SRC = 'src/loader'
OUT = join(BUILD_DIR, 'loader')

DEFINES = ['-DOOT_VERSION=NTSC_1_0', '-DOOT_REGION=REGION_US', '-DPLATFORM_N64=1', '-DAVOID_UB=1', '-DNON_MATCHING=1']
INCLUDES = ['-Iinclude', '-Iinclude/libc', '-Isrc', f'-I{SRC}/include']
FLAGS = [*ARCH_FLAGS, '-mips3', '-O2', *DEFINES, *INCLUDES]

# IPL3 comes from the extracted OoT ROM
IPL3 = 'src/oot/extracted/ntsc-1.0/incbin/ipl3'


@dataclass(frozen=True)
class LoaderOutputs:
    elf: str
    # Linker script defining the loader's symbols, for linking the games against it
    symbols: str
    # Flat image, and ROM header + IPL3
    binary: str
    makerom: str
    regen_deps: list[str]


def configure_loader(n: NinjaWriter) -> LoaderOutputs:
    n.newline()
    n.comment('Loader')

    elf = join(OUT, 'loader.elf')
    symbols = join(OUT, 'loader_syms.ld')
    binary = join(OUT, 'loader.bin')
    makerom = join(OUT, 'makerom.bin')

    # entry.S must be the first object: it is the code at 0x80000400
    src_dir = join(SRC, 'src')
    objects = []
    for src in [join(SRC, 'entry.S'), *walk(src_dir, lambda f: re.search(r'\.(c|s|S)$', f) is not None)]:
        rel = src[len(src_dir) + 1:] if src.startswith(src_dir + '/') else src[len(SRC) + 1:]
        out = join(OUT, rel + '.o')
        (compile_c if src.endswith('.c') else compile_asm)(n, out=out, src=src, flags=FLAGS)
        objects.append(out)

    link(n, out=elf, map=join(OUT, 'loader.map'), ldscript=join(SRC, 'loader.ld'), flags=['--orphan-handling=error'], inputs=objects)
    export_symbols(n, out=symbols, elf=elf)

    # Flat image, as IPL3 loads it at 0x80000400
    elf_to_binary(n, out=binary, elf=elf)

    # ROM header + IPL3. The header's entrypoint comes from the loader
    makerom_obj = join(OUT, 'makerom.o')
    makerom_elf = join(OUT, 'makerom.elf')
    compile_asm(n, out=makerom_obj, src=join(SRC, 'makerom.S'), flags=[*FLAGS, '-Wa,-Isrc'], implicit=IPL3)
    link(n, out=makerom_elf, map=join(OUT, 'makerom.map'), ldscript=join(SRC, 'raw.ld'), flags=['-T', symbols], inputs=makerom_obj, implicit=symbols)
    elf_to_binary(n, out=makerom, elf=makerom_elf, sections=['.text'])

    return LoaderOutputs(elf=elf, symbols=symbols, binary=binary, makerom=makerom, regen_deps=[src_dir])
