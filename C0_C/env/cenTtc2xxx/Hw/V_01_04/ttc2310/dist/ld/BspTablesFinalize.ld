/*
 * Startup code configuration table.
 *
 * This linker file provides the required configuration table used by the startup code in the I/O Driver Board Support
 * Package (BSP). It also maps the symbols declared for the copy and clear tables in BspTablesBegin.ld to the entry in
 * the configuration table, such that the startup code can properly initialize the corresponding memory area.
 *
 * All symbols defined in this linker script must be provided by the linker script that includes this file.
 *
 * ATTENTION: Do not modify this file except to update the referenced symbols in case they have been changed in the
 *            main linker script. The structure of this table cannot be changed since its layout is defined by the
 *            startup code provided with the I/O Driver BSP.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

ASSERT(DEFINED(BSP_BEGIN_ASSERT_ONCE)? 1 : 0, "BspTablesBegin.ld must be included before BspTablesFinalize.ld.");
ASSERT(DEFINED(BSP_END_ASSERT_ONCE)?   1 : 0, "BspTablesEnd.ld must be included before BspTablesFinalize.ld.");

BSP_FINAL_ASSERT_ONCE = DEFINED(BSP_FINAL_ASSERT_ONCE)? BSP_FINAL_ASSERT_ONCE + 1 : 0;
ASSERT(BSP_FINAL_ASSERT_ONCE == 0, "BspTablesFinalize.ld: Linker script must only be included once.");

ASSERT(DEFINED(STACK_CPU0_)?                    1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_SIZE_CPU0_)?               1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_CPU0_)?                    1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_SIZE_CPU0_)?               1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__CSA_BEGIN_CPU0_)?              1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__CSA_SIZE_ALIGNED_CPU0_)?       1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(_SMALL_DATA2_)?                  1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(_SMALL_DATA4_CPU0_)?             1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__clear_table_CPU0_)?            1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__copy_table_CPU0_)?             1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_CPU1_)?                    1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_SIZE_CPU1_)?               1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_CPU1_)?                    1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_SIZE_CPU1_)?               1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__CSA_BEGIN_CPU1_)?              1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__CSA_SIZE_ALIGNED_CPU1_)?       1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(_SMALL_DATA2_)?                  1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(_SMALL_DATA4_CPU1_)?             1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__clear_table_CPU1_)?            1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__copy_table_CPU1_)?             1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_CPU2_)?                    1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_SIZE_CPU2_)?               1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_CPU2_)?                    1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_SIZE_CPU2_)?               1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__CSA_BEGIN_CPU2_)?              1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__CSA_SIZE_ALIGNED_CPU2_)?       1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(_SMALL_DATA2_)?                  1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(_SMALL_DATA4_CPU2_)?             1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__clear_table_CPU2_)?            1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__copy_table_CPU2_)?             1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_CPU3_)?                    1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_SIZE_CPU3_)?               1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_CPU3_)?                    1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_SIZE_CPU3_)?               1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__CSA_BEGIN_CPU3_)?              1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__CSA_SIZE_ALIGNED_CPU3_)?       1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(_SMALL_DATA2_)?                  1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(_SMALL_DATA4_CPU3_)?             1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__clear_table_CPU3_)?            1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__copy_table_CPU3_)?             1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_CPU4_)?                    1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_SIZE_CPU4_)?               1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_CPU4_)?                    1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_SIZE_CPU4_)?               1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__CSA_BEGIN_CPU4_)?              1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__CSA_SIZE_ALIGNED_CPU4_)?       1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(_SMALL_DATA2_)?                  1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(_SMALL_DATA4_CPU4_)?             1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__clear_table_CPU4_)?            1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__copy_table_CPU4_)?             1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_CPU5_)?                    1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_SIZE_CPU5_)?               1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_CPU5_)?                    1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(STACK_SIZE_CPU5_)?               1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__CSA_BEGIN_CPU5_)?              1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__CSA_SIZE_ALIGNED_CPU5_)?       1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(_SMALL_DATA2_)?                  1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(_SMALL_DATA4_CPU5_)?             1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__clear_table_CPU5_)?            1 : 0, "BspTablesFinalize.ld: Missing symbol");
ASSERT(DEFINED(__copy_table_CPU5_)?             1 : 0, "BspTablesFinalize.ld: Missing symbol");

SECTIONS
{
    .crt0_config : ALIGN(8)
    {
        PROVIDE(__crt0_config = .);             /* Base address of the configuration table */

        /* Core[0] */
        LONG(STACK_CPU0_);                      /* User STACK address */
        LONG(STACK_SIZE_CPU0_);                 /* User STACK size */
        LONG(STACK_CPU0_);                      /* Interrupt STACK address */
        LONG(STACK_SIZE_CPU0_);                 /* Interrupt STACK size */
        LONG(__CSA_BEGIN_CPU0_);                /* CSA address */
        LONG(__CSA_SIZE_ALIGNED_CPU0_);         /* CSA size */
        LONG(0);                                /* SDATA address */
        LONG(_SMALL_DATA2_);                    /* SDATA2 address */
        LONG(0);                                /* SDATA3 address */
        LONG(_SMALL_DATA4_CPU0_);               /* SDATA4 address - PXROS-HR kernel */
        LONG(__clear_table_CPU0_);              /* CLEAR table */
        LONG(__copy_table_CPU0_);               /* COPY table */

        /* Core[1] */
        LONG(STACK_CPU1_);                      /* User STACK address */
        LONG(STACK_SIZE_CPU1_);                 /* User STACK size */
        LONG(STACK_CPU1_);                      /* Interrupt STACK address */
        LONG(STACK_SIZE_CPU1_);                 /* Interrupt STACK size */
        LONG(__CSA_BEGIN_CPU1_);                /* CSA address */
        LONG(__CSA_SIZE_ALIGNED_CPU1_);         /* CSA size */
        LONG(0);                                /* SDATA address */
        LONG(_SMALL_DATA2_);                    /* SDATA2 address */
        LONG(0);                                /* SDATA3 address */
        LONG(_SMALL_DATA4_CPU1_);               /* SDATA4 address - PXROS-HR kernel */
        LONG(__clear_table_CPU1_);              /* CLEAR table */
        LONG(__copy_table_CPU1_);               /* COPY table */

        /* Core[2] */
        LONG(STACK_CPU2_);                      /* User STACK address */
        LONG(STACK_SIZE_CPU2_);                 /* User STACK size */
        LONG(STACK_CPU2_);                      /* Interrupt STACK address */
        LONG(STACK_SIZE_CPU2_);                 /* Interrupt STACK size */
        LONG(__CSA_BEGIN_CPU2_);                /* CSA address */
        LONG(__CSA_SIZE_ALIGNED_CPU2_);         /* CSA size */
        LONG(0);                                /* SDATA address */
        LONG(_SMALL_DATA2_);                    /* SDATA2 address */
        LONG(0);                                /* SDATA3 address */
        LONG(_SMALL_DATA4_CPU2_);               /* SDATA4 address - PXROS-HR kernel */
        LONG(__clear_table_CPU2_);              /* CLEAR table */
        LONG(__copy_table_CPU2_);               /* COPY table */

        /* Core[3] */
        LONG(STACK_CPU3_);                      /* User STACK address */
        LONG(STACK_SIZE_CPU3_);                 /* User STACK size */
        LONG(STACK_CPU3_);                      /* Interrupt STACK address */
        LONG(STACK_SIZE_CPU3_);                 /* Interrupt STACK size */
        LONG(__CSA_BEGIN_CPU3_);                /* CSA address */
        LONG(__CSA_SIZE_ALIGNED_CPU3_);         /* CSA size */
        LONG(0);                                /* SDATA address */
        LONG(_SMALL_DATA2_);                    /* SDATA2 address */
        LONG(0);                                /* SDATA3 address */
        LONG(_SMALL_DATA4_CPU3_);               /* SDATA4 address - PXROS-HR kernel */
        LONG(__clear_table_CPU3_);              /* CLEAR table */
        LONG(__copy_table_CPU3_);               /* COPY table */

        /* Core[4] */
        LONG(STACK_CPU4_);                      /* User STACK address */
        LONG(STACK_SIZE_CPU4_);                 /* User STACK size */
        LONG(STACK_CPU4_);                      /* Interrupt STACK address */
        LONG(STACK_SIZE_CPU4_);                 /* Interrupt STACK size */
        LONG(__CSA_BEGIN_CPU4_);                /* CSA address */
        LONG(__CSA_SIZE_ALIGNED_CPU4_);         /* CSA size */
        LONG(0);                                /* SDATA address */
        LONG(_SMALL_DATA2_);                    /* SDATA2 address */
        LONG(0);                                /* SDATA3 address */
        LONG(_SMALL_DATA4_CPU4_);               /* SDATA4 address - PXROS-HR kernel */
        LONG(__clear_table_CPU4_);              /* CLEAR table */
        LONG(__copy_table_CPU4_);               /* COPY table */

        /* Core[5] */
        LONG(STACK_CPU5_);                      /* User STACK address */
        LONG(STACK_SIZE_CPU5_);                 /* User STACK size */
        LONG(STACK_CPU5_);                      /* Interrupt STACK address */
        LONG(STACK_SIZE_CPU5_);                 /* Interrupt STACK size */
        LONG(__CSA_BEGIN_CPU5_);                /* CSA address */
        LONG(__CSA_SIZE_ALIGNED_CPU5_);         /* CSA size */
        LONG(0);                                /* SDATA address */
        LONG(_SMALL_DATA2_);                    /* SDATA2 address */
        LONG(0);                                /* SDATA3 address */
        LONG(_SMALL_DATA4_CPU5_);               /* SDATA4 address - PXROS-HR kernel */
        LONG(__clear_table_CPU5_);              /* CLEAR table */
        LONG(__copy_table_CPU5_);               /* COPY table */

    } > RODATA_MEM
}