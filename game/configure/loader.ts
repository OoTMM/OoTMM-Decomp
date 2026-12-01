import { NinjaWriter } from './ninja.ts';
import { BUILD_DIR, join, walk } from './util.ts';
import { ARCH_FLAGS } from './flags.ts';

/* The loader owns RAM from 0x80000400 up to this address; games start here */
export const LOADER_RAM_END = 0x80010000;

const LOADER_ROOT = 'src/loader';
const LOADER_OUT = join(BUILD_DIR, 'loader');
export const LOADER_ELF = join(LOADER_OUT, 'loader.elf');
/* Linker script defining the loader's symbols, for linking the games against it */
export const LOADER_SYMS = join(LOADER_OUT, 'loader_syms.ld');

export function configureLoader(n: NinjaWriter) {
  const defines = ['-DOOT_VERSION=NTSC_1_0', '-DOOT_REGION=REGION_US', '-DPLATFORM_N64=1', '-DAVOID_UB=1', '-DNON_MATCHING=1'];
  const includes = ['-Iinclude', '-Iinclude/libc', '-Isrc', `-I${LOADER_ROOT}/include`];
  const cflags = [...ARCH_FLAGS, '-mips3', '-O2', ...defines, ...includes];

  n.newline();
  n.comment('Loader');

  /* entry.S must be the first object: it is the code at 0x80000400 */
  const srcRoot = join(LOADER_ROOT, 'src');
  const sources = [join(LOADER_ROOT, 'entry.S'), ...walk(srcRoot, (f) => /\.(c|s|S)$/.test(f))];
  const objs: string[] = [];
  for (const src of sources) {
    const rel = src.startsWith(srcRoot + '/') ? src.slice(srcRoot.length + 1) : src.slice(LOADER_ROOT.length + 1);
    const obj = join(LOADER_OUT, rel + '.o');
    n.build({ outputs: obj, rule: src.endsWith('.c') ? 'cc' : 'ccas', inputs: src, vars: { cflags } });
    objs.push(obj);
  }

  const ldscript = join(LOADER_ROOT, 'loader.ld');
  const map = join(LOADER_OUT, 'loader.map');
  n.build({
    outputs: LOADER_ELF,
    implicitOutputs: map,
    rule: 'ld',
    inputs: objs,
    implicit: ldscript,
    vars: { ldscript, map, ldflags: '--orphan-handling=error' },
  });
  n.build({ outputs: LOADER_SYMS, rule: 'syms_ld', inputs: LOADER_ELF });

  return { regenDeps: [srcRoot] };
}
