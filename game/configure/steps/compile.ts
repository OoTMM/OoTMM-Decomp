/* Compiling, assembling and preprocessing */
import { list, type NinjaWriter, type Paths, type Rule } from '../ninja.ts';

/* gcc depfiles; -MT $out keeps them valid when a command has intermediate files */
const DEPFILE = { depfile: '$out.d', deps: 'gcc' } as const;

type CompileArgs = {
  out: string;
  src: string;
  flags: string[];
  implicit?: Paths;
  orderOnly?: Paths;
};

const CC: Rule = {
  name: 'cc',
  command: '${cross}gcc -MMD -MF $out.d -MT $out $cflags -c $in -o $out',
  description: 'CC $out',
  ...DEPFILE,
};

/* C source -> object */
export function compileC(n: NinjaWriter, { out, src, flags, implicit, orderOnly }: CompileArgs) {
  n.build({ rule: CC, outputs: out, inputs: src, implicit, orderOnly, vars: { cflags: flags } });
}

const CC_ASM: Rule = {
  name: 'cc_asm',
  command: '${cross}gcc -x assembler-with-cpp -MMD -MF $out.d -MT $out $cflags -c $in -o $out',
  description: 'AS $out',
  ...DEPFILE,
};

/* Assembly source (with C preprocessor) -> object, through gcc */
export function compileAsm(n: NinjaWriter, { out, src, flags, implicit, orderOnly }: CompileArgs) {
  n.build({ rule: CC_ASM, outputs: out, inputs: src, implicit, orderOnly, vars: { cflags: flags } });
}

const CC_LINK_SCRIPT: Rule = {
  name: 'cc_link_script',
  command: '${cross}gcc -MMD -MF $out.d -MT $out $cflags -c $in -o $out.tmp && ${cross}ld -r -T $ldscript -o $out $out.tmp && rm -f $out.tmp',
  description: 'CC $out',
  ...DEPFILE,
};

/* C source -> object, then partial-linked through a linker script (e.g. to move .data into .rodata) */
export function compileCWithLinkerScript(n: NinjaWriter, { out, src, flags, ldscript, implicit, orderOnly }: CompileArgs & { ldscript: string }) {
  n.build({ rule: CC_LINK_SCRIPT, outputs: out, inputs: src, implicit: [...list(implicit), ldscript], orderOnly, vars: { cflags: flags, ldscript } });
}

const CPP_AS: Rule = {
  name: 'cpp_as',
  command: '${cross}gcc -E $cppflags -MMD -MF $out.d -MT $out $in | ${cross}as $asflags -o $out',
  description: 'AS $out',
  ...DEPFILE,
};

/* Assembly source -> cpp -> plain as (for files gcc's assembler driver can't take) */
export function preprocessAndAssemble(n: NinjaWriter, args: { out: string; src: string; cppflags: string[]; asflags: string[]; orderOnly?: Paths }) {
  n.build({ rule: CPP_AS, outputs: args.out, inputs: args.src, orderOnly: args.orderOnly, vars: { cppflags: args.cppflags, asflags: args.asflags } });
}

const AS: Rule = {
  name: 'as',
  command: '${cross}as $asflags $in -o $out',
  description: 'AS $out',
};

/* Generated assembly -> object */
export function assemble(n: NinjaWriter, args: { out: string; src: string; asflags: string[] }) {
  n.build({ rule: AS, outputs: args.out, inputs: args.src, vars: { asflags: args.asflags } });
}

const AS_TEXT: Rule = {
  name: 'as_text',
  command: 'echo "$text" | ${cross}as $asflags -o $out',
  description: 'AS $out',
};

/* A line of assembly -> object */
export function assembleText(n: NinjaWriter, args: { out: string; text: string; asflags: string[] }) {
  n.build({ rule: AS_TEXT, outputs: args.out, vars: { text: args.text, asflags: args.asflags } });
}

const CPP: Rule = {
  name: 'cpp',
  command: '${cross}gcc -E $cppflags $in -o $out',
  description: 'CPP $out',
};

/* Run the C preprocessor on a file (linker scripts, tables...) */
export function preprocess(n: NinjaWriter, args: { out: string; src: string; cppflags: string[] }) {
  n.build({ rule: CPP, outputs: args.out, inputs: args.src, vars: { cppflags: args.cppflags } });
}
