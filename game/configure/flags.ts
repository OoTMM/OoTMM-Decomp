/* Code generation flags shared by everything that runs on the N64 */
export const ARCH_FLAGS = [
  '-G 0', '-nostdinc', '-march=vr4300', '-mfix4300', '-mabi=32', '-mno-abicalls',
  '-mdivide-breaks', '-fno-PIC', '-fno-common', '-ffreestanding',
  '-funsigned-char', '-fbuiltin', '-fno-builtin-sinf', '-fno-builtin-cosf',
];

/* Flags for assembly through gcc (no C-only options) */
export const ARCH_ASM_FLAGS = [
  '-G 0', '-nostdinc', '-march=vr4300', '-mfix4300', '-mabi=32', '-mno-abicalls', '-fno-PIC', '-fno-common', '-Wa,-no-pad-sections',
];

/* Same warnings the decomp builds use; the -Werror ones catch real bugs */
export const WARNING_FLAGS = [
  '-Wall', '-Wextra', '-Wno-format-security', '-Wno-unknown-pragmas', '-Wno-unused-parameter',
  '-Wno-unused-variable', '-Wno-missing-braces',
  '-Werror=implicit-int', '-Werror=implicit-function-declaration', '-Werror=int-conversion', '-Werror=incompatible-pointer-types',
];
