"""
Builds a decomp-based game (OoT, MM) into build/<game>/<game>.elf.
Its files are then cut out of the ELF by tools/mkbase, using the spec.

Non-matching only: this does what a working ELF needs (spec, assets, audio,
overlay relocations), none of the matching machinery.

Prerequisite: the decomp's baserom is extracted
(src/<game>/extracted/<version>), as done by the decomp's `make setup`.
"""
from __future__ import annotations

from dataclasses import dataclass

from ..flags import DATA_FLAGS, gcc_object_flags
from ..host_tools import HostTools
from ..loader import LoaderOutputs
from ..ninja import NinjaWriter
from ..steps.compile import compile_c, compile_c_with_linker_script
from ..steps.link import link
from ..util import join
from .assets import configure_assets, configure_text
from .audio import configure_audio
from .objects import configure_objects
from .spec import configure_spec
from .types import Game


@dataclass(frozen=True)
class GameOutputs:
    elf: str
    # The preprocessed spec: which segments make up the game
    spec: str
    regen_deps: list[str]


class _Context:
    """The GameContext object rules work with"""

    def __init__(self, n: NinjaWriter, game: Game, tools: HostTools, generated: str, audio_table_headers: list[str]):
        self.n = n
        self.game = game
        self.tools = tools
        self.generated = generated
        self.audio_table_headers = audio_table_headers

    def _object_flags(self, out: str) -> list[str]:
        rel = out[len(self.game.out) + 1:-len('.o')]
        return [*gcc_object_flags(rel), *self.game.object_flags(rel)]

    def compile(self, out: str, src: str, extra_flags: list[str] | None = None) -> None:
        flags = [*self.game.flags.c, *self._object_flags(out), *(extra_flags or [])]
        compile_c(self.n, out=out, src=src, flags=flags, order_only=self.generated)

    def compile_data_to_rodata(self, out: str, src: str, extra_flags: list[str] | None = None, implicit: list[str] | None = None) -> None:
        flags = [*self.game.flags.c, *self._object_flags(out), *DATA_FLAGS, *(extra_flags or [])]
        compile_c_with_linker_script(
            self.n,
            out=out,
            src=src,
            flags=flags,
            ldscript=join(self.game.src, 'linker_scripts/data_with_rodata.ld'),
            implicit=implicit,
            order_only=self.generated,
        )


def configure_game(n: NinjaWriter, game: Game, tools: HostTools, loader: LoaderOutputs, data_headers: list[str]) -> GameOutputs:
    n.newline()
    n.comment(game.name)

    spec = configure_spec(n, game, tools)

    # Generated headers / .inc.c files: every compile waits for all of them
    audio = configure_audio(n, game, tools)
    generated = f'{game.name}_generated'
    n.phony(generated, [
        *data_headers,
        *configure_assets(n, game),
        *configure_text(n, game),
        *audio.headers,
        *(game.generate(n) if game.generate else []),
    ])

    ctx = _Context(n, game, tools, generated, audio.table_headers)
    objects = configure_objects(ctx, spec.segments)

    # Link against the loader's symbols
    elf = join(game.out, f'{game.name}.elf')
    link(
        n,
        out=elf,
        map=join(game.out, f'{game.name}.map'),
        ldscript=spec.ldscript,
        flags=[
            *[f for script in spec.extra_ldscripts for f in ('-T', script)],
            '-T', loader.symbols,
            '--no-check-sections', '--accept-unknown-input-arch', '--emit-relocs',
        ],
        implicit=[*objects, *spec.extra_ldscripts, loader.symbols],
    )

    return GameOutputs(elf=elf, spec=spec.spec, regen_deps=spec.regen_deps)
