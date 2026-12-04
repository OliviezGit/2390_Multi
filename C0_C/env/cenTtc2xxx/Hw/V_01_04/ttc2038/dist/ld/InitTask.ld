/*
 * Linker file for init tasks.
 *
 * This file is intended to be modified according to the application's needs.
 *
 * NOTE: All copy and clear tables are mapped to RODATA_MEM and thus to the same core since there is no 1:1 mapping
 *       between the available flash banks and the CPU cores. The application may optimize the output section by
 *       using the corresponding memory aliases, e.g., RODATA_MEM_CPU1_.
 *
 * ATTENTION: Because the stack of the inittask is placed at the beginning of the inittasks context it is vital that
 *            its linker file is included before any other one that defines sections to which the inittask has access
 *            to via its APRs (advanced protected regions).
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

SECTIONS
{
    CORE_SEC(.bss.app.inittask) :
    {
        . = ALIGN(8);
        CORE_SYM(INITTASK_DATA_BASE) = .;
        /* The task stack must be placed to the beginning of the tasks BSS section to avoid that the task is overwriting
         * its own data in case of an overflow and as well to get an MPU trap in such a case. */
        *(CORE_SEC(.bss.a8.app.inittask.stack*))

        . = ALIGN(8);
        *(CORE_SEC(.bss.a8.app.inittask*))
        *(CORE_SEC(.bss.a4.app.inittask*))
        *(CORE_SEC(.bss.a2.app.inittask*))
        *(CORE_SEC(.bss.a1.app.inittask*))
        *(CORE_SEC(.bss.app.inittask*))

        . = ALIGN(8);
    } > CORE_SYM(BSS)

    CORE_SEC(.data.app.inittask) :
    {
        . = ALIGN(8);
        *(CORE_SEC(.data.a8.app.inittask*))
        *(CORE_SEC(.data.a4.app.inittask*))
        *(CORE_SEC(.data.a2.app.inittask*))
        *(CORE_SEC(.data.a1.app.inittask*))
        *(CORE_SEC(.data.app.inittask*))

        . = ALIGN(8);
        CORE_SYM(INITTASK_DATA_END) = .;
    } > CORE_SYM(DATA) AT> RODATA_MEM

    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss.app.inittask))); LONG(SIZEOF(CORE_SEC(.bss.app.inittask)));
    } > RODATA_MEM

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.data.app.inittask))); LONG(0 + ADDR(CORE_SEC(.data.app.inittask))); LONG(SIZEOF(CORE_SEC(.data.app.inittask)));
    } > RODATA_MEM
}

ASSERT(CORE_SYM(INITTASK_DATA_BASE) % 8 == 0, "InitTask.ld: Invalid symbol alignment.");
ASSERT(CORE_SYM(INITTASK_DATA_END) % 8 == 0,  "InitTask.ld: Invalid symbol alignment.");
