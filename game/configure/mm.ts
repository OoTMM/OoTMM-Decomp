/* Majora's Mask (N64 US) */
import type { NinjaWriter } from './ninja.ts';
import { BUILD_DIR, exists, join, walk } from './util.ts';
import { ARCH_FLAGS, DATA_FLAGS } from './flags.ts';
import { zapd } from './steps/assets.ts';
import { preprocessAndAssemble } from './steps/compile.ts';
import { binaryToObject } from './steps/link.ts';
import { makeyar, pythonScript } from './steps/tools.ts';
import { findAssetSource } from './game/objects.ts';
import { PYTHON, type Game, type ObjectRule } from './game/types.ts';

const SRC = 'src/mm';
const EXTRACTED = join(SRC, 'extracted/n64-us');
const OUT = join(BUILD_DIR, 'mm');
const TOOLS = join(SRC, 'tools');

const INCLUDES = [
  '-Iinclude', '-Iinclude/libc', `-I${BUILD_DIR}/include`,
  `-I${SRC}/include`, `-I${SRC}/include/libc`, `-I${SRC}/src`, `-I${OUT}`, `-I${SRC}`, `-I${EXTRACTED}`,
];

const C_DEFINES = ['-D__MM__', '-DF3DEX_GBI_2', '-DF3DEX_GBI_PL', '-DGBI_DOWHILE', '-D_LANGUAGE_C'];
const WARNINGS = [
  '-Wall', '-Wextra', '-Wno-unknown-pragmas', '-Wno-unused-parameter', '-Wno-unused-variable', '-Wno-missing-braces',
  '-Wno-unused-but-set-variable', '-Wno-unused-label', '-Wno-sign-compare', '-Wno-tautological-compare',
  '-Werror=implicit-int', '-Werror=implicit-function-declaration', '-Werror=int-conversion', '-Werror=incompatible-pointer-types',
];
const OPTIMIZATION = ['-Os', '-ffast-math', '-ftrapping-math', '-fno-associative-math'];

const CPP_FLAGS = ['-DCOMPILER_GCC', '-DNON_MATCHING', '-DAVOID_UB', '-P', '-xc', '-fno-dollars-in-identifiers'];
const C_FLAGS = ['-DNON_MATCHING', '-DAVOID_UB', ...ARCH_FLAGS, '-mtune=vr4300', ...INCLUDES, ...WARNINGS, ...C_DEFINES, '-mips3', ...OPTIMIZATION];
const AS_FLAGS = ['-march=vr4300', '-32', '-G0', ...INCLUDES];

const ZAPD = join(TOOLS, 'ZAPD/ZAPD.out');

/* Sources that must be converted from UTF-8 to Shift-JIS before compiling */
const SHIFTJIS_SOURCES = new Set(['src/libultra/voice/voicecheckword', 'src/audio/voice_external', 'src/code/z_message', 'src/code/z_message_nes']);

const OBJECT_RULES: ObjectRule[] = [
  /* Data moved into .rodata */
  {
    match: (obj) => obj.rel === 'src/code/z_game_over',
    build: (ctx, obj) => ctx.compileDataToRodata(obj.path, join(SRC, obj.rel + '.c')),
  },

  {
    match: (obj) => SHIFTJIS_SOURCES.has(obj.rel),
    build: (ctx, obj) => {
      const encoded = join(OUT, obj.rel + '.enc.c');
      pythonScript(ctx.n, { python: PYTHON, script: join(TOOLS, 'buildtools/shiftjis_conv.py'), out: encoded, src: join(SRC, obj.rel + '.c'), desc: 'SHIFTJIS' });
      ctx.compile(obj.path, encoded);
    },
  },

  /*
   * Archives: an asset object packed into a compressed "yar" archive.
   *   X.o -> X.yar.bin + X.symbols.o (symbols of the packed files) -> X.yar.o
   * The spec lists X.yar.o, and sometimes X.symbols.o.
   */
  {
    match: (obj) => /^assets\/archives\/.+\.(yar|symbols)$/.test(obj.rel),
    build: (ctx, obj) => {
      const archive = obj.rel.replace(/\.(yar|symbols)$/, '');
      const base = join(OUT, archive);
      ctx.compile(base + '.o', findAssetSource(ctx, archive), DATA_FLAGS);
      makeyar(ctx.n, { python: PYTHON, script: join(TOOLS, 'buildtools/makeyar.py'), out: base + '.yar.bin', symbols: base + '.symbols.o', object: base + '.o' });
      binaryToObject(ctx.n, { out: base + '.yar.o', src: base + '.yar.bin' });
    },
  },

  /* Hand-written and undecompiled assembly */
  {
    match: (obj) => /^(src|asm|data)\//.test(obj.rel) && exists(join(SRC, obj.rel + '.s')),
    build: (ctx, obj) => {
      preprocessAndAssemble(ctx.n, { out: obj.path, src: join(SRC, obj.rel + '.s'), cppflags: [...CPP_FLAGS, ...INCLUDES], asflags: AS_FLAGS, orderOnly: ctx.generated });
    },
  },
];

/* NPC schedules: .schl -> includable .schl.inc */
function generateSchedules(n: NinjaWriter): string[] {
  return walk(join(SRC, 'src'), (f) => f.endsWith('.schl')).map((src) => {
    const out = join(OUT, src.slice(SRC.length + 1) + '.inc');
    pythonScript(n, { python: PYTHON, script: join(TOOLS, 'buildtools/schc.py'), out, src, desc: 'SCHC' });
    return out;
  });
}

export const MM: Game = {
  name: 'mm',
  src: SRC,
  extracted: EXTRACTED,
  out: OUT,
  tools: TOOLS,

  flags: { cpp: CPP_FLAGS, c: C_FLAGS, as: AS_FLAGS },
  mmlVersion: 'MML_VERSION_MM',

  mkldscript: 'buildtools/mkldscript',
  msgenc: 'text/msgenc.py',

  linkerScripts: ['linker_scripts/final/extra.ld', 'linker_scripts/final/hardware_regs.ld', 'linker_scripts/final/undefined_syms.ld'],
  textHeaders: [
    { out: 'assets/text/message_data.enc.h', src: 'assets/text/message_data.h', extracted: 'text/message_data.h', charmap: 'assets/text/charmap.txt', msgencArgs: '--encoding nes' },
    { out: 'assets/text/message_data_staff.enc.h', src: 'assets/text/message_data_staff.h', extracted: 'text/message_data_staff.h', charmap: 'assets/text/charmap.txt', msgencArgs: '--encoding credits' },
  ],

  assets: {
    texture(n, { src, out, format }) {
      zapd(n, { tool: ZAPD, mode: 'btex', out, src, args: `-tt ${format}` });
      return [out];
    },
    blob(n, { src, out }) {
      zapd(n, { tool: ZAPD, mode: 'bblb', out, src });
    },
    jpeg(n, { src, out }) {
      zapd(n, { tool: ZAPD, mode: 'bren', out, src });
    },
  },

  objectFlags(rel) {
    const flags: string[] = [];
    if (rel.startsWith('assets/')) {
      /* Some assets still contain hardcoded pointers */
      flags.push('-Wno-error=int-conversion');
    }
    if (rel === 'src/audio/lib/seqplayer') {
      flags.push('-DMML_VERSION=MML_VERSION_MM');
    }
    return flags;
  },
  objectRules: OBJECT_RULES,
  generate: generateSchedules,
};
