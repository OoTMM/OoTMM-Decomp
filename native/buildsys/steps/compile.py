"""Compiling, assembling and preprocessing"""
from __future__ import annotations

from ..ninja import NinjaWriter, Paths, Rule, as_list

# gcc depfiles; -MT $out keeps them valid when a command has intermediate files
_DEPFILE = dict(depfile='$out.d', deps='gcc')

CC = Rule(
    name='cc',
    command='${cross}gcc -MMD -MF $out.d -MT $out $cflags -c $in -o $out',
    description='CC $out',
    **_DEPFILE,
)


def compile_c(n: NinjaWriter, *, out: str, src: str, flags: list[str], implicit: Paths = None, order_only: Paths = None) -> None:
    """C source -> object"""
    n.build(CC, out, inputs=src, implicit=implicit, order_only=order_only, variables={'cflags': flags})


CC_ASM = Rule(
    name='cc_asm',
    command='${cross}gcc -x assembler-with-cpp -MMD -MF $out.d -MT $out $cflags -c $in -o $out',
    description='AS $out',
    **_DEPFILE,
)


def compile_asm(n: NinjaWriter, *, out: str, src: str, flags: list[str], implicit: Paths = None, order_only: Paths = None) -> None:
    """Assembly source (with C preprocessor) -> object, through gcc"""
    n.build(CC_ASM, out, inputs=src, implicit=implicit, order_only=order_only, variables={'cflags': flags})


CC_LINK_SCRIPT = Rule(
    name='cc_link_script',
    command='${cross}gcc -MMD -MF $out.d -MT $out $cflags -c $in -o $out.tmp && ${cross}ld -r -T $ldscript -o $out $out.tmp && rm -f $out.tmp',
    description='CC $out',
    **_DEPFILE,
)


def compile_c_with_linker_script(n: NinjaWriter, *, out: str, src: str, flags: list[str], ldscript: str, implicit: Paths = None, order_only: Paths = None) -> None:
    """C source -> object, then partial-linked through a linker script (e.g. to move .data into .rodata)"""
    n.build(CC_LINK_SCRIPT, out, inputs=src, implicit=[*as_list(implicit), ldscript], order_only=order_only, variables={'cflags': flags, 'ldscript': ldscript})


CPP_AS = Rule(
    name='cpp_as',
    command='${cross}gcc -E $cppflags -MMD -MF $out.d -MT $out $in | ${cross}as $asflags -o $out',
    description='AS $out',
    **_DEPFILE,
)


def preprocess_and_assemble(n: NinjaWriter, *, out: str, src: str, cppflags: list[str], asflags: list[str], order_only: Paths = None) -> None:
    """Assembly source -> cpp -> plain as (for files gcc's assembler driver can't take)"""
    n.build(CPP_AS, out, inputs=src, order_only=order_only, variables={'cppflags': cppflags, 'asflags': asflags})


AS = Rule(
    name='as',
    command='${cross}as $asflags $in -o $out',
    description='AS $out',
)


def assemble(n: NinjaWriter, *, out: str, src: str, asflags: list[str]) -> None:
    """Generated assembly -> object"""
    n.build(AS, out, inputs=src, variables={'asflags': asflags})


AS_TEXT = Rule(
    name='as_text',
    command='echo "$text" | ${cross}as $asflags -o $out',
    description='AS $out',
)


def assemble_text(n: NinjaWriter, *, out: str, text: str, asflags: list[str]) -> None:
    """A line of assembly -> object"""
    n.build(AS_TEXT, out, variables={'text': text, 'asflags': asflags})


CPP = Rule(
    name='cpp',
    command='${cross}gcc -E $cppflags $in -o $out',
    description='CPP $out',
)


def preprocess(n: NinjaWriter, *, out: str, src: str, cppflags: list[str]) -> None:
    """Run the C preprocessor on a file (linker scripts, tables...)"""
    n.build(CPP, out, inputs=src, variables={'cppflags': cppflags})
