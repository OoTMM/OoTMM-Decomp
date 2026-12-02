"""
Audio pipeline:
  samples (.wav -> .aifc)
  -> samplebanks (.xml -> .s -> .o) and soundfonts (.xml -> .c/.h -> .o)
  -> sequences (.seq -> .o, using the soundfont headers)
  -> tables (headers and objects describing all of the above)
"""
from __future__ import annotations

from dataclasses import dataclass

from ..flags import DATA_FLAGS
from ..ninja import NinjaWriter
from ..steps.audio import afile_sizes, atblgen, sampleconv, sbc, sequence, sfc, soundfont_object
from ..steps.compile import assemble, assemble_text, preprocess
from ..steps.tools import copy, subst_build_dir
from ..util import join, walk
from ..host_tools import HostTools
from .types import Game

# The audio tools' --matching reproduces the original data layout (padding, quirks).
# Both decomps use it even for non-matching builds, and sfc's other path is broken for MM.
AUDIO_TOOL_FLAGS = '--matching'


@dataclass(frozen=True)
class AudioOutputs:
    # Headers any C file may include
    headers: list[str]
    # Headers the audio tables (src/audio/tables/*, session_init) include
    table_headers: list[str]


def configure_audio(n: NinjaWriter, game: Game, tools: HostTools) -> AudioOutputs:
    out = join(game.out, 'assets/audio')

    def sources(kind: str, ext: str) -> list[tuple[str, str]]:
        """Audio source files of a kind, committed ones first: (src, rel)"""
        result = []
        for root in (game.src, game.extracted):
            directory = join(root, 'assets/audio', kind)
            result += [(src, src[len(directory) + 1:]) for src in walk(directory, lambda f: f.endswith(ext))]
        return result

    # Samples, plus raw sample blobs (MM) that samplebanks reference directly
    samples: list[str] = []
    for src, rel in sources('samples', '.wav'):
        aifc = join(out, 'samples', rel[:-len('.wav')] + '.aifc')
        if not n.has(aifc):
            sampleconv(n, tool=tools.sampleconv, out=aifc, src=src, half=rel.endswith('.half.wav'))
            samples.append(aifc)
    for src, rel in sources('samples', '.bin'):
        blob = join(out, 'samples', rel)
        if not n.has(blob):
            copy(n, out=blob, src=src)
            samples.append(blob)

    # Samplebanks
    samplebank_xmls: list[str] = []
    for src, rel in sources('samplebanks', '.xml'):
        xml = join(out, 'samplebanks', rel)
        base = xml[:-len('.xml')]
        subst_build_dir(n, out=xml, src=src, build_dir=game.out)
        sbc(n, tool=tools.sbc, flags=AUDIO_TOOL_FLAGS, out=base + '.s', xml=xml, implicit=samples)
        assemble(n, out=base + '.o', src=base + '.s', asflags=game.flags.asm)
        samplebank_xmls.append(xml)

    # Soundfonts
    soundfont_xmls: list[str] = []
    soundfont_headers: list[str] = []
    soundfont_objects: list[str] = []
    for src, rel in sources('soundfonts', '.xml'):
        xml = join(out, 'soundfonts', rel)
        base = xml[:-len('.xml')]
        subst_build_dir(n, out=xml, src=src, build_dir=game.out)
        sfc(n, tool=game.sfc, flags=AUDIO_TOOL_FLAGS, xml=xml, base=base, implicit=[*samplebank_xmls, *samples])
        soundfont_object(
            n,
            out=base + '.o',
            base=base,
            cflags=[*game.flags.c, *DATA_FLAGS, f'-I{game.src}/include/audio'],
            ldscript=join(game.src, 'linker_scripts/soundfont.ld'),
            sfpatch=tools.sfpatch,
        )
        soundfont_xmls.append(xml)
        soundfont_headers.append(base + '.h')
        soundfont_objects.append(base + '.o')

    # Sequences
    sequence_table = join(game.src, 'include/tables/sequence_table.h')
    sequence_objects: list[str] = []
    for src, rel in sources('sequences', '.seq'):
        obj = join(out, 'sequences', rel[:-len('.seq')] + '.o')
        if n.has(obj):
            continue
        sequence(
            n,
            out=obj,
            src=src,
            seqflags=[
                '-D_LANGUAGE_ASEQ',
                f'-DMML_VERSION={game.mml_version}',
                *[f for f in game.flags.cpp if f.startswith('-D')],
                '-I', join(game.src, 'include'),
                '-I', join(game.src, 'include/audio'),
                '-I', join(game.src, 'include/tables/sfx'),
                '-I', join(out, 'soundfonts'),
            ],
            asflags=[*game.flags.asm, '-I', join(out, 'soundfonts'), '-I', join(game.src, 'include/audio'), '-I', src[:src.rindex('/')]],
            implicit=[join(game.src, 'include/audio/aseq.h'), sequence_table],
            order_only=soundfont_headers,
        )
        sequence_objects.append(obj)

    # Tables
    samplebank_table = join(out, 'samplebank_table.h')
    atblgen(n, tool=tools.atblgen, mode='--banks', out=samplebank_table, inputs=samplebank_xmls)

    soundfont_table = join(out, 'soundfont_table.h')
    atblgen(n, tool=tools.atblgen, mode='--fonts', out=soundfont_table, inputs=soundfont_xmls, implicit=samplebank_xmls)

    sequence_order = join(out, 'sequence_order.in')
    preprocess(
        n,
        out=sequence_order,
        src=sequence_table,
        cppflags=[*game.flags.cpp, "'-DDEFINE_SEQUENCE_PTR(name,seqId,_2,_3,_4)=*(name,seqId)'", "'-DDEFINE_SEQUENCE(name,seqId,_2,_3,_4)=(name,seqId)'"],
    )
    sequence_font_table = join(out, 'sequence_font_table')
    atblgen(n, tool=tools.atblgen, mode='--sequences', out=sequence_font_table + '.s', inputs=[sequence_order, *sequence_objects])
    assemble(n, out=sequence_font_table + '.o', src=sequence_font_table + '.s', asflags=game.flags.asm)

    soundfont_sizes = join(out, 'soundfont_sizes.h')
    afile_sizes(n, tool=tools.afile_sizes, out=soundfont_sizes, inputs=soundfont_objects, count_name='NUM_SOUNDFONTS', sizes_name='SOUNDFONT_SIZES', section='.rodata')
    sequence_sizes = join(out, 'sequence_sizes.h')
    afile_sizes(n, tool=tools.afile_sizes, out=sequence_sizes, inputs=sequence_objects, count_name='NUM_SEQUENCES', sizes_name='SEQUENCE_SIZES', section='.data')

    # Padding that doesn't belong to any soundfont (OoT)
    assemble_text(n, out=join(out, 'audiobank_padding.o'), text='.section .rodata; .fill 0x20', asflags=game.flags.asm)

    return AudioOutputs(
        headers=soundfont_headers,
        table_headers=[samplebank_table, soundfont_table, soundfont_sizes, sequence_sizes, *soundfont_headers, sequence_table],
    )
