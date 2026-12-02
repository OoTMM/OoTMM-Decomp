"""Majora's Mask (N64 US)"""
from __future__ import annotations

import re

from .flags import ARCH_FLAGS, DATA_FLAGS
from .game.objects import find_asset_source
from .game.types import PYTHON, Game, GameContext, GameFlags, ObjectRef, ObjectRule, TextHeader
from .host_tools import HostTools
from .ninja import NinjaWriter
from .data import DATA_INCLUDE_DIR
from .steps.assets import zapd
from .steps.compile import preprocess_and_assemble
from .steps.link import binary_to_object
from .steps.tools import makeyar, python_script
from .util import BUILD_DIR, exists, join, walk

SRC = 'src/mm'
# Written by setup.py, including the disassembly (asm/, data/)
EXTRACTED = 'extracted/mm'
OUT = join(BUILD_DIR, 'mm')

C_DEFINES = ['-D__MM__', '-DF3DEX_GBI_2', '-DF3DEX_GBI_PL', '-DGBI_DOWHILE', '-D_LANGUAGE_C']
WARNINGS = [
    '-Wall', '-Wextra', '-Wno-unknown-pragmas', '-Wno-unused-parameter', '-Wno-unused-variable', '-Wno-missing-braces',
    '-Wno-unused-but-set-variable', '-Wno-unused-label', '-Wno-sign-compare', '-Wno-tautological-compare',
    '-Werror=implicit-int', '-Werror=implicit-function-declaration', '-Werror=int-conversion', '-Werror=incompatible-pointer-types',
]
OPTIMIZATION = ['-Os', '-ffast-math', '-ftrapping-math', '-fno-associative-math']
CPP_FLAGS = ['-D__MM__', '-DCOMPILER_GCC', '-DNON_MATCHING', '-DAVOID_UB', '-P', '-xc', '-fno-dollars-in-identifiers']

# Sources that must be converted from UTF-8 to Shift-JIS before compiling
SHIFTJIS_SOURCES = {'src/libultra/voice/voicecheckword', 'src/audio/voice_external', 'src/code/z_message', 'src/code/z_message_nes'}


class _Assets:
    """ZAPD for everything"""

    def __init__(self, tools: HostTools):
        self.tools = tools

    def texture(self, n: NinjaWriter, *, src: str, out: str, format: str, u32: bool) -> list[str]:
        zapd(n, tool=self.tools.zapd_mm, mode='btex', out=out, src=src, args=f'-tt {format}')
        return [out]

    def blob(self, n: NinjaWriter, *, src: str, out: str) -> None:
        zapd(n, tool=self.tools.zapd_mm, mode='bblb', out=out, src=src)

    def jpeg(self, n: NinjaWriter, *, src: str, out: str) -> None:
        zapd(n, tool=self.tools.zapd_mm, mode='bren', out=out, src=src)


def _object_flags(rel: str) -> list[str]:
    flags: list[str] = []
    if rel.startswith('assets/'):
        # Some assets still contain hardcoded pointers
        flags.append('-Wno-error=int-conversion')
    if rel == 'src/audio/lib/seqplayer':
        flags.append('-DMML_VERSION=MML_VERSION_MM')
    return flags


def _build_shiftjis(ctx: GameContext, obj: ObjectRef) -> None:
    encoded = join(OUT, obj.rel + '.enc.c')
    python_script(ctx.n, python=PYTHON, script='tools/mm/shiftjis_conv.py', out=encoded, src=join(SRC, obj.rel + '.c'), desc='SHIFTJIS')
    ctx.compile(obj.path, encoded)


def _build_archive(ctx: GameContext, obj: ObjectRef) -> None:
    """
    Archives: an asset object packed into a compressed "yar" archive.
      X.o -> X.yar.bin + X.symbols.o (symbols of the packed files) -> X.yar.o
    The spec lists X.yar.o, and sometimes X.symbols.o.
    """
    archive = re.sub(r'\.(yar|symbols)$', '', obj.rel)
    base = join(OUT, archive)
    ctx.compile(base + '.o', find_asset_source(ctx, archive), DATA_FLAGS)
    makeyar(ctx.n, python=PYTHON, script='tools/mm/makeyar.py', out=base + '.yar.bin', symbols=base + '.symbols.o', obj=base + '.o')
    binary_to_object(ctx.n, out=base + '.yar.o', src=base + '.yar.bin')


def _asm_source(rel: str) -> str | None:
    """An object's assembly source, if it has one: in the decomp, or disassembled"""
    for root in (SRC, EXTRACTED):
        if exists(join(root, rel + '.s')):
            return join(root, rel + '.s')
    return None


def _generate_schedules(n: NinjaWriter) -> list[str]:
    """NPC schedules: .schl -> includable .schl.inc"""
    outputs = []
    for src in walk(join(SRC, 'src'), lambda f: f.endswith('.schl')):
        out = join(OUT, src[len(SRC) + 1:] + '.inc')
        python_script(n, python=PYTHON, script='tools/mm/schc.py', out=out, src=src, desc='SCHC')
        outputs.append(out)
    return outputs


def mm_game(tools: HostTools) -> Game:
    includes = [
        '-Iinclude', '-Iinclude/libc', f'-I{DATA_INCLUDE_DIR}',
        f'-I{SRC}/include', f'-I{SRC}/include/libc', f'-I{SRC}/src', f'-I{OUT}', f'-I{SRC}', f'-I{EXTRACTED}',
        # Other games' assets, by explicit path: "oot/assets/..."
        '-Iextracted',
    ]
    c_flags = ['-DNON_MATCHING', '-DAVOID_UB', *ARCH_FLAGS, '-mtune=vr4300', *includes, *WARNINGS, *C_DEFINES, '-mips3', *OPTIMIZATION]
    as_flags = ['-march=vr4300', '-32', '-G0', *includes]

    def build_asm(ctx: GameContext, obj: ObjectRef) -> None:
        """Hand-written (decomp) and undecompiled (disassembled by setup.py) assembly"""
        src = _asm_source(obj.rel)
        assert src is not None
        preprocess_and_assemble(ctx.n, out=obj.path, src=src, cppflags=[*CPP_FLAGS, *includes], asflags=as_flags, order_only=ctx.generated)

    return Game(
        name='mm',
        src=SRC,
        extracted=EXTRACTED,
        out=OUT,
        flags=GameFlags(cpp=CPP_FLAGS, c=c_flags, asm=as_flags),
        mml_version='MML_VERSION_MM',
        msgenc='tools/mm/msgenc.py',
        sfc=tools.sfc_mm,
        linker_scripts=['linker_scripts/final/extra.ld', 'linker_scripts/final/hardware_regs.ld', 'linker_scripts/final/undefined_syms.ld'],
        text_headers=[
            TextHeader('assets/text/message_data.enc.h', 'assets/text/message_data.h', 'text/message_data.h', 'assets/text/charmap.txt', '--encoding nes'),
            TextHeader('assets/text/message_data_staff.enc.h', 'assets/text/message_data_staff.h', 'text/message_data_staff.h', 'assets/text/charmap.txt', '--encoding credits'),
        ],
        assets=_Assets(tools),
        object_flags=_object_flags,
        object_rules=[
            # Data moved into .rodata
            ObjectRule(match=lambda o: o.rel == 'src/code/z_game_over', build=lambda ctx, o: ctx.compile_data_to_rodata(o.path, join(SRC, o.rel + '.c'))),
            ObjectRule(match=lambda o: o.rel in SHIFTJIS_SOURCES, build=_build_shiftjis),
            ObjectRule(match=lambda o: re.match(r'assets/archives/.+\.(yar|symbols)$', o.rel) is not None, build=_build_archive),
            ObjectRule(match=lambda o: re.match(r'(src|asm|data)/', o.rel) is not None and _asm_source(o.rel) is not None, build=build_asm),
        ],
        generate=_generate_schedules,
    )
