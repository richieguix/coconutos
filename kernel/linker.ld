ENTRY(_start)           /* Entry point is _start from kernel_entry.asm */

SECTIONS {
    . = 0x1000;         /* Kernel loads at 0x1000 */
    
    .text : {           /* Code section */
        *(.text)
    }
    
    .rodata : {         /* Read-only data */
        *(.rodata)
    }
    
    .data : {           /* Initialized data */
        *(.data)
    }
    
    .bss : {            /* Uninitialized data */
        *(.bss)
    }
}
