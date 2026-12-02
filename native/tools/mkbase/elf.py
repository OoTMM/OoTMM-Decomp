"""Reading what the build needs from our ELF files: symbols, and the loadable image"""
from __future__ import annotations

import struct
from dataclasses import dataclass

from elftools.elf.elffile import ELFFile


@dataclass
class Elf:
    # Name -> value. With duplicate (local) names, the last one wins
    symbols: dict[str, int]
    # Loadable contents laid out by load address (LMA), starting at `base`
    image: bytes
    base: int

    def symbol(self, name: str) -> int:
        try:
            return self.symbols[name]
        except KeyError:
            raise KeyError(f'Symbol not found: {name}') from None

    def load(self, start: int, end: int) -> bytes:
        """Bytes between two load addresses"""
        return self.image[start - self.base:end - self.base]


def read_elf(path: str) -> Elf:
    with open(path, 'rb') as f:
        elf = ELFFile(f)
        return Elf(symbols=_read_symbols(elf), **_read_image(elf))


def _read_image(elf: ELFFile) -> dict:
    """Same layout as `objcopy -O binary`: each loadable segment at its physical address"""
    segments = [s for s in elf.iter_segments() if s['p_type'] == 'PT_LOAD' and s['p_filesz'] > 0]
    if not segments:
        return {'image': b'', 'base': 0}
    base = min(s['p_paddr'] for s in segments)
    end = max(s['p_paddr'] + s['p_filesz'] for s in segments)
    image = bytearray(end - base)
    for s in segments:
        offset = s['p_paddr'] - base
        image[offset:offset + s['p_filesz']] = s.data()
    return {'image': bytes(image), 'base': base}


def _read_symbols(elf: ELFFile) -> dict[str, int]:
    """
    Decoded directly from the section data: pyelftools' symbol objects take
    seconds for the ~100k symbols of a game ELF.
    """
    if elf.elfclass != 32 or elf.little_endian:
        raise ValueError('Expected a 32-bit big-endian ELF')
    symtab = elf.get_section_by_name('.symtab')
    strtab = elf.get_section(symtab['sh_link']).data()
    symbols = {}
    # Elf32_Sym: name, value, size, info, other, shndx
    for name_offset, value, _size, _info, _other, _shndx in struct.iter_unpack('>IIIBBH', symtab.data()):
        if name_offset:
            symbols[strtab[name_offset:strtab.index(b'\0', name_offset)].decode()] = value
    return symbols
