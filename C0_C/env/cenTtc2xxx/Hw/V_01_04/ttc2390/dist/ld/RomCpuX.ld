/*
 * Linker file for core specific application ROM sections.
 *
 * This linker file interprets the CORE_ID macro. It selects core specific input sections and puts them to their
 * corresponding core specific memories.
 *
 * This file is intended to be modified according to the application's needs. It provides a minimal set of selection
 * statements for input sections that may be extended by the user. The minimal set of statements must, however, not be
 * removed.
 *
 * ATTENTION: This linker script must be included for every CORE.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

SECTIONS
{
    /* Select core specific text sections. */
    CORE_SEC(.text) : FLAGS(axl)
    {
        . = ALIGN(32);
        CORE_SYM(__TEXT_BEGIN) = .;
        *(CORE_SEC(.text*))
        . = ALIGN(32);
        CORE_SYM(__TEXT_END) = .;
    } > CORE_SYM(CODE_MEM) =0

    /* Select core specific rodata sections. */
    CORE_SEC(.rodata) :
    {
        . = ALIGN(32);
        __RODATA_BEGIN_CPU0 = .;
        *(CORE_SEC(.rodata.a32*))
        *(CORE_SEC(.rodata.a16*))
        *(CORE_SEC(.rodata.a8*))
        *(CORE_SEC(.rodata.a4*))
        *(CORE_SEC(.rodata.a2*))
        *(CORE_SEC(.rodata*))
        . = ALIGN(32);
        CORE_SYM(__RODATA_END) = .;
    } > CORE_SYM(CODE_MEM) =0
}