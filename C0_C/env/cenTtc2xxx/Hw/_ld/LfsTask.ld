
/* Task stack size in bytes */
LFSTASK_STACK_SIZE_BYTES =  DEFINED(LFSTASK_STACK_SIZE_BYTES) ? LFSTASK_STACK_SIZE_BYTES : 0x800; /* Default 2KB */

/* Task stack size in words */
LFSTASK_STACK_SIZE_WORDS = LFSTASK_STACK_SIZE_BYTES / 4;


SECTIONS
{

    CORE_SEC(.bss.app.matchlfstask) (NOLOAD) :
    {
        . = ALIGN(8);
        LFSTASK_DATA_START = .;

        /* reserve stack size */
        LFSTASK_STACK_TOP = .;
        . += LFSTASK_STACK_SIZE_BYTES;
        LFSTASK_STACK_BOTTOM = .;

        . = ALIGN(8);
        *(.bss.a8.app.matchlfstask*)
        *(.bss.a8.app.matchlfstask.*)
        *(.bss.a4.app.matchlfstask*)
        *(.bss.a4.app.matchlfstask.*)
        *(.bss.a2.app.matchlfstask*)
        *(.bss.a2.app.matchlfstask.*)
        *(.bss.a1.app.matchlfstask*)
        *(.bss.a1.app.matchlfstask.*)
        *(.bss.app.matchlfstask*)
        *(.bss.app.matchlfstask.*)
        . = ALIGN(8);
    } > CORE_SYM(BSS)

    CORE_SEC(.data.app.matchlfstask) :
    {
        . = ALIGN(8);
        *(.data.a8.app.matchlfstask*)
        *(.data.a8.app.matchlfstask.*)
        *(.data.a4.app.matchlfstask*)
        *(.data.a4.app.matchlfstask.*)
        *(.data.a2.app.matchlfstask*)
        *(.data.a2.app.matchlfstask.*)
        *(.data.a1.app.matchlfstask*)
        *(.data.a1.app.matchlfstask.*)
        *(.data.app.matchlfstask*)
        *(.data.app.matchlfstask.*)
        . = ALIGN(8);
        LFSTASK_DATA_END = .;
    } > CORE_SYM(DATA) AT> CORE_SYM(RODATA_MEM)

    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss.app.matchlfstask))); LONG(SIZEOF(CORE_SEC(.bss.app.matchlfstask)));
    } > CORE_SYM(RODATA_MEM)

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.data.app.matchlfstask))); LONG(0 + ADDR(CORE_SEC(.data.app.matchlfstask))); LONG(SIZEOF(CORE_SEC(.data.app.matchlfstask)));
    } > CORE_SYM(RODATA_MEM)
}
