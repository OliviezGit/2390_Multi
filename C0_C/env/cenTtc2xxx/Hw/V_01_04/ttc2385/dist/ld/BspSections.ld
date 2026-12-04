/*
 * BSP sections.
 *
 * ATTENTION: Do not modify this file.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

BSP_SECTIONS_ASSERT_ONCE = DEFINED(BSP_SECTIONS_ASSERT_ONCE)? BSP_SECTIONS_ASSERT_ONCE + 1 : 0;
ASSERT(BSP_SECTIONS_ASSERT_ONCE == 0, "BspSections.ld: Linker script must only be included once.");

SECTIONS
{
    .text.bsp.crt0reset : FLAGS(axl)
    {
        /* Reset handler */
        __BSP_CRT0_RESET_BEGIN = .;
        KEEP(*(.text.bsp.crt0reset))
        __BSP_CRT0_RESET_END = .;

        /* Early trap table */
        . = ALIGN(0x100);
        __BSP_EARLY_TRAP_TAB_BEGIN = .;
        KEEP(*(.text.bsp.early_trap_table))
        . = ALIGN(8);
        __BSP_EARLY_TRAP_TAB_END = .;
    } > CODE_MEM = 0x00

    .text.bsp.crt0 : FLAGS(axl)
    {
        /* Startup code */
        __BSP_CRT0_C_BEGIN = .;
        KEEP(*(.text.bsp.crt0c))
        __BSP_CRT0_C_END = .;

        /*
         * All other BSP functions must be callable in the context of a task and are therefore not selected here.
         * The application must ensure that the corresponding areas are executable by configuring the code protection
         * areas accordingly.
         *
         * The BSP code uses the following pattern, which can be explicitly selected by the application linker script:
         * *(.text.bsp.*)
         */
    } > CODE_MEM = 0x00
}
