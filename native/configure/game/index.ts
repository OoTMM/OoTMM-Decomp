/*
 * Builds a decomp-based game (OoT, MM) into build/<game>/<game>.elf, plus the
 * flat image and file list the generator consumes (<dist>/<game>.z64, .json).
 *
 * Non-matching only: this does what a working ELF needs (spec, assets, audio,
 * overlay relocations), none of the matching machinery.
 *
 * Prerequisite: the decomp's tools are built and its baserom extracted
 * (src/<game>/extracted/<version>), as done by the decomp's `make setup`.
 */
import type { NinjaWriter } from '../ninja.ts';
import { join } from '../util.ts';
import { DIST_DIR } from '../options.ts';
import { DATA_FLAGS, gccObjectFlags } from '../flags.ts';
import { LOADER_SYMS } from '../loader.ts';
import { compileC, compileCWithLinkerScript } from '../steps/compile.ts';
import { elfToBinary, link } from '../steps/link.ts';
import { spec2fs } from '../steps/tools.ts';
import { configureSpec } from './spec.ts';
import { configureAssets, configureText } from './assets.ts';
import { configureAudio } from './audio.ts';
import { configureObjects } from './objects.ts';
import type { Game, GameContext } from './types.ts';

export function configureGame(n: NinjaWriter, game: Game, codegenOutputs: string[]) {
  n.newline();
  n.comment(game.name);

  const spec = configureSpec(n, game);

  /* Generated headers / .inc.c files: every compile waits for all of them */
  const audio = configureAudio(n, game);
  const generated = `${game.name}_generated`;
  n.phony(generated, [
    ...codegenOutputs,
    ...configureAssets(n, game),
    ...configureText(n, game),
    ...audio.headers,
    ...(game.generate?.(n) ?? []),
  ]);

  const objectFlags = (out: string) => {
    const rel = out.slice(game.out.length + 1, -'.o'.length);
    return [...gccObjectFlags(rel), ...game.objectFlags(rel)];
  };
  const ctx: GameContext = {
    n,
    game,
    generated,
    audioTableHeaders: audio.tableHeaders,
    compile(out, src, extraFlags = []) {
      compileC(n, { out, src, flags: [...game.flags.c, ...objectFlags(out), ...extraFlags], orderOnly: generated });
    },
    compileDataToRodata(out, src, extraFlags = [], implicit = []) {
      compileCWithLinkerScript(n, {
        out,
        src,
        flags: [...game.flags.c, ...objectFlags(out), ...DATA_FLAGS, ...extraFlags],
        ldscript: join(game.src, 'linker_scripts/data_with_rodata.ld'),
        implicit,
        orderOnly: generated,
      });
    },
  };
  const objects = configureObjects(ctx, spec.segments);

  /* Link against the loader's symbols */
  const elf = join(game.out, `${game.name}.elf`);
  link(n, {
    out: elf,
    map: join(game.out, `${game.name}.map`),
    ldscript: spec.ldscript,
    flags: [...spec.extraLdScripts.flatMap((s) => ['-T', s]), '-T', LOADER_SYMS, '--no-check-sections', '--accept-unknown-input-arch', '--emit-relocs'],
    implicit: [...objects, ...spec.extraLdScripts, LOADER_SYMS],
  });

  /* Outputs for the generator */
  const dist = [join(DIST_DIR, `${game.name}.z64`), join(DIST_DIR, `${game.name}.json`)];
  elfToBinary(n, { out: dist[0], elf });
  spec2fs(n, { out: dist[1], elf, spec: spec.spec });

  return { elf, dist, regenDeps: spec.regenDeps };
}
