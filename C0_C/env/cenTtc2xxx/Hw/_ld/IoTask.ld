
/* Task stack size in bytes */
IOTASK_STACK_SIZE_BYTES = 0x200; /* Default 512Bytes */

/* Task stack size in words */
IOTASK_STACK_SIZE_WORDS = IOTASK_STACK_SIZE_BYTES / 4;

SECTIONS
{
    CORE_SEC(.bss.app.iotask) (NOLOAD) :
    {
        . = ALIGN(8);
        IOTASK_DATA_START = .;

        /* reserve stack size */
        IOTASK_STACK_TOP = .;
        . += IOTASK_STACK_SIZE_BYTES;
        IOTASK_STACK_BOTTOM = .;

        . = ALIGN(8);
        *(.bss.a8.app.iotask*)
        *(.bss.a4.app.iotask*)
        *(.bss.a2.app.iotask*)
        *(.bss.a1.app.iotask*)
        *(.bss.app.iotask*)
        . = ALIGN(8);
    } > CORE_SYM(BSS)

    CORE_SEC(.data.app.iotask) :
    {
        . = ALIGN(8);
        *(.data.a8.app.iotask*)
        *(.data.a4.app.iotask*)
        *(.data.a2.app.iotask*)
        *(.data.a1.app.iotask*)
        *(.data.app.iotask*)
        . = ALIGN(8);
        IOTASK_DATA_END = .;
    } > CORE_SYM(DATA) AT> RODATA_MEM

    CORE_SEC(.bss_dlmu.app.iotask) (NOLOAD) :
    {
        . = ALIGN(8);
        IOTASK_DATA_DLMU_START = .;
        *(.bss_dlmu.a8.app.iotask*)
        *(.bss_dlmu.a4.app.iotask*)
        *(.bss_dlmu.a2.app.iotask*)
        *(.bss_dlmu.a1.app.iotask*)
        *(.bss_dlmu.app.iotask*)
        . = ALIGN(8);
    } > CORE_SYM(DLMU_DATA)

    CORE_SEC(.data_dlmu.app.iotask) :
    {
        . = ALIGN(8);
        *(.data_dlmu.a8.app.iotask*)
        *(.data_dlmu.a4.app.iotask*)
        *(.data_dlmu.a2.app.iotask*)
        *(.data_dlmu.a1.app.iotask*)
        *(.data_dlmu.app.iotask*)
        . = ALIGN(8);
        IOTASK_DATA_DLMU_END = .;
    } > CORE_SYM(DLMU_DATA) AT> RODATA_MEM

    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss.app.iotask))); LONG(SIZEOF(CORE_SEC(.bss.app.iotask)));
        LONG(0 + ADDR(CORE_SEC(.bss_dlmu.app.iotask))); LONG(SIZEOF(CORE_SEC(.bss_dlmu.app.iotask)));
    } > RODATA_MEM

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.data.app.iotask))); LONG(0 + ADDR(CORE_SEC(.data.app.iotask))); LONG(SIZEOF(CORE_SEC(.data.app.iotask)));
        LONG(LOADADDR(CORE_SEC(.data_dlmu.app.iotask))); LONG(0 + ADDR(CORE_SEC(.data_dlmu.app.iotask))); LONG(SIZEOF(CORE_SEC(.data_dlmu.app.iotask)));
    } > RODATA_MEM
}
