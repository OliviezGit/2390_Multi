/*
 * Clear and copy table CLOSING.
 *
 * This file is used to correctly align the memory addresses of the open clear and copy tables. It must be included
 * once after all memory regins have been added to the corresponding tables and thus AFTER the file BspTablesBegin.ld.
 *
 * ATTENTION: Do not modify this file. Copy and clear tables of the application software must be provided in dedicated
 *            linker scripts (refer to the example linker scripts).
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

ASSERT(DEFINED(BSP_BEGIN_ASSERT_ONCE)? 1 : 0, "BspTablesBegin.ld must be included before BspTablesEnd.ld.");

BSP_END_ASSERT_ONCE = DEFINED(BSP_END_ASSERT_ONCE)? BSP_END_ASSERT_ONCE + 1 : 0;
ASSERT(BSP_END_ASSERT_ONCE == 0, "BspTablesEnd.ld: Linker script must only be included once.");

SECTIONS
{
    /* CORE 0 */
    .CPU0.clear_sec :
    {
        LONG(-1); LONG(-1);
        . = ALIGN(8);
    } > RODATA_MEM

    .CPU0.copy_sec :
    {
        LONG(-1); LONG(-1); LONG(-1);
        . = ALIGN(8);
    } > RODATA_MEM

    /* CORE 1 */
    .CPU1.clear_sec :
    {
        LONG(-1); LONG(-1);
        . = ALIGN(8);
    } > RODATA_MEM

    .CPU1.copy_sec :
    {
        LONG(-1); LONG(-1); LONG(-1);
        . = ALIGN(8);
    } > RODATA_MEM

    /* CORE 2 */
    .CPU2.clear_sec :
    {
        LONG(-1); LONG(-1);
        . = ALIGN(8);
    } > RODATA_MEM

    .CPU2.copy_sec :
    {
        LONG(-1); LONG(-1); LONG(-1);
        . = ALIGN(8);
    } > RODATA_MEM

    /* CORE 3 */
    .CPU3.clear_sec :
    {
        LONG(-1); LONG(-1);
        . = ALIGN(8);
    } > RODATA_MEM

    .CPU3.copy_sec :
    {
        LONG(-1); LONG(-1); LONG(-1);
        . = ALIGN(8);
    } > RODATA_MEM

    /* CORE 4 */
    .CPU4.clear_sec :
    {
        LONG(-1); LONG(-1);
        . = ALIGN(8);
    } > RODATA_MEM

    .CPU4.copy_sec :
    {
        LONG(-1); LONG(-1); LONG(-1);
        . = ALIGN(8);
    } > RODATA_MEM

    /* CORE 5 */
    .CPU5.clear_sec :
    {
        LONG(-1); LONG(-1);
        . = ALIGN(8);
    } > RODATA_MEM

    .CPU5.copy_sec :
    {
        LONG(-1); LONG(-1); LONG(-1);
        . = ALIGN(8);
    } > RODATA_MEM
}
