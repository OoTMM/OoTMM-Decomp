"""Linking and ELF/binary conversions"""
from __future__ import annotations

from ..ninja import NinjaWriter, Paths, Rule, as_list

LD = Rule(
    name='ld',
    command='${cross}ld $ldflags -T $ldscript -Map $map -o $out $in',
    description='LD $out',
)


def link(n: NinjaWriter, *, out: str, map: str, ldscript: str, flags: list[str] | None = None, inputs: Paths = None, implicit: Paths = None) -> None:
    """Objects -> linked ELF (+ map file)"""
    n.build(
        LD,
        out,
        implicit_outputs=map,
        inputs=inputs,
        implicit=[*as_list(implicit), ldscript],
        variables={'ldscript': ldscript, 'map': map, 'ldflags': flags or []},
    )


LD_PARTIAL = Rule(
    name='ld_r',
    command='${cross}ld -r $ldflags -o $out $in',
    description='LD $out',
)


def partial_link(n: NinjaWriter, *, out: str, inputs: list[str], flags: list[str], implicit: Paths = None) -> None:
    """Objects -> one relocatable object"""
    n.build(LD_PARTIAL, out, inputs=inputs, implicit=implicit, variables={'ldflags': flags})


ELF_TO_BINARY = Rule(
    name='elf_to_binary',
    command='${cross}objcopy --gap-fill=0x00 -O binary $flags $in $out',
    description='OBJCOPY $out',
)


def elf_to_binary(n: NinjaWriter, *, out: str, elf: str, sections: list[str] | None = None) -> None:
    """ELF -> flat image, laid out by load address (optionally only some sections)"""
    n.build(ELF_TO_BINARY, out, inputs=elf, variables={'flags': [f'-j {s}' for s in sections or []]})


BINARY_TO_OBJECT = Rule(
    name='binary_to_object',
    command='${cross}objcopy -I binary -O elf32-big $in $out',
    description='OBJCOPY $out',
)


def binary_to_object(n: NinjaWriter, *, out: str, src: str) -> None:
    """Raw file -> object containing it as .data"""
    n.build(BINARY_TO_OBJECT, out, inputs=src)


# Used instead of --just-symbols: a 64-bit MIPS ld sign-extends ELF32 addresses
# read that way, which breaks jal range checks against addresses that come from
# linker scripts.
EXPORT_SYMBOLS = Rule(
    name='export_symbols',
    command="${cross}nm -g --defined-only $in | awk '{ print $$3 \" = 0x\" $$1 \";\" }' > $out",
    description='SYMS $out',
)


def export_symbols(n: NinjaWriter, *, out: str, elf: str) -> None:
    """ELF -> linker script defining its global symbols (NAME = 0xADDR;)"""
    n.build(EXPORT_SYMBOLS, out, inputs=elf)
