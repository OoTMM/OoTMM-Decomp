/*
 * Objects listed in the spec, and how each is built.
 *
 * Each object goes through the game's own rules, then the shared rules below;
 * the first rule that matches builds it.
 */
import { exists, join } from '../util.ts';
import { DATA_FLAGS } from '../flags.ts';
import { binaryToObject } from '../steps/link.ts';
import { fado } from '../steps/tools.ts';
import type { Segment } from '../spec.ts';
import { segmentIncludes } from '../spec.ts';
import type { GameContext, ObjectRef, ObjectRule } from './types.ts';

const SHARED_RULES: ObjectRule[] = [
  /* Overlay relocation table, computed from the overlay's other objects */
  {
    match: (obj) => obj.rel.endsWith('_reloc'),
    build: ({ n, game }, obj) => {
      fado(n, {
        tool: join(game.tools, 'fado/fado.elf'),
        out: obj.path,
        overlay: obj.rel.split('/').pop()!.slice(0, -'_reloc'.length),
        objects: obj.segment.filter((o) => o !== obj.path),
        asflags: game.flags.as,
      });
    },
  },

  /* Audio tables: data moved into .rodata. -I. because they include headers by their build/<game>/... path */
  {
    match: (obj) => obj.rel === 'src/audio/session_init' || obj.rel.startsWith('src/audio/tables/'),
    build: (ctx, obj) => {
      const extra = ['-I.', ...(obj.rel.endsWith('sequence_table') ? [`-I${ctx.game.src}/include/tables`] : [])];
      ctx.compileDataToRodata(obj.path, join(ctx.game.src, obj.rel + '.c'), extra, ctx.audioTableHeaders);
    },
  },

  /* Shared combo code, compiled with this game's headers */
  {
    match: (obj) => obj.rel.startsWith('src/z64/'),
    build: (ctx, obj) => ctx.compile(obj.path, join('src/z64', obj.rel.slice('src/z64/'.length) + '.c')),
  },

  /* Game code */
  {
    match: (obj) => /^(src|asm|data)\//.test(obj.rel),
    build: (ctx, obj) => {
      const src = join(ctx.game.src, obj.rel + '.c');
      if (!exists(src)) {
        throw new Error(`${ctx.game.name}: no source for ${obj.path}`);
      }
      ctx.compile(obj.path, src);
    },
  },

  /* Files kept as-is from the baserom */
  {
    match: (obj) => obj.rel.startsWith('baserom/'),
    build: ({ n, game }, obj) => binaryToObject(n, { out: obj.path, src: join(game.extracted, obj.rel) }),
  },

  /* Assets, committed or extracted (audio objects come from the audio pipeline) */
  {
    match: (obj) => obj.rel.startsWith('assets/') && !obj.rel.startsWith('assets/audio/'),
    build: (ctx, obj) => ctx.compile(obj.path, findAssetSource(ctx, obj.rel), DATA_FLAGS),
  },
];

/* Committed assets take priority over extracted ones */
export function findAssetSource(ctx: GameContext, rel: string) {
  const src = [join(ctx.game.src, rel + '.c'), join(ctx.game.extracted, rel + '.c')].find(exists);
  if (!src) {
    throw new Error(`${ctx.game.name}: no source for ${rel}`);
  }
  return src;
}

/* Emit the edges for every object of the spec. Returns all objects to link */
export function configureObjects(ctx: GameContext, segments: Segment[]): string[] {
  const { n, game } = ctx;
  const rules = [...game.objectRules, ...SHARED_RULES];
  const objects: string[] = [];

  for (const segment of segments) {
    const paths = segmentIncludes(segment);
    for (const path of paths) {
      objects.push(path);
      /* Already built: shared object, or produced as a side output (e.g. MM archives) */
      if (n.has(path)) {
        continue;
      }
      if (!path.startsWith(game.out + '/')) {
        throw new Error(`${game.name} spec: object outside of the build dir: ${path}`);
      }

      const obj: ObjectRef = { path, rel: path.slice(game.out.length + 1, -'.o'.length), segment: paths };
      const rule = rules.find((r) => r.match(obj));
      if (!rule) {
        throw new Error(`${game.name}: don't know how to build ${path}`);
      }
      rule.build(ctx, obj);
    }
  }

  return objects;
}
