/* The spec: which objects make up each ROM segment, and the linker script made from it */
import type { NinjaWriter } from '../ninja.ts';
import { parseSpec, serializeSpec, setSegmentField, type Segment } from '../spec.ts';
import { hex, join, preprocess as runCpp, walk, writeIfChanged } from '../util.ts';
import { LOADER_RAM_END } from '../loader.ts';
import { mkldscript } from '../steps/tools.ts';
import { preprocess } from '../steps/compile.ts';
import type { Game } from './types.ts';

export function configureSpec(n: NinjaWriter, game: Game) {
  /*
   * Preprocessed now rather than at build time: configure needs the object
   * list to generate the build edges.
   */
  const text = runCpp([...game.flags.cpp, `-I${game.src}`, join(game.src, 'spec/spec')]).replaceAll('$(BUILD_DIR)', game.out);
  const segments = adaptSegments(game, parseSpec(text));

  const spec = join(game.out, 'spec');
  writeIfChanged(spec, serializeSpec(segments));

  const ldscript = join(game.out, `${game.name}.ld`);
  mkldscript(n, { tool: join(game.tools, game.mkldscript), out: ldscript, spec });

  const extraLdScripts = game.linkerScripts.map((script) => {
    const out = join(game.out, script);
    preprocess(n, { out, src: join(game.src, script), cppflags: game.flags.cpp });
    return out;
  });

  return {
    segments,
    spec,
    ldscript,
    extraLdScripts,
    /* Files configure read: re-run it when they change */
    regenDeps: walk(join(game.src, 'spec'), () => true),
  };
}

/*
 * The loader is linked separately and the games import its symbols, so drop its
 * segments and start the game right after the RAM reserved for it.
 */
function adaptSegments(game: Game, segments: Segment[]) {
  const result = segments.filter((s) => s.name !== 'makerom' && s.name !== 'loader');
  const boot = result.find((s) => s.name === 'boot');
  if (!boot) {
    throw new Error(`${game.name} spec: no boot segment`);
  }
  setSegmentField(boot, 'address', hex(LOADER_RAM_END));
  return result;
}
