/*
 * Linker file for the system configuration.
 *
 * This file is intended to be modified according to the application's needs.
 *
 * NOTE: All clear tables are mapped to RODATA_MEM and thus to the same core since there is no 1:1 mapping
 *       between the available flash banks and the CPU cores. The application may optimize the output section by
 *       using the corresponding memory aliases, e.g., RODATA_MEM_CPU1_.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

SECTIONS
{
    /* InitSpec - Task Memory Class (PXMcTaskdefault) */
    CORE_SEC(.bss.app.taskmemory) :
    {
        *(CORE_SEC(.bss.a8.app.taskmemory*))
        *(CORE_SEC(.bss.a4.app.taskmemory*))
        *(CORE_SEC(.bss.a2.app.taskmemory*))
        *(CORE_SEC(.bss.a1.app.taskmemory*))
        *(CORE_SEC(.bss.app.taskmemory*))
        /* notice that a CORE_SEC is required for the taskmemory */
    } > CORE_SYM(BSS)

    /* Clear area in crt0 */
    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss.app.taskmemory))); LONG(SIZEOF(CORE_SEC(.bss.app.taskmemory)));
    } > RODATA_MEM
}
