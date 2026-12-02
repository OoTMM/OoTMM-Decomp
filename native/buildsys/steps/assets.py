"""Converting extracted assets (textures, blobs, text) into includable C"""
from __future__ import annotations

from typing import Literal

from ..ninja import NinjaWriter, Paths, Rule, as_list

N64TEXCONV = Rule(
    name='n64texconv',
    command='$tool $format "$u32" $in $out $palette',
    description='TEX $out',
)


def n64texconv(n: NinjaWriter, *, tool: str, out: str, src: str, format: str, u32: bool = False, palette: str | None = None) -> None:
    """PNG / JPEG -> .inc.c (OoT's n64texconv). CI formats also write a palette .inc.c"""
    n.build(
        N64TEXCONV,
        out,
        implicit_outputs=palette,
        inputs=src,
        implicit=tool,
        variables={'tool': tool, 'format': format, 'u32': 'u32' if u32 else '', 'palette': palette or ''},
    )


BIN2C = Rule(
    name='bin2c',
    command='$tool -t 1 $in $out',
    description='BIN2C $out',
)


def bin2c(n: NinjaWriter, *, tool: str, out: str, src: str) -> None:
    """Binary blob -> .inc.c (OoT's bin2c)"""
    n.build(BIN2C, out, inputs=src, implicit=tool, variables={'tool': tool})


ZAPD = Rule(
    name='zapd',
    command='$tool $mode -eh $args -i $in -o $out',
    description='ZAPD $out',
)


def zapd(n: NinjaWriter, *, tool: str, mode: Literal['btex', 'bblb', 'bren'], out: str, src: str, args: str = '') -> None:
    """Texture / blob / JPEG -> .inc.c (MM's ZAPD: btex, bblb, bren)"""
    n.build(ZAPD, out, inputs=src, implicit=tool, variables={'tool': tool, 'mode': mode, 'args': args})


MSGENC = Rule(
    name='msgenc',
    command='${cross}gcc -E $cppflags $in | $python $tool $args --charmap $charmap - $out',
    description='MSGENC $out',
)


def msgenc(n: NinjaWriter, *, python: str, tool: str, out: str, src: str, cppflags: list[str], charmap: str, args: str, implicit: Paths = None) -> None:
    """Message data header -> cpp -> encoded message header"""
    n.build(
        MSGENC,
        out,
        inputs=src,
        implicit=[*as_list(implicit), charmap, tool],
        variables={'cppflags': cppflags, 'python': python, 'tool': tool, 'args': args, 'charmap': charmap},
    )
