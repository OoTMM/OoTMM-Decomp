/* Ocarina of Time (NTSC 1.0) */
import { NinjaWriter } from './ninja.ts';
import { BUILD_DIR, join } from './util.ts';
import { ARCH_ASM_FLAGS, ARCH_FLAGS, WARNING_FLAGS } from './flags.ts';
import { DATA_FLAGS, type Game } from './game.ts';

const VERSION = 'ntsc-1.0';
const SRC = 'src/oot';
const EXTRACTED = join(SRC, 'extracted', VERSION);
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

const CCASFLAGS = [...DEFINES, '-DF3DEX_GBI_2', ...INCLUDES, ...ARCH_ASM_FLAGS, '-mips3', '-O1'];
const CPPFLAGS = ['-P', '-xc', '-fno-dollars-in-identifiers', ...DEFINES];
const DATA_CPPFLAGS = [...CPPFLAGS, `-I${SRC}/include`, '-Iinclude', '-Iinclude/libc', `-I${BUILD_DIR}/include`];
const ASFLAGS = ['-march=vr4300', '-32', '-no-pad-sections', `-I${SRC}/include`, '-Iinclude', '-Iinclude/libc', `-I${BUILD_DIR}/include`, `-I${EXTRACTED}`];

const N64TEXCONV = join(TOOLS, 'assets/n64texconv/n64texconv');

/* Per-object extra flags */
const OBJECT_FLAGS: Record<string, string[]> = {
  /* Fixed values: the base ROM must be reproducible */
  'src/boot/build': ['\'-DBUILD_CREATOR="ootmm"\'', '\'-DBUILD_DATE="00-00-00"\'', '\'-DBUILD_TIME="00:00:00"\''],
  'src/audio/lib/seqplayer': ['-DMML_VERSION=MML_VERSION_OOT'],
};

export const OOT: Game = {
  name: 'oot',
  src: SRC,
  extracted: EXTRACTED,
  out: OUT,
  tools: TOOLS,

  cppflags: CPPFLAGS,
  cflags: [...DEFINES, '-DF3DEX_GBI_2', ...INCLUDES, ...ARCH_FLAGS, ...WARNING_FLAGS, '-mips3', '-Os', '-ffast-math', '-fno-unsafe-math-optimizations'],
  asflags: ASFLAGS,
  mmlVersion: 'MML_VERSION_OOT',

  mkldscript: 'mkldscript',
  msgenc: 'msgenc.py',

  linkerScripts: ['undefined_syms.txt'],
  textHeaders: [
    { out: 'assets/text/message_data.enc.nes.h', src: 'assets/text/message_data.h', extracted: 'text/message_data.h', charmap: 'assets/text/charmap.nes.txt', msgencArgs: '--encoding utf-8' },
    { out: 'assets/text/message_data_staff.enc.nes.h', src: 'assets/text/message_data_staff.h', extracted: 'text/message_data_staff.h', charmap: 'assets/text/charmap.nes.txt', msgencArgs: '--encoding utf-8' },
    { out: 'assets/text/message_data.enc.jpn.h', src: 'assets/text/message_data.h', extracted: 'text/message_data.h', charmap: 'assets/text/charmap.jpn.txt', msgencArgs: '--encoding SHIFT-JIS --wchar' },
  ],

  texture(n: NinjaWriter, file: string, out: string, fmt: string, u32: boolean) {
    /* CI textures also produce a palette */
    const pal = fmt.startsWith('ci') ? out.replace(/\.inc\.c$/, '.pal.inc.c') : undefined;
    n.build({ outputs: out, implicitOutputs: pal, rule: 'texconv', inputs: file, implicit: N64TEXCONV, vars: { tool: N64TEXCONV, fmt, u32: u32 ? 'u32' : '', pal: pal ?? '' } });
    return [out];
  },
  blob(n: NinjaWriter, file: string, out: string) {
    n.build({ outputs: out, rule: 'bin2c', inputs: file, vars: { tool: join(TOOLS, 'bin2c') } });
  },
  jpeg(n: NinjaWriter, file: string, out: string) {
    n.build({ outputs: out, rule: 'texconv', inputs: file, implicit: N64TEXCONV, vars: { tool: N64TEXCONV, fmt: 'JFIF', u32: '', pal: '' } });
  },

  objectFlags(rel: string) {
    return OBJECT_FLAGS[rel] ?? [];
  },

  assembleSource(n: NinjaWriter, obj: string, src: string, orderOnly: string) {
    if (src.startsWith(join(SRC, 'data/'))) {
      n.build({ outputs: obj, rule: 'cpp_as', inputs: src, orderOnly, vars: { cppflags: DATA_CPPFLAGS, asflags: ASFLAGS } });
    } else {
      n.build({ outputs: obj, rule: 'ccas', inputs: src, orderOnly, vars: { cflags: CCASFLAGS } });
    }
  },

  resolveObject(ctx, rel, obj) {
    if (rel === 'src/code/z_message_z_game_over') {
      /* Partial link moving z_message and z_game_over data into rodata */
      const parts = ['src/code/z_message', 'src/code/z_game_over'];
      for (const p of parts) {
        ctx.cc(join(OUT, p + '.o'), join(SRC, p + '.c'), DATA_FLAGS);
      }
      const ld = join(SRC, 'linker_scripts/data_with_rodata.ld');
      ctx.n.build({ outputs: obj, rule: 'ld_r', inputs: parts.map((p) => join(OUT, p + '.o')), implicit: ld, vars: { ldflags: ['-G 0', '-T', ld] } });
      return true;
    }
    return false;
  },
};
