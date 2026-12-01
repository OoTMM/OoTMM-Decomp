/* Textures, blobs and text: generated .inc.c / headers included by asset sources */
import type { NinjaWriter } from '../ninja.ts';
import { join, walk } from '../util.ts';
import { msgenc } from '../steps/assets.ts';
import { PYTHON, type Game } from './types.ts';

const TEXTURE_FORMATS = new Set(['rgba16', 'rgba32', 'i4', 'i8', 'ia4', 'ia8', 'ia16', 'ci4', 'ci8']);

/* Returns the generated files */
export function configureAssets(n: NinjaWriter, game: Game): string[] {
  const generated: string[] = [];

  /* Committed assets are listed first, so they take priority over extracted ones */
  const roots = [
    { root: game.src, skip: [join(game.src, 'assets/xml'), join(game.src, 'assets/audio'), join(game.src, 'assets/text')] },
    { root: game.extracted, skip: [join(game.extracted, 'assets/audio')] },
  ];

  for (const { root, skip } of roots) {
    const files = walk(join(root, 'assets'), (f) => /\.(png|jpg|bin)$/.test(f), (d) => skip.includes(d));
    for (const src of files) {
      const rel = src.slice(root.length + 1);

      if (src.endsWith('.png')) {
        /* name.<format>.png, or name.u32.<format>.png */
        const base = rel.slice(0, -'.png'.length);
        const parts = base.split('.');
        const format = parts[parts.length - 1];
        if (!TEXTURE_FORMATS.has(format)) {
          throw new Error(`Unknown texture format: ${src}`);
        }
        const out = join(game.out, base + '.inc.c');
        if (!n.has(out)) {
          generated.push(...game.assets.texture(n, { src, out, format, u32: parts[parts.length - 2] === 'u32' }));
        }
      } else {
        const out = join(game.out, rel + '.inc.c');
        if (!n.has(out)) {
          if (src.endsWith('.jpg')) {
            game.assets.jpeg(n, { src, out });
          } else {
            game.assets.blob(n, { src, out });
          }
          generated.push(out);
        }
      }
    }
  }

  return generated;
}

/* Encoded message data headers. Returns the generated files */
export function configureText(n: NinjaWriter, game: Game): string[] {
  return game.textHeaders.map((t) => {
    const out = join(game.out, t.out);
    msgenc(n, {
      python: PYTHON,
      tool: join(game.tools, game.msgenc),
      out,
      src: join(game.src, t.src),
      cppflags: [...game.flags.cpp, `-I${game.extracted}`],
      charmap: join(game.src, t.charmap),
      args: t.msgencArgs,
      implicit: join(game.extracted, t.extracted),
    });
    return out;
  });
}
