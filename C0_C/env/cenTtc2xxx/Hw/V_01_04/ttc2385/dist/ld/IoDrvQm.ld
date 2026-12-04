/*
 * Linker file for general I/O Driver QM task.
 *
 * ATTENTION: Modifications to this file are not allowed. This linker script must be included on the core with ID 1.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

IO_DRV_QM_ASSERT_ONCE = DEFINED(IO_DRV_QM_ASSERT_ONCE)? IO_DRV_QM_ASSERT_ONCE + 1 : 0;
ASSERT(IO_DRV_QM_ASSERT_ONCE == 0, "IoDrvQm.ld: Linker script must only be included once.");

IO_DRV_QM_ASSERT_CORE_CPU1_ = 0;
ASSERT(DEFINED(CORE_SYM(IO_DRV_QM_ASSERT_CORE)) ? 1 : 0, "IoDrvQm.ld must be included on core 1.");

/* Io Drv Qm stack size in bytes */
IO_DRV_QM_SYNC_TASK_STACK_SIZE_BYTES = 0x900;   /* 2304 Bytes */

/* Io Drv Qm stack size in words */
IO_DRV_QM_SYNC_TASK_STACK_SIZE_WORDS = IO_DRV_QM_SYNC_TASK_STACK_SIZE_BYTES / 4;

SECTIONS
{
    /*******************************************************************************************************************
     * Context of IoDrvQmSyncTask
     ******************************************************************************************************************/

    CORE_SEC(.bss.drv.io.qm.drv.sync.task) (NOLOAD) :
    {
        /* reserve stack size for IoDrvQmSyncTask */
        . = ALIGN(8);
        IO_DRV_QM_SYNC_TASK_MEM_START = .;

        IO_DRV_QM_SYNC_TASK_STACK_TOP = .;
        . += IO_DRV_QM_SYNC_TASK_STACK_SIZE_BYTES;
        IO_DRV_QM_SYNC_TASK_STACK_BOTTOM = .;

        /* variables */
        . = ALIGN(8);
        *IoDrvQmSyncTask.o(.bss.a8.drv.io.qm.drv.all*)
        *IoDrvQmSyncTask.o(.bss.a4.drv.io.qm.drv.all*)
        *IoDrvQmSyncTask.o(.bss.a2.drv.io.qm.drv.all*)
        *IoDrvQmSyncTask.o(.bss.a1.drv.io.qm.drv.all*)

        /*
         * DDI subsystems - these subsystems are currently only accessed by the Qm Sync task.
         */
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.ddi*)
        *(.bss.a4.drv.cdd.ddi*)
        *(.bss.a2.drv.cdd.ddi*)
        *(.bss.a1.drv.cdd.ddi*)
        *(.bss.a8.drv.io.ddi*)
        *(.bss.a4.drv.io.ddi*)
        *(.bss.a2.drv.io.ddi*)
        *(.bss.a1.drv.io.ddi*)

        . = ALIGN(8);
    } > CORE_SYM(BSS)

    CORE_SEC(.data.drv.io.qm.drv.sync.task) :
    {
        /* variables */
        . = ALIGN(8);
        *IoDrvQmSyncTask.o(.data.a8.drv.io.qm.drv.all*)
        *IoDrvQmSyncTask.o(.data.a4.drv.io.qm.drv.all*)
        *IoDrvQmSyncTask.o(.data.a2.drv.io.qm.drv.all*)
        *IoDrvQmSyncTask.o(.data.a1.drv.io.qm.drv.all*)

        /* DDI subsystems - see comment from BSS section */
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.ddi*)
        *(.bss.a4.drv.cdd.ddi*)
        *(.bss.a2.drv.cdd.ddi*)
        *(.bss.a1.drv.cdd.ddi*)
        *(.bss.a8.drv.io.ddi*)
        *(.bss.a4.drv.io.ddi*)
        *(.bss.a2.drv.io.ddi*)
        *(.bss.a1.drv.io.ddi*)

        . = ALIGN(8);
        IO_DRV_QM_SYNC_TASK_MEM_END = .;
    }  > CORE_SYM(DATA) AT> RODATA_MEM
}

/***********************************************************************************************************************
 * Add sections to clear and copy table
 **********************************************************************************************************************/

SECTIONS
{
    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.qm.drv.sync.task))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.qm.drv.sync.task)));
    } > RODATA_MEM

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.data.drv.io.qm.drv.sync.task))); LONG(0 + ADDR(CORE_SEC(.data.drv.io.qm.drv.sync.task))); LONG(SIZEOF(CORE_SEC(.data.drv.io.qm.drv.sync.task)));
    } > RODATA_MEM
}

ASSERT(IO_DRV_QM_SYNC_TASK_MEM_START % 8 == 0, "IoDrvQm.ld: Invalid symbol alignment.");
ASSERT(IO_DRV_QM_SYNC_TASK_MEM_END % 8 == 0,   "IoDrvQm.ld: Invalid symbol alignment.");

ASSERT(IO_DRV_QM_SYNC_TASK_STACK_TOP % 8 == 0,    "IoDrvQm.ld: Invalid symbol alignment.");
ASSERT(IO_DRV_QM_SYNC_TASK_STACK_BOTTOM % 8 == 0, "IoDrvQm.ld: Invalid symbol alignment.");