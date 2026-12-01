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
/* Outputs consumed by the generator */
export const LOADER_BIN = 'dist/loader.bin';
export const MAKEROM_BIN = 'dist/makerom.bin';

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

  /* Flat loader image, as loaded by IPL3 at 0x80000400 */
  n.build({ outputs: LOADER_BIN, rule: 'objcopy_binary', inputs: LOADER_ELF });

  /*
   * ROM header + IPL3. The header's entrypoint comes from the loader.
   * IPL3 is taken from the extracted OoT ROM.
   */
  const makeromObj = join(LOADER_OUT, 'makerom.o');
  const makeromElf = join(LOADER_OUT, 'makerom.elf');
  const ipl3 = 'src/oot/extracted/ntsc-1.0/incbin/ipl3';
  n.build({ outputs: makeromObj, rule: 'ccas', inputs: join(LOADER_ROOT, 'makerom.S'), implicit: ipl3, vars: { cflags: [...cflags, '-Wa,-Isrc'] } });
  n.build({
    outputs: makeromElf,
    implicitOutputs: join(LOADER_OUT, 'makerom.map'),
    rule: 'ld',
    inputs: makeromObj,
    implicit: [join(LOADER_ROOT, 'raw.ld'), LOADER_SYMS],
    vars: { ldscript: join(LOADER_ROOT, 'raw.ld'), map: join(LOADER_OUT, 'makerom.map'), ldflags: ['-T', LOADER_SYMS] },
  });
  n.build({ outputs: MAKEROM_BIN, rule: 'objcopy_binary', inputs: makeromElf, vars: { flags: '-j .text' } });

  return { regenDeps: [srcRoot] };
}
