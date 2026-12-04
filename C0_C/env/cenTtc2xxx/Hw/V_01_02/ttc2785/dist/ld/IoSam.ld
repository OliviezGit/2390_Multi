/*
 * Linker file for SAM task.
 *
 * ATTENTION: Modifications to this file are not allowed. This linker script must be included on the core with ID 1.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

IO_SAM_QM_ASSERT_ONCE = DEFINED(IO_SAM_QM_ASSERT_ONCE)? IO_SAM_QM_ASSERT_ONCE + 1 : 0;
ASSERT(IO_SAM_QM_ASSERT_ONCE == 0, "IoSam.ld: Linker script must only be included once.");

IO_SAM_QM_ASSERT_CORE_CPU1_ = 0;
ASSERT(DEFINED(CORE_SYM(IO_SAM_QM_ASSERT_CORE)) ? 1 : 0, "IoSam.ld must be included on core 1.");

/* Io Sam satck size in bytes */
IO_SAM_SYNC_TASK_STACK_SIZE_BYTES = 0x400;   /* 1kB */
IO_SAM_ASYNC_TASK_STACK_SIZE_BYTES = 0x400;  /* 1kB */

/* Io Sam stack size in words */
IO_SAM_SYNC_TASK_STACK_SIZE_WORDS = IO_SAM_SYNC_TASK_STACK_SIZE_BYTES / 4;
IO_SAM_ASYNC_TASK_STACK_SIZE_WORDS = IO_SAM_ASYNC_TASK_STACK_SIZE_BYTES / 4;

SECTIONS
{
    /*******************************************************************************************************************
     * Context of IoSamSyncTask
     ******************************************************************************************************************/
    CORE_SEC(.bss.drv.io.sam.sync.task) (NOLOAD) :
    {
        /* reserve stack size for IoSamSyncTask */
        . = ALIGN(8);
        IO_SAM_SYNC_TASK_MEM_START = .;

        IO_SAM_SYNC_TASK_STACK_TOP = .;
        . += IO_SAM_SYNC_TASK_STACK_SIZE_BYTES;
        IO_SAM_SYNC_TASK_STACK_BOTTOM = .;

        /* variables */
        . = ALIGN(8);
        *IoSamSyncTask.o(.bss.a8.drv.io.sam*)
        *IoSamSyncTask.o(.bss.a4.drv.io.sam*)
        *IoSamSyncTask.o(.bss.a2.drv.io.sam*)
        *IoSamSyncTask.o(.bss.a1.drv.io.sam*)
        . = ALIGN(8);
    } > CORE_SYM(BSS)


    CORE_SEC(.data.drv.io.sam.sync.task) :
    {
        /* variables */
        . = ALIGN(8);
        *IoSamSyncTask.o(.data.a8.drv.io.sam*)
        *IoSamSyncTask.o(.data.a4.drv.io.sam*)
        *IoSamSyncTask.o(.data.a2.drv.io.sam*)
        *IoSamSyncTask.o(.data.a1.drv.io.sam*)
        . = ALIGN(8);
        IO_SAM_SYNC_TASK_MEM_END = .;
    }  > CORE_SYM(DATA) AT> CORE_SYM(RODATA_MEM)

    /*******************************************************************************************************************
     * Context of IoSamAsyncTask
     ******************************************************************************************************************/
    CORE_SEC(.bss.drv.io.sam.async.task) (NOLOAD) :
    {
        /* reserve stack size for IoSamAsyncTask */
        . = ALIGN(8);
        IO_SAM_ASYNC_TASK_MEM_START = .;

        IO_SAM_ASYNC_TASK_STACK_TOP = .;
        . += IO_SAM_ASYNC_TASK_STACK_SIZE_BYTES;
        IO_SAM_ASYNC_TASK_STACK_BOTTOM = .;

        /* variables */
        . = ALIGN(8);
        *IoSamAsyncTask.o(.bss.a8.drv.io.sam*)
        *IoSamAsyncTask.o(.bss.a4.drv.io.sam*)
        *IoSamAsyncTask.o(.bss.a2.drv.io.sam*)
        *IoSamAsyncTask.o(.bss.a1.drv.io.sam*)
        . = ALIGN(8);
    } > CORE_SYM(BSS)


    CORE_SEC(.data.drv.io.sam.async.task) :
    {
        /* variables */
        . = ALIGN(8);
        *IoSamAsyncTask.o(.data.a8.drv.io.sam*)
        *IoSamAsyncTask.o(.data.a4.drv.io.sam*)
        *IoSamAsyncTask.o(.data.a2.drv.io.sam*)
        *IoSamAsyncTask.o(.data.a1.drv.io.sam*)
        . = ALIGN(8);
        IO_SAM_ASYNC_TASK_MEM_END = .;
    }  > CORE_SYM(DATA) AT> CORE_SYM(RODATA_MEM)

    /*******************************************************************************************************************
     * Shared/global memory area of subsystem IoSam
     ******************************************************************************************************************/
    CORE_SEC(.bss.drv.io.sam.shared) (NOLOAD) :
    {
        . = ALIGN(8);
        IO_SAM_SHARED_MEM_START = .;

        . = ALIGN(32);
        /* MCAL - mem assigned to Core1 */
        *(CORE_SEC(.bss.a32.mcal.dma*))
        *(CORE_SEC(.bss.a32.mcal.spi*))
        *(CORE_SEC(.bss.a16.mcal.dma*))
        *(CORE_SEC(.bss.a16.mcal.spi*))
        *(CORE_SEC(.bss.a8.mcal.dma*))
        *(CORE_SEC(.bss.a8.mcal.spi*))
        *(CORE_SEC(.bss.a4.mcal.dma*))
        *(CORE_SEC(.bss.a4.mcal.spi*))
        *(CORE_SEC(.bss.a2.mcal.dma*))
        *(CORE_SEC(.bss.a2.mcal.spi*))
        *(CORE_SEC(.bss.a1.mcal.dma*))
        *(CORE_SEC(.bss.a1.mcal.spi*))
        *(CORE_SEC(.bss.mcal.dma*))
        *(CORE_SEC(.bss.mcal.spi*))

        . = ALIGN(8);
        *(.bss.a8.drv.cdd.sam*)
        *(.bss.a4.drv.cdd.sam*)
        *(.bss.a2.drv.cdd.sam*)
        *(.bss.a1.drv.cdd.sam*)
        *(.bss.a8.drv.io.sam*)
        *(.bss.a4.drv.io.sam*)
        *(.bss.a2.drv.io.sam*)
        *(.bss.a1.drv.io.sam*)
        . = ALIGN(32);
    } > CORE_SYM(BSS)

    CORE_SEC(.data.drv.io.sam.shared) :
    {
        . = ALIGN(32);
        /* MCAL - mem assigned to Core1 */
        *(CORE_SEC(.data.a32.mcal.dma*))
        *(CORE_SEC(.data.a32.mcal.spi*))
        *(CORE_SEC(.data.a16.mcal.dma*))
        *(CORE_SEC(.data.a16.mcal.spi*))
        *(CORE_SEC(.data.a8.mcal.dma*))
        *(CORE_SEC(.data.a8.mcal.spi*))
        *(CORE_SEC(.data.a4.mcal.dma*))
        *(CORE_SEC(.data.a4.mcal.spi*))
        *(CORE_SEC(.data.a2.mcal.dma*))
        *(CORE_SEC(.data.a2.mcal.spi*))
        *(CORE_SEC(.data.a1.mcal.dma*))
        *(CORE_SEC(.data.a1.mcal.spi*))
        *(CORE_SEC(.data.mcal.dma*))
        *(CORE_SEC(.data.mcal.spi*))

        . = ALIGN(8);
        *(.data.a8.drv.cdd.sam*)
        *(.data.a4.drv.cdd.sam*)
        *(.data.a2.drv.cdd.sam*)
        *(.data.a1.drv.cdd.sam*)
        *(.data.a8.drv.io.sam*)
        *(.data.a4.drv.io.sam*)
        *(.data.a2.drv.io.sam*)
        *(.data.a1.drv.io.sam*)

        . = ALIGN(32);
        IO_SAM_SHARED_MEM_END = .;
    } > CORE_SYM(DATA) AT> CORE_SYM(RODATA_MEM)
}

/***********************************************************************************************************************
 * Add sections to clear and copy table
 **********************************************************************************************************************/

SECTIONS
{
    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.sam.shared))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.sam.shared)));
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.sam.sync.task))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.sam.sync.task)));
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.sam.async.task))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.sam.async.task)));
    } > CORE_SYM(RODATA_MEM)

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.data.drv.io.sam.shared))); LONG(0 + ADDR(CORE_SEC(.data.drv.io.sam.shared))); LONG(SIZEOF(CORE_SEC(.data.drv.io.sam.shared)));
        LONG(LOADADDR(CORE_SEC(.data.drv.io.sam.sync.task))); LONG(0 + ADDR(CORE_SEC(.data.drv.io.sam.sync.task))); LONG(SIZEOF(CORE_SEC(.data.drv.io.sam.sync.task)));
        LONG(LOADADDR(CORE_SEC(.data.drv.io.sam.async.task))); LONG(0 + ADDR(CORE_SEC(.data.drv.io.sam.async.task))); LONG(SIZEOF(CORE_SEC(.data.drv.io.sam.async.task)));
    } > CORE_SYM(RODATA_MEM)
}

ASSERT(IO_SAM_ASYNC_TASK_MEM_START % 8 == 0, "IoSam.ld: Invalid symbol alignment.");
ASSERT(IO_SAM_ASYNC_TASK_MEM_END % 8 == 0,   "IoSam.ld: Invalid symbol alignment.");

ASSERT(IO_SAM_SYNC_TASK_MEM_START % 8 == 0, "IoSam.ld: Invalid symbol alignment.");
ASSERT(IO_SAM_SYNC_TASK_MEM_END % 8 == 0,   "IoSam.ld: Invalid symbol alignment.");

ASSERT(IO_SAM_SHARED_MEM_START % 8 == 0, "IoSam.ld: Invalid symbol alignment.");
ASSERT(IO_SAM_SHARED_MEM_END % 8 == 0,   "IoSam.ld: Invalid symbol alignment.");

ASSERT(IO_SAM_ASYNC_TASK_STACK_TOP % 8 == 0,    "IoSam.ld: Invalid symbol alignment.");
ASSERT(IO_SAM_ASYNC_TASK_STACK_BOTTOM % 8 == 0, "IoSam.ld: Invalid symbol alignment.");

ASSERT(IO_SAM_SYNC_TASK_STACK_TOP % 8 == 0,    "IoSam.ld: Invalid symbol alignment.");
ASSERT(IO_SAM_SYNC_TASK_STACK_BOTTOM % 8 == 0, "IoSam.ld: Invalid symbol alignment.");
