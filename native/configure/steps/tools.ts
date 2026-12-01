/* Other tools: file utilities, decomp build tools, and our own scripts */
import type { NinjaWriter, Paths, Rule } from '../ninja.ts';

const COPY: Rule = {
  name: 'copy',
  command: 'cp $in $out',
  description: 'COPY $out',
};

export function copy(n: NinjaWriter, args: { out: string; src: string }) {
  n.build({ rule: COPY, outputs: args.out, inputs: args.src });
}

const SUBST_BUILD_DIR: Rule = {
  name: 'subst_build_dir',
  command: "sed -e 's|$$(BUILD_DIR)|$build_dir|g' $in > $out",
  description: 'GEN $out',
};

/* Copy a file, replacing the decomp's $(BUILD_DIR) placeholder with our build dir */
export function substBuildDir(n: NinjaWriter, args: { out: string; src: string; buildDir: string }) {
  n.build({ rule: SUBST_BUILD_DIR, outputs: args.out, inputs: args.src, vars: { build_dir: args.buildDir } });
}

const MKLDSCRIPT: Rule = {
  name: 'mkldscript',
  command: '$tool $in $out',
  description: 'MKLDSCRIPT $out',
};

/* Preprocessed spec -> linker script */
export function mkldscript(n: NinjaWriter, args: { tool: string; out: string; spec: string }) {
  n.build({ rule: MKLDSCRIPT, outputs: args.out, inputs: args.spec, implicit: args.tool, vars: { tool: args.tool } });
}

const FADO: Rule = {
  name: 'fado',
  command: '$tool $in -n $overlay -o $out.s && ${cross}as $asflags $out.s -o $out',
  description: 'RELOC $out',
};

/* An overlay's objects -> its relocation table object */
export function fado(n: NinjaWriter, args: { tool: string; out: string; overlay: string; objects: string[]; asflags: string[] }) {
  n.build({ rule: FADO, outputs: args.out, inputs: args.objects, implicit: args.tool, vars: { tool: args.tool, overlay: args.overlay, asflags: args.asflags } });
}

const PYTHON_SCRIPT: Rule = {
  name: 'python_script',
  command: '$python $script -o $out $in',
  description: '$desc $out',
};

/* Run a decomp python script with the `script -o out in` convention */
export function pythonScript(n: NinjaWriter, args: { python: string; script: string; out: string; src: string; desc: string }) {
  n.build({ rule: PYTHON_SCRIPT, outputs: args.out, inputs: args.src, implicit: args.script, vars: { python: args.python, script: args.script, desc: args.desc } });
}

const MAKEYAR: Rule = {
  name: 'makeyar',
  command: '$python $script $in $out $symbols',
  description: 'YAR $out',
};

/* MM archives: object -> compressed archive + object holding the symbols of its files */
export function makeyar(n: NinjaWriter, args: { python: string; script: string; out: string; symbols: string; object: string }) {
  n.build({
    rule: MAKEYAR,
    outputs: args.out,
    implicitOutputs: args.symbols,
    inputs: args.object,
    implicit: args.script,
    vars: { python: args.python, script: args.script, symbols: args.symbols },
  });
}

const SPEC2FS: Rule = {
  name: 'spec2fs',
  command: 'node spec2fs.ts $spec $in $out',
  description: 'SPEC2FS $out',
};

/* Game ELF + spec -> file list consumed by the generator */
export function spec2fs(n: NinjaWriter, args: { out: string; elf: string; spec: string }) {
  n.build({ rule: SPEC2FS, outputs: args.out, inputs: args.elf, implicit: [args.spec, 'spec2fs.ts'], vars: { spec: args.spec } });
}

/* Writes its outputs only when they change, hence restat */
const CODEGEN: Rule = {
  name: 'codegen',
  command: 'node codegen.ts $data_dir',
  description: 'CODEGEN',
  restat: true,
};

/* Headers generated from @ootmm/data's JSON */
export function codegen(n: NinjaWriter, args: { outputs: string[]; dataDir: string; implicit: Paths }) {
  n.build({ rule: CODEGEN, outputs: args.outputs, implicit: args.implicit, vars: { data_dir: args.dataDir } });
}

const CONFIGURE: Rule = {
  name: 'configure',
  command: 'node configure.ts $configure_args',
  description: 'CONFIGURE',
  generator: true,
};

/* Re-run configure.ts when anything it read changes */
export function regenerate(n: NinjaWriter, args: { configureArgs: string[]; implicit: string[] }) {
  n.build({ rule: CONFIGURE, outputs: 'build.ninja', implicit: args.implicit, vars: { configure_args: args.configureArgs } });
}
