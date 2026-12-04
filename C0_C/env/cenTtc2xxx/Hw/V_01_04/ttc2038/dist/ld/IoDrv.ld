/*
 * Linker file for general I/O Driver tasks.
 *
 * ATTENTION: Modifications to this file are not allowed. This file must be included on the master core.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

IO_DRV_ASSERT_ONCE = DEFINED(IO_DRV_ASSERT_ONCE)? IO_DRV_ASSERT_ONCE + 1 : 0;
ASSERT(IO_DRV_ASSERT_ONCE == 0, "IoDrv.ld: Linker script must only be included once.");

IO_DRV_ASSERT_CORE_CPU0_ = 0;
ASSERT(DEFINED(CORE_SYM(IO_DRV_ASSERT_CORE)) ? 1 : 0, "IoDrv.ld must be included on core 0.");

/* Shared dependency IoDrvShared.ld. */
IO_DRV_DEP_SHARED = DEFINED(IO_DRV_SHARED_ASSERT_ONCE)? 1 : 0;
ASSERT(IO_DRV_DEP_SHARED == 0, "IoDrvShared.ld must be included after IoDrv.ld.");

/* Only use the unlocked testregions if required */
IO_DRV_TEST_MEM_START = DEFINED(IO_DRV_TEST_MEM_UNLOCK) ? IO_DRV_TEST_MEM_START : 0;
IO_DRV_TEST_MEM_END   = DEFINED(IO_DRV_TEST_MEM_UNLOCK) ? IO_DRV_TEST_MEM_END : 0;

/* Task stack sizes in bytes */
IO_DRV_SYNC_TASK_STACK_SIZE_BYTES  = 0x400; /* 1K */
IO_DRV_ASYNC_TASK_STACK_SIZE_BYTES = 0x400; /* 1K */

/* Task stack sizes in words */
IO_DRV_SYNC_TASK_STACK_SIZE_WORDS  = IO_DRV_SYNC_TASK_STACK_SIZE_BYTES / 4;
IO_DRV_ASYNC_TASK_STACK_SIZE_WORDS = IO_DRV_ASYNC_TASK_STACK_SIZE_BYTES / 4;

SECTIONS
{
    /*******************************************************************************************************************
     * Bus MPU and transaction control sets.
     ******************************************************************************************************************/

    /* Bus MPU regions. */
    CORE_SEC(.bss.drv.io.safe.drv.bus.mpu) (NOLOAD) :
    {
        /* DMA RP 0 */
        . = ALIGN(32);
        DMA_RP0_START = .;
        *(.bss.a8.drv.rp0.*)
        *(.bss.a4.drv.rp0.*)
        *(.bss.a2.drv.rp0.*)
        *(.bss.a1.drv.rp0.*)
        . = ALIGN(32);
        DMA_RP0_END = .;

        /* DMA RP 1 */
        . = ALIGN(32);
        DMA_RP1_START = .;
        *(.bss.a8.drv.rp1.*)
        *(.bss.a4.drv.rp1.*)
        *(.bss.a2.drv.rp1.*)
        *(.bss.a1.drv.rp1.*)
        . = ALIGN(32);
        DMA_RP1_END = .;

        /* DMA RP 2 */
        . = ALIGN(32);
        DMA_RP2_START = .;
        *(.bss.a8.drv.rp2.*)
        *(.bss.a4.drv.rp2.*)
        *(.bss.a2.drv.rp2.*)
        *(.bss.a1.drv.rp2.*)
        . = ALIGN(32);
        DMA_RP2_END = .;

        /* DMA RP 3 */
        . = ALIGN(32);
        DMA_RP3_START = .;
        *(.bss.a32.drv.rp3.*)
        *(.bss.a8.drv.rp3.*)
        *(.bss.a4.drv.rp3.*)
        *(.bss.a2.drv.rp3.*)
        *(.bss.a1.drv.rp3.*)
        . = ALIGN(32);
        DMA_RP3_END = .;

    } > CORE_SYM(BSS)

    /* Static (one time configured) transaction control sets the driver tasks must not access. */
    CORE_SEC(.bss.drv.io.safe.drv.tcs) (NOLOAD) :
    {
        /* The ADC TCSs are static (set up during early init and never changed). This region is only accessed during
         * early init but not by any task. */
        . = ALIGN(32);
        PCB_ADC_TCS_START = .;
        *(.bss.a32.drv.tcs.pcb.adc*)
        . = ALIGN(32);
        PCB_ADC_TCS_END = .;
    } > CORE_SYM(BSS)

    /*******************************************************************************************************************
     * Context of IoDrvSyncTask
     ******************************************************************************************************************/

    CORE_SEC(.bss.drv.io.safe.drv.sync.task) (NOLOAD) :
    {
        /* reserve stack size for IoDrvSyncTask */
        . = ALIGN(8);
        IO_DRV_SYNC_TASK_MEM_START = .;

        IO_DRV_SYNC_TASK_STACK_TOP = .;
        . += IO_DRV_SYNC_TASK_STACK_SIZE_BYTES;
        IO_DRV_SYNC_TASK_STACK_BOTTOM = .;

        /* variables */
        . = ALIGN(8);
        *IoDrvSyncTask.o(.bss.a8.drv.io.safe.drv.all*)
        *IoDrvSyncTask.o(.bss.a4.drv.io.safe.drv.all*)
        *IoDrvSyncTask.o(.bss.a2.drv.io.safe.drv.all*)
        *IoDrvSyncTask.o(.bss.a1.drv.io.safe.drv.all*)

        *IoPin.o(.bss.a8.drv.io.pin*)
        *IoPin.o(.bss.a4.drv.io.pin*)
        *IoPin.o(.bss.a2.drv.io.pin*)
        *IoPin.o(.bss.a1.drv.io.pin*)

        *IoPinDrvOwner.o(.bss.a8.drv.io.pin*)
        *IoPinDrvOwner.o(.bss.a4.drv.io.pin*)
        *IoPinDrvOwner.o(.bss.a2.drv.io.pin*)
        *IoPinDrvOwner.o(.bss.a1.drv.io.pin*)
        . = ALIGN(8);
    } > CORE_SYM(BSS)

    CORE_SEC(.data.drv.io.safe.drv.sync.task) :
    {
        /* variables */
        . = ALIGN(8);
        *IoDrvSyncTask.o(.data.a8.drv.io.safe.drv.all*)
        *IoDrvSyncTask.o(.data.a4.drv.io.safe.drv.all*)
        *IoDrvSyncTask.o(.data.a2.drv.io.safe.drv.all*)
        *IoDrvSyncTask.o(.data.a1.drv.io.safe.drv.all*)

        *IoPin.o(.data.a8.drv.io.pin*)
        *IoPin.o(.data.a4.drv.io.pin*)
        *IoPin.o(.data.a2.drv.io.pin*)
        *IoPin.o(.data.a1.drv.io.pin*)

        *IoPinDrvOwner.o(.data.a8.drv.io.pin*)
        *IoPinDrvOwner.o(.data.a4.drv.io.pin*)
        *IoPinDrvOwner.o(.data.a2.drv.io.pin*)
        *IoPinDrvOwner.o(.data.a1.drv.io.pin*)
        . = ALIGN(8);
        IO_DRV_SYNC_TASK_MEM_END = .;
    }  > CORE_SYM(DATA) AT> RODATA_MEM

    /*******************************************************************************************************************
     * Context of IoDrvAsyncTask
     ******************************************************************************************************************/

    CORE_SEC(.bss.drv.io.safe.drv.async.task) (NOLOAD) :
    {
        /* reserve stack size for IoDrvAsyncTask */
        . = ALIGN(8);
        IO_DRV_ASYNC_TASK_MEM_START = .;

        IO_DRV_ASYNC_TASK_STACK_TOP = .;
        . += IO_DRV_ASYNC_TASK_STACK_SIZE_BYTES;
        IO_DRV_ASYNC_TASK_STACK_BOTTOM = .;

        /* variables */
        . = ALIGN(8);
        *IoDrvAsyncTask.o(.bss.a8.drv.io.safe.drv.all*)
        *IoDrvAsyncTask.o(.bss.a4.drv.io.safe.drv.all*)
        *IoDrvAsyncTask.o(.bss.a2.drv.io.safe.drv.all*)
        *IoDrvAsyncTask.o(.bss.a1.drv.io.safe.drv.all*)
        . = ALIGN(8);
    } > CORE_SYM(BSS)

    CORE_SEC(.data.drv.io.safe.drv.async.task) :
    {
        /* variables */
        . = ALIGN(8);
        *IoDrvAsyncTask.o(.data.a8.drv.io.safe.drv.all*)
        *IoDrvAsyncTask.o(.data.a4.drv.io.safe.drv.all*)
        *IoDrvAsyncTask.o(.data.a2.drv.io.safe.drv.all*)
        *IoDrvAsyncTask.o(.data.a1.drv.io.safe.drv.all*)
        . = ALIGN(8);
        IO_DRV_ASYNC_TASK_MEM_END = .;
    }  > CORE_SYM(DATA) AT> RODATA_MEM

/***********************************************************************************************************************
 * Add sections to clear and copy table
 **********************************************************************************************************************/

    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.safe.drv.bus.mpu))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.safe.drv.bus.mpu)));
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.safe.drv.tcs))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.safe.drv.tcs)));
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.safe.drv.sync.task))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.safe.drv.sync.task)));
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.safe.drv.async.task))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.safe.drv.async.task)));
    } > RODATA_MEM

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.data.drv.io.safe.drv.sync.task))); LONG(0 + ADDR(CORE_SEC(.data.drv.io.safe.drv.sync.task))); LONG(SIZEOF(CORE_SEC(.data.drv.io.safe.drv.sync.task)));
        LONG(LOADADDR(CORE_SEC(.data.drv.io.safe.drv.async.task))); LONG(0 + ADDR(CORE_SEC(.data.drv.io.safe.drv.async.task))); LONG(SIZEOF(CORE_SEC(.data.drv.io.safe.drv.async.task)));
    } > RODATA_MEM
}

ASSERT(IO_DRV_SYNC_TASK_MEM_START % 8 == 0,  "IoDrv.ld: Invalid symbol alignment.");
ASSERT(IO_DRV_SYNC_TASK_MEM_END % 8 == 0,    "IoDrv.ld: Invalid symbol alignment.");
ASSERT(IO_DRV_ASYNC_TASK_MEM_START % 8 == 0, "IoDrv.ld: Invalid symbol alignment.");
ASSERT(IO_DRV_ASYNC_TASK_MEM_END % 8 == 0,   "IoDrv.ld: Invalid symbol alignment.");

ASSERT(IO_DRV_SYNC_TASK_STACK_TOP % 8 == 0,     "IoDrv.ld: Invalid symbol alignment.");
ASSERT(IO_DRV_SYNC_TASK_STACK_BOTTOM % 8 == 0,  "IoDrv.ld: Invalid symbol alignment.");
ASSERT(IO_DRV_ASYNC_TASK_STACK_TOP % 8 == 0,    "IoDrv.ld: Invalid symbol alignment.");
ASSERT(IO_DRV_ASYNC_TASK_STACK_BOTTOM % 8 == 0, "IoDrv.ld: Invalid symbol alignment.");

ASSERT(IO_DRV_TEST_MEM_START % 8 == 0, "IoDrv.ld: Invalid symbol alignment.");
ASSERT(IO_DRV_TEST_MEM_END % 8 == 0,   "IoDrv.ld: Invalid symbol alignment.");

ASSERT(DMA_RP0_START % 8 == 0, "IoDrv.ld: Invalid symbol alignment.");
ASSERT(DMA_RP0_END % 8 == 0,   "IoDrv.ld: Invalid symbol alignment.");
ASSERT(DMA_RP1_START % 8 == 0, "IoDrv.ld: Invalid symbol alignment.");
ASSERT(DMA_RP1_END % 8 == 0,   "IoDrv.ld: Invalid symbol alignment.");
ASSERT(DMA_RP3_START % 8 == 0, "IoDrv.ld: Invalid symbol alignment.");
ASSERT(DMA_RP3_END % 8 == 0,   "IoDrv.ld: Invalid symbol alignment.");

ASSERT(PCB_ADC_TCS_START % 8 == 0, "IoDrv.ld: Invalid symbol alignment.");
ASSERT(PCB_ADC_TCS_END % 8 == 0,   "IoDrv.ld: Invalid symbol alignment.");