/*
 * Linker file for the FEE tasks.
 *
 * ATTENTION: Modifications to this file are not allowed. This file must be included on the master core.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

IO_FEE_ASSERT_ONCE = DEFINED(IO_FEE_ASSERT_ONCE)? IO_FEE_ASSERT_ONCE + 1 : 0;
ASSERT(IO_FEE_ASSERT_ONCE == 0, "IoFee.ld: Linker script must only be included once.");

IO_FEE_ASSERT_CORE_CPU0_ = 0;
ASSERT(DEFINED(CORE_SYM(IO_FEE_ASSERT_CORE)) ? 1 : 0, "IoFee.ld must be included on core 0.");

/* Shared dependency IoDrvShared.ld. */
IO_DRV_DEP_SHARED = DEFINED(IO_DRV_SHARED_ASSERT_ONCE)? 1 : 0;
ASSERT(IO_DRV_DEP_SHARED == 0, "IoDrvShared.ld must be included after IoFee.ld.");

/* Io Fee stack sizes in bytes */
IO_FEE_SYNC_TASK_STACK_SIZE_BYTES      = 0x400; /* 1KB */
IO_FEE_ASYNC_TASK_STACK_SIZE_BYTES     = 0x400; /* 1KB */

/* Task stack sizes in words */
IO_FEE_SYNC_TASK_STACK_SIZE_WORDS     = IO_FEE_SYNC_TASK_STACK_SIZE_BYTES / 4;
IO_FEE_ASYNC_TASK_STACK_SIZE_WORDS    = IO_FEE_ASYNC_TASK_STACK_SIZE_BYTES / 4;

SECTIONS
{
    /*******************************************************************************************************************
     * Context of IoFeeSyncTask
     ******************************************************************************************************************/
    CORE_SEC(.bss.drv.io.fee.sync.task) (NOLOAD) :
    {
        /* reserve stack size for IoFeeSyncTask */
        . = ALIGN(8);
        IO_FEE_SYNC_TASK_MEM_START = .;

        IO_FEE_SYNC_TASK_STACK_TOP = .;
        . += IO_FEE_SYNC_TASK_STACK_SIZE_BYTES;
        IO_FEE_SYNC_TASK_STACK_BOTTOM = .;

        /* variables */
        . = ALIGN(8);
        *IoFeeSyncTask.o(.bss.a8.drv.io.fee*)
        *IoFeeSyncTask.o(.bss.a4.drv.io.fee*)
        *IoFeeSyncTask.o(.bss.a2.drv.io.fee*)
        *IoFeeSyncTask.o(.bss.a1.drv.io.fee*)
        . = ALIGN(8);
    } > CORE_SYM(BSS)

    CORE_SEC(.data.drv.io.fee.sync.task) :
    {
        /* variables */
        . = ALIGN(8);
        *IoFeeSyncTask.o(.data.a8.drv.io.fee*)
        *IoFeeSyncTask.o(.data.a4.drv.io.fee*)
        *IoFeeSyncTask.o(.data.a2.drv.io.fee*)
        *IoFeeSyncTask.o(.data.a1.drv.io.fee*)
        . = ALIGN(8);
        IO_FEE_SYNC_TASK_MEM_END = .;
    }  > CORE_SYM(DATA) AT> RODATA_MEM

    /*******************************************************************************************************************
     * Context of IoFeeAsyncTask
     ******************************************************************************************************************/
    CORE_SEC(.bss.drv.io.fee.async.task) (NOLOAD) :
    {
        /* reserve stack size for IoFeeAsyncTask */
        . = ALIGN(8);
        IO_FEE_ASYNC_TASK_MEM_START = .;

        IO_FEE_ASYNC_TASK_STACK_TOP = .;
        . += IO_FEE_ASYNC_TASK_STACK_SIZE_BYTES;
        IO_FEE_ASYNC_TASK_STACK_BOTTOM = .;

        /* variables */
        . = ALIGN(8);
        *IoFeeAsyncTask.o(.bss.a8.drv.io.fee*)
        *IoFeeAsyncTask.o(.bss.a4.drv.io.fee*)
        *IoFeeAsyncTask.o(.bss.a2.drv.io.fee*)
        *IoFeeAsyncTask.o(.bss.a1.drv.io.fee*)
        . = ALIGN(8);
    } > CORE_SYM(BSS)

    CORE_SEC(.data.drv.io.fee.async.task) :
    {
        /* variables */
        . = ALIGN(8);
        *IoFeeAsyncTask.o(.data.a8.drv.io.fee*)
        *IoFeeAsyncTask.o(.data.a4.drv.io.fee*)
        *IoFeeAsyncTask.o(.data.a2.drv.io.fee*)
        *IoFeeAsyncTask.o(.data.a1.drv.io.fee*)
        . = ALIGN(8);
        IO_FEE_ASYNC_TASK_MEM_END = .;
    }  > CORE_SYM(DATA) AT> RODATA_MEM

    /*******************************************************************************************************************
     * Shared/global memory area of subsystem IoFee
     ******************************************************************************************************************/
    CORE_SEC(.bss.drv.io.fee.shared) (NOLOAD) :
    {
        . = ALIGN(8);
        IO_FEE_SHARED_MEM_START = .;

        *(.bss.a8.drv.cdd.fee*)
        *(.bss.a4.drv.cdd.fee*)
        *(.bss.a2.drv.cdd.fee*)
        *(.bss.a1.drv.cdd.fee*)

        *(.bss.a8.drv.io.fee*)
        *(.bss.a4.drv.io.fee*)
        *(.bss.a2.drv.io.fee*)
        *(.bss.a1.drv.io.fee*)

        . = ALIGN(8);
    } > CORE_SYM(BSS)

    CORE_SEC(.data.drv.io.fee.shared) :
    {
        . = ALIGN(8);

        *(.data.a8.drv.cdd.fee*)
        *(.data.a4.drv.cdd.fee*)
        *(.data.a2.drv.cdd.fee*)
        *(.data.a1.drv.cdd.fee*)

        *(.data.a8.drv.io.fee*)
        *(.data.a4.drv.io.fee*)
        *(.data.a2.drv.io.fee*)
        *(.data.a1.drv.io.fee*)

        . = ALIGN(8);
        IO_FEE_SHARED_MEM_END = .;
    } > CORE_SYM(DATA) AT> RODATA_MEM
}

/***********************************************************************************************************************
 * Add sections to clear and copy table
 **********************************************************************************************************************/

SECTIONS
{
    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.fee.shared))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.fee.shared)));
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.fee.sync.task))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.fee.sync.task)));
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.fee.async.task))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.fee.async.task)));
    } > RODATA_MEM

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.data.drv.io.fee.shared))); LONG(0 + ADDR(CORE_SEC(.data.drv.io.fee.shared))); LONG(SIZEOF(CORE_SEC(.data.drv.io.fee.shared)));
        LONG(LOADADDR(CORE_SEC(.data.drv.io.fee.sync.task))); LONG(0 + ADDR(CORE_SEC(.data.drv.io.fee.sync.task))); LONG(SIZEOF(CORE_SEC(.data.drv.io.fee.sync.task)));
        LONG(LOADADDR(CORE_SEC(.data.drv.io.fee.async.task))); LONG(0 + ADDR(CORE_SEC(.data.drv.io.fee.async.task))); LONG(SIZEOF(CORE_SEC(.data.drv.io.fee.async.task)));
    } > RODATA_MEM
}

ASSERT(IO_FEE_ASYNC_TASK_MEM_START % 8 == 0, "IoFee.ld: Invalid symbol alignment.");
ASSERT(IO_FEE_ASYNC_TASK_MEM_END % 8 == 0,   "IoFee.ld: Invalid symbol alignment.");

ASSERT(IO_FEE_SHARED_MEM_START % 8 == 0, "IoFee.ld: Invalid symbol alignment.");
ASSERT(IO_FEE_SHARED_MEM_END % 8 == 0,   "IoFee.ld: Invalid symbol alignment.");

ASSERT(IO_FEE_ASYNC_TASK_STACK_TOP % 8 == 0,    "IoFee.ld: Invalid symbol alignment.");
ASSERT(IO_FEE_ASYNC_TASK_STACK_BOTTOM % 8 == 0, "IoFee.ld: Invalid symbol alignment.");
