/*
 * Linker file for UART tasks.
 *
 * UART driver tasks can be initialized on a lockstep core chosen by the application. This script should be included on
 * the core where the UART tasks are initialized by the application software.
 *
 * ATTENTION: Except for the output section, modifications to this file are not allowed. The application may optimize the
 *            output section by using the corresponding memory aliases, e.g., RODATA_MEM_CPU1_.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

IO_UART_ASSERT_ONCE = DEFINED(IO_UART_ASSERT_ONCE)? IO_UART_ASSERT_ONCE + 1 : 0;
ASSERT(IO_UART_ASSERT_ONCE == 0, "IoUart.ld: Linker script must only be included once.");

/* Io Uart satck size in bytes */
IO_UART_SYNC_TASK_STACK_SIZE_BYTES = 0x400;   /* 1kB */

/* Io Uart stack size in words */
IO_UART_SYNC_TASK_STACK_SIZE_WORDS = IO_UART_SYNC_TASK_STACK_SIZE_BYTES / 4;

SECTIONS
{
    /*******************************************************************************************************************
     * Context of IoUartSyncTask
     ******************************************************************************************************************/
    CORE_SEC(.bss.drv.io.uart.sync.task) (NOLOAD) :
    {
        /* reserve stack size for IoUartSyncTask */
        . = ALIGN(8);
        IO_UART_SYNC_TASK_MEM_START = .;

        IO_UART_SYNC_TASK_STACK_TOP = .;
        . += IO_UART_SYNC_TASK_STACK_SIZE_BYTES;
        IO_UART_SYNC_TASK_STACK_BOTTOM = .;

        /* variables */
        . = ALIGN(8);
        *IoUartSyncTask.o(.bss.a8.drv.io.uart*)
        *IoUartSyncTask.o(.bss.a4.drv.io.uart*)
        *IoUartSyncTask.o(.bss.a2.drv.io.uart*)
        *IoUartSyncTask.o(.bss.a1.drv.io.uart*)
        . = ALIGN(8);
    } > CORE_SYM(BSS)


    CORE_SEC(.data.drv.io.uart.sync.task) :
    {
        /* variables */
        . = ALIGN(8);
        *IoUartSyncTask.o(.data.a8.drv.io.uart*)
        *IoUartSyncTask.o(.data.a4.drv.io.uart*)
        *IoUartSyncTask.o(.data.a2.drv.io.uart*)
        *IoUartSyncTask.o(.data.a1.drv.io.uart*)
        . = ALIGN(8);
        IO_UART_SYNC_TASK_MEM_END = .;
    }  > CORE_SYM(DATA) AT> RODATA_MEM

    /*******************************************************************************************************************
     * Shared/global memory area of subsystem IoUart
     ******************************************************************************************************************/
    CORE_SEC(.bss.drv.io.uart.shared) (NOLOAD) :
    {
        . = ALIGN(8);
        IO_UART_SHARED_MEM_START = .;

        *(.bss.a8.drv.cdd.uart*)
        *(.bss.a4.drv.cdd.uart*)
        *(.bss.a2.drv.cdd.uart*)
        *(.bss.a1.drv.cdd.uart*)

        *(.bss.a8.drv.io.uart*)
        *(.bss.a4.drv.io.uart*)
        *(.bss.a2.drv.io.uart*)
        *(.bss.a1.drv.io.uart*)
        . = ALIGN(8);

    } > CORE_SYM(BSS)

    CORE_SEC(.data.drv.io.uart.shared) :
    {
        . = ALIGN(8);

        *(.data.a8.drv.cdd.uart*)
        *(.data.a4.drv.cdd.uart*)
        *(.data.a2.drv.cdd.uart*)
        *(.data.a1.drv.cdd.uart*)

        *(.data.a8.drv.io.uart*)
        *(.data.a4.drv.io.uart*)
        *(.data.a2.drv.io.uart*)
        *(.data.a1.drv.io.uart*)
        . = ALIGN(8);
        IO_UART_SHARED_MEM_END = .;
    } > CORE_SYM(DATA) AT> RODATA_MEM
}

/***********************************************************************************************************************
 * Add sections to clear and copy table
 **********************************************************************************************************************/

SECTIONS
{
    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.uart.shared))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.uart.shared)));
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.uart.sync.task))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.uart.sync.task)));
    } > RODATA_MEM

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.data.drv.io.uart.shared))); LONG(0 + ADDR(CORE_SEC(.data.drv.io.uart.shared))); LONG(SIZEOF(CORE_SEC(.data.drv.io.uart.shared)));
        LONG(LOADADDR(CORE_SEC(.data.drv.io.uart.sync.task))); LONG(0 + ADDR(CORE_SEC(.data.drv.io.uart.sync.task))); LONG(SIZEOF(CORE_SEC(.data.drv.io.uart.sync.task)));
    } > RODATA_MEM
}

ASSERT(IO_UART_SYNC_TASK_MEM_START % 8 == 0, "IoUart.ld: Invalid symbol alignment.");
ASSERT(IO_UART_SYNC_TASK_MEM_END % 8 == 0,   "IoUart.ld: Invalid symbol alignment.");

ASSERT(IO_UART_SHARED_MEM_START % 8 == 0, "IoUart.ld: Invalid symbol alignment.");
ASSERT(IO_UART_SHARED_MEM_END % 8 == 0,   "IoUart.ld: Invalid symbol alignment.");

ASSERT(IO_UART_SYNC_TASK_STACK_TOP % 8 == 0,     "IoUart.ld: Invalid symbol alignment.");
ASSERT(IO_UART_SYNC_TASK_STACK_BOTTOM % 8 == 0,  "IoUart.ld: Invalid symbol alignment.");
