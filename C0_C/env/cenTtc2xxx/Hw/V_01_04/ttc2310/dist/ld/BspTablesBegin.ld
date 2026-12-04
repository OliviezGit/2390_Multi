/*
 * Clear and copy table OPENING.
 *
 * This file contains the opening declarations of the clear and copy tables used by the startup code contained in the
 * Board Support Package (BSP). The opening declarations define the following sybmols for each supported core:
 *
 * - __clear_table_CPUn_ ... Start of the clear table of CPUn
 * - __copy_table_CPUn_ .... Start of the copy table of CPUn
 *
 * These definitions are used in the startup code configuration table in BspTablesFinalize.ld to define the start
 * address of the copy and clear tables of the corresponding core. The length of the tables are calculated using the
 * size of the sections .clear_sec and .copy_sec correspondingly.
 *
 * It is therefore important to include this linker script BEFORE any other linker script that adds regions to the
 * clear and copy sections. Otherwise, the mapped memory is not initialized or cleared correclty.
 *
 * NOTE: All copy and clear tables are mapped to RODATA_MEM and thus to the same core since there is no 1:1 mapping
 *       between the available flash banks and the CPU cores.
 *
 * ATTENTION: Do not modify this file. Modifications to this file always need to be aligned to BspTablesBegin.ld and
 *            the startup code provided with the I/O Driver BSP.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

BSP_BEGIN_ASSERT_ONCE = DEFINED(BSP_BEGIN_ASSERT_ONCE)? BSP_BEGIN_ASSERT_ONCE + 1 : 0;
ASSERT(BSP_BEGIN_ASSERT_ONCE == 0, "BspTablesBegin.ld: Linker script must only be included once.");

SECTIONS
{
    /* CORE 0 */
    .CPU0.clear_sec :
    {
        . = ALIGN(4);
        PROVIDE(__clear_table_CPU0_ = .);
    } > RODATA_MEM

    .CPU0.copy_sec :
    {
        . = ALIGN(4);
        PROVIDE(__copy_table_CPU0_ = .);
    } > RODATA_MEM

    /* CORE 1 */
    .CPU1.clear_sec :
    {
        . = ALIGN(4);
        PROVIDE(__clear_table_CPU1_ = .);
    } > RODATA_MEM

    .CPU1.copy_sec :
    {
        . = ALIGN(4);
        PROVIDE(__copy_table_CPU1_ = .);
    } > RODATA_MEM

    /* CORE 2 */
    .CPU2.clear_sec :
    {
        . = ALIGN(4);
        PROVIDE(__clear_table_CPU2_ = .);
    } > RODATA_MEM

    .CPU2.copy_sec :
    {
        . = ALIGN(4);
        PROVIDE(__copy_table_CPU2_ = .);
    } > RODATA_MEM

    /* CORE 3 */
    .CPU3.clear_sec :
    {
        . = ALIGN(4);
        PROVIDE(__clear_table_CPU3_ = .);
    } > RODATA_MEM

    .CPU3.copy_sec :
    {
        . = ALIGN(4);
        PROVIDE(__copy_table_CPU3_ = .);
    } > RODATA_MEM

    /* CORE 4 */
    .CPU4.clear_sec :
    {
        . = ALIGN(4);
        PROVIDE(__clear_table_CPU4_ = .);
    } > RODATA_MEM

    .CPU4.copy_sec :
    {
        . = ALIGN(4);
        PROVIDE(__copy_table_CPU4_ = .);
    } > RODATA_MEM

    /* CORE 5 */
    .CPU5.clear_sec :
    {
        . = ALIGN(4);
        PROVIDE(__clear_table_CPU5_ = .);
    } > RODATA_MEM

    .CPU5.copy_sec :
    {
        . = ALIGN(4);
        PROVIDE(__copy_table_CPU5_ = .);
    } > RODATA_MEM
}
