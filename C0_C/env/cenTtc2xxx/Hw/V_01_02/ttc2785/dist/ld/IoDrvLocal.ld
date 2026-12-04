/*
 * Linker file for general I/O Driver tasks.
 *
 * ATTENTION: Modifications to this file are not allowed. This linker script must be included by the main linker script
 *            immediately after the opening of the clear and copy tables.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

ASSERT(DEFINED(BSP_BEGIN_ASSERT_ONCE)? 1 : 0, "BspTablesBegin.ld must be included before IoDrvLocal.ld.");

IO_DRV_PERIODIC_TASK_STACK_SIZE_BYTES = 0x400; /* 1K */
IO_DRV_PERIODIC_TASK_STACK_SIZE_WORDS = IO_DRV_PERIODIC_TASK_STACK_SIZE_BYTES / 4;

/* Linked to the local PSPR view. Each core has a copy in its PSPR */
SECTIONS
{
    .text.drv.io.drv.fast.local :
    {
        . = ALIGN(32);
        IO_DRV_FAST_CODE_START = .;
        /* This section is currently empty but kept for future use to link code for faster execution to the local PSPR
         * of each core. */
        . = ALIGN(32);
        IO_DRV_FAST_CODE_END = .;
    } > LOCAL_FASTCODE_MEM AT> RODATA_MEM
}

/* Linked to the local DSPR view. Each core has a copy in its DSPR */
SECTIONS
{
    /*******************************************************************************************************************
     * Context of IoDrvPeriodicTask (exists on all cores)
     ******************************************************************************************************************/
    .bss.drv.io.drv.periodic.task (NOLOAD) :
    {
        . = ALIGN(8);
        IO_DRV_PERIODIC_TASK_MEM_START = .;

        /* reserve stack size for IoDrvPeriodicTask */
        /* TODO: TTC2000-8341 optimize stack usage across cores */
        . = ALIGN(8);
        IO_DRV_PERIODIC_TASK_STACK_TOP = .;
        . += IO_DRV_PERIODIC_TASK_STACK_SIZE_BYTES;
        IO_DRV_PERIODIC_TASK_STACK_BOTTOM = .;

        /* variables */
        . = ALIGN(8);
        *IoDrvPeriodicTask.o(.bss.a8.drv.io.local.drv.all*)
        *IoDrvPeriodicTask.o(.bss.a4.drv.io.local.drv.all*)
        *IoDrvPeriodicTask.o(.bss.a2.drv.io.local.drv.all*)
        *IoDrvPeriodicTask.o(.bss.a1.drv.io.local.drv.all*)
        *IoWdtDrv.o(.bss.a8.drv.io.local.wdt*)
        *IoWdtDrv.o(.bss.a4.drv.io.local.wdt*)
        *IoWdtDrv.o(.bss.a2.drv.io.local.wdt*)
        *IoWdtDrv.o(.bss.a1.drv.io.local.wdt*)
        . = ALIGN(8);
    } > LOCAL_MEM

    .data.drv.io.drv.periodic.task :
    {
        /* variables */
        . = ALIGN(8);
        *IoDrvPeriodicTask.o(.data.a8.drv.io.local.drv.all*)
        *IoDrvPeriodicTask.o(.data.a4.drv.io.local.drv.all*)
        *IoDrvPeriodicTask.o(.data.a2.drv.io.local.drv.all*)
        *IoDrvPeriodicTask.o(.data.a1.drv.io.local.drv.all*)
        *IoWdtDrv.o(.data.a8.drv.io.local.wdt*)
        *IoWdtDrv.o(.data.a4.drv.io.local.wdt*)
        *IoWdtDrv.o(.data.a2.drv.io.local.wdt*)
        *IoWdtDrv.o(.data.a1.drv.io.local.wdt*)
        . = ALIGN(8);
        IO_DRV_PERIODIC_TASK_MEM_END = .;
    }  > LOCAL_MEM AT> RODATA_MEM

    /*******************************************************************************************************************
     * Shared local memory area of subsystem IoDrv
     ******************************************************************************************************************/
    .bss.drv.io.local.drv (NOLOAD) : FLAGS(aw)
    {
        . = ALIGN(8);
        IO_LOCAL_DRV_MEM_START = .;
        *(.bss.a8.drv.io.local.drv.all*)
        *(.bss.a4.drv.io.local.drv.all*)
        *(.bss.a2.drv.io.local.drv.all*)
        *(.bss.a1.drv.io.local.drv.all*)

        . = ALIGN(8);
        *(.bss.a8.drv.io.local.ecu*)
        *(.bss.a4.drv.io.local.ecu*)
        *(.bss.a2.drv.io.local.ecu*)
        *(.bss.a1.drv.io.local.ecu*)

        . = ALIGN(8);
        IO_LOCAL_MCAL_MEM_START = .;
        *(.bss.a8.mcal.local*)
        *(.bss.a4.mcal.local*)
        *(.bss.a2.mcal.local*)
        *(.bss.a1.mcal.local*)

        . = ALIGN(8);
    } > LOCAL_MEM

    .data.drv.io.local.drv (NOLOAD) :
    {
        . = ALIGN(8);
        *(.data.a8.mcal.local*)
        *(.data.a4.mcal.local*)
        *(.data.a2.mcal.local*)
        *(.data.a1.mcal.local*)

        . = ALIGN(8);
        IO_LOCAL_MCAL_MEM_END = .;
        *(.data.a8.drv.io.local.drv.all*)
        *(.data.a4.drv.io.local.drv.all*)
        *(.data.a2.drv.io.local.drv.all*)
        *(.data.a1.drv.io.local.drv.all*)

        . = ALIGN(8);
        *(.data.a8.drv.io.local.ecu*)
        *(.data.a4.drv.io.local.ecu*)
        *(.data.a2.drv.io.local.ecu*)
        *(.data.a1.drv.io.local.ecu*)

        . = ALIGN(8);
        IO_LOCAL_DRV_MEM_END = .;
    }  > LOCAL_MEM AT> RODATA_MEM
}

/***********************************************************************************************************************
 * CORE[x] Clear & Copy tables
 **********************************************************************************************************************/

SECTIONS
{
    /* CORE 0 */
    .CPU0.clear_sec :
    {
        LONG(0 + ADDR(.bss.drv.io.local.drv));         LONG(SIZEOF(.bss.drv.io.local.drv));
        LONG(0 + ADDR(.bss.drv.io.drv.periodic.task)); LONG(SIZEOF(.bss.drv.io.drv.periodic.task));
    } > RODATA_MEM

    .CPU0.copy_sec :
    {
        LONG(LOADADDR(.text.drv.io.drv.fast.local));    LONG(0 + ADDR(.text.drv.io.drv.fast.local));    LONG(SIZEOF(.text.drv.io.drv.fast.local));
        LONG(LOADADDR(.data.drv.io.local.drv));         LONG(0 + ADDR(.data.drv.io.local.drv));         LONG(SIZEOF(.data.drv.io.local.drv));
        LONG(LOADADDR(.data.drv.io.drv.periodic.task)); LONG(0 + ADDR(.data.drv.io.drv.periodic.task)); LONG(SIZEOF(.data.drv.io.drv.periodic.task));
    } > RODATA_MEM

    /* CORE 1 */
    .CPU1.clear_sec :
    {
        LONG(0 + ADDR(.bss.drv.io.local.drv));         LONG(SIZEOF(.bss.drv.io.local.drv));
        LONG(0 + ADDR(.bss.drv.io.drv.periodic.task)); LONG(SIZEOF(.bss.drv.io.drv.periodic.task));
    } > RODATA_MEM

    .CPU1.copy_sec :
    {
        LONG(LOADADDR(.text.drv.io.drv.fast.local));    LONG(0 + ADDR(.text.drv.io.drv.fast.local));    LONG(SIZEOF(.text.drv.io.drv.fast.local));
        LONG(LOADADDR(.data.drv.io.local.drv));         LONG(0 + ADDR(.data.drv.io.local.drv));         LONG(SIZEOF(.data.drv.io.local.drv));
        LONG(LOADADDR(.data.drv.io.local.drv));         LONG(0 + ADDR(.data.drv.io.local.drv));         LONG(SIZEOF(.data.drv.io.local.drv));
        LONG(LOADADDR(.data.drv.io.drv.periodic.task)); LONG(0 + ADDR(.data.drv.io.drv.periodic.task)); LONG(SIZEOF(.data.drv.io.drv.periodic.task));
    } > RODATA_MEM

    /* CORE 2 */
    .CPU2.clear_sec :
    {
        LONG(0 + ADDR(.bss.drv.io.local.drv));         LONG(SIZEOF(.bss.drv.io.local.drv));
        LONG(0 + ADDR(.bss.drv.io.drv.periodic.task)); LONG(SIZEOF(.bss.drv.io.drv.periodic.task));
    } > RODATA_MEM

    .CPU2.copy_sec :
    {
        LONG(LOADADDR(.text.drv.io.drv.fast.local));    LONG(0 + ADDR(.text.drv.io.drv.fast.local));    LONG(SIZEOF(.text.drv.io.drv.fast.local));
        LONG(LOADADDR(.data.drv.io.local.drv));         LONG(0 + ADDR(.data.drv.io.local.drv));         LONG(SIZEOF(.data.drv.io.local.drv));
        LONG(LOADADDR(.data.drv.io.drv.periodic.task)); LONG(0 + ADDR(.data.drv.io.drv.periodic.task)); LONG(SIZEOF(.data.drv.io.drv.periodic.task));
    } > RODATA_MEM

    /* CORE 3 */
    .CPU3.clear_sec :
    {
        LONG(0 + ADDR(.bss.drv.io.local.drv));         LONG(SIZEOF(.bss.drv.io.local.drv));
        LONG(0 + ADDR(.bss.drv.io.drv.periodic.task)); LONG(SIZEOF(.bss.drv.io.drv.periodic.task));
    } > RODATA_MEM

    .CPU3.copy_sec :
    {
        LONG(LOADADDR(.text.drv.io.drv.fast.local));    LONG(0 + ADDR(.text.drv.io.drv.fast.local));    LONG(SIZEOF(.text.drv.io.drv.fast.local));
        LONG(LOADADDR(.data.drv.io.local.drv));         LONG(0 + ADDR(.data.drv.io.local.drv));         LONG(SIZEOF(.data.drv.io.local.drv));
        LONG(LOADADDR(.data.drv.io.drv.periodic.task)); LONG(0 + ADDR(.data.drv.io.drv.periodic.task)); LONG(SIZEOF(.data.drv.io.drv.periodic.task));
    } > RODATA_MEM

    /* CORE 4 */
    .CPU4.clear_sec :
    {
        LONG(0 + ADDR(.bss.drv.io.local.drv));         LONG(SIZEOF(.bss.drv.io.local.drv));
        LONG(0 + ADDR(.bss.drv.io.drv.periodic.task)); LONG(SIZEOF(.bss.drv.io.drv.periodic.task));
    } > RODATA_MEM

    .CPU4.copy_sec :
    {
        LONG(LOADADDR(.text.drv.io.drv.fast.local));    LONG(0 + ADDR(.text.drv.io.drv.fast.local));    LONG(SIZEOF(.text.drv.io.drv.fast.local));
        LONG(LOADADDR(.data.drv.io.local.drv));         LONG(0 + ADDR(.data.drv.io.local.drv));         LONG(SIZEOF(.data.drv.io.local.drv));
        LONG(LOADADDR(.data.drv.io.drv.periodic.task)); LONG(0 + ADDR(.data.drv.io.drv.periodic.task)); LONG(SIZEOF(.data.drv.io.drv.periodic.task));
    } > RODATA_MEM

    /* CORE 5 */
    .CPU5.clear_sec :
    {
        LONG(0 + ADDR(.bss.drv.io.local.drv));         LONG(SIZEOF(.bss.drv.io.local.drv));
        LONG(0 + ADDR(.bss.drv.io.drv.periodic.task)); LONG(SIZEOF(.bss.drv.io.drv.periodic.task));
    } > RODATA_MEM

    .CPU5.copy_sec :
    {
        LONG(LOADADDR(.text.drv.io.drv.fast.local));    LONG(0 + ADDR(.text.drv.io.drv.fast.local));    LONG(SIZEOF(.text.drv.io.drv.fast.local));
        LONG(LOADADDR(.data.drv.io.local.drv));         LONG(0 + ADDR(.data.drv.io.local.drv));         LONG(SIZEOF(.data.drv.io.local.drv));
        LONG(LOADADDR(.data.drv.io.drv.periodic.task)); LONG(0 + ADDR(.data.drv.io.drv.periodic.task)); LONG(SIZEOF(.data.drv.io.drv.periodic.task));
    } > RODATA_MEM
}

ASSERT(IO_DRV_PERIODIC_TASK_MEM_START % 8 == 0, "IoDrvLocal.ld: Invalid symbol alignment.");
ASSERT(IO_DRV_PERIODIC_TASK_MEM_END % 8 == 0,   "IoDrvLocal.ld: Invalid symbol alignment.");

ASSERT(IO_LOCAL_DRV_MEM_START % 8 == 0, "IoDrvLocal.ld: Invalid symbol alignment.");
ASSERT(IO_LOCAL_DRV_MEM_END  % 8 == 0,  "IoDrvLocal.ld: Invalid symbol alignment.");

ASSERT(IO_DRV_PERIODIC_TASK_STACK_TOP % 8 == 0,     "IoDrvLocal.ld: Invalid symbol alignment.");
ASSERT(IO_DRV_PERIODIC_TASK_STACK_BOTTOM % 8 == 0,  "IoDrvLocal.ld: Invalid symbol alignment.");
