#!/usr/bin/env python3
"""
Prepares what the native build needs from the original ROMs. Run once (and
again when the extraction changes), before configure.py.

    setup.py --oot-rom <z64> --mm-rom <z64> [--game oot|mm] [--jobs N] [--force]

For each game, builds its ZAPD then runs its extraction scripts
(tools/<game>/extract/) into extracted/<game>/: decompressed ROM, ROM files,
incbins, text, assets, audio, and for MM, archives and disassembly.

The scripts run from the decomp directory (src/<game>/), where they read the
game's data: baseroms/<version>/config.yml, assets/xml/, tools/ZAPDConfigs/...
Nothing is written there.

Last, the objects listed in reorder/ have some of their symbols moved to the top.
"""
from __future__ import annotations

import argparse
import os
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parent


@dataclass(frozen=True)
class Step:
    description: str
    script: str
    args: list[str]


@dataclass(frozen=True)
class GameSetup:
    name: str
    # Decomp directory: the scripts run from there
    src: Path
    # Extraction scripts, and ZAPD
    tools: Path
    # Where everything is extracted to
    out: Path

    @property
    def zapd(self) -> Path:
        return self.tools / 'ZAPD/ZAPD.out'


def oot_steps(game: GameSetup, rom: Path, jobs: int, force: bool) -> list[Step]:
    version = 'ntsc-1.0'
    out = game.out
    return [
        Step('Decompressing the ROM', 'decompress_baserom.py', [version, '--rom', str(rom), '--out', f'{out}/baserom-decompressed.z64']),
        Step('Extracting the ROM files', 'extract_baserom.py', [f'{out}/baserom-decompressed.z64', f'{out}/baserom', '-v', version]),
        Step('Extracting incbins', 'extract_incbins.py', [f'{out}/baserom', f'{out}/incbin', '-v', version]),
        Step('Extracting text', 'extract_text.py', [f'{out}/baserom', f'{out}/text', '-v', version]),
        Step('Extracting assets', 'extract_assets.py', [f'{out}/baserom', f'{out}/assets', '-v', version, f'-j{jobs}', '--zapd', str(game.zapd), *FORCE[force]]),
        Step('Extracting audio', 'extract_audio.py', ['-b', f'{out}/baserom', '-o', str(out), '-v', version, '--read-xml']),
    ]


def mm_steps(game: GameSetup, rom: Path, jobs: int, force: bool) -> list[Step]:
    version = 'n64-us'
    out = game.out
    return [
        Step('Decompressing the ROM', 'decompress_baserom.py', ['-v', version, '--rom', str(rom), '--out', f'{out}/baserom-decompressed.z64']),
        Step('Extracting the ROM files', 'extract_baserom.py', [f'{out}/baserom-decompressed.z64', f'{out}/baserom', '-v', version]),
        Step('Extracting incbins', 'extract_incbins.py', [f'{out}/baserom', f'{out}/incbin', '-v', version]),
        Step('Extracting archives', 'extract_yars.py', [f'{out}/baserom', '-v', version]),
        Step('Extracting assets', 'extract_assets.py', [f'{out}/baserom', f'{out}/assets', f'-j{jobs}', '-Z', 'Wno-hardcoded-pointer', '-v', version, '--zapd', str(game.zapd), *FORCE[force]]),
        Step('Extracting text', 'extract_text.py', [f'{out}/baserom', f'{out}/text', '-v', version]),
        Step('Extracting audio', 'extract_audio.py', ['-o', str(out), '-v', version, '--read-xml']),
        # Code and data that aren't decompiled yet
        Step('Disassembling', 'disasm/disasm.py', [f'{out}/baserom', '-j', str(jobs), '--reg-names=o32', '--asm-out', f'{out}/asm', '--data-out', f'{out}/data']),
    ]


# The asset extraction only re-extracts XMLs that changed, unless forced
FORCE = {False: [], True: ['-f']}

GAMES = {
    'oot': oot_steps,
    'mm': mm_steps,
}


# Tools setup needs, built here since it runs before configure.py
SETUP_TOOLS = ROOT / 'build/setup'
SAMPLECONV = SETUP_TOOLS / 'sampleconv'


def run(cmd: list[str], cwd: Path, env: dict[str, str] | None = None) -> None:
    result = subprocess.run(cmd, cwd=cwd, env=env)
    if result.returncode != 0:
        raise SystemExit(f'Failed ({result.returncode}): {" ".join(cmd)}')


def build_sampleconv() -> None:
    """The audio extraction converts samples back to .wav (same flags as the build, see buildsys/host_tools.py)"""
    print('Building sampleconv', flush=True)
    SETUP_TOOLS.mkdir(parents=True, exist_ok=True)
    sources = sorted(str(p) for p in (ROOT / 'tools/audio/sampleconv/src').rglob('*.c'))
    run(['cc', '-Wall', '-Wextra', '-O3', *sources, '-lm', '-o', str(SAMPLECONV)], cwd=ROOT)


def setup_game(name: str, rom: Path, jobs: int, force: bool) -> None:
    game = GameSetup(name=name, src=ROOT / 'src' / name, tools=ROOT / 'tools' / name, out=ROOT / 'extracted' / name)
    if not rom.is_file():
        raise SystemExit(f'{name}: ROM not found: {rom}')

    print(f'[{name}] Building ZAPD', flush=True)
    run(['make', '-C', str(game.zapd.parent), f'-j{jobs}', 'ZAPD.out'], cwd=ROOT)

    game.out.mkdir(parents=True, exist_ok=True)
    env = {**os.environ, 'SAMPLECONV': str(SAMPLECONV)}
    for step in GAMES[name](game, rom.resolve(), jobs, force):
        print(f'[{name}] {step.description}', flush=True)
        run([sys.executable, str(game.tools / 'extract' / step.script), *step.args], cwd=game.src, env=env)

    for symbols in sorted((ROOT / 'reorder').glob('*.txt')):
        source = game.out / 'assets/objects' / symbols.stem / f'{symbols.stem}.c'
        print(f'[{name}] Reordering {symbols.stem}', flush=True)
        run([sys.executable, str(ROOT / 'tools/reorder_symbols.py'), str(symbols), str(source)], cwd=ROOT)


def main() -> None:
    parser = argparse.ArgumentParser(description='Extract what the native build needs from the original ROMs')
    parser.add_argument('--oot-rom', type=Path, required=True, help='Ocarina of Time (NTSC 1.0, US)')
    parser.add_argument('--mm-rom', type=Path, required=True, help="Majora's Mask (N64, US)")
    parser.add_argument('--game', choices=GAMES.keys(), action='append', help='Only set up these games (default: all)')
    parser.add_argument('-j', '--jobs', type=int, default=os.cpu_count() or 1)
    parser.add_argument('-f', '--force', action='store_true',
                        help='Re-extract every asset, not just the ones whose XML changed (e.g. after renaming a symbol other files reference)')
    args = parser.parse_args()

    roms = {'oot': args.oot_rom, 'mm': args.mm_rom}
    build_sampleconv()
    for name in args.game or GAMES.keys():
        setup_game(name, roms[name], args.jobs, args.force)
    print('Setup done')


if __name__ == '__main__':
    main()
