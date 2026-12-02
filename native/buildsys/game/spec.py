"""The spec: which objects make up each ROM segment, and the linker script made from it"""
from __future__ import annotations

from dataclasses import dataclass

from ..host_tools import HostTools
from ..loader import LOADER_RAM_END
from ..ninja import NinjaWriter
from ..spec import Segment, parse_spec, serialize_spec
from ..steps.compile import preprocess
from ..steps.tools import mkldscript
from ..util import hex32, join, preprocess as run_cpp, walk, write_if_changed
from .types import Game


@dataclass(frozen=True)
class SpecOutputs:
    segments: list[Segment]
    spec: str
    ldscript: str
    extra_ldscripts: list[str]
    # Files configure read: re-run it when they change
    regen_deps: list[str]


def configure_spec(n: NinjaWriter, game: Game, tools: HostTools) -> SpecOutputs:
    # Preprocessed now rather than at build time: configure needs the object
    # list to generate the build edges.
    # -Ispec: fragments shared by both games (native/spec)
    text = run_cpp([*game.flags.cpp, f'-I{game.src}', '-Ispec', join(game.src, 'spec/spec')]).replace('$(BUILD_DIR)', game.out)
    segments = _adapt_segments(game, parse_spec(text))

    spec = join(game.out, 'spec')
    write_if_changed(spec, serialize_spec(segments))

    ldscript = join(game.out, f'{game.name}.ld')
    mkldscript(n, tool=tools.mkldscript, out=ldscript, spec=spec)

    extra_ldscripts = []
    for script in game.linker_scripts:
        out = join(game.out, script)
        preprocess(n, out=out, src=join(game.src, script), cppflags=game.flags.cpp)
        extra_ldscripts.append(out)

    return SpecOutputs(
        segments=segments,
        spec=spec,
        ldscript=ldscript,
        extra_ldscripts=extra_ldscripts,
        regen_deps=[*walk(join(game.src, 'spec'), lambda _: True), *walk('spec', lambda _: True)],
    )


def _adapt_segments(game: Game, segments: list[Segment]) -> list[Segment]:
    """
    The loader is linked separately and the games import its symbols, so drop its
    segments and start the game right after the RAM reserved for it.
    """
    result = [s for s in segments if s.name not in ('makerom', 'loader')]
    boot = next((s for s in result if s.name == 'boot'), None)
    if boot is None:
        raise ValueError(f'{game.name} spec: no boot segment')
    boot.set_field('address', hex32(LOADER_RAM_END))
    return result
