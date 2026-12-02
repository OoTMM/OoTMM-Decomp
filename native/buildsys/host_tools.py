"""
Tools that run on the host, all built from tools/.

Simple C tools are built by ninja; large ones (n64texconv, ZAPD) by their own
Makefiles. Extraction tools are run by setup.py.
"""
from __future__ import annotations

import re
import subprocess
from dataclasses import dataclass

from .ninja import NinjaWriter
from .steps.host import host_compile, host_link, make_tool
from .util import BUILD_DIR, join, walk

OUT = join(BUILD_DIR, 'tools')


@dataclass(frozen=True)
class HostTools:
    fado: str
    mkldscript: str
    bin2c: str
    n64texconv: str
    # MM's ZAPD (textures, blobs). OoT's is only used for extraction, by setup.py
    zapd_mm: str
    sampleconv: str
    sbc: str
    # The soundfont compiler is built once per game: MM's sample structure has an extra field
    sfc_oot: str
    sfc_mm: str
    sfpatch: str
    atblgen: str
    afile_sizes: str
    # Directories configure read: re-run it when files are added or removed
    regen_deps: list[str]


# Shared by both games
FADO_FLAGS = [  # fado's own Makefile (release build, with gcc)
    '-std=c11', '-O2', '-Itools/fado/include', '-Itools/fado/lib',
    '-Wall', '-Wextra', '-Wpedantic', '-Wshadow', '-Werror=implicit-function-declaration', '-Wvla', '-Wno-unused-function',
    '-Wno-implicit-fallthrough', '-Wno-maybe-uninitialized',
]
MKLDSCRIPT_FLAGS = ['-std=c99', '-Os', '-Wall', '-Wextra', '-Wpedantic']  # MM's buildtools Makefile
AUDIO_FLAGS = ['-Wall', '-Wextra', '-pedantic', '-O2']  # the decomps' tools/audio Makefile
SAMPLECONV_FLAGS = ['-Wall', '-Wextra', '-O3']

# OoT
BIN2C_FLAGS = ['-Wall', '-Wextra', '-pedantic', '-std=gnu99', '-O2']  # OoT's tools Makefile


def _program(n: NinjaWriter, *, name: str, src_dir: str, sources: list[str], flags: list[str], ldflags: list[str] | None = None, variant: str | None = None) -> str:
    """
    Compile sources (relative to src_dir) into build/tools/<src_dir>/, link build/tools/<src_dir>/<name>.
    A variant (built with different flags) gets its own objects, in a subdirectory.
    """
    out_dir = join(OUT, src_dir[len('tools/'):])
    obj_dir = join(out_dir, variant) if variant else out_dir
    objects = []
    for src in sources:
        obj = join(obj_dir, src + '.o')
        if not n.has(obj):
            host_compile(n, out=obj, src=join(src_dir, src), flags=flags)
        objects.append(obj)
    exe = join(out_dir, name)
    host_link(n, out=exe, objects=objects, flags=ldflags)
    return exe


def _all_c(src_dir: str) -> list[str]:
    return [f[len(src_dir) + 1:] for f in walk(src_dir, lambda f: f.endswith('.c'))]


def _makefile_tool(n: NinjaWriter, *, directory: str, target: str, out: str) -> str:
    """A tool built by its own Makefile, re-run when any of its sources changes"""
    sources = walk(directory, lambda f: re.search(r'(\.(c|h|cpp|hpp|inc)|Makefile)$', f) is not None, lambda d: d.endswith('/build'))
    make_tool(n, out=out, directory=directory, target=target, sources=sources)
    return out


def _xml2_flags() -> tuple[list[str], list[str]]:
    """libxml2 compile / link flags, for the audio tools"""
    try:
        cflags = subprocess.run(['xml2-config', '--cflags'], check=True, capture_output=True, text=True).stdout.split()
        libs = subprocess.run(['xml2-config', '--libs'], check=True, capture_output=True, text=True).stdout.split()
    except FileNotFoundError:
        raise SystemExit('xml2-config not found: install libxml2 (development files)') from None
    return cflags, libs


def configure_host_tools(n: NinjaWriter) -> HostTools:
    n.newline()
    n.comment('Host tools')

    xml_cflags, xml_libs = _xml2_flags()
    audio_flags = [*AUDIO_FLAGS, *xml_cflags]

    def audio(name: str, sources: list[str], ldflags: list[str] | None = None, extra_flags: list[str] | None = None, variant: str | None = None) -> str:
        return _program(n, name=name, src_dir='tools/audio', sources=sources, flags=[*audio_flags, *(extra_flags or [])], ldflags=ldflags, variant=variant)

    sfc_sources = ['soundfont_compiler.c', 'samplebank.c', 'soundfont.c', 'aifc.c', 'xml.c', 'util.c']

    tools = HostTools(
        fado=_program(n, name='fado', src_dir='tools/fado', sources=_all_c('tools/fado'), flags=FADO_FLAGS),
        mkldscript=_program(n, name='mkldscript', src_dir='tools/mkldscript', sources=_all_c('tools/mkldscript'), flags=MKLDSCRIPT_FLAGS),
        bin2c=_program(n, name='bin2c', src_dir='tools/bin2c', sources=['bin2c.c'], flags=BIN2C_FLAGS),
        n64texconv=_makefile_tool(n, directory='tools/n64texconv', target='n64texconv', out='tools/n64texconv/n64texconv'),
        zapd_mm=_makefile_tool(n, directory='tools/mm/ZAPD', target='ZAPD.out', out='tools/mm/ZAPD/ZAPD.out'),
        sampleconv=_program(n, name='sampleconv', src_dir='tools/audio/sampleconv', sources=_all_c('tools/audio/sampleconv'), flags=SAMPLECONV_FLAGS, ldflags=['-lm']),
        # Same program/source split as the decomps' tools/audio Makefile
        sbc=audio('sbc', ['samplebank_compiler.c', 'samplebank.c', 'aifc.c', 'xml.c', 'util.c'], xml_libs),
        sfc_oot=audio('sfc', sfc_sources, xml_libs),
        sfc_mm=audio('sfc-mm', sfc_sources, xml_libs, extra_flags=['-DSFC_MM'], variant='mm'),
        atblgen=audio('atblgen', ['audio_tablegen.c', 'samplebank.c', 'soundfont.c', 'xml.c', 'util.c'], xml_libs),
        sfpatch=audio('sfpatch', ['sfpatch.c', 'util.c']),
        afile_sizes=audio('afile_sizes', ['afile_sizes.c', 'util.c']),
        regen_deps=sorted({f.rsplit('/', 1)[0] for f in walk('tools', lambda f: re.search(r'\.(c|cpp)$', f) is not None, lambda d: d.endswith('/build'))}),
    )
    return tools
