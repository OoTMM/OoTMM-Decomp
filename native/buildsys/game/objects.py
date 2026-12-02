"""
Objects listed in the spec, and how each is built.

Each object goes through the game's own rules, then the shared rules below;
the first rule that matches builds it.
"""
from __future__ import annotations

import re

from ..flags import DATA_FLAGS
from ..spec import Segment
from ..steps.link import binary_to_object
from ..steps.tools import fado
from ..util import BUILD_DIR, exists, join
from .types import GameContext, ObjectRef, ObjectRule


def _build_reloc(ctx: GameContext, obj: ObjectRef) -> None:
    """Overlay relocation table, computed from the overlay's other objects"""
    fado(
        ctx.n,
        tool=ctx.tools.fado,
        out=obj.path,
        overlay=obj.rel.split('/')[-1][:-len('_reloc')],
        objects=[o for o in obj.segment if o != obj.path],
        asflags=ctx.game.flags.asm,
    )


def _build_audio_table(ctx: GameContext, obj: ObjectRef) -> None:
    """Audio tables: data moved into .rodata. -I. because they include headers by their build/<game>/... path"""
    extra = ['-I.', *([f'-I{ctx.game.src}/include/tables'] if obj.rel.endswith('sequence_table') else [])]
    ctx.compile_data_to_rodata(obj.path, join(ctx.game.src, obj.rel + '.c'), extra, ctx.audio_table_headers)


def _build_game_code(ctx: GameContext, obj: ObjectRef) -> None:
    src = join(ctx.game.src, obj.rel + '.c')
    if not exists(src):
        raise ValueError(f'{ctx.game.name}: no source for {obj.path}')
    ctx.compile(obj.path, src)


SHARED_RULES = [
    ObjectRule(match=lambda o: o.rel.endswith('_reloc'), build=_build_reloc),
    ObjectRule(match=lambda o: o.rel == 'src/audio/session_init' or o.rel.startswith('src/audio/tables/'), build=_build_audio_table),
    # Shared combo code, compiled with this game's headers
    ObjectRule(
        match=lambda o: o.rel.startswith('src/z64/'),
        build=lambda ctx, o: ctx.compile(o.path, join('src/z64', o.rel[len('src/z64/'):] + '.c')),
    ),
    ObjectRule(match=lambda o: re.match(r'(src|asm|data)/', o.rel) is not None, build=_build_game_code),
    # Files kept as-is from the baserom
    ObjectRule(
        match=lambda o: o.rel.startswith('baserom/'),
        build=lambda ctx, o: binary_to_object(ctx.n, out=o.path, src=join(ctx.game.extracted, o.rel)),
    ),
    # Assets, committed or extracted (audio objects come from the audio pipeline)
    ObjectRule(
        match=lambda o: o.rel.startswith('assets/') and not o.rel.startswith('assets/audio/'),
        build=lambda ctx, o: ctx.compile(o.path, find_asset_source(ctx, o.rel), DATA_FLAGS),
    ),
]


def find_asset_source(ctx: GameContext, rel: str) -> str:
    """Committed assets take priority over extracted ones"""
    for src in (join(ctx.game.src, rel + '.c'), join(ctx.game.extracted, rel + '.c')):
        if exists(src):
            return src
    raise ValueError(f'{ctx.game.name}: no source for {rel}')


def _other_game_object(game_out: str, path: str) -> bool:
    """True for an object in another game's build dir (build/<game>/...)"""
    parts = path.split('/')
    return len(parts) > 2 and parts[0] == BUILD_DIR and join(parts[0], parts[1]) != game_out


def configure_objects(ctx: GameContext, segments: list[Segment]) -> list[str]:
    """Emit the edges for every object of the spec. Returns all objects to link"""
    n, game = ctx.n, ctx.game
    rules = [*game.object_rules, *SHARED_RULES]
    objects: list[str] = []

    for segment in segments:
        paths = segment.includes
        for path in paths:
            objects.append(path)
            # Already built: shared object, or produced as a side output (e.g. MM archives)
            if n.has(path):
                continue
            # Another game's object (e.g. build/mm/assets/...): built by that game's own
            # spec, linked here too. Only for self-contained files such as most objects
            if _other_game_object(game.out, path):
                continue
            if not path.startswith(game.out + '/'):
                raise ValueError(f'{game.name} spec: object outside of the build dir: {path}')

            obj = ObjectRef(path=path, rel=path[len(game.out) + 1:-len('.o')], segment=paths)
            rule = next((r for r in rules if r.match(obj)), None)
            if rule is None:
                raise ValueError(f"{game.name}: don't know how to build {path}")
            rule.build(ctx, obj)

    return objects
