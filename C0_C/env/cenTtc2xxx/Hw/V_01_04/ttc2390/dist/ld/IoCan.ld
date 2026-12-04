/*
 * Linker file for CAN tasks.
 *
 * CAN driver tasks can be initialized on multiple cores, but only this linker script handles the common parts of
 * all CAN driver tasks. The linker script should be included on the lockstep core that handles most traffic. The
 * output section RODATA_MEM may be replaced by the memory alias for the corresponding core, if available.
 *
 * NOTE: The local context area of the CAN synchronous task is allocated in local memory and therefore defined in
 *       IoCanLocal.ld.
 *
 * ATTENTION: Except for the output section, modifications to this file are not allowed. The application may optimize the
 *            output section by using the corresponding memory aliases, e.g., RODATA_MEM_CPU1_.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

IO_CAN_ASSERT_ONCE = DEFINED(IO_CAN_ASSERT_ONCE)? IO_CAN_ASSERT_ONCE + 1 : 0;
ASSERT(IO_CAN_ASSERT_ONCE == 0, "IoCan.ld: Linker script must only be included once.");

/***********************************************************************************************************************
 * Shared/global memory areas of the subsystem IoCan
 **********************************************************************************************************************/

SECTIONS
{
    CORE_SEC(.bss.drv.io.can.shared) (NOLOAD) :
    {
        /* shared variables of IoCan subsystem */
        . = ALIGN(8);
        IO_CAN_SHARED_MEM_START = .;

        . = ALIGN(8);
        IO_CAN_SYNC_TASK_SHARED_MEM_START = .;
        *IoCanSyncTask.o(.bss.a8.drv.io.can.shared*)
        *IoCanSyncTask.o(.bss.a4.drv.io.can.shared*)
        *IoCanSyncTask.o(.bss.a2.drv.io.can.shared*)
        *IoCanSyncTask.o(.bss.a1.drv.io.can.shared*)
        *IoCanDrv.o(.bss.a8.drv.io.can.shared*)
        *IoCanDrv.o(.bss.a4.drv.io.can.shared*)
        *IoCanDrv.o(.bss.a2.drv.io.can.shared*)
        *IoCanDrv.o(.bss.a1.drv.io.can.shared*)
         /* CAN subsystems - global variables of those subsystems have to be put into shared memory as well */
        *(.bss.a8.drv.cdd.can*)
        *(.bss.a4.drv.cdd.can*)
        *(.bss.a2.drv.cdd.can*)
        *(.bss.a1.drv.cdd.can*)

        . = ALIGN(8);
    } > CORE_SYM(BSS)

    CORE_SEC(.data.drv.io.can.shared) :
    {
        . = ALIGN(8);
        *IoCanSyncTask.o(.data.a8.drv.io.can.shared*)
        *IoCanSyncTask.o(.data.a4.drv.io.can.shared*)
        *IoCanSyncTask.o(.data.a2.drv.io.can.shared*)
        *IoCanSyncTask.o(.data.a1.drv.io.can.shared*)
        *IoCanDrv.o(.data.a8.drv.io.can.shared*)
        *IoCanDrv.o(.data.a4.drv.io.can.shared*)
        *IoCanDrv.o(.data.a2.drv.io.can.shared*)
        *IoCanDrv.o(.data.a1.drv.io.can.shared*)
         /* CAN subsystems - global variables of those subsystems have to be put into shared memory as well */
        *(.data.a8.drv.cdd.can*)
        *(.data.a4.drv.cdd.can*)
        *(.data.a2.drv.cdd.can*)
        *(.data.a1.drv.cdd.can*)

        . = ALIGN(8);
        IO_CAN_SYNC_TASK_SHARED_MEM_END = .;

        . = ALIGN(8);
        IO_CAN_SHARED_MEM_END = .;
    }  > CORE_SYM(DATA) AT> RODATA_MEM
}

/***********************************************************************************************************************
 * Add sections to clear and copy table
 **********************************************************************************************************************/

SECTIONS
{
    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.can.shared))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.can.shared)));
    } > RODATA_MEM

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.data.drv.io.can.shared))); LONG(0 + ADDR(CORE_SEC(.data.drv.io.can.shared))); LONG(SIZEOF(CORE_SEC(.data.drv.io.can.shared)));
    } > RODATA_MEM
}

ASSERT(IO_CAN_SHARED_MEM_START % 8 == 0, "IoCan.ld: Invalid symbol alignment.");
ASSERT(IO_CAN_SHARED_MEM_END % 8 == 0,   "IoCan.ld: Invalid symbol alignment.");

ASSERT(IO_CAN_SYNC_TASK_SHARED_MEM_START % 8 == 0, "IoCan.ld: Invalid symbol alignment.");
ASSERT(IO_CAN_SYNC_TASK_SHARED_MEM_END % 8 == 0,   "IoCan.ld: Invalid symbol alignment.");
