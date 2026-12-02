"""Textures, blobs and text: generated .inc.c / headers included by asset sources"""
from __future__ import annotations

import re

from ..ninja import NinjaWriter
from ..steps.assets import msgenc
from ..util import join, walk
from .types import PYTHON, Game

TEXTURE_FORMATS = {'rgba16', 'rgba32', 'i4', 'i8', 'ia4', 'ia8', 'ia16', 'ci4', 'ci8'}


def configure_assets(n: NinjaWriter, game: Game) -> list[str]:
    """Returns the generated files"""
    generated: list[str] = []

    # Committed assets are listed first, so they take priority over extracted ones
    roots = [
        (game.src, [join(game.src, 'assets/xml'), join(game.src, 'assets/audio'), join(game.src, 'assets/text')]),
        (game.extracted, [join(game.extracted, 'assets/audio')]),
    ]

    for root, skip in roots:
        files = walk(join(root, 'assets'), lambda f: re.search(r'\.(png|jpg|bin)$', f) is not None, lambda d: d in skip)
        for src in files:
            rel = src[len(root) + 1:]

            if src.endswith('.png'):
                # name.<format>.png, or name.u32.<format>.png
                base = rel[:-len('.png')]
                parts = base.split('.')
                fmt = parts[-1]
                if fmt not in TEXTURE_FORMATS:
                    raise ValueError(f'Unknown texture format: {src}')
                out = join(game.out, base + '.inc.c')
                if not n.has(out):
                    generated += game.assets.texture(n, src=src, out=out, format=fmt, u32=len(parts) >= 2 and parts[-2] == 'u32')
            else:
                out = join(game.out, rel + '.inc.c')
                if not n.has(out):
                    if src.endswith('.jpg'):
                        game.assets.jpeg(n, src=src, out=out)
                    else:
                        game.assets.blob(n, src=src, out=out)
                    generated.append(out)

    return generated


def configure_text(n: NinjaWriter, game: Game) -> list[str]:
    """Encoded message data headers. Returns the generated files"""
    outputs = []
    for t in game.text_headers:
        out = join(game.out, t.out)
        msgenc(
            n,
            python=PYTHON,
            tool=game.msgenc,
            out=out,
            src=join(game.src, t.src),
            cppflags=[*game.flags.cpp, f'-I{game.extracted}'],
            charmap=join(game.src, t.charmap),
            args=t.msgenc_args,
            implicit=join(game.extracted, t.extracted),
        )
        outputs.append(out)
    return outputs
