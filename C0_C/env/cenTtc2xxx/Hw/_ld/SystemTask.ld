
/* Task stack size in bytes */
SYSTEMTASK_STACK_SIZE_BYTES = 0x200; /* Default 512Bytes */

/* Task stack size in words */
SYSTEMTASK_STACK_SIZE_WORDS = SYSTEMTASK_STACK_SIZE_BYTES / 4;


SECTIONS
{

    CORE_SEC(.bss.app.systemtask) (NOLOAD) :
    {
        . = ALIGN(8);
        SYSTEMTASK_DATA_START = .;

        /* reserve stack size */
        SYSTEMTASK_STACK_TOP = .;
        . += SYSTEMTASK_STACK_SIZE_BYTES;
        SYSTEMTASK_STACK_BOTTOM = .;

        . = ALIGN(8);
        *(.bss.a8.app.systemtask*)
        *(.bss.a4.app.systemtask*)
        *(.bss.a2.app.systemtask*)
        *(.bss.a1.app.systemtask*)
        *(.bss.app.systemtask*)
        . = ALIGN(8);
    } > CORE_SYM(BSS)

    CORE_SEC(.data.app.systemtask) :
    {
        . = ALIGN(8);
        *(.data.a8.app.systemtask*)
        *(.data.a4.app.systemtask*)
        *(.data.a2.app.systemtask*)
        *(.data.a1.app.systemtask*)
        *(.data.app.systemtask*)
        . = ALIGN(8);
        SYSTEMTASK_DATA_END = .;
    } > CORE_SYM(DATA) AT> CORE_SYM(RODATA_MEM)

    CORE_SEC(.bss_dlmu.app.systemtask) (NOLOAD) :
    {
        . = ALIGN(8);
        SYSTEMTASK_DATA_DLMU_START = .;
        *(.bss_dlmu.a8.app.systemtask*)
        *(.bss_dlmu.a4.app.systemtask*)
        *(.bss_dlmu.a2.app.systemtask*)
        *(.bss_dlmu.a1.app.systemtask*)
        *(.bss_dlmu.app.systemtask*)
        . = ALIGN(8);
    } > CORE_SYM(DLMU_DATA)

    CORE_SEC(.data_dlmu.app.systemtask) :
    {
        . = ALIGN(8);
        *(.data_dlmu.a8.app.systemtask*)
        *(.data_dlmu.a4.app.systemtask*)
        *(.data_dlmu.a2.app.systemtask*)
        *(.data_dlmu.a1.app.systemtask*)
        *(.data_dlmu.app.systemtask*)
        . = ALIGN(8);
        SYSTEMTASK_DATA_DLMU_END = .;
    } > CORE_SYM(DLMU_DATA) AT> RODATA_MEM


    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss.app.systemtask))); LONG(SIZEOF(CORE_SEC(.bss.app.systemtask)));
        LONG(0 + ADDR(CORE_SEC(.bss_dlmu.app.systemtask))); LONG(SIZEOF(CORE_SEC(.bss_dlmu.app.systemtask)));
    } > CORE_SYM(RODATA_MEM)

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.data.app.systemtask))); LONG(0 + ADDR(CORE_SEC(.data.app.systemtask))); LONG(SIZEOF(CORE_SEC(.data.app.systemtask)));
        LONG(LOADADDR(CORE_SEC(.data_dlmu.app.systemtask))); LONG(0 + ADDR(CORE_SEC(.data_dlmu.app.systemtask))); LONG(SIZEOF(CORE_SEC(.data_dlmu.app.systemtask)));
    } > CORE_SYM(RODATA_MEM)
}
