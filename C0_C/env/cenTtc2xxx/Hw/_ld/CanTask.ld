
/* Task stack size in bytes */
CANTASK_STACK_SIZE_BYTES = 0x600; /* Default 512Bytes */

/* Task stack size in words */
CANTASK_STACK_SIZE_WORDS = CANTASK_STACK_SIZE_BYTES / 4;

/* CAN manager buffer size in words */
CANTASK_BUFFER_MEMORY_BYTES = DEFINED(CANTASK_BUFFER_MEMORY_SIZE) ? CANTASK_BUFFER_MEMORY_SIZE : 9000; /* default value: max for 2390 */

SECTIONS
{

    CORE_SEC(.bss.app.matchcantask) (NOLOAD) :
    {
        . = ALIGN(8);
        CANTASK_DATA_START = .;

        /* reserve stack size */
        CANTASK_STACK_TOP = .;
        . += CANTASK_STACK_SIZE_BYTES;
        CANTASK_STACK_BOTTOM = .;

        . = ALIGN(8);

        CANTASK_BUFFER_START = .;
        . += CANTASK_BUFFER_MEMORY_BYTES;
        CANTASK_BUFFER_END = .;

        . = ALIGN(8);
        *(.bss.a8.app.matchcantask*)
        *(.bss.a4.app.matchcantask*)
        *(.bss.a2.app.matchcantask*)
        *(.bss.a1.app.matchcantask*)
        *(.bss.app.matchcantask*)
        . = ALIGN(8);
    } > CORE_SYM(BSS)

    CORE_SEC(.data.app.matchcantask) :
    {
        . = ALIGN(8);
        *(.data.a8.app.matchcantask*)
        *(.data.a4.app.matchcantask*)
        *(.data.a2.app.matchcantask*)
        *(.data.a1.app.matchcantask*)
        *(.data.app.matchcantask*)
        . = ALIGN(8);
        CANTASK_DATA_END = .;
    } > CORE_SYM(DATA) AT> RODATA_MEM

    CORE_SEC(.bss_dlmu.app.matchcantask) (NOLOAD) :
    {
        . = ALIGN(8);
        CANTASK_DATA_DLMU_START = .;
        *(.bss_dlmu.a8.app.matchcantask*)
        *(.bss_dlmu.a4.app.matchcantask*)
        *(.bss_dlmu.a2.app.matchcantask*)
        *(.bss_dlmu.a1.app.matchcantask*)
        *(.bss_dlmu.app.matchcantask*)
        . = ALIGN(8);
    } > CORE_SYM(DLMU_DATA)

    CORE_SEC(.data_dlmu.app.matchcantask) :
    {
        . = ALIGN(8);
        *(.data_dlmu.a8.app.matchcantask*)
        *(.data_dlmu.a4.app.matchcantask*)
        *(.data_dlmu.a2.app.matchcantask*)
        *(.data_dlmu.a1.app.matchcantask*)
        *(.data_dlmu.app.matchcantask*)
        . = ALIGN(8);
        CANTASK_DATA_DLMU_END = .;
    } > CORE_SYM(DLMU_DATA) AT> RODATA_MEM

    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss.app.matchcantask))); LONG(SIZEOF(CORE_SEC(.bss.app.matchcantask)));
        LONG(0 + ADDR(CORE_SEC(.bss_dlmu.app.matchcantask))); LONG(SIZEOF(CORE_SEC(.bss_dlmu.app.matchcantask)));
    } > RODATA_MEM

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.data.app.matchcantask))); LONG(0 + ADDR(CORE_SEC(.data.app.matchcantask))); LONG(SIZEOF(CORE_SEC(.data.app.matchcantask)));
        LONG(LOADADDR(CORE_SEC(.data_dlmu.app.matchcantask))); LONG(0 + ADDR(CORE_SEC(.data_dlmu.app.matchcantask))); LONG(SIZEOF(CORE_SEC(.data_dlmu.app.matchcantask)));
    } > RODATA_MEM
}
