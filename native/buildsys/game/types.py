from __future__ import annotations

from dataclasses import dataclass, field
from typing import Callable, Protocol

from ..host_tools import HostTools
from ..ninja import NinjaWriter

# Python for the decomps' scripts (see requirements.txt)
PYTHON = '.venv/bin/python3'


class AssetConverter(Protocol):
    """How a game converts textures / blobs / JPEGs into .inc.c files"""

    def texture(self, n: NinjaWriter, *, src: str, out: str, format: str, u32: bool) -> list[str]:
        """Returns the generated files"""
        ...

    def blob(self, n: NinjaWriter, *, src: str, out: str) -> None: ...

    def jpeg(self, n: NinjaWriter, *, src: str, out: str) -> None: ...


@dataclass(frozen=True)
class TextHeader:
    # Output, relative to the game's build dir
    out: str
    # Source header, relative to the game's source dir
    src: str
    # Extracted header it includes, relative to the extracted dir
    extracted: str
    # Relative to the game's source dir
    charmap: str
    msgenc_args: str


@dataclass(frozen=True)
class GameFlags:
    # Preprocessing (spec, linker scripts, text, tables)
    cpp: list[str]
    # C compilation
    c: list[str]
    # Plain `as`
    asm: list[str]


@dataclass
class Game:
    name: str
    # Decomp checkout, its extracted baserom, our build dir
    src: str
    extracted: str
    out: str

    flags: GameFlags
    mml_version: str

    # Message encoder script
    msgenc: str
    # Soundfont compiler (built per game, see HostTools)
    sfc: str

    # Linker scripts (relative to src) preprocessed and added to the final link
    linker_scripts: list[str]
    text_headers: list[TextHeader]
    assets: AssetConverter

    # Extra C flags for one object (see ObjectRef.rel)
    object_flags: Callable[[str], list[str]]
    # Rules for this game's special objects, tried before the shared ones
    object_rules: list[ObjectRule] = field(default_factory=list)
    # Extra generated headers every compile must wait for
    generate: Callable[[NinjaWriter], list[str]] | None = None


@dataclass(frozen=True)
class ObjectRef:
    """An object file listed in the spec"""
    path: str
    # Path relative to the game's build dir, without `.o` (e.g. src/code/z_actor)
    rel: str
    # All objects of the segment it belongs to
    segment: list[str]


@dataclass(frozen=True)
class ObjectRule:
    """Turns a spec object into build edges"""
    match: Callable[[ObjectRef], bool]
    build: Callable[[GameContext, ObjectRef], None]


class GameContext(Protocol):
    """What object rules get to work with"""
    n: NinjaWriter
    game: Game
    tools: HostTools
    # Phony target for all generated headers; compiles wait on it
    generated: str
    # Headers the audio tables include
    audio_table_headers: list[str]

    def compile(self, out: str, src: str, extra_flags: list[str] | None = None) -> None:
        """Compile a C file with the game's flags + per-object flags"""
        ...

    def compile_data_to_rodata(self, out: str, src: str, extra_flags: list[str] | None = None, implicit: list[str] | None = None) -> None:
        """Same, then partial-link with data_with_rodata.ld (moves .data into .rodata)"""
        ...
