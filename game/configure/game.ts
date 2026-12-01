/*
 * Shared build logic for a decomp-based game (OoT, MM): builds build/<game>/<game>.elf.
 *
 * Non-matching only: this reproduces what is needed for a working ELF (spec,
 * assets, audio, overlay relocations), none of the matching machinery.
 *
 * Prerequisite: the decomp's tools are built and the baserom is extracted
 * (src/<game>/extracted/<version>), as done by the old `make setup`.
 */
import { NinjaWriter } from './ninja.ts';
import { parseSpec, segmentIncludes, serializeSpec, setSegmentField } from './spec.ts';
import { BUILD_DIR, exists, hex, join, preprocess, walk, writeIfChanged } from './util.ts';
import { LOADER_RAM_END, LOADER_SYMS } from './loader.ts';

/*
 * Files that are loaded as raw data (assets) or partial-linked into .rodata:
 * - keep zero-initialized data in the file: there is no .bss for them at runtime
 * - keep source order and unreferenced statics: the layout must match the original
 *   file, data may be referenced by offset
 */
export const DATA_FLAGS = ['-fno-zero-initialized-in-bss', '-fno-toplevel-reorder'];

/* Per-object flags both decomps need when building with GCC */
function gccObjectFlags(rel: string): string[] {
  const flags: string[] = [];
  if (rel.startsWith('src/')) {
    /* Strings in the sources are EUC-JP in the original games */
    flags.push('-fexec-charset=euc-jp');
  }
  if (rel.startsWith('src/overlays/')) {
    /*
     * Overlays are relocated at runtime from fado's tables. The relocator pairs each
     * %lo with the lui (%hi) that loaded the same register, so keep %hi/%lo pairs on
     * the same register and constants inside the overlay.
     */
    flags.push('-fno-merge-constants', '-mno-explicit-relocs', '-mno-split-addresses');
  }
  if (rel === 'src/libultra/libc/ll') {
    flags.push('-Ofast');
  }
  return flags;
}

/* Python for the decomp's scripts (see requirements.txt) */
export const PYTHON = '.venv/bin/python3';

/*
 * The audio tools' --matching reproduces the original data layout (padding, quirks).
 * Both decomps use it even for non-matching builds, and sfc's other path is broken for MM.
 */
const AUDIO_TOOL_FLAGS = '--matching';

export type TextHeader = {
  /* Output, relative to the game's build dir */
  out: string;
  /* Source header, relative to the game's source dir */
  src: string;
  /* Extracted header it includes, relative to the extracted dir */
  extracted: string;
  charmap: string;
  msgencArgs: string;
};

export type Game = {
  name: string;
  src: string;
  extracted: string;
  out: string;
  tools: string;

  /* Flags */
  cppflags: string[];
  cflags: string[];
  asflags: string[];
  mmlVersion: string;

  /* Tools, relative to the game's tools dir */
  mkldscript: string;
  msgenc: string;

  /* Extra linker scripts to preprocess and pass to the final link (relative to src) */
  linkerScripts: string[];
  textHeaders: TextHeader[];

  /* Emit the edge turning a texture / blob into a .inc.c */
  texture(n: NinjaWriter, file: string, out: string, fmt: string, u32: boolean): string[];
  blob(n: NinjaWriter, file: string, out: string): void;
  jpeg(n: NinjaWriter, file: string, out: string): void;

  /* Extra C flags for an object (rel is relative to the build dir, without .o) */
  objectFlags(rel: string): string[];
  /* Build a non-C source under src/ or data/ (.s files) */
  assembleSource(n: NinjaWriter, obj: string, src: string, orderOnly: string): void;
  /* Game-specific objects; return true if handled */
  resolveObject?(ctx: ResolveContext, rel: string, obj: string): boolean;
  /* Game-specific generated files every compile must wait for */
  generate?(n: NinjaWriter): string[];
};

export type ResolveContext = {
  n: NinjaWriter;
  game: Game;
  barrier: string;
  cc(obj: string, src: string, extra?: string[]): void;
  /* Compile then partial-link with data_with_rodata.ld */
  ccDataWithRodata(obj: string, src: string, extra?: string[], implicit?: string[]): void;
};

const TEXTURE_FORMATS = new Set(['rgba16', 'rgba32', 'i4', 'i8', 'ia4', 'ia8', 'ia16', 'ci4', 'ci8']);

export function gameElf(game: Game) {
  return join(game.out, `${game.name}.elf`);
}

export function configureGame(n: NinjaWriter, game: Game, codegenOutputs: string[]) {
  const { src: SRC, extracted: EXTRACTED, out: OUT, tools: TOOLS } = game;

  n.newline();
  n.comment(game.name);

  const barrier = `${game.name}_generated`;
  const generated: string[] = [...codegenOutputs];
  const regenDeps: string[] = [];

  /* ---------------------------------------------------------------------- */
  /* Spec                                                                   */
  /* ---------------------------------------------------------------------- */

  regenDeps.push(...walk(join(SRC, 'spec'), () => true));

  const specText = preprocess([...game.cppflags, `-I${SRC}`, join(SRC, 'spec/spec')]).replaceAll('$(BUILD_DIR)', OUT);
  let segments = parseSpec(specText);

  /* The loader is linked separately; games import its symbols */
  segments = segments.filter((s) => s.name !== 'makerom' && s.name !== 'loader');
  const boot = segments.find((s) => s.name === 'boot');
  if (!boot) {
    throw new Error(`${game.name} spec: no boot segment`);
  }
  setSegmentField(boot, 'address', hex(LOADER_RAM_END));

  const spec = join(OUT, 'spec');
  writeIfChanged(spec, serializeSpec(segments));

  const mkldscript = join(TOOLS, game.mkldscript);
  const ldscript = join(OUT, `${game.name}.ld`);
  n.build({ outputs: ldscript, rule: 'tool_in_out', inputs: spec, implicit: mkldscript, vars: { tool: mkldscript, desc: 'MKLDSCRIPT' } });

  const extraLdScripts: string[] = [];
  for (const script of game.linkerScripts) {
    const out = join(OUT, script);
    n.build({ outputs: out, rule: 'cpp', inputs: join(SRC, script), vars: { cppflags: game.cppflags } });
    extraLdScripts.push(out);
  }

  /* ---------------------------------------------------------------------- */
  /* Assets: textures, binary blobs                                         */
  /* ---------------------------------------------------------------------- */

  /* Committed assets take priority over extracted ones */
  const assetRoots = [
    { root: SRC, skip: (d: string) => [join(SRC, 'assets/xml'), join(SRC, 'assets/audio'), join(SRC, 'assets/text')].includes(d) },
    { root: EXTRACTED, skip: (d: string) => d === join(EXTRACTED, 'assets/audio') },
  ];
  for (const { root, skip } of assetRoots) {
    for (const file of walk(join(root, 'assets'), (f) => /\.(png|jpg|bin)$/.test(f), skip)) {
      const rel = file.slice(root.length + 1);
      if (file.endsWith('.png')) {
        const base = rel.slice(0, -'.png'.length);
        const parts = base.split('.');
        const fmt = parts[parts.length - 1];
        if (!TEXTURE_FORMATS.has(fmt)) {
          throw new Error(`Unknown texture format: ${file}`);
        }
        const out = join(OUT, base + '.inc.c');
        if (!n.has(out)) {
          generated.push(...game.texture(n, file, out, fmt, parts[parts.length - 2] === 'u32'));
        }
      } else {
        const out = join(OUT, rel + '.inc.c');
        if (!n.has(out)) {
          (file.endsWith('.jpg') ? game.jpeg : game.blob)(n, file, out);
          generated.push(out);
        }
      }
    }
  }

  /* ---------------------------------------------------------------------- */
  /* Text                                                                   */
  /* ---------------------------------------------------------------------- */

  const msgenc = join(TOOLS, game.msgenc);
  for (const t of game.textHeaders) {
    const out = join(OUT, t.out);
    const charmap = join(SRC, t.charmap);
    n.build({
      outputs: out,
      rule: 'msgenc',
      inputs: join(SRC, t.src),
      implicit: [join(EXTRACTED, t.extracted), charmap, msgenc],
      vars: { cppflags: [...game.cppflags, `-I${EXTRACTED}`], python: PYTHON, tool: msgenc, args: t.msgencArgs, charmap },
    });
    generated.push(out);
  }

  /* ---------------------------------------------------------------------- */
  /* Audio, game-specific generation                                        */
  /* ---------------------------------------------------------------------- */

  const audio = configureAudio(n, game);
  generated.push(...audio.headers);
  if (game.generate) {
    generated.push(...game.generate(n));
  }

  n.phony(barrier, generated);

  /* ---------------------------------------------------------------------- */
  /* Objects referenced by the spec                                         */
  /* ---------------------------------------------------------------------- */

  const dataWithRodata = join(SRC, 'linker_scripts/data_with_rodata.ld');
  const ctx: ResolveContext = {
    n,
    game,
    barrier,
    cc(obj, src, extra = []) {
      const rel = obj.slice(OUT.length + 1, -'.o'.length);
      n.build({ outputs: obj, rule: 'cc', inputs: src, orderOnly: barrier, vars: { cflags: [...game.cflags, ...gccObjectFlags(rel), ...game.objectFlags(rel), ...extra] } });
    },
    ccDataWithRodata(obj, src, extra = [], implicit = []) {
      const rel = obj.slice(OUT.length + 1, -'.o'.length);
      n.build({
        outputs: obj,
        rule: 'cc_ldr',
        inputs: src,
        implicit: [...implicit, dataWithRodata],
        orderOnly: barrier,
        vars: { cflags: [...game.cflags, ...gccObjectFlags(rel), ...game.objectFlags(rel), ...DATA_FLAGS, ...extra], ldscript: dataWithRodata },
      });
    },
  };

  const fado = join(TOOLS, 'fado/fado.elf');
  const objects: string[] = [];
  for (const seg of segments) {
    const includes = segmentIncludes(seg);
    for (const obj of includes) {
      objects.push(obj);
      if (n.has(obj)) {
        continue;
      }
      if (!obj.startsWith(OUT + '/')) {
        throw new Error(`${game.name} spec: object outside of the build dir: ${obj}`);
      }
      const rel = obj.slice(OUT.length + 1, -'.o'.length);

      if (game.resolveObject && game.resolveObject(ctx, rel, obj)) {
        continue;
      }

      if (rel.endsWith('_reloc')) {
        /* Overlay relocations, computed from the overlay's other objects */
        const ovl = rel.split('/').pop()!.slice(0, -'_reloc'.length);
        n.build({ outputs: obj, rule: 'fado', inputs: includes.filter((o) => o !== obj), implicit: fado, vars: { tool: fado, ovl, asflags: game.asflags } });
      } else if (rel === 'src/audio/session_init' || rel.startsWith('src/audio/tables/')) {
        /* -I. : the generated audio tables include headers by their build/<game>/... path */
        const extra = ['-I.', ...(rel.endsWith('sequence_table') ? [`-I${SRC}/include/tables`] : [])];
        ctx.ccDataWithRodata(obj, join(SRC, rel + '.c'), extra, audio.tableHeaders);
      } else if (rel.startsWith('src/z64/')) {
        /* Shared combo code, compiled with this game's headers */
        ctx.cc(obj, join('src/z64', rel.slice('src/z64/'.length) + '.c'));
      } else if (rel.startsWith('src/') || rel.startsWith('data/') || rel.startsWith('asm/')) {
        if (exists(join(SRC, rel + '.c'))) {
          ctx.cc(obj, join(SRC, rel + '.c'));
        } else if (exists(join(SRC, rel + '.s'))) {
          game.assembleSource(n, obj, join(SRC, rel + '.s'), barrier);
        } else {
          throw new Error(`${game.name}: no source for ${obj}`);
        }
      } else if (rel.startsWith('baserom/')) {
        n.build({ outputs: obj, rule: 'bin_obj', inputs: join(EXTRACTED, rel) });
      } else if (rel.startsWith('assets/audio/')) {
        throw new Error(`${game.name}: unhandled audio object ${obj}`);
      } else if (rel.startsWith('assets/')) {
        const src = [join(SRC, rel + '.c'), join(EXTRACTED, rel + '.c')].find(exists);
        if (!src) {
          throw new Error(`${game.name}: no source for ${obj}`);
        }
        ctx.cc(obj, src, DATA_FLAGS);
      } else {
        throw new Error(`${game.name}: don't know how to build ${obj}`);
      }
    }
  }

  /* ---------------------------------------------------------------------- */
  /* Link                                                                   */
  /* ---------------------------------------------------------------------- */

  const elf = gameElf(game);
  const map = join(OUT, `${game.name}.map`);
  n.build({
    outputs: elf,
    implicitOutputs: map,
    rule: 'ld',
    implicit: [...objects, ldscript, ...extraLdScripts, LOADER_SYMS],
    vars: {
      ldscript,
      map,
      ldflags: [...extraLdScripts.flatMap((s) => ['-T', s]), '-T', LOADER_SYMS, '--no-check-sections', '--accept-unknown-input-arch', '--emit-relocs'],
    },
  });

  /* Outputs consumed by the generator: flat ROM image + file list */
  const dist = [join('dist', `${game.name}.z64`), join('dist', `${game.name}.json`)];
  n.build({ outputs: dist[0], rule: 'objcopy_binary', inputs: elf });
  n.build({ outputs: dist[1], rule: 'spec2fs', inputs: elf, implicit: [spec, 'spec2fs.ts'], vars: { spec } });

  return { elf, dist, regenDeps };
}

/* -------------------------------------------------------------------------- */
/* Audio pipeline: samples -> samplebanks / soundfonts -> sequences -> tables  */
/* -------------------------------------------------------------------------- */

function configureAudio(n: NinjaWriter, game: Game) {
  const { src: SRC, extracted: EXTRACTED, out: OUT, tools: TOOLS } = game;
  const AUDIO_OUT = join(OUT, 'assets/audio');
  const roots = [SRC, EXTRACTED];
  const audioFiles = (sub: string, ext: string) =>
    roots.flatMap((root) => walk(join(root, 'assets/audio', sub), (f) => f.endsWith(ext)).map((file) => ({ file, rel: file.slice(join(root, 'assets/audio', sub).length + 1) })));

  /* Samples, plus raw sample blobs (MM) that the samplebanks reference */
  const samples: string[] = [];
  const sampleconv = join(TOOLS, 'audio/sampleconv/sampleconv');
  for (const { file, rel } of audioFiles('samples', '.wav')) {
    const out = join(AUDIO_OUT, 'samples', rel.replace(/\.wav$/, '.aifc'));
    if (!n.has(out)) {
      n.build({ outputs: out, rule: 'sampleconv', inputs: file, implicit: sampleconv, vars: { tool: sampleconv, mode: rel.endsWith('.half.wav') ? 'vadpcm-half' : 'vadpcm' } });
      samples.push(out);
    }
  }
  for (const { file, rel } of audioFiles('samples', '.bin')) {
    const out = join(AUDIO_OUT, 'samples', rel);
    if (!n.has(out)) {
      n.build({ outputs: out, rule: 'copy', inputs: file });
      samples.push(out);
    }
  }

  /* Samplebanks */
  const sbc = join(TOOLS, 'audio/sbc');
  const sbXmls: string[] = [];
  for (const { file, rel } of audioFiles('samplebanks', '.xml')) {
    const xml = join(AUDIO_OUT, 'samplebanks', rel);
    const base = xml.slice(0, -'.xml'.length);
    n.build({ outputs: xml, rule: 'subst_build_dir', inputs: file, vars: { builddir_game: OUT } });
    n.build({ outputs: base + '.s', rule: 'sbc', inputs: xml, implicit: [...samples, sbc], vars: { tool: sbc, flags: AUDIO_TOOL_FLAGS } });
    n.build({ outputs: base + '.o', rule: 'as', inputs: base + '.s', vars: { asflags: game.asflags } });
    sbXmls.push(xml);
  }

  /* Soundfonts */
  const sfc = join(TOOLS, 'audio/sfc');
  const sfpatch = join(TOOLS, 'audio/sfpatch');
  const sfXmls: string[] = [];
  const sfHeaders: string[] = [];
  const sfObjs: string[] = [];
  for (const { file, rel } of audioFiles('soundfonts', '.xml')) {
    const xml = join(AUDIO_OUT, 'soundfonts', rel);
    const base = xml.slice(0, -'.xml'.length);
    n.build({ outputs: xml, rule: 'subst_build_dir', inputs: file, vars: { builddir_game: OUT } });
    n.build({
      outputs: base + '.c',
      implicitOutputs: [base + '.h', base + '.name'],
      rule: 'sfc',
      inputs: xml,
      implicit: [...sbXmls, ...samples, sfc],
      vars: { tool: sfc, flags: AUDIO_TOOL_FLAGS, out_c: base + '.c', out_h: base + '.h', out_name: base + '.name' },
    });
    n.build({
      outputs: base + '.o',
      rule: 'soundfont_obj',
      inputs: base + '.c',
      implicit: [base + '.name', base + '.h', sfpatch],
      vars: {
        cflags: [...game.cflags, ...DATA_FLAGS, `-I${SRC}/include/audio`],
        ldscript: join(SRC, 'linker_scripts/soundfont.ld'),
        sfpatch,
        name: base + '.name',
      },
    });
    sfXmls.push(xml);
    sfHeaders.push(base + '.h');
    sfObjs.push(base + '.o');
  }

  /* Sequences */
  const sequenceTable = join(SRC, 'include/tables/sequence_table.h');
  const seqObjs: string[] = [];
  for (const { file, rel } of audioFiles('sequences', '.seq')) {
    const out = join(AUDIO_OUT, 'sequences', rel.replace(/\.seq$/, '.o'));
    if (n.has(out)) {
      continue;
    }
    const dir = file.slice(0, file.lastIndexOf('/'));
    n.build({
      outputs: out,
      rule: 'seq',
      inputs: file,
      implicit: [join(SRC, 'include/audio/aseq.h'), sequenceTable],
      orderOnly: sfHeaders,
      vars: {
        seqflags: ['-D_LANGUAGE_ASEQ', `-DMML_VERSION=${game.mmlVersion}`, ...game.cppflags.filter((f) => f.startsWith('-D')), '-I', join(SRC, 'include'), '-I', join(SRC, 'include/audio'), '-I', join(SRC, 'include/tables/sfx'), '-I', join(AUDIO_OUT, 'soundfonts')],
        asflags: [...game.asflags, '-I', join(AUDIO_OUT, 'soundfonts'), '-I', join(SRC, 'include/audio'), '-I', dir],
      },
    });
    seqObjs.push(out);
  }

  /* Tables */
  const atblgen = join(TOOLS, 'audio/atblgen');
  const sbTable = join(AUDIO_OUT, 'samplebank_table.h');
  n.build({ outputs: sbTable, rule: 'tool_out_in', inputs: sbXmls, implicit: atblgen, vars: { tool: atblgen, flags: '--banks', desc: 'ATBLGEN' } });
  const sfTable = join(AUDIO_OUT, 'soundfont_table.h');
  n.build({ outputs: sfTable, rule: 'tool_out_in', inputs: sfXmls, implicit: [...sbXmls, atblgen], vars: { tool: atblgen, flags: '--fonts', desc: 'ATBLGEN' } });

  const seqOrder = join(AUDIO_OUT, 'sequence_order.in');
  n.build({
    outputs: seqOrder,
    rule: 'cpp',
    inputs: sequenceTable,
    vars: { cppflags: [...game.cppflags, "'-DDEFINE_SEQUENCE_PTR(name,seqId,_2,_3,_4)=*(name,seqId)'", "'-DDEFINE_SEQUENCE(name,seqId,_2,_3,_4)=(name,seqId)'"] },
  });
  const seqFontTable = join(AUDIO_OUT, 'sequence_font_table');
  n.build({ outputs: seqFontTable + '.s', rule: 'tool_out_in', inputs: [seqOrder, ...seqObjs], implicit: atblgen, vars: { tool: atblgen, flags: '--sequences', desc: 'ATBLGEN' } });
  n.build({ outputs: seqFontTable + '.o', rule: 'as', inputs: seqFontTable + '.s', vars: { asflags: game.asflags } });

  const afileSizes = join(TOOLS, 'audio/afile_sizes');
  const sfSizes = join(AUDIO_OUT, 'soundfont_sizes.h');
  n.build({ outputs: sfSizes, rule: 'tool_out_in', inputs: sfObjs, implicit: afileSizes, vars: { tool: afileSizes, mid: 'NUM_SOUNDFONTS SOUNDFONT_SIZES .rodata', desc: 'AFILE_SIZES' } });
  const seqSizes = join(AUDIO_OUT, 'sequence_sizes.h');
  n.build({ outputs: seqSizes, rule: 'tool_out_in', inputs: seqObjs, implicit: afileSizes, vars: { tool: afileSizes, mid: 'NUM_SEQUENCES SEQUENCE_SIZES .data', desc: 'AFILE_SIZES' } });

  /* Padding that doesn't belong to any soundfont (OoT) */
  n.build({ outputs: join(AUDIO_OUT, 'audiobank_padding.o'), rule: 'as_text', vars: { text: '.section .rodata; .fill 0x20', asflags: game.asflags } });

  return {
    /* Headers any C file may include */
    headers: sfHeaders,
    /* Headers needed by src/audio/tables/* and session_init */
    tableHeaders: [sbTable, sfTable, sfSizes, seqSizes, ...sfHeaders, sequenceTable],
  };
}
