ENTRY(_start)
SECTIONS
{
    . = 0x08000000;
    .text : { *(.text*) *(.rodata*) }
    . = ALIGN(4);
    .data : { *(.data*) }
    .bss : { *(.bss*) *(COMMON) }
}
