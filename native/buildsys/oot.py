"""Ocarina of Time (NTSC 1.0)"""
from __future__ import annotations

from .flags import ARCH_ASM_FLAGS, ARCH_FLAGS, DATA_FLAGS, WARNING_FLAGS
from .game.types import Game, GameContext, GameFlags, ObjectRef, ObjectRule, TextHeader
from .host_tools import HostTools
from .ninja import NinjaWriter
from .data import DATA_INCLUDE_DIR
from .steps.assets import bin2c, n64texconv
from .steps.compile import compile_asm, preprocess_and_assemble
from .steps.link import partial_link
from .util import BUILD_DIR, exists, join

SRC = 'src/oot'
# Written by setup.py
EXTRACTED = 'extracted/oot'
OUT = join(BUILD_DIR, 'oot')

DEFINES = [
    '-D__OOT__', '-DCOMPILER_GCC', '-DNON_MATCHING', '-DAVOID_UB',
    '-DPLATFORM_N64=1', '-DPLATFORM_GC=0', '-DPLATFORM_IQUE=0',
    '-DOOT_VERSION=NTSC_1_0', '-DOOT_REVISION=0', '-DOOT_REGION=REGION_US',
    '-DLIBULTRA_VERSION=LIBULTRA_VERSION_I', '-DLIBULTRA_PATCH=1',
    '-DDEBUG_FEATURES=0', '-DNDEBUG',
]

CPP_FLAGS = ['-P', '-xc', '-fno-dollars-in-identifiers', *DEFINES]

OBJECT_FLAGS = {
    # Fixed values: the base ROM must be reproducible
    'src/boot/build': ['\'-DBUILD_CREATOR="ootmm"\'', '\'-DBUILD_DATE="00-00-00"\'', '\'-DBUILD_TIME="00:00:00"\''],
    'src/audio/lib/seqplayer': ['-DMML_VERSION=MML_VERSION_OOT'],
}


class _Assets:
    """n64texconv for textures and JPEGs, bin2c for blobs"""

    def __init__(self, tools: HostTools):
        self.tools = tools

    def texture(self, n: NinjaWriter, *, src: str, out: str, format: str, u32: bool) -> list[str]:
        # CI textures also produce their palette
        palette = out[:-len('.inc.c')] + '.pal.inc.c' if format.startswith('ci') else None
        n64texconv(n, tool=self.tools.n64texconv, out=out, src=src, format=format, u32=u32, palette=palette)
        return [out]

    def blob(self, n: NinjaWriter, *, src: str, out: str) -> None:
        bin2c(n, tool=self.tools.bin2c, out=out, src=src)

    def jpeg(self, n: NinjaWriter, *, src: str, out: str) -> None:
        n64texconv(n, tool=self.tools.n64texconv, out=out, src=src, format='JFIF')


def oot_game(tools: HostTools) -> Game:
    includes = [
        f'-I{SRC}/include', f'-I{SRC}/include/libc',
        '-Iinclude', '-Iinclude/libc', f'-I{DATA_INCLUDE_DIR}',
        f'-I{SRC}/src', f'-I{OUT}', f'-I{SRC}', f'-I{EXTRACTED}',
        # Other games' assets, by explicit path: "mm/assets/..."
        '-Iextracted',
    ]
    c_flags = [*DEFINES, '-DF3DEX_GBI_2', *includes, *ARCH_FLAGS, *WARNING_FLAGS, '-mips3', '-Os', '-ffast-math', '-fno-unsafe-math-optimizations']
    as_flags = ['-march=vr4300', '-32', '-no-pad-sections', f'-I{SRC}/include', '-Iinclude', '-Iinclude/libc', f'-I{DATA_INCLUDE_DIR}', f'-I{EXTRACTED}']

    # src/*.s go through gcc; data/*.s through cpp + as
    asm_flags = [*DEFINES, '-DF3DEX_GBI_2', *includes, *ARCH_ASM_FLAGS, '-mips3', '-O1']
    data_cpp_flags = [*CPP_FLAGS, f'-I{SRC}/include', '-Iinclude', '-Iinclude/libc', f'-I{DATA_INCLUDE_DIR}']

    def build_message_game_over(ctx: GameContext, obj: ObjectRef) -> None:
        """z_message and z_game_over, partial-linked together with their data moved into .rodata"""
        parts = []
        for p in ('src/code/z_message', 'src/code/z_game_over'):
            ctx.compile(join(OUT, p + '.o'), join(SRC, p + '.c'), DATA_FLAGS)
            parts.append(join(OUT, p + '.o'))
        ldscript = join(SRC, 'linker_scripts/data_with_rodata.ld')
        partial_link(ctx.n, out=obj.path, inputs=parts, flags=['-G 0', '-T', ldscript], implicit=ldscript)

    def build_data(ctx: GameContext, obj: ObjectRef) -> None:
        """Undecompiled data"""
        preprocess_and_assemble(ctx.n, out=obj.path, src=join(SRC, obj.rel + '.s'), cppflags=data_cpp_flags, asflags=as_flags, order_only=ctx.generated)

    def build_asm(ctx: GameContext, obj: ObjectRef) -> None:
        """Hand-written assembly"""
        compile_asm(ctx.n, out=obj.path, src=join(SRC, obj.rel + '.s'), flags=asm_flags, order_only=ctx.generated)

    return Game(
        name='oot',
        src=SRC,
        extracted=EXTRACTED,
        out=OUT,
        flags=GameFlags(cpp=CPP_FLAGS, c=c_flags, asm=as_flags),
        mml_version='MML_VERSION_OOT',
        msgenc='tools/oot/msgenc.py',
        sfc=tools.sfc_oot,
        linker_scripts=['undefined_syms.txt'],
        text_headers=[
            TextHeader('assets/text/message_data.enc.nes.h', 'assets/text/message_data.h', 'text/message_data.h', 'assets/text/charmap.nes.txt', '--encoding utf-8'),
            TextHeader('assets/text/message_data_staff.enc.nes.h', 'assets/text/message_data_staff.h', 'text/message_data_staff.h', 'assets/text/charmap.nes.txt', '--encoding utf-8'),
            TextHeader('assets/text/message_data.enc.jpn.h', 'assets/text/message_data.h', 'text/message_data.h', 'assets/text/charmap.jpn.txt', '--encoding SHIFT-JIS --wchar'),
        ],
        assets=_Assets(tools),
        object_flags=lambda rel: OBJECT_FLAGS.get(rel, []),
        object_rules=[
            ObjectRule(match=lambda o: o.rel == 'src/code/z_message_z_game_over', build=build_message_game_over),
            ObjectRule(match=lambda o: o.rel.startswith('data/'), build=build_data),
            ObjectRule(match=lambda o: o.rel.startswith('src/') and exists(join(SRC, o.rel + '.s')), build=build_asm),
        ],
    )
