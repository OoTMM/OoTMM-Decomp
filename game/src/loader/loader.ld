OUTPUT_ARCH(mips)
ENTRY(entrypoint)

SECTIONS
{
    . = 0x80000400;
    _loaderSegmentStart = .;

    .text :
    {
        KEEP(*/entry.S.o(.text))
        *(.text .text.*)
    }

    .rodata :
    {
        *(.rodata .rodata.*)
    }

    .data :
    {
        *(.data .data.*)
    }

    . = ALIGN(16);
    _loaderSegmentEnd = .;

    .bss (NOLOAD) :
    {
        _loaderSegmentBssStart = .;
        *(.bss .bss.*)
        *(COMMON)
        . = ALIGN(16);
        _loaderSegmentBssEnd = .;
    }

    /DISCARD/ :
    {
        *(.MIPS.abiflags)
        *(.reginfo)
        *(.pdr)
        *(.mdebug*)
        *(.comment)
        *(.gnu.attributes)
        *(.note.*)
    }
}

/* Games are linked to start at this address (LOADER_RAM_END in configure/loader.ts) */
ASSERT(_loaderSegmentBssEnd <= 0x80010000, "loader overflows into game memory")
