/* Linking and ELF/binary conversions */
import { list, type NinjaWriter, type Paths, type Rule } from '../ninja.ts';

const LD: Rule = {
  name: 'ld',
  command: '${cross}ld $ldflags -T $ldscript -Map $map -o $out $in',
  description: 'LD $out',
};

/* Objects -> linked ELF (+ map file) */
export function link(n: NinjaWriter, args: { out: string; map: string; ldscript: string; flags?: string[]; inputs?: Paths; implicit?: Paths }) {
  n.build({
    rule: LD,
    outputs: args.out,
    implicitOutputs: args.map,
    inputs: args.inputs,
    implicit: [...list(args.implicit), args.ldscript],
    vars: { ldscript: args.ldscript, map: args.map, ldflags: args.flags ?? [] },
  });
}

const LD_PARTIAL: Rule = {
  name: 'ld_r',
  command: '${cross}ld -r $ldflags -o $out $in',
  description: 'LD $out',
};

/* Objects -> one relocatable object */
export function partialLink(n: NinjaWriter, args: { out: string; inputs: string[]; flags: string[]; implicit?: Paths }) {
  n.build({ rule: LD_PARTIAL, outputs: args.out, inputs: args.inputs, implicit: args.implicit, vars: { ldflags: args.flags } });
}

const ELF_TO_BINARY: Rule = {
  name: 'elf_to_binary',
  command: '${cross}objcopy --gap-fill=0x00 -O binary $flags $in $out',
  description: 'OBJCOPY $out',
};

/* ELF -> flat image, laid out by load address (optionally only some sections) */
export function elfToBinary(n: NinjaWriter, args: { out: string; elf: string; sections?: string[] }) {
  const flags = (args.sections ?? []).map((s) => `-j ${s}`);
  n.build({ rule: ELF_TO_BINARY, outputs: args.out, inputs: args.elf, vars: { flags } });
}

const BINARY_TO_OBJECT: Rule = {
  name: 'binary_to_object',
  command: '${cross}objcopy -I binary -O elf32-big $in $out',
  description: 'OBJCOPY $out',
};

/* Raw file -> object containing it as .data */
export function binaryToObject(n: NinjaWriter, args: { out: string; src: string }) {
  n.build({ rule: BINARY_TO_OBJECT, outputs: args.out, inputs: args.src });
}

/*
 * Used instead of --just-symbols: a 64-bit MIPS ld sign-extends ELF32 addresses
 * read that way, which breaks jal range checks against addresses that come from
 * linker scripts.
 */
const EXPORT_SYMBOLS: Rule = {
  name: 'export_symbols',
  command: "${cross}nm -g --defined-only $in | awk '{ print $$3 \" = 0x\" $$1 \";\" }' > $out",
  description: 'SYMS $out',
};

/* ELF -> linker script defining its global symbols (NAME = 0xADDR;) */
export function exportSymbols(n: NinjaWriter, args: { out: string; elf: string }) {
  n.build({ rule: EXPORT_SYMBOLS, outputs: args.out, inputs: args.elf });
}
