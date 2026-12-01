/*
 * Audio pipeline:
 *   samples (.wav -> .aifc)
 *   -> samplebanks (.xml -> .s -> .o) and soundfonts (.xml -> .c/.h -> .o)
 *   -> sequences (.seq -> .o, using the soundfont headers)
 *   -> tables (headers and objects describing all of the above)
 */
import type { NinjaWriter } from '../ninja.ts';
import { join, walk } from '../util.ts';
import { DATA_FLAGS } from '../flags.ts';
import { assemble, assembleText, preprocess } from '../steps/compile.ts';
import { copy, substBuildDir } from '../steps/tools.ts';
import { afileSizes, atblgen, sampleconv, sbc, sequence, sfc, soundfontObject } from '../steps/audio.ts';
import type { Game } from './types.ts';

/*
 * The audio tools' --matching reproduces the original data layout (padding, quirks).
 * Both decomps use it even for non-matching builds, and sfc's other path is broken for MM.
 */
const AUDIO_TOOL_FLAGS = '--matching';

export function configureAudio(n: NinjaWriter, game: Game) {
  const tool = (name: string) => join(game.tools, 'audio', name);
  const out = join(game.out, 'assets/audio');

  /* Audio source files of a kind, committed ones first: { src, rel } */
  const sources = (kind: string, ext: string) =>
    [game.src, game.extracted].flatMap((root) => {
      const dir = join(root, 'assets/audio', kind);
      return walk(dir, (f) => f.endsWith(ext)).map((src) => ({ src, rel: src.slice(dir.length + 1) }));
    });

  /* Samples, plus raw sample blobs (MM) that samplebanks reference directly */
  const samples: string[] = [];
  for (const { src, rel } of sources('samples', '.wav')) {
    const aifc = join(out, 'samples', rel.replace(/\.wav$/, '.aifc'));
    if (!n.has(aifc)) {
      sampleconv(n, { tool: tool('sampleconv/sampleconv'), out: aifc, src, half: rel.endsWith('.half.wav') });
      samples.push(aifc);
    }
  }
  for (const { src, rel } of sources('samples', '.bin')) {
    const blob = join(out, 'samples', rel);
    if (!n.has(blob)) {
      copy(n, { out: blob, src });
      samples.push(blob);
    }
  }

  /* Samplebanks */
  const samplebankXmls: string[] = [];
  for (const { src, rel } of sources('samplebanks', '.xml')) {
    const xml = join(out, 'samplebanks', rel);
    const base = xml.slice(0, -'.xml'.length);
    substBuildDir(n, { out: xml, src, buildDir: game.out });
    sbc(n, { tool: tool('sbc'), flags: AUDIO_TOOL_FLAGS, out: base + '.s', xml, implicit: samples });
    assemble(n, { out: base + '.o', src: base + '.s', asflags: game.flags.as });
    samplebankXmls.push(xml);
  }

  /* Soundfonts */
  const soundfontXmls: string[] = [];
  const soundfontHeaders: string[] = [];
  const soundfontObjects: string[] = [];
  for (const { src, rel } of sources('soundfonts', '.xml')) {
    const xml = join(out, 'soundfonts', rel);
    const base = xml.slice(0, -'.xml'.length);
    substBuildDir(n, { out: xml, src, buildDir: game.out });
    sfc(n, { tool: tool('sfc'), flags: AUDIO_TOOL_FLAGS, xml, base, implicit: [...samplebankXmls, ...samples] });
    soundfontObject(n, {
      out: base + '.o',
      base,
      cflags: [...game.flags.c, ...DATA_FLAGS, `-I${game.src}/include/audio`],
      ldscript: join(game.src, 'linker_scripts/soundfont.ld'),
      sfpatch: tool('sfpatch'),
    });
    soundfontXmls.push(xml);
    soundfontHeaders.push(base + '.h');
    soundfontObjects.push(base + '.o');
  }

  /* Sequences */
  const sequenceTable = join(game.src, 'include/tables/sequence_table.h');
  const sequenceObjects: string[] = [];
  for (const { src, rel } of sources('sequences', '.seq')) {
    const obj = join(out, 'sequences', rel.replace(/\.seq$/, '.o'));
    if (n.has(obj)) {
      continue;
    }
    sequence(n, {
      out: obj,
      src,
      seqflags: [
        '-D_LANGUAGE_ASEQ',
        `-DMML_VERSION=${game.mmlVersion}`,
        ...game.flags.cpp.filter((f) => f.startsWith('-D')),
        '-I', join(game.src, 'include'),
        '-I', join(game.src, 'include/audio'),
        '-I', join(game.src, 'include/tables/sfx'),
        '-I', join(out, 'soundfonts'),
      ],
      asflags: [...game.flags.as, '-I', join(out, 'soundfonts'), '-I', join(game.src, 'include/audio'), '-I', src.slice(0, src.lastIndexOf('/'))],
      implicit: [join(game.src, 'include/audio/aseq.h'), sequenceTable],
      orderOnly: soundfontHeaders,
    });
    sequenceObjects.push(obj);
  }

  /* Tables */
  const samplebankTable = join(out, 'samplebank_table.h');
  atblgen(n, { tool: tool('atblgen'), mode: '--banks', out: samplebankTable, inputs: samplebankXmls });

  const soundfontTable = join(out, 'soundfont_table.h');
  atblgen(n, { tool: tool('atblgen'), mode: '--fonts', out: soundfontTable, inputs: soundfontXmls, implicit: samplebankXmls });

  const sequenceOrder = join(out, 'sequence_order.in');
  preprocess(n, {
    out: sequenceOrder,
    src: sequenceTable,
    cppflags: [...game.flags.cpp, "'-DDEFINE_SEQUENCE_PTR(name,seqId,_2,_3,_4)=*(name,seqId)'", "'-DDEFINE_SEQUENCE(name,seqId,_2,_3,_4)=(name,seqId)'"],
  });
  const sequenceFontTable = join(out, 'sequence_font_table');
  atblgen(n, { tool: tool('atblgen'), mode: '--sequences', out: sequenceFontTable + '.s', inputs: [sequenceOrder, ...sequenceObjects] });
  assemble(n, { out: sequenceFontTable + '.o', src: sequenceFontTable + '.s', asflags: game.flags.as });

  const soundfontSizes = join(out, 'soundfont_sizes.h');
  afileSizes(n, { tool: tool('afile_sizes'), out: soundfontSizes, inputs: soundfontObjects, countName: 'NUM_SOUNDFONTS', sizesName: 'SOUNDFONT_SIZES', section: '.rodata' });
  const sequenceSizes = join(out, 'sequence_sizes.h');
  afileSizes(n, { tool: tool('afile_sizes'), out: sequenceSizes, inputs: sequenceObjects, countName: 'NUM_SEQUENCES', sizesName: 'SEQUENCE_SIZES', section: '.data' });

  /* Padding that doesn't belong to any soundfont (OoT) */
  assembleText(n, { out: join(out, 'audiobank_padding.o'), text: '.section .rodata; .fill 0x20', asflags: game.flags.as });

  return {
    /* Headers any C file may include */
    headers: soundfontHeaders,
    /* Headers the audio tables (src/audio/tables/*, session_init) include */
    tableHeaders: [samplebankTable, soundfontTable, soundfontSizes, sequenceSizes, ...soundfontHeaders, sequenceTable],
  };
}
