/* Ocarina of Time (NTSC 1.0) */
import { BUILD_DIR, exists, join } from './util.ts';
import { ARCH_ASM_FLAGS, ARCH_FLAGS, DATA_FLAGS, WARNING_FLAGS } from './flags.ts';
import { bin2c, n64texconv } from './steps/assets.ts';
import { compileAsm, preprocessAndAssemble } from './steps/compile.ts';
import { partialLink } from './steps/link.ts';
import type { Game, ObjectRule } from './game/types.ts';

const SRC = 'src/oot';
const EXTRACTED = join(SRC, 'extracted/ntsc-1.0');
const OUT = join(BUILD_DIR, 'oot');
const TOOLS = join(SRC, 'tools');

const DEFINES = [
  '-D__OOT__', '-DCOMPILER_GCC', '-DNON_MATCHING', '-DAVOID_UB',
  '-DPLATFORM_N64=1', '-DPLATFORM_GC=0', '-DPLATFORM_IQUE=0',
  '-DOOT_VERSION=NTSC_1_0', '-DOOT_REVISION=0', '-DOOT_REGION=REGION_US',
  '-DLIBULTRA_VERSION=LIBULTRA_VERSION_I', '-DLIBULTRA_PATCH=1',
  '-DDEBUG_FEATURES=0', '-DNDEBUG',
];

const INCLUDES = [
  `-I${SRC}/include`, `-I${SRC}/include/libc`,
  '-Iinclude', '-Iinclude/libc', `-I${BUILD_DIR}/include`,
  `-I${SRC}/src`, `-I${OUT}`, `-I${SRC}`, `-I${EXTRACTED}`,
];

const CPP_FLAGS = ['-P', '-xc', '-fno-dollars-in-identifiers', ...DEFINES];
const C_FLAGS = [...DEFINES, '-DF3DEX_GBI_2', ...INCLUDES, ...ARCH_FLAGS, ...WARNING_FLAGS, '-mips3', '-Os', '-ffast-math', '-fno-unsafe-math-optimizations'];
const AS_FLAGS = ['-march=vr4300', '-32', '-no-pad-sections', `-I${SRC}/include`, '-Iinclude', '-Iinclude/libc', `-I${BUILD_DIR}/include`, `-I${EXTRACTED}`];

/* src/*.s go through gcc; data/*.s through cpp + as */
const ASM_FLAGS = [...DEFINES, '-DF3DEX_GBI_2', ...INCLUDES, ...ARCH_ASM_FLAGS, '-mips3', '-O1'];
const DATA_CPP_FLAGS = [...CPP_FLAGS, `-I${SRC}/include`, '-Iinclude', '-Iinclude/libc', `-I${BUILD_DIR}/include`];

const N64TEXCONV = join(TOOLS, 'assets/n64texconv/n64texconv');

const OBJECT_FLAGS: Record<string, string[]> = {
  /* Fixed values: the base ROM must be reproducible */
  'src/boot/build': ['\'-DBUILD_CREATOR="ootmm"\'', '\'-DBUILD_DATE="00-00-00"\'', '\'-DBUILD_TIME="00:00:00"\''],
  'src/audio/lib/seqplayer': ['-DMML_VERSION=MML_VERSION_OOT'],
};

const OBJECT_RULES: ObjectRule[] = [
  /* z_message and z_game_over, partial-linked together with their data moved into .rodata */
  {
    match: (obj) => obj.rel === 'src/code/z_message_z_game_over',
    build: (ctx, obj) => {
      const parts = ['src/code/z_message', 'src/code/z_game_over'].map((p) => {
        ctx.compile(join(OUT, p + '.o'), join(SRC, p + '.c'), DATA_FLAGS);
        return join(OUT, p + '.o');
      });
      const ldscript = join(SRC, 'linker_scripts/data_with_rodata.ld');
      partialLink(ctx.n, { out: obj.path, inputs: parts, flags: ['-G 0', '-T', ldscript], implicit: ldscript });
    },
  },

  /* Undecompiled data */
  {
    match: (obj) => obj.rel.startsWith('data/'),
    build: (ctx, obj) => {
      preprocessAndAssemble(ctx.n, { out: obj.path, src: join(SRC, obj.rel + '.s'), cppflags: DATA_CPP_FLAGS, asflags: AS_FLAGS, orderOnly: ctx.generated });
    },
  },

  /* Hand-written assembly */
  {
    match: (obj) => obj.rel.startsWith('src/') && exists(join(SRC, obj.rel + '.s')),
    build: (ctx, obj) => compileAsm(ctx.n, { out: obj.path, src: join(SRC, obj.rel + '.s'), flags: ASM_FLAGS, orderOnly: ctx.generated }),
  },
];

export const OOT: Game = {
  name: 'oot',
  src: SRC,
  extracted: EXTRACTED,
  out: OUT,
  tools: TOOLS,

  flags: { cpp: CPP_FLAGS, c: C_FLAGS, as: AS_FLAGS },
  mmlVersion: 'MML_VERSION_OOT',

  mkldscript: 'mkldscript',
  msgenc: 'msgenc.py',

  linkerScripts: ['undefined_syms.txt'],
  textHeaders: [
    { out: 'assets/text/message_data.enc.nes.h', src: 'assets/text/message_data.h', extracted: 'text/message_data.h', charmap: 'assets/text/charmap.nes.txt', msgencArgs: '--encoding utf-8' },
    { out: 'assets/text/message_data_staff.enc.nes.h', src: 'assets/text/message_data_staff.h', extracted: 'text/message_data_staff.h', charmap: 'assets/text/charmap.nes.txt', msgencArgs: '--encoding utf-8' },
    { out: 'assets/text/message_data.enc.jpn.h', src: 'assets/text/message_data.h', extracted: 'text/message_data.h', charmap: 'assets/text/charmap.jpn.txt', msgencArgs: '--encoding SHIFT-JIS --wchar' },
  ],

  assets: {
    texture(n, { src, out, format, u32 }) {
      /* CI textures also produce their palette */
      const palette = format.startsWith('ci') ? out.replace(/\.inc\.c$/, '.pal.inc.c') : undefined;
      n64texconv(n, { tool: N64TEXCONV, out, src, format, u32, palette });
      return [out];
    },
    blob(n, { src, out }) {
      bin2c(n, { tool: join(TOOLS, 'bin2c'), out, src });
    },
    jpeg(n, { src, out }) {
      n64texconv(n, { tool: N64TEXCONV, out, src, format: 'JFIF' });
    },
  },

  objectFlags: (rel) => OBJECT_FLAGS[rel] ?? [],
  objectRules: OBJECT_RULES,
};
