/*
 * Linker file for LIN tasks.
 *
 * LIN driver tasks can be initialized on a lockstep core chosen by the application. This script should be included on
 * the core where the LIN tasks are initialized by the application software.
 *
 * ATTENTION: Except for the output section, modifications to this file are not allowed. The application may optimize the
 *            output section by using the corresponding memory aliases, e.g., RODATA_MEM_CPU1_.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

IO_LIN_ASSERT_ONCE = DEFINED(IO_LIN_ASSERT_ONCE)? IO_LIN_ASSERT_ONCE + 1 : 0;
ASSERT(IO_LIN_ASSERT_ONCE == 0, "IoLin.ld: Linker script must only be included once.");

/* Io Lin satck size in bytes */
IO_LIN_SYNC_TASK_STACK_SIZE_BYTES = 0x400;   /* 1kB */
IO_LIN_ASYNC_TASK_STACK_SIZE_BYTES = 0x400;  /* 1kB */

/* Io Lin stack size in words */
IO_LIN_SYNC_TASK_STACK_SIZE_WORDS = IO_LIN_SYNC_TASK_STACK_SIZE_BYTES / 4;
IO_LIN_ASYNC_TASK_STACK_SIZE_WORDS = IO_LIN_ASYNC_TASK_STACK_SIZE_BYTES / 4;

SECTIONS
{
    /*******************************************************************************************************************
     * Context of IoLinSyncTask
     ******************************************************************************************************************/
    CORE_SEC(.bss.drv.io.lin.sync.task) (NOLOAD) :
    {
        /* reserve stack size for IoLinSyncTask */
        . = ALIGN(8);
        IO_LIN_SYNC_TASK_MEM_START = .;

        IO_LIN_SYNC_TASK_STACK_TOP = .;
        . += IO_LIN_SYNC_TASK_STACK_SIZE_BYTES;
        IO_LIN_SYNC_TASK_STACK_BOTTOM = .;

        /* variables */
        . = ALIGN(8);
        *IoLinSyncTask.o(.bss.a8.drv.io.lin*)
        *IoLinSyncTask.o(.bss.a4.drv.io.lin*)
        *IoLinSyncTask.o(.bss.a2.drv.io.lin*)
        *IoLinSyncTask.o(.bss.a1.drv.io.lin*)
        . = ALIGN(8);
    } > CORE_SYM(BSS)


    CORE_SEC(.data.drv.io.lin.sync.task) :
    {
        /* variables */
        . = ALIGN(8);
        *IoLinSyncTask.o(.data.a8.drv.io.lin*)
        *IoLinSyncTask.o(.data.a4.drv.io.lin*)
        *IoLinSyncTask.o(.data.a2.drv.io.lin*)
        *IoLinSyncTask.o(.data.a1.drv.io.lin*)
        . = ALIGN(8);
        IO_LIN_SYNC_TASK_MEM_END = .;
    }  > CORE_SYM(DATA) AT> RODATA_MEM

    /*******************************************************************************************************************
     * Context of IoLinAsyncTask
     ******************************************************************************************************************/
    CORE_SEC(.bss.drv.io.lin.async.task) (NOLOAD) :
    {
        /* reserve stack size for IoLinAsyncTask */
        . = ALIGN(8);
        IO_LIN_ASYNC_TASK_MEM_START = .;

        IO_LIN_ASYNC_TASK_STACK_TOP = .;
        . += IO_LIN_ASYNC_TASK_STACK_SIZE_BYTES;
        IO_LIN_ASYNC_TASK_STACK_BOTTOM = .;

        /* variables */
        . = ALIGN(8);
        *IoLinAsyncTask.o(.bss.a8.drv.io.lin*)
        *IoLinAsyncTask.o(.bss.a4.drv.io.lin*)
        *IoLinAsyncTask.o(.bss.a2.drv.io.lin*)
        *IoLinAsyncTask.o(.bss.a1.drv.io.lin*)
        . = ALIGN(8);
    } > CORE_SYM(BSS)


    CORE_SEC(.data.drv.io.lin.async.task) :
    {
        /* variables */
        . = ALIGN(8);
        *IoLinAsyncTask.o(.data.a8.drv.io.lin*)
        *IoLinAsyncTask.o(.data.a4.drv.io.lin*)
        *IoLinAsyncTask.o(.data.a2.drv.io.lin*)
        *IoLinAsyncTask.o(.data.a1.drv.io.lin*)
        . = ALIGN(8);
        IO_LIN_ASYNC_TASK_MEM_END = .;
    }  > CORE_SYM(DATA) AT> RODATA_MEM

    /*******************************************************************************************************************
     * Shared/global memory area of subsystem IoLin
     ******************************************************************************************************************/
    CORE_SEC(.bss.drv.io.lin.shared) (NOLOAD) :
    {
        . = ALIGN(8);
        IO_LIN_SHARED_MEM_START = .;

        *(.bss.a8.drv.cdd.lin*)
        *(.bss.a4.drv.cdd.lin*)
        *(.bss.a2.drv.cdd.lin*)
        *(.bss.a1.drv.cdd.lin*)
        *(.bss.a8.drv.io.lin*)
        *(.bss.a4.drv.io.lin*)
        *(.bss.a2.drv.io.lin*)
        *(.bss.a1.drv.io.lin*)
        . = ALIGN(8);

    } > CORE_SYM(BSS)

    CORE_SEC(.data.drv.io.lin.shared) :
    {
        . = ALIGN(8);
        *(.data.a8.drv.cdd.lin*)
        *(.data.a4.drv.cdd.lin*)
        *(.data.a2.drv.cdd.lin*)
        *(.data.a1.drv.cdd.lin*)
        *(.data.a8.drv.io.lin*)
        *(.data.a4.drv.io.lin*)
        *(.data.a2.drv.io.lin*)
        *(.data.a1.drv.io.lin*)
        . = ALIGN(8);
        IO_LIN_SHARED_MEM_END = .;
    } > CORE_SYM(DATA) AT> RODATA_MEM
}

/***********************************************************************************************************************
 * Add sections to clear and copy table
 **********************************************************************************************************************/

SECTIONS
{
    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.lin.shared))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.lin.shared)));
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.lin.sync.task))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.lin.sync.task)));
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.lin.async.task))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.lin.async.task)));
    } > RODATA_MEM

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.data.drv.io.lin.shared))); LONG(0 + ADDR(CORE_SEC(.data.drv.io.lin.shared))); LONG(SIZEOF(CORE_SEC(.data.drv.io.lin.shared)));
        LONG(LOADADDR(CORE_SEC(.data.drv.io.lin.sync.task))); LONG(0 + ADDR(CORE_SEC(.data.drv.io.lin.sync.task))); LONG(SIZEOF(CORE_SEC(.data.drv.io.lin.sync.task)));
        LONG(LOADADDR(CORE_SEC(.data.drv.io.lin.async.task))); LONG(0 + ADDR(CORE_SEC(.data.drv.io.lin.async.task))); LONG(SIZEOF(CORE_SEC(.data.drv.io.lin.async.task)));
    } > RODATA_MEM
}

ASSERT(IO_LIN_ASYNC_TASK_MEM_START % 8 == 0, "IoLin.ld: Invalid symbol alignment.");
ASSERT(IO_LIN_ASYNC_TASK_MEM_END % 8 == 0,   "IoLin.ld: Invalid symbol alignment.");

ASSERT(IO_LIN_SYNC_TASK_MEM_START % 8 == 0, "IoLin.ld: Invalid symbol alignment.");
ASSERT(IO_LIN_SYNC_TASK_MEM_END % 8 == 0,   "IoLin.ld: Invalid symbol alignment.");

ASSERT(IO_LIN_SHARED_MEM_START % 8 == 0, "IoLin.ld: Invalid symbol alignment.");
ASSERT(IO_LIN_SHARED_MEM_END % 8 == 0,   "IoLin.ld: Invalid symbol alignment.");

ASSERT(IO_LIN_ASYNC_TASK_STACK_TOP % 8 == 0,    "IoLin.ld: Invalid symbol alignment.");
ASSERT(IO_LIN_ASYNC_TASK_STACK_BOTTOM % 8 == 0, "IoLin.ld: Invalid symbol alignment.");

ASSERT(IO_LIN_SYNC_TASK_STACK_TOP % 8 == 0,    "IoLin.ld: Invalid symbol alignment.");
ASSERT(IO_LIN_SYNC_TASK_STACK_BOTTOM % 8 == 0, "IoLin.ld: Invalid symbol alignment.");
