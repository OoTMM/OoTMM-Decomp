import { NinjaWriter } from './ninja.ts';

/*
 * Rules shared by every part of the build. Anything tool-specific is passed in
 * through edge variables ($tool, $cflags, ...) so the same rule serves both games.
 */
export function writeRules(n: NinjaWriter) {
  /* C (and .S) compilation. -MT $out keeps depfiles valid for multi-step commands */
  n.rule('cc', {
    command: '${cross}gcc -MMD -MF $out.d -MT $out $cflags -c $in -o $out',
    depfile: '$out.d',
    deps: 'gcc',
    description: 'CC $out',
  });
  n.rule('ccas', {
    command: '${cross}gcc -x assembler-with-cpp -MMD -MF $out.d -MT $out $cflags -c $in -o $out',
    depfile: '$out.d',
    deps: 'gcc',
    description: 'AS $out',
  });
  /* Compile, then partial-link with a linker script (moves .data into .rodata, etc.) */
  n.rule('cc_ldr', {
    command: '${cross}gcc -MMD -MF $out.d -MT $out $cflags -c $in -o $out.tmp && ${cross}ld -r -T $ldscript -o $out $out.tmp && rm -f $out.tmp',
    depfile: '$out.d',
    deps: 'gcc',
    description: 'CC $out',
  });
  /* cpp | as, for files that use C preprocessor syntax but must be assembled by plain as */
  n.rule('cpp_as', {
    command: '${cross}gcc -E $cppflags -MMD -MF $out.d -MT $out $in | ${cross}as $asflags -o $out',
    depfile: '$out.d',
    deps: 'gcc',
    description: 'AS $out',
  });
  n.rule('as', {
    command: '${cross}as $asflags $in -o $out',
    description: 'AS $out',
  });
  n.rule('as_text', {
    command: 'echo "$text" | ${cross}as $asflags -o $out',
    description: 'AS $out',
  });
  n.rule('bin_obj', {
    command: '${cross}objcopy -I binary -O elf32-big $in $out',
    description: 'OBJCOPY $out',
  });
  /* ELF -> flat image laid out by load address */
  n.rule('objcopy_binary', {
    command: '${cross}objcopy --gap-fill=0x00 -O binary $flags $in $out',
    description: 'OBJCOPY $out',
  });
  /* Game ELF + spec -> file list consumed by the generator */
  n.rule('spec2fs', {
    command: 'node spec2fs.ts $spec $in $out',
    description: 'SPEC2FS $out',
  });
  n.rule('ld_r', {
    command: '${cross}ld -r $ldflags -o $out $in',
    description: 'LD $out',
  });
  n.rule('ld', {
    command: '${cross}ld $ldflags -T $ldscript -Map $map -o $out $in',
    description: 'LD $out',
  });
  /*
   * Export an ELF's global symbols as a linker script (NAME = 0xADDR;).
   * Used instead of --just-symbols: a 64-bit MIPS ld sign-extends ELF32
   * addresses read that way, which breaks jal range checks against
   * addresses that come from linker scripts.
   */
  n.rule('syms_ld', {
    command: "${cross}nm -g --defined-only $in | awk '{ print $$3 \" = 0x\" $$1 \";\" }' > $out",
    description: 'SYMS $out',
  });
  n.rule('cpp', {
    command: '${cross}gcc -E $cppflags $in -o $out',
    description: 'CPP $out',
  });

  /*
   * Generic "run a tool" rules. $in/$out can't be used inside edge variables,
   * so the argument order lives in the rule: tool <flags> out <mid> in...
   */
  n.rule('tool_out_in', {
    command: '$tool $flags $out $mid $in',
    description: '$desc $out',
  });
  n.rule('tool_in_out', {
    command: '$tool $flags $in $out',
    description: '$desc $out',
  });
  n.rule('subst_build_dir', {
    command: "sed -e 's|$$(BUILD_DIR)|$builddir_game|g' $in > $out",
    description: 'GEN $out',
  });

  /* Assets */
  n.rule('texconv', {
    command: '$tool $fmt "$u32" $in $out $pal',
    description: 'TEX $out',
  });
  n.rule('bin2c', {
    command: '$tool -t 1 $in $out',
    description: 'BIN2C $out',
  });
  n.rule('msgenc', {
    command: '${cross}gcc -E $cppflags $in | $python $tool $args --charmap $charmap - $out',
    description: 'MSGENC $out',
  });
  n.rule('zapd', {
    command: '$tool $mode -eh $args -i $in -o $out',
    description: 'ZAPD $out',
  });
  n.rule('copy', {
    command: 'cp $in $out',
    description: 'COPY $out',
  });

  /* Python scripts: script <flags> out in */
  n.rule('py_out_in', {
    command: '$python $tool $flags $out $in',
    description: '$desc $out',
  });
  /* MM archives: object -> compressed archive + symbols object */
  n.rule('makeyar', {
    command: '$python $tool $in $out $symbols',
    description: 'YAR $out',
  });

  /* Overlay relocations */
  n.rule('fado', {
    command: '$tool $in -n $ovl -o $out.s && ${cross}as $asflags $out.s -o $out',
    description: 'RELOC $out',
  });

  /* Audio */
  n.rule('sampleconv', {
    command: '$tool $mode $in $out',
    description: 'SAMPLE $out',
  });
  n.rule('sbc', {
    command: '$tool $flags $in $out',
    description: 'SAMPLEBANK $out',
  });
  n.rule('sfc', {
    command: '$tool $flags $in $out_c $out_h $out_name',
    description: 'SOUNDFONT $out_c',
  });
  n.rule('soundfont_obj', {
    command: [
      '${cross}gcc -MMD -MF $out.d -MT $out $cflags -c $in -o $out.tmp',
      '${cross}ld -r -T $ldscript $out.tmp -o $out.tmp2',
      '$sfpatch $out.tmp2 $out.tmp2',
      '${cross}objcopy --add-symbol $$(tr -d "\\0" < $name)_Start=.rodata:0,global --redefine-sym __LEN__=$$(tr -d "\\0" < $name)_Size --add-section .note.name=$name $out.tmp2 $out',
      'rm -f $out.tmp $out.tmp2',
    ].join(' && '),
    depfile: '$out.d',
    deps: 'gcc',
    description: 'CC $out',
  });
  n.rule('seq', {
    command: '${cross}gcc -E -x assembler-with-cpp -fno-dollars-in-identifiers $seqflags -MD -MF $out.d -MT $out $in -o $out.s && ${cross}as $asflags $out.s -o $out',
    depfile: '$out.d',
    deps: 'gcc',
    description: 'SEQ $out',
  });

  /* TS codegen (writes only on change, hence restat) */
  n.rule('codegen', {
    command: 'pnpm exec tsx codegen.ts',
    restat: '1',
    description: 'CODEGEN',
  });

  /* Self-regeneration */
  n.rule('configure', {
    command: 'node configure.ts',
    generator: '1',
    description: 'CONFIGURE',
  });
}
