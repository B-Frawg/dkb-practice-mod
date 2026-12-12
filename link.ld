OUTPUT_FORMAT(elf64-littleaarch64)
ENTRY(__module_start)

PHDRS
{
    text    PT_LOAD FLAGS(5);
    rodata  PT_LOAD FLAGS(4);
    data    PT_LOAD FLAGS(6);
    dynamic PT_DYNAMIC;
}

SECTIONS
{
    . = 0;
    HIDDEN(__text_start = .);
    .text : { KEEP(*(.text.crt0)) *(.text .text.*) } :text
    .plt  : { *(.plt .plt.*) } :text
    HIDDEN(__text_end = .);

    . = ALIGN(0x1000);
    HIDDEN(__ro_start = .);
    .rodata    : { KEEP(*(.rodata.mod0)) *(.rodata .rodata.*) } :rodata
    .dynsym    : { *(.dynsym) } :rodata
    .dynstr    : { *(.dynstr) } :rodata
    .hash      : { *(.hash) } :rodata
    .gnu.hash  : { *(.gnu.hash) } :rodata
    .rela.dyn  : { *(.rela.dyn) } :rodata
    .rela.plt  : { *(.rela.plt) } :rodata
    .eh_frame_hdr : { HIDDEN(__eh_frame_hdr_start = .); *(.eh_frame_hdr) HIDDEN(__eh_frame_hdr_end = .); } :rodata
    .eh_frame  : { *(.eh_frame) } :rodata
    HIDDEN(__ro_end = .);

    . = ALIGN(0x1000);
    HIDDEN(__data_start = .);
    .data.rel.ro : { *(.data.rel.ro .data.rel.ro.*) } :data
    .dynamic     : { *(.dynamic) } :data :dynamic
    .got         : { *(.got) } :data
    .got.plt     : { *(.got.plt) } :data
    .data        : { *(.data .data.*) } :data
    . = ALIGN(8);
    HIDDEN(__data_end = .);
    HIDDEN(__bss_start__ = .);
    .bss (NOLOAD) : { *(.bss .bss.* COMMON) . = ALIGN(8); } :data
    HIDDEN(__bss_end__ = .);

    /DISCARD/ : { *(.interp) *(.comment) *(.note .note.*) }
}
