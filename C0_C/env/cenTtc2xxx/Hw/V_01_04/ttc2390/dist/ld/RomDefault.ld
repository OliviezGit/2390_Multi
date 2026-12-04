/*
 * Linker file for default application ROM section.
 *
 * This linker file tries to catch all text and rodata sections that have not been selected before.
 *
 * This linker file interprets the CORE_ID macro to chose the memory where the default section should be placed. The
 * CORE_ID macro is not used for selecting input sections or generating linker labels! If no "_CPU[x]_" prefix should
 * be added, the CORE_ID must be set to "GLOBAL" beore including this file.
 *
 * This file is intended to be modified according to the application's needs. It provides a minimal set of selection
 * statements for input sections that may be extended by the user. The minimal set of statements must, however, not be
 * removed.
 *
 * ATTENTION: This linker file must be included on a single core only.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

SECTIONS
{
    /*
     * "Common" .text
     * All input sections which do not match with ".CPUn.text*" are allocated in this output section.
     *
     * Note: Also ".CPUn.text*" where "n" is non-existing PFLASH module will be selected.
     */
    .text : FLAGS(axl)
    {
        . = ALIGN(32);
        __TEXT_BEGIN = .;
        *(.text*)
        *(.CPU*.text*)
        . = ALIGN(32);
        __TEXT_END = .;
    } > CORE_SYM(CODE_MEM) =0

     /*
     * "Common" .rodata
     * All input sections which do not match with ".CPUn.rodata*" are allocated in this output section.
     *
     * Note: Also ".CPUn.rodata*" where "n" is non-existing PFLASH module will be selected.
     */
    .rodata :
    {
        . = ALIGN(32);
        __RODATA_BEGIN = .;
        *(.rodata.a32*)
        *(.CPU*.rodata.a32*)
        *(.rodata.a16*)
        *(.CPU*.rodata.a16*)
        *(.rodata.a8*)
        *(.CPU*.rodata.a8*)
        *(.rodata.a4*)
        *(.CPU*.rodata.a4*)
        *(.rodata.a2*)
        *(.CPU*.rodata.a2*)
        *(.rodata*)
        *(.CPU*.rodata*)

        PROVIDE(__build_id = .);
        __BUILD_ID_BEGIN = .;
        *(.note.gnu.build-id)
        __BUILD_ID_END = .;
    } > CORE_SYM(RODATA_MEM)

    /* Small Read-only data */
    .sdata2 : FLAGS(asl)
    {
        _SMALL_DATA2_ = . + 0x8000;
        *(.srodata.a4*)
        *(.srodata.a2*)
        *(.srodata*)
        . = ALIGN(32);
        __RODATA_END = .;
    } > CORE_SYM(RODATA_MEM)
}