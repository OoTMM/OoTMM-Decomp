/*
 * The loader: the code IPL3 boots into, shared by both games. It loads a game,
 * and switches between them. Linked once; the games import its symbols.
 */
import type { NinjaWriter } from './ninja.ts';
import { BUILD_DIR, join, walk } from './util.ts';
import { ARCH_FLAGS } from './flags.ts';
import { DIST_DIR } from './options.ts';
import { compileAsm, compileC } from './steps/compile.ts';
import { elfToBinary, exportSymbols, link } from './steps/link.ts';

/* The loader owns RAM from 0x80000400 up to this address; games start here */
export const LOADER_RAM_END = 0x80010000;

const SRC = 'src/loader';
const OUT = join(BUILD_DIR, 'loader');

export const LOADER_ELF = join(OUT, 'loader.elf');
/* Linker script defining the loader's symbols, for linking the games against it */
export const LOADER_SYMS = join(OUT, 'loader_syms.ld');
/* Outputs for the generator */
export const LOADER_BIN = join(DIST_DIR, 'loader.bin');
export const MAKEROM_BIN = join(DIST_DIR, 'makerom.bin');

const DEFINES = ['-DOOT_VERSION=NTSC_1_0', '-DOOT_REGION=REGION_US', '-DPLATFORM_N64=1', '-DAVOID_UB=1', '-DNON_MATCHING=1'];
const INCLUDES = ['-Iinclude', '-Iinclude/libc', '-Isrc', `-I${SRC}/include`];
const FLAGS = [...ARCH_FLAGS, '-mips3', '-O2', ...DEFINES, ...INCLUDES];

/* IPL3 comes from the extracted OoT ROM */
const IPL3 = 'src/oot/extracted/ntsc-1.0/incbin/ipl3';

export function configureLoader(n: NinjaWriter) {
  n.newline();
  n.comment('Loader');

  /* entry.S must be the first object: it is the code at 0x80000400 */
  const srcDir = join(SRC, 'src');
  const objects = [join(SRC, 'entry.S'), ...walk(srcDir, (f) => /\.(c|s|S)$/.test(f))].map((src) => {
    const rel = src.startsWith(srcDir + '/') ? src.slice(srcDir.length + 1) : src.slice(SRC.length + 1);
    const out = join(OUT, rel + '.o');
    (src.endsWith('.c') ? compileC : compileAsm)(n, { out, src, flags: FLAGS });
    return out;
  });

  link(n, { out: LOADER_ELF, map: join(OUT, 'loader.map'), ldscript: join(SRC, 'loader.ld'), flags: ['--orphan-handling=error'], inputs: objects });
  exportSymbols(n, { out: LOADER_SYMS, elf: LOADER_ELF });

  /* Flat image, as IPL3 loads it at 0x80000400 */
  elfToBinary(n, { out: LOADER_BIN, elf: LOADER_ELF });

  /* ROM header + IPL3. The header's entrypoint comes from the loader */
  const makeromObj = join(OUT, 'makerom.o');
  const makeromElf = join(OUT, 'makerom.elf');
  compileAsm(n, { out: makeromObj, src: join(SRC, 'makerom.S'), flags: [...FLAGS, '-Wa,-Isrc'], implicit: IPL3 });
  link(n, { out: makeromElf, map: join(OUT, 'makerom.map'), ldscript: join(SRC, 'raw.ld'), flags: ['-T', LOADER_SYMS], inputs: makeromObj, implicit: LOADER_SYMS });
  elfToBinary(n, { out: MAKEROM_BIN, elf: makeromElf, sections: ['.text'] });

  return { regenDeps: [srcDir] };
}
