"""The decomps' audio tools"""
from __future__ import annotations

from typing import Literal

from ..ninja import NinjaWriter, Paths, Rule, as_list

SAMPLECONV = Rule(
    name='sampleconv',
    command='$tool $mode $in $out',
    description='SAMPLE $out',
)


def sampleconv(n: NinjaWriter, *, tool: str, out: str, src: str, half: bool) -> None:
    """.wav -> .aifc (VADPCM)"""
    n.build(SAMPLECONV, out, inputs=src, implicit=tool, variables={'tool': tool, 'mode': 'vadpcm-half' if half else 'vadpcm'})


SBC = Rule(
    name='sbc',
    command='$tool $flags $in $out',
    description='SAMPLEBANK $out',
)


def sbc(n: NinjaWriter, *, tool: str, flags: str, out: str, xml: str, implicit: Paths) -> None:
    """Samplebank .xml -> .s"""
    n.build(SBC, out, inputs=xml, implicit=[*as_list(implicit), tool], variables={'tool': tool, 'flags': flags})


SFC = Rule(
    name='sfc',
    command='$tool $flags $in $out_c $out_h $out_name',
    description='SOUNDFONT $out_c',
)


def sfc(n: NinjaWriter, *, tool: str, flags: str, xml: str, base: str, implicit: Paths) -> None:
    """Soundfont .xml -> .c + .h + .name (its symbolic name)"""
    c, h, name = base + '.c', base + '.h', base + '.name'
    n.build(
        SFC,
        c,
        implicit_outputs=[h, name],
        inputs=xml,
        implicit=[*as_list(implicit), tool],
        variables={'tool': tool, 'flags': flags, 'out_c': c, 'out_h': h, 'out_name': name},
    )


# Compile, partial-link into .rodata, make defined symbols absolute (so they stay
# file-relative offsets), then add <Name>_Start / <Name>_Size symbols and a
# .note.name section with the soundfont's symbolic name.
SOUNDFONT_OBJECT = Rule(
    name='soundfont_object',
    command=' && '.join([
        '${cross}gcc -MMD -MF $out.d -MT $out $cflags -c $in -o $out.tmp',
        '${cross}ld -r -T $ldscript $out.tmp -o $out.tmp2',
        '$sfpatch $out.tmp2 $out.tmp2',
        '${cross}objcopy --add-symbol $$(tr -d "\\0" < $name)_Start=.rodata:0,global --redefine-sym __LEN__=$$(tr -d "\\0" < $name)_Size --add-section .note.name=$name $out.tmp2 $out',
        'rm -f $out.tmp $out.tmp2',
    ]),
    description='CC $out',
    depfile='$out.d',
    deps='gcc',
)


def soundfont_object(n: NinjaWriter, *, out: str, base: str, cflags: list[str], ldscript: str, sfpatch: str) -> None:
    """Soundfont .c -> object"""
    name = base + '.name'
    n.build(
        SOUNDFONT_OBJECT,
        out,
        inputs=base + '.c',
        implicit=[name, base + '.h', sfpatch, ldscript],
        variables={'cflags': cflags, 'ldscript': ldscript, 'sfpatch': sfpatch, 'name': name},
    )


SEQUENCE = Rule(
    name='sequence',
    command='${cross}gcc -E -x assembler-with-cpp -fno-dollars-in-identifiers $seqflags -MD -MF $out.d -MT $out $in -o $out.s && ${cross}as $asflags $out.s -o $out',
    description='SEQ $out',
    depfile='$out.d',
    deps='gcc',
)


def sequence(n: NinjaWriter, *, out: str, src: str, seqflags: list[str], asflags: list[str], implicit: Paths, order_only: Paths) -> None:
    """Sequence .seq -> cpp -> object"""
    n.build(SEQUENCE, out, inputs=src, implicit=implicit, order_only=order_only, variables={'seqflags': seqflags, 'asflags': asflags})


ATBLGEN = Rule(
    name='atblgen',
    command='$tool $mode $out $in',
    description='ATBLGEN $out',
)


def atblgen(n: NinjaWriter, *, tool: str, mode: Literal['--banks', '--fonts', '--sequences'], out: str, inputs: list[str], implicit: Paths = None) -> None:
    """Audio tables: samplebank / soundfont headers, sequence-font table"""
    n.build(ATBLGEN, out, inputs=inputs, implicit=[*as_list(implicit), tool], variables={'tool': tool, 'mode': mode})


AFILE_SIZES = Rule(
    name='afile_sizes',
    command='$tool $out $names $in',
    description='AFILE_SIZES $out',
)


def afile_sizes(n: NinjaWriter, *, tool: str, out: str, inputs: list[str], count_name: str, sizes_name: str, section: str) -> None:
    """Header with the count and sizes of audio files (one section of each object)"""
    n.build(AFILE_SIZES, out, inputs=inputs, implicit=tool, variables={'tool': tool, 'names': [count_name, sizes_name, section]})
