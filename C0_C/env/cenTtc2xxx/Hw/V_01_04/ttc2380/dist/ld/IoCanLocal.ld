/*
 * Linker file for local data of the CAN tasks.
 *
 * CAN driver tasks can be initialized on multiple cores. Data local to each CAN sync task is handled with this
 * linker script, which must be included only once.
 *
 * ATTENTION: Except for the output section, modifications to this file are not allowed. The application may optimize the
 *            output section by using the corresponding memory aliases, e.g., RODATA_MEM_CPU1_. This linker script must
 *            be included by the main linker script immediately after the opening of the clear and copy tables.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

ASSERT(DEFINED(BSP_BEGIN_ASSERT_ONCE)? 1 : 0, "BspTablesBegin.ld must be included before IoCanLocal.ld.");

IO_CAN_LOCAL_ASSERT_ONCE = DEFINED(IO_CAN_LOCAL_ASSERT_ONCE)? IO_CAN_LOCAL_ASSERT_ONCE + 1 : 0;
ASSERT(IO_CAN_LOCAL_ASSERT_ONCE == 0, "IoCanLocal.ld: Linker script must only be included once.");

/* Io Can stack size in bytes */
IO_CAN_SYNC_TASK_STACK_SIZE_BYTES = 0x400;
/* Io Can stack size in words */
IO_CAN_SYNC_TASK_STACK_SIZE_WORDS = IO_CAN_SYNC_TASK_STACK_SIZE_BYTES / 4;

SECTIONS
{
    /* CAN task local memory */
    .bss.drv.io.can.local.sync.task (NOLOAD) : FLAGS(aw)
    {
        . = ALIGN(8);
        IO_CAN_SYNC_TASK_MEM_START = .;

        . = ALIGN(8);
        IO_CAN_SYNC_TASK_STACK_TOP = .;
        . += IO_CAN_SYNC_TASK_STACK_SIZE_BYTES;
        IO_CAN_SYNC_TASK_STACK_BOTTOM = .;

        . = ALIGN(8);
        *IoCanSyncTask.o(.bss.a8.drv.io.can.local*)
        *IoCanSyncTask.o(.bss.a4.drv.io.can.local*)
        *IoCanSyncTask.o(.bss.a2.drv.io.can.local*)
        *IoCanSyncTask.o(.bss.a1.drv.io.can.local*)

        . = ALIGN(8);
    } > LOCAL_MEM

    .data.drv.io.can.local.sync.task :
    {
        . = ALIGN(8);
        *IoCanSyncTask.o(.data.a8.drv.io.can.local*)
        *IoCanSyncTask.o(.data.a4.drv.io.can.local*)
        *IoCanSyncTask.o(.data.a2.drv.io.can.local*)
        *IoCanSyncTask.o(.data.a1.drv.io.can.local*)

        . = ALIGN(8);
        IO_CAN_SYNC_TASK_MEM_END = .;
    } > LOCAL_MEM AT> RODATA_MEM
}

/***********************************************************************************************************************
 * CORE[x] Clear and copy tables
 **********************************************************************************************************************/

SECTIONS
{
    /* CORE 0 */
    .CPU0.clear_sec :
    {
        LONG(0 + ADDR(.bss.drv.io.can.local.sync.task)); LONG(SIZEOF(.bss.drv.io.can.local.sync.task));
    } > RODATA_MEM

    .CPU0.copy_sec :
    {
        LONG(LOADADDR(.data.drv.io.can.local.sync.task)); LONG(0 + ADDR(.data.drv.io.can.local.sync.task)); LONG(SIZEOF(.data.drv.io.can.local.sync.task));
    } > RODATA_MEM

    /* CORE 1 */
    .CPU1.clear_sec :
    {
        LONG(0 + ADDR(.bss.drv.io.can.local.sync.task)); LONG(SIZEOF(.bss.drv.io.can.local.sync.task));
    } > RODATA_MEM

    .CPU1.copy_sec :
    {
        LONG(LOADADDR(.data.drv.io.can.local.sync.task)); LONG(0 + ADDR(.data.drv.io.can.local.sync.task)); LONG(SIZEOF(.data.drv.io.can.local.sync.task));
    } > RODATA_MEM

    /* CORE 2 */
    .CPU2.clear_sec :
    {
        LONG(0 + ADDR(.bss.drv.io.can.local.sync.task)); LONG(SIZEOF(.bss.drv.io.can.local.sync.task));
    } > RODATA_MEM

    .CPU2.copy_sec :
    {
        LONG(LOADADDR(.data.drv.io.can.local.sync.task)); LONG(0 + ADDR(.data.drv.io.can.local.sync.task)); LONG(SIZEOF(.data.drv.io.can.local.sync.task));
    } > RODATA_MEM

    /* CORE 3 */
    .CPU3.clear_sec :
    {
        LONG(0 + ADDR(.bss.drv.io.can.local.sync.task)); LONG(SIZEOF(.bss.drv.io.can.local.sync.task));
    } > RODATA_MEM

    .CPU3.copy_sec :
    {
        LONG(LOADADDR(.data.drv.io.can.local.sync.task)); LONG(0 + ADDR(.data.drv.io.can.local.sync.task)); LONG(SIZEOF(.data.drv.io.can.local.sync.task));
    } > RODATA_MEM

    /* CORE 4 */
    .CPU4.clear_sec :
    {
        LONG(0 + ADDR(.bss.drv.io.can.local.sync.task)); LONG(SIZEOF(.bss.drv.io.can.local.sync.task));
    } > RODATA_MEM

    .CPU4.copy_sec :
    {
        LONG(LOADADDR(.data.drv.io.can.local.sync.task)); LONG(0 + ADDR(.data.drv.io.can.local.sync.task)); LONG(SIZEOF(.data.drv.io.can.local.sync.task));
    } > RODATA_MEM

    /* CORE 5 */
    .CPU5.clear_sec :
    {
        LONG(0 + ADDR(.bss.drv.io.can.local.sync.task)); LONG(SIZEOF(.bss.drv.io.can.local.sync.task));
    } > RODATA_MEM

    .CPU5.copy_sec :
    {
        LONG(LOADADDR(.data.drv.io.can.local.sync.task)); LONG(0 + ADDR(.data.drv.io.can.local.sync.task)); LONG(SIZEOF(.data.drv.io.can.local.sync.task));
   } > RODATA_MEM

}

ASSERT(IO_CAN_SYNC_TASK_MEM_START % 8 == 0, "IoCanLocal.ld: Invalid symbol alignment.");
ASSERT(IO_CAN_SYNC_TASK_MEM_END % 8 == 0,   "IoCanLocal.ld: Invalid symbol alignment.");

ASSERT(IO_CAN_SYNC_TASK_STACK_TOP % 8 == 0,    "IoCanLocal.ld: Invalid symbol alignment.");
ASSERT(IO_CAN_SYNC_TASK_STACK_BOTTOM % 8 == 0, "IoCanLocal.ld: Invalid symbol alignment.");
