/* Majora's Mask (N64 US) */
import { NinjaWriter } from './ninja.ts';
import { BUILD_DIR, exists, join, walk } from './util.ts';
import { ARCH_FLAGS } from './flags.ts';
import { DATA_FLAGS, PYTHON, type Game } from './game.ts';

const VERSION = 'n64-us';
const SRC = 'src/mm';
const EXTRACTED = join(SRC, 'extracted', VERSION);
const OUT = join(BUILD_DIR, 'mm');
const TOOLS = join(SRC, 'tools');

const INCLUDES = [
  '-Iinclude', '-Iinclude/libc', `-I${BUILD_DIR}/include`,
  `-I${SRC}/include`, `-I${SRC}/include/libc`, `-I${SRC}/src`, `-I${OUT}`, `-I${SRC}`, `-I${EXTRACTED}`,
];

const CPPFLAGS = ['-DCOMPILER_GCC', '-DNON_MATCHING', '-DAVOID_UB', '-P', '-xc', '-fno-dollars-in-identifiers'];
const C_DEFINES = ['-D__MM__', '-DF3DEX_GBI_2', '-DF3DEX_GBI_PL', '-DGBI_DOWHILE', '-D_LANGUAGE_C'];
const WARNINGS = [
  '-Wall', '-Wextra', '-Wno-unknown-pragmas', '-Wno-unused-parameter', '-Wno-unused-variable', '-Wno-missing-braces',
  '-Wno-unused-but-set-variable', '-Wno-unused-label', '-Wno-sign-compare', '-Wno-tautological-compare',
  '-Werror=implicit-int', '-Werror=implicit-function-declaration', '-Werror=int-conversion', '-Werror=incompatible-pointer-types',
];
const OPTFLAGS = ['-Os', '-ffast-math', '-ftrapping-math', '-fno-associative-math'];
const ASFLAGS = ['-march=vr4300', '-32', '-G0', ...INCLUDES];

const ZAPD = join(TOOLS, 'ZAPD/ZAPD.out');

/* Sources that must be converted from UTF-8 to Shift-JIS before compiling */
const SHIFTJIS_SOURCES = new Set(['src/libultra/voice/voicecheckword', 'src/audio/voice_external', 'src/code/z_message', 'src/code/z_message_nes']);

export const MM: Game = {
  name: 'mm',
  src: SRC,
  extracted: EXTRACTED,
  out: OUT,
  tools: TOOLS,

  cppflags: CPPFLAGS,
  cflags: ['-DNON_MATCHING', '-DAVOID_UB', ...ARCH_FLAGS, '-mtune=vr4300', ...INCLUDES, ...WARNINGS, ...C_DEFINES, '-mips3', ...OPTFLAGS],
  asflags: ASFLAGS,
  mmlVersion: 'MML_VERSION_MM',

  mkldscript: 'buildtools/mkldscript',
  msgenc: 'text/msgenc.py',

  linkerScripts: ['linker_scripts/final/extra.ld', 'linker_scripts/final/hardware_regs.ld', 'linker_scripts/final/undefined_syms.ld'],
  textHeaders: [
    { out: 'assets/text/message_data.enc.h', src: 'assets/text/message_data.h', extracted: 'text/message_data.h', charmap: 'assets/text/charmap.txt', msgencArgs: '--encoding nes' },
    { out: 'assets/text/message_data_staff.enc.h', src: 'assets/text/message_data_staff.h', extracted: 'text/message_data_staff.h', charmap: 'assets/text/charmap.txt', msgencArgs: '--encoding credits' },
  ],

  texture(n: NinjaWriter, file: string, out: string, fmt: string) {
    n.build({ outputs: out, rule: 'zapd', inputs: file, implicit: ZAPD, vars: { tool: ZAPD, mode: 'btex', args: `-tt ${fmt}` } });
    return [out];
  },
  blob(n: NinjaWriter, file: string, out: string) {
    n.build({ outputs: out, rule: 'zapd', inputs: file, implicit: ZAPD, vars: { tool: ZAPD, mode: 'bblb', args: '' } });
  },
  jpeg(n: NinjaWriter, file: string, out: string) {
    n.build({ outputs: out, rule: 'zapd', inputs: file, implicit: ZAPD, vars: { tool: ZAPD, mode: 'bren', args: '' } });
  },

  objectFlags(rel: string) {
    const flags: string[] = [];
    if (rel.startsWith('src/')) {
      /* Strings in the sources are EUC-JP in the original game */
      flags.push('-fexec-charset=euc-jp');
    }
    if (rel.startsWith('src/overlays/')) {
      /* Keeps relocations in a form fado understands */
      flags.push('-fno-merge-constants', '-mno-explicit-relocs', '-mno-split-addresses');
    }
    if (rel.startsWith('assets/')) {
      /* Some assets still contain hardcoded pointers */
      flags.push('-Wno-error=int-conversion');
    }
    if (rel === 'src/libultra/libc/ll') {
      flags.push('-Ofast');
    }
    if (rel === 'src/audio/lib/seqplayer') {
      flags.push('-DMML_VERSION=MML_VERSION_MM');
    }
    return flags;
  },

  assembleSource(n: NinjaWriter, obj: string, src: string, orderOnly: string) {
    n.build({ outputs: obj, rule: 'cpp_as', inputs: src, orderOnly, vars: { cppflags: [...CPPFLAGS, ...INCLUDES], asflags: ASFLAGS } });
  },

  resolveObject(ctx, rel, obj) {
    const { n } = ctx;

    if (rel === 'src/code/z_game_over') {
      ctx.ccDataWithRodata(obj, join(SRC, rel + '.c'));
      return true;
    }

    if (SHIFTJIS_SOURCES.has(rel)) {
      const conv = join(TOOLS, 'buildtools/shiftjis_conv.py');
      const encoded = join(OUT, rel + '.enc.c');
      n.build({ outputs: encoded, rule: 'py_out_in', inputs: join(SRC, rel + '.c'), implicit: conv, vars: { python: PYTHON, tool: conv, flags: '-o', desc: 'SHIFTJIS' } });
      ctx.cc(obj, encoded);
      return true;
    }

    /*
     * Archives: an asset object packed into a compressed "yar" archive.
     *   X.o -> X.yar.bin + X.symbols.o (symbols of the unpacked files) -> X.yar.o
     */
    const yar = rel.match(/^(assets\/archives\/.+?)\.(yar|symbols)$/);
    if (yar) {
      const base = join(OUT, yar[1]);
      if (!n.has(base + '.yar.o')) {
        const src = [join(SRC, yar[1] + '.c'), join(EXTRACTED, yar[1] + '.c')].find(exists);
        if (!src) {
          throw new Error(`mm: no source for archive ${yar[1]}`);
        }
        ctx.cc(base + '.o', src, DATA_FLAGS);
        const makeyar = join(TOOLS, 'buildtools/makeyar.py');
        n.build({
          outputs: base + '.yar.bin',
          implicitOutputs: base + '.symbols.o',
          rule: 'makeyar',
          inputs: base + '.o',
          implicit: makeyar,
          vars: { python: PYTHON, tool: makeyar, symbols: base + '.symbols.o' },
        });
        n.build({ outputs: base + '.yar.o', rule: 'bin_obj', inputs: base + '.yar.bin' });
      }
      return true;
    }

    return false;
  },

  generate(n: NinjaWriter) {
    /* NPC schedules, compiled from .schl into includable .inc files */
    const schc = join(TOOLS, 'buildtools/schc.py');
    const outs: string[] = [];
    for (const file of walk(join(SRC, 'src'), (f) => f.endsWith('.schl'))) {
      const out = join(OUT, file.slice(SRC.length + 1) + '.inc');
      n.build({ outputs: out, rule: 'py_out_in', inputs: file, implicit: schc, vars: { python: PYTHON, tool: schc, flags: '-o', desc: 'SCHC' } });
      outs.push(out);
    }
    return outs;
  },
};
