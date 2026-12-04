/*
 * This linker script is used for all files that are part of the LFS (littlefs) integration.
 *
 * All LFS functions are executed in the context of the calling task, LFS itself - and the provided LFS integration
 * code - do not maintain and private state information, meaning they do not have any internal variables. The .bss
 * and the .data mappings in this linker script have been kept for the sake of completeness.
 *
 * These definitions serve as a reference for user applications which may, e.g., implement a shared memory. Shared
 * LFS configurations could be placed into this memory, any task that is allowed to access this shared memory would
 * only need to add the memory area [LFS_MEM_START, LFS_MEM_END] to its protected regions.
 *
 * This linker script can be used to map the shared LFS memory areas to a specific core. This approach has been chosen
 * since not all cores have a globally accessible memory (e.g., DAM-RAM).
 *
 * The access penalty for any application that is not running on the same core where the memory areas have been mapped
 * to is documented in the Aurix User Manual Chapter '4.8 Resource Access Times'. Another option would be to use the
 * LMU, which is typically available on all cores.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

LFS_ASSERT_ONCE = DEFINED(LFS_ASSERT_ONCE)? LFS_ASSERT_ONCE + 1 : 0;
ASSERT(LFS_ASSERT_ONCE == 0, "Lfs.ld: Linker script must only be included once.");

SECTIONS
{
    CORE_SEC(.bss.lfs) (NOLOAD) :
    {
        . = ALIGN(8);
        LFS_MEM_START = .;

        /* LFS memory mapping (unused by the integration code) 
        *(.bss.a8.*.lfs*)
        *(.bss.a4.*.lfs*)
        *(.bss.a2.*.lfs*)
        *(.bss.a1.*.lfs*)*/

        /* Selectors for original content of the LFS distribution */
        *lfs.o*(.bss.a8*)
        *lfs.o*(.bss.a4*)
        *lfs.o*(.bss.a2*)
        *lfs.o*(.bss.a1*)

        *lfs_util.o*(.bss.a8*)
        *lfs_util.o*(.bss.a4*)
        *lfs_util.o*(.bss.a2*)
        *lfs_util.o*(.bss.a1*)

        . = ALIGN(8);
    } > CORE_SYM(BSS)

    CORE_SEC(.data.lfs) :
    {
        . = ALIGN(8);

        /* LFS memory mapping (unused by the integration code) 
        *(.data.a8.*.lfs*)
        *(.data.a4.*.lfs*)
        *(.data.a2.*.lfs*)
        *(.data.a1.*.lfs*)*/

        /* Selectors for original content of the LFS distribution */
        *lfs.o*(.data.a8*)
        *lfs.o*(.data.a4*)
        *lfs.o*(.data.a2*)
        *lfs.o*(.data.a1*)

        *lfs_util.o*(.data.a8*)
        *lfs_util.o*(.data.a4*)
        *lfs_util.o*(.data.a2*)
        *lfs_util.o*(.data.a1*)

        . = ALIGN(8);
        LFS_MEM_END = .;
    } > CORE_SYM(DATA) AT> RODATA_MEM

    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss.lfs))); LONG(SIZEOF(CORE_SEC(.bss.lfs)));
    } > RODATA_MEM

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.data.lfs))); LONG(0 + ADDR(CORE_SEC(.data.lfs))); LONG(SIZEOF(CORE_SEC(.data.lfs)));
    } > RODATA_MEM
}

ASSERT(LFS_MEM_START % 8 == 0, "Lfs.ld: Invalid symbol alignment.");
ASSERT(LFS_MEM_END % 8 == 0,   "Lfs.ld: Invalid symbol alignment.");
