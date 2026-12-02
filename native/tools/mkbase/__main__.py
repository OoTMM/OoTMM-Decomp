"""
Builds the base package: every file of the combo ROM, uncompressed, in one
blob, described by a JSON manifest. This is what the generator consumes.

    python -m tools.mkbase --makerom <bin> --loader <elf> <bin>
                           --game <name> <elf> <spec> [--game ...]
                           --blob <out> --manifest <out>

Manifest, read by @ootmm/game (the blob is base.bin, next to it):

    {
      "loader": {                      where the packer patches the `loader` file
        "gameConfigsOffset": ...,      GameConfig[] (ram, rom, size, entrypoint), in `games` order
        "fileConfigOffset": ...        FileConfig (file table ROM offset, entry count)
      },
      "games": [                       in GameConfig order
        { "name": "oot", "boot": "oot/boot", "ram": ..., "entrypoint": ... }
      ],
      "files": [                       sorted by id
        {
          "name": "oot/ovl_En_Bom",
          "id": ...,
          "offset": ..., "size": ...,  in the blob; identical files share their data
          "compress": true             whether the packer should compress it
        }
      ]
    }

File IDs: makerom 0, loader 1, oot/dmadata 2, mm/dmadata 3 (see include/combo.h),
game files (game index << 24 | segment index in the spec).
"""
from __future__ import annotations

import argparse
import json
import struct
from dataclasses import dataclass

from buildsys.spec import Segment, parse_spec
from .elf import Elf, read_elf


FILE_ID_MAKEROM = 0
FILE_ID_LOADER = 1
FILE_ID_DMADATA = {'oot': 2, 'mm': 3}


@dataclass
class File:
    name: str
    id: int
    data: bytes
    compress: bool = False
    # (game, start, size) in the game's original ROM layout
    vrom: tuple[str, int, int] | None = None


def game_files(game_index: int, name: str, elf: Elf, spec_path: str) -> list[File]:
    """The files of a game: one per loadable segment of its spec"""
    with open(spec_path) as f:
        segments = parse_spec(f.read())

    files = []
    index = 0
    for seg in segments:
        if _is_noload(seg):
            continue
        seg_index, index = index, index + 1
        # Replaced by the dmadata built below
        if seg.name == 'dmadata':
            continue
        start = elf.symbol(f'_{seg.name}SegmentRomStart')
        end = elf.symbol(f'_{seg.name}SegmentRomEnd')
        files.append(File(
            name=f'{name}/{seg.name}',
            id=(game_index << 24) | seg_index,
            data=elf.load(start, end),
            compress='compress' in seg.lines,
            vrom=(name, start, end - start),
        ))
    return files


def _is_noload(seg: Segment) -> bool:
    return any(line.startswith('flags') and 'NOLOAD' in line for line in seg.lines)


def dmadata(game: str, files: list[File]) -> File:
    """
    The game's compatibility table: original ROM address (VROM) -> file ID.
    u32 count, then (vstart, vsize, id) entries sorted by vstart.
    """
    entries = sorted((f.vrom[1], f.vrom[2], f.id) for f in files if f.vrom and f.vrom[0] == game)
    data = struct.pack('>I', len(entries)) + b''.join(struct.pack('>III', *e) for e in entries)
    return File(name=f'{game}/dmadata', id=FILE_ID_DMADATA[game], data=data)


def main() -> None:
    parser = argparse.ArgumentParser(description='Build the base package (blob + manifest)')
    parser.add_argument('--makerom', required=True, help='ROM header + IPL3')
    parser.add_argument('--loader', required=True, nargs=2, metavar=('ELF', 'BIN'))
    parser.add_argument('--game', required=True, nargs=3, action='append', metavar=('NAME', 'ELF', 'SPEC'))
    parser.add_argument('--blob', required=True)
    parser.add_argument('--manifest', required=True)
    args = parser.parse_args()

    loader_elf_path, loader_bin_path = args.loader
    loader_elf = read_elf(loader_elf_path)
    loader_start = loader_elf.symbol('_loaderSegmentStart')

    files = [
        File(name='makerom', id=FILE_ID_MAKEROM, data=open(args.makerom, 'rb').read()),
        File(name='loader', id=FILE_ID_LOADER, data=open(loader_bin_path, 'rb').read()),
    ]
    games = []
    for game_index, (name, elf_path, spec_path) in enumerate(args.game, start=1):
        elf = read_elf(elf_path)
        game = game_files(game_index, name, elf, spec_path)
        files += game
        files.append(dmadata(name, game))
        games.append({'name': name, 'boot': f'{name}/boot', 'ram': elf.symbol('_bootSegmentStart'), 'entrypoint': elf.symbol('bootproc')})
    files.sort(key=lambda f: f.id)

    # Blob: files in id order, identical contents stored once
    blob = bytearray()
    offsets: dict[bytes, int] = {}
    entries = []
    for f in files:
        if f.data not in offsets:
            offsets[f.data] = len(blob)
            blob += f.data
        entries.append({'name': f.name, 'id': f.id, 'offset': offsets[f.data], 'size': len(f.data), 'compress': f.compress})

    manifest = {
        'loader': {
            'gameConfigsOffset': loader_elf.symbol('gLoaderGameConfigs') - loader_start,
            'fileConfigOffset': loader_elf.symbol('kLoaderFileConfig') - loader_start,
        },
        'games': games,
        'files': entries,
    }

    with open(args.blob, 'wb') as f:
        f.write(blob)
    with open(args.manifest, 'w') as f:
        json.dump(manifest, f, separators=(',', ':'))


if __name__ == '__main__':
    main()
