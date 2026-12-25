/* S32K344, CM7_0 only. Conservative ranges: the HSE firmware areas are not used. */
ENTRY(Reset_Handler)

MEMORY
{
    flash (rx)  : ORIGIN = 0x00400000, LENGTH = 0x003D4000
    ram   (rwx) : ORIGIN = 0x20400000, LENGTH = 0x00030000
}

__ram_start = ORIGIN(ram);
__ram_end = ORIGIN(ram) + LENGTH(ram);
__stack_top = __ram_end;

SECTIONS
{
    .boot_header : { KEEP(*(.boot_header)) } > flash
    .vectors : ALIGN(1024) { KEEP(*(.vectors)) } > flash
    .text : ALIGN(4) { *(.text*) *(.rodata*) . = ALIGN(4); } > flash
    .ARM.exidx : { *(.ARM.exidx*) } > flash
    .data : ALIGN(4)
    {
        __data_start = .;
        *(.data*)
        . = ALIGN(4);
        __data_end = .;
    } > ram AT > flash
    __data_load = LOADADDR(.data);
    .bss (NOLOAD) : ALIGN(4) { *(.bss*) *(COMMON) } > ram
}
