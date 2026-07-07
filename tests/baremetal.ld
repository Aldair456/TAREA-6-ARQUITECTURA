/* Linker script bare-metal RV32I
   Todo empieza en 0x00000000, stack en el tope de la memoria (1MB) */

ENTRY(_start)

SECTIONS {
    . = 0x00000000;

    .text : {
        *(.text.startup)
        *(.text*)
    }

    .rodata : { *(.rodata*) }

    .data : { *(.data*) }

    .bss : {
        *(.bss*)
        *(COMMON)
    }

    /* Stack al tope de la memoria del simulador (1MB - 4) */
    _stack_top = 0x000FFFFC;
}
