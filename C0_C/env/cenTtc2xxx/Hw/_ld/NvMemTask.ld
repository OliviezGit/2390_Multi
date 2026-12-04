
/* Task stack size in bytes */
NVMEMTASK_STACK_SIZE_BYTES = 0x200; /* Default 512Bytes */

/* Task stack size in words */
NVMEMTASK_STACK_SIZE_WORDS = NVMEMTASK_STACK_SIZE_BYTES / 4;

SECTIONS
{
 

    CORE_SEC(.bss.app.nvmemtask) (NOLOAD) :
    {
        . = ALIGN(8);
        NVMEMTASK_DATA_START = .;

        /* reserve stack size */
        NVMEMTASK_STACK_TOP = .;
        . += NVMEMTASK_STACK_SIZE_BYTES;
        NVMEMTASK_STACK_BOTTOM = .;

        . = ALIGN(8);
        *(.bss.a8.app.nvmemtask*)
        *(.bss.a4.app.nvmemtask*)
        *(.bss.a2.app.nvmemtask*)
        *(.bss.a1.app.nvmemtask*)
        *(.bss.app.nvmemtask*)
        . = ALIGN(8);
    } > CORE_SYM(BSS)

    CORE_SEC(.data.app.nvmemtask) :
    {
        . = ALIGN(8);
        *(.data.a8.app.nvmemtask*)
        *(.data.a4.app.nvmemtask*)
        *(.data.a2.app.nvmemtask*)
        *(.data.a1.app.nvmemtask*)
        *(.data.app.nvmemtask*)
        . = ALIGN(8);
        NVMEMTASK_DATA_END = .;
    } > CORE_SYM(DATA) AT> RODATA_MEM

    CORE_SEC(.bss_dlmu.app.nvmemtask) (NOLOAD) :
    {
        . = ALIGN(8);
        NVMEMTASK_DATA_DLMU_START = .;
        *(.bss_dlmu.a8.app.nvmemtask*)
        *(.bss_dlmu.a4.app.nvmemtask*)
        *(.bss_dlmu.a2.app.nvmemtask*)
        *(.bss_dlmu.a1.app.nvmemtask*)
        *(.bss_dlmu.app.nvmemtask*)
        . = ALIGN(8);
    } > CORE_SYM(DLMU_DATA)

    CORE_SEC(.data_dlmu.app.nvmemtask) :
    {
        . = ALIGN(8);
        *(.data_dlmu.a8.app.nvmemtask*)
        *(.data_dlmu.a4.app.nvmemtask*)
        *(.data_dlmu.a2.app.nvmemtask*)
        *(.data_dlmu.a1.app.nvmemtask*)
        *(.data_dlmu.app.nvmemtask*)
        . = ALIGN(8);
        NVMEMTASK_DATA_DLMU_END = .;
    } > CORE_SYM(DLMU_DATA) AT> RODATA_MEM

    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss.app.nvmemtask))); LONG(SIZEOF(CORE_SEC(.bss.app.nvmemtask)));
        LONG(0 + ADDR(CORE_SEC(.bss_dlmu.app.nvmemtask))); LONG(SIZEOF(CORE_SEC(.bss_dlmu.app.nvmemtask)));
    } > RODATA_MEM

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.data.app.nvmemtask))); LONG(0 + ADDR(CORE_SEC(.data.app.nvmemtask))); LONG(SIZEOF(CORE_SEC(.data.app.nvmemtask)));
        LONG(LOADADDR(CORE_SEC(.data_dlmu.app.nvmemtask))); LONG(0 + ADDR(CORE_SEC(.data_dlmu.app.nvmemtask))); LONG(SIZEOF(CORE_SEC(.data_dlmu.app.nvmemtask)));
    } > RODATA_MEM
}
