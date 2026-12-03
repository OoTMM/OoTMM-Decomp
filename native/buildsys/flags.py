"""Compiler flags shared by everything that runs on the N64"""

# Code generation
ARCH_FLAGS = [
    '-G 0', '-nostdinc', '-march=vr4300', '-mfix4300', '-mabi=32', '-mno-abicalls',
    '-mdivide-breaks', '-fno-PIC', '-fno-common', '-ffreestanding',
    '-funsigned-char', '-fbuiltin', '-fno-builtin-sinf', '-fno-builtin-cosf',
]

# Assembly through gcc (no C-only options)
ARCH_ASM_FLAGS = [
    '-G 0', '-nostdinc', '-march=vr4300', '-mfix4300', '-mabi=32', '-mno-abicalls',
    '-fno-PIC', '-fno-common', '-Wa,-no-pad-sections',
]

# Same warnings as the decomp builds; the -Werror ones catch real bugs
WARNING_FLAGS = [
    '-Wall', '-Wextra', '-Wno-format-security', '-Wno-unknown-pragmas', '-Wno-unused-parameter',
    '-Wno-unused-variable', '-Wno-missing-braces',
    '-Werror=implicit-int', '-Werror=implicit-function-declaration', '-Werror=int-conversion', '-Werror=incompatible-pointer-types',
]

# Files that are loaded as raw data (assets) or partial-linked into .rodata:
# - keep zero-initialized data in the file: there is no .bss for them at runtime
# - keep source order and unreferenced statics: the layout must match the original
#   file, data may be referenced by offset
DATA_FLAGS = ['-fno-zero-initialized-in-bss', '-fno-toplevel-reorder']


def gcc_object_flags(rel: str) -> list[str]:
    """
    Per-object flags both decomps need when building with GCC.
    `rel` is the object's path relative to the game's build dir, without `.o`.
    """
    flags: list[str] = []
    if rel.startswith('src/'):
        # Strings in the sources are EUC-JP in the original games
        flags.append('-fexec-charset=euc-jp')
    if rel.startswith(('src/overlays/', 'src/z64/ovl/')):
        # Overlays are relocated at runtime from fado's tables. The relocator pairs each
        # %lo with the lui (%hi) that loaded the same register, so keep %hi/%lo pairs on
        # the same register and constants inside the overlay.
        flags += ['-fno-merge-constants', '-mno-explicit-relocs', '-mno-split-addresses']
    if rel == 'src/libultra/libc/ll':
        flags.append('-Ofast')
    return flags
