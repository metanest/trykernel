OUTPUT_ARCH("riscv")
OUTPUT_FORMAT("elf32-littleriscv")

ENTRY(start)

MEMORY {
    FLASH (rx)	: ORIGIN = 0x00000000, LENGTH = 16K
    SRAM (rw)	: ORIGIN = 0x20000000, LENGTH = 2K
}

SECTIONS {
    .start : {
        *(.start)
    } >FLASH
    .vector : {
        *(.vector)
    } >FLASH

    .text : ALIGN(16) {
        *(.text .text.*)
    } >FLASH

    .rodata : {
        *(.rodata .rodata.*)
        *(.note.*)
    } >FLASH

    /* needs to be 1KiB aligned */
    .vector_ram (NOLOAD) : {
        *(.vector_ram)
    } >SRAM

    __data_org = LOADADDR(.data);
    .data : ALIGN(4) {
        __data_start = .;
        *(.data .data.*)
    } >SRAM AT>FLASH

    .sdata : {
        __global_pointer$ = . + 0x400;
        . = ALIGN(16);
        *(.srodata.cst16)
        *(.srodata.cst8)
        *(.srodata.cst4)
        *(.srodata.cst2)
        *(.srodata .srodata.*)
        *(.sdata .sdata.*)
        . = ALIGN(4);
        __data_end = .;
    } >SRAM AT>FLASH

    .sbss (NOLOAD) : ALIGN(4) {
        __bss_start = .;
        *(.sbss .sbss.*)
    } >SRAM

    .bss (NOLOAD) : {
        *(.bss .bss.*)
        *(COMMON)
        . = ALIGN(4);
        __bss_end = .;
    } >SRAM
}
