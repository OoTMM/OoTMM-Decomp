/* The decomps' audio tools */
import { list, type NinjaWriter, type Paths, type Rule } from '../ninja.ts';

const SAMPLECONV: Rule = {
  name: 'sampleconv',
  command: '$tool $mode $in $out',
  description: 'SAMPLE $out',
};

/* .wav -> .aifc (VADPCM) */
export function sampleconv(n: NinjaWriter, args: { tool: string; out: string; src: string; half: boolean }) {
  n.build({ rule: SAMPLECONV, outputs: args.out, inputs: args.src, implicit: args.tool, vars: { tool: args.tool, mode: args.half ? 'vadpcm-half' : 'vadpcm' } });
}

const SBC: Rule = {
  name: 'sbc',
  command: '$tool $flags $in $out',
  description: 'SAMPLEBANK $out',
};

/* Samplebank .xml -> .s */
export function sbc(n: NinjaWriter, args: { tool: string; flags: string; out: string; xml: string; implicit: Paths }) {
  n.build({ rule: SBC, outputs: args.out, inputs: args.xml, implicit: [...list(args.implicit), args.tool], vars: { tool: args.tool, flags: args.flags } });
}

const SFC: Rule = {
  name: 'sfc',
  command: '$tool $flags $in $out_c $out_h $out_name',
  description: 'SOUNDFONT $out_c',
};

/* Soundfont .xml -> .c + .h + .name (its symbolic name) */
export function sfc(n: NinjaWriter, args: { tool: string; flags: string; xml: string; base: string; implicit: Paths }) {
  const [c, h, name] = [args.base + '.c', args.base + '.h', args.base + '.name'];
  n.build({
    rule: SFC,
    outputs: c,
    implicitOutputs: [h, name],
    inputs: args.xml,
    implicit: [...list(args.implicit), args.tool],
    vars: { tool: args.tool, flags: args.flags, out_c: c, out_h: h, out_name: name },
  });
}

/*
 * Compile, partial-link into .rodata, make defined symbols absolute (so they stay
 * file-relative offsets), then add <Name>_Start / <Name>_Size symbols and a
 * .note.name section with the soundfont's symbolic name.
 */
const SOUNDFONT_OBJECT: Rule = {
  name: 'soundfont_object',
  command: [
    '${cross}gcc -MMD -MF $out.d -MT $out $cflags -c $in -o $out.tmp',
    '${cross}ld -r -T $ldscript $out.tmp -o $out.tmp2',
    '$sfpatch $out.tmp2 $out.tmp2',
    '${cross}objcopy --add-symbol $$(tr -d "\\0" < $name)_Start=.rodata:0,global --redefine-sym __LEN__=$$(tr -d "\\0" < $name)_Size --add-section .note.name=$name $out.tmp2 $out',
    'rm -f $out.tmp $out.tmp2',
  ].join(' && '),
  description: 'CC $out',
  depfile: '$out.d',
  deps: 'gcc',
};

/* Soundfont .c -> object */
export function soundfontObject(n: NinjaWriter, args: { out: string; base: string; cflags: string[]; ldscript: string; sfpatch: string }) {
  const name = args.base + '.name';
  n.build({
    rule: SOUNDFONT_OBJECT,
    outputs: args.out,
    inputs: args.base + '.c',
    implicit: [name, args.base + '.h', args.sfpatch, args.ldscript],
    vars: { cflags: args.cflags, ldscript: args.ldscript, sfpatch: args.sfpatch, name },
  });
}

const SEQUENCE: Rule = {
  name: 'sequence',
  command: '${cross}gcc -E -x assembler-with-cpp -fno-dollars-in-identifiers $seqflags -MD -MF $out.d -MT $out $in -o $out.s && ${cross}as $asflags $out.s -o $out',
  description: 'SEQ $out',
  depfile: '$out.d',
  deps: 'gcc',
};

/* Sequence .seq -> cpp -> object */
export function sequence(n: NinjaWriter, args: { out: string; src: string; seqflags: string[]; asflags: string[]; implicit: Paths; orderOnly: Paths }) {
  n.build({ rule: SEQUENCE, outputs: args.out, inputs: args.src, implicit: args.implicit, orderOnly: args.orderOnly, vars: { seqflags: args.seqflags, asflags: args.asflags } });
}

const ATBLGEN: Rule = {
  name: 'atblgen',
  command: '$tool $mode $out $in',
  description: 'ATBLGEN $out',
};

/* Audio tables: samplebank / soundfont headers, sequence-font table */
export function atblgen(n: NinjaWriter, args: { tool: string; mode: '--banks' | '--fonts' | '--sequences'; out: string; inputs: string[]; implicit?: Paths }) {
  n.build({ rule: ATBLGEN, outputs: args.out, inputs: args.inputs, implicit: [...list(args.implicit), args.tool], vars: { tool: args.tool, mode: args.mode } });
}

const AFILE_SIZES: Rule = {
  name: 'afile_sizes',
  command: '$tool $out $names $in',
  description: 'AFILE_SIZES $out',
};

/* Header with the count and sizes of audio files (one section of each object) */
export function afileSizes(n: NinjaWriter, args: { tool: string; out: string; inputs: string[]; countName: string; sizesName: string; section: string }) {
  n.build({ rule: AFILE_SIZES, outputs: args.out, inputs: args.inputs, implicit: args.tool, vars: { tool: args.tool, names: [args.countName, args.sizesName, args.section] } });
}
