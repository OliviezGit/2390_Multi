/*
 * BspMemoryAliases.ld
 *
 * Memory aliases, -mirrors and -maps for the TC3xx.
 *
 *  - Memory MIRRORs describe same physical memory accessible by different addresses.
 *  - Memory MAPs allow the mapping of locally visible addresses to a global view.
 *  - Memory ALIASes create more readable names for memories and allow to use linker macros (e.g., CORE_SYM). In
 *    addition, aliases allow to use different names for the same memory and thus a flexible mapping by just changing
 *    the alias (see the mapping of local data below).
 *  - Memory address ranges.
 *
 * ATTENTION: Do not modify this file. Separate mirrors or aliases used by the application software should be defined
 *            in a separate linker script.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

/***********************************************************************************************************************
 * GLOBAL / LOCAL ADDRESSING
 **********************************************************************************************************************/

/* Create region mirrors for memories describing the same physical memory (local and global addresses). */
REGION_MIRROR("loc_dsprcpu0", "dsprcpu0", "loc_dspr")
REGION_MIRROR("loc_dsprcpu1", "dsprcpu1", "loc_dspr")
REGION_MIRROR("loc_dsprcpu2", "dsprcpu2", "loc_dspr")
REGION_MIRROR("loc_dsprcpu3", "dsprcpu3", "loc_dspr")
REGION_MIRROR("loc_dsprcpu4", "dsprcpu4", "loc_dspr")
REGION_MIRROR("loc_dsprcpu5", "dsprcpu5", "loc_dspr")

REGION_MIRROR("loc_psprcpu0", "psprcpu0", "loc_pspr")
REGION_MIRROR("loc_psprcpu1", "psprcpu1", "loc_pspr")
REGION_MIRROR("loc_psprcpu2", "psprcpu2", "loc_pspr")
REGION_MIRROR("loc_psprcpu3", "psprcpu3", "loc_pspr")
REGION_MIRROR("loc_psprcpu4", "psprcpu4", "loc_pspr")
REGION_MIRROR("loc_psprcpu5", "psprcpu5", "loc_pspr")

/* Map local memory addresses to the corresponding global addresses. */
REGION_MAP("CPU0", ORIGIN(loc_dsprcpu0), LENGTH(loc_dsprcpu0), ORIGIN(dsprcpu0))
REGION_MAP("CPU1", ORIGIN(loc_dsprcpu1), LENGTH(loc_dsprcpu1), ORIGIN(dsprcpu1))
REGION_MAP("CPU2", ORIGIN(loc_dsprcpu2), LENGTH(loc_dsprcpu2), ORIGIN(dsprcpu2))
REGION_MAP("CPU3", ORIGIN(loc_dsprcpu3), LENGTH(loc_dsprcpu3), ORIGIN(dsprcpu3))
REGION_MAP("CPU4", ORIGIN(loc_dsprcpu4), LENGTH(loc_dsprcpu4), ORIGIN(dsprcpu4))
REGION_MAP("CPU5", ORIGIN(loc_dsprcpu5), LENGTH(loc_dsprcpu5), ORIGIN(dsprcpu5))

REGION_MAP("CPU0", ORIGIN(loc_psprcpu0), LENGTH(loc_psprcpu0), ORIGIN(psprcpu0))
REGION_MAP("CPU1", ORIGIN(loc_psprcpu1), LENGTH(loc_psprcpu1), ORIGIN(psprcpu1))
REGION_MAP("CPU2", ORIGIN(loc_psprcpu2), LENGTH(loc_psprcpu2), ORIGIN(psprcpu2))
REGION_MAP("CPU3", ORIGIN(loc_psprcpu3), LENGTH(loc_psprcpu3), ORIGIN(psprcpu3))
REGION_MAP("CPU4", ORIGIN(loc_psprcpu4), LENGTH(loc_psprcpu4), ORIGIN(psprcpu4))
REGION_MAP("CPU5", ORIGIN(loc_psprcpu5), LENGTH(loc_psprcpu5), ORIGIN(psprcpu5))

/***********************************************************************************************************************
 * ALIASES for Memory region
 **********************************************************************************************************************/

/* PFLASH regions */
REGION_ALIAS("APDB",       pflash_apdb)
REGION_ALIAS("CODE_MEM",   pflash_app0)
REGION_ALIAS("RODATA_MEM", pflash_app0)

REGION_ALIAS("CODE_MEM_CPU0_",   pflash_app0)
REGION_ALIAS("RODATA_MEM_CPU0_", pflash_app0)
REGION_ALIAS("CODE_MEM_CPU1_",   pflash_app1)
REGION_ALIAS("RODATA_MEM_CPU1_", pflash_app1)
REGION_ALIAS("CODE_MEM_CPU2_",   pflash_app2)
REGION_ALIAS("RODATA_MEM_CPU2_", pflash_app2)
REGION_ALIAS("CODE_MEM_CPU3_",   pflash_app3)
REGION_ALIAS("RODATA_MEM_CPU3_", pflash_app3)
REGION_ALIAS("CODE_MEM_CPU4_",   pflash_app4)
REGION_ALIAS("RODATA_MEM_CPU4_", pflash_app4)
REGION_ALIAS("CODE_MEM_CPU5_",   pflash_app5)
REGION_ALIAS("RODATA_MEM_CPU5_", pflash_app5)

/* PSPR regions */
REGION_ALIAS("FASTCODE_MEM_CPU0_", psprcpu0)
REGION_ALIAS("FASTCODE_MEM_CPU1_", psprcpu1)
REGION_ALIAS("FASTCODE_MEM_CPU2_", psprcpu2)
REGION_ALIAS("FASTCODE_MEM_CPU3_", psprcpu3)
REGION_ALIAS("FASTCODE_MEM_CPU4_", psprcpu4)
REGION_ALIAS("FASTCODE_MEM_CPU5_", psprcpu5)

/* PSPR regions (internal access) */
REGION_ALIAS("LOCAL_FASTCODE_MEM",       loc_pspr)
REGION_ALIAS("LOCAL_FASTCODE_MEM_CPU0_", loc_psprcpu0)
REGION_ALIAS("LOCAL_FASTCODE_MEM_CPU1_", loc_psprcpu1)
REGION_ALIAS("LOCAL_FASTCODE_MEM_CPU2_", loc_psprcpu2)
REGION_ALIAS("LOCAL_FASTCODE_MEM_CPU3_", loc_psprcpu3)
REGION_ALIAS("LOCAL_FASTCODE_MEM_CPU4_", loc_psprcpu4)
REGION_ALIAS("LOCAL_FASTCODE_MEM_CPU5_", loc_psprcpu5)

/* CSA regions */
REGION_ALIAS("CSA_MEM",       loc_dspr)
REGION_ALIAS("PXROS_MEM",     loc_dspr)
REGION_ALIAS("CSA_MEM_CPU0_", dsprcpu0)
REGION_ALIAS("CSA_MEM_CPU1_", dsprcpu1)
REGION_ALIAS("CSA_MEM_CPU2_", dsprcpu2)
REGION_ALIAS("CSA_MEM_CPU3_", dsprcpu3)
REGION_ALIAS("CSA_MEM_CPU4_", dsprcpu4)
REGION_ALIAS("CSA_MEM_CPU5_", dsprcpu5)

/* Locally addressed memory */
REGION_ALIAS("LOCAL_MEM", loc_dspr)

/*
 * The following region aliases include the definitions for PXDATA_CPUx_
 * as required by GNR-LD-CONF in the PXROS Safety Manual.
 */

/* Core 0 local data */
REGION_ALIAS("PXDATA_CPU0_", dsprcpu0)
REGION_ALIAS("DATA_CPU0_",   dsprcpu0)
REGION_ALIAS("SDATA_CPU0_",  dsprcpu0)
REGION_ALIAS("ZDATA_CPU0_",  dsprcpu0)
REGION_ALIAS("BSS_CPU0_",    dsprcpu0)
REGION_ALIAS("NOINIT_CPU0_", dsprcpu0)

/* Core 1 local data */
REGION_ALIAS("PXDATA_CPU1_", dsprcpu1)
REGION_ALIAS("DATA_CPU1_",   dsprcpu1)
REGION_ALIAS("SDATA_CPU1_",  dsprcpu1)
REGION_ALIAS("ZDATA_CPU1_",  dsprcpu1)
REGION_ALIAS("BSS_CPU1_",    dsprcpu1)
REGION_ALIAS("NOINIT_CPU1_", dsprcpu1)

/* Core 2 local data */
REGION_ALIAS("PXDATA_CPU2_", dsprcpu2)
REGION_ALIAS("DATA_CPU2_",   dsprcpu2)
REGION_ALIAS("SDATA_CPU2_",  dsprcpu2)
REGION_ALIAS("ZDATA_CPU2_",  dsprcpu2)
REGION_ALIAS("BSS_CPU2_",    dsprcpu2)
REGION_ALIAS("NOINIT_CPU2_", dsprcpu2)

/* Core 3 local data */
REGION_ALIAS("PXDATA_CPU3_", dsprcpu3)
REGION_ALIAS("DATA_CPU3_",   dsprcpu3)
REGION_ALIAS("SDATA_CPU3_",  dsprcpu3)
REGION_ALIAS("ZDATA_CPU3_",  dsprcpu3)
REGION_ALIAS("BSS_CPU3_",    dsprcpu3)
REGION_ALIAS("NOINIT_CPU3_", dsprcpu3)

/* Core 4 local data */
REGION_ALIAS("PXDATA_CPU4_", dsprcpu4)
REGION_ALIAS("DATA_CPU4_",   dsprcpu4)
REGION_ALIAS("SDATA_CPU4_",  dsprcpu4)
REGION_ALIAS("ZDATA_CPU4_",  dsprcpu4)
REGION_ALIAS("BSS_CPU4_",    dsprcpu4)
REGION_ALIAS("NOINIT_CPU4_", dsprcpu4)

/* Core 5 local data */
REGION_ALIAS("PXDATA_CPU5_", dsprcpu5)
REGION_ALIAS("DATA_CPU5_",   dsprcpu5)
REGION_ALIAS("SDATA_CPU5_",  dsprcpu5)
REGION_ALIAS("ZDATA_CPU5_",  dsprcpu5)
REGION_ALIAS("BSS_CPU5_",    dsprcpu5)
REGION_ALIAS("NOINIT_CPU5_", dsprcpu5)

/* Core x DLMUs */
REGION_ALIAS("DLMU_DATA_CPU0_", dlmucpu0)
REGION_ALIAS("DLMU_DATA_CPU1_", dlmucpu1)
REGION_ALIAS("DLMU_DATA_CPU2_", dlmucpu2)
REGION_ALIAS("DLMU_DATA_CPU3_", dlmucpu3)
REGION_ALIAS("DLMU_DATA_CPU4_", dlmucpu4)
REGION_ALIAS("DLMU_DATA_CPU5_", dlmucpu5)
REGION_ALIAS("DLMU_BSS_CPU0_", dlmucpu0)
REGION_ALIAS("DLMU_BSS_CPU1_", dlmucpu1)
REGION_ALIAS("DLMU_BSS_CPU2_", dlmucpu2)
REGION_ALIAS("DLMU_BSS_CPU3_", dlmucpu3)
REGION_ALIAS("DLMU_BSS_CPU4_", dlmucpu4)
REGION_ALIAS("DLMU_BSS_CPU5_", dlmucpu5)

/* Global data */
REGION_ALIAS("GLOBAL_DATA_DAM00", dam0_ram0)
REGION_ALIAS("GLOBAL_DATA_DAM01", dam0_ram1)
REGION_ALIAS("GLOBAL_DATA_DAM10", dam1_ram0)
REGION_ALIAS("GLOBAL_DATA_DAM11", dam1_ram1)
REGION_ALIAS("GLOBAL_BSS_DAM00", dam0_ram0)
REGION_ALIAS("GLOBAL_BSS_DAM01", dam0_ram1)
REGION_ALIAS("GLOBAL_BSS_DAM10", dam1_ram0)
REGION_ALIAS("GLOBAL_BSS_DAM11", dam1_ram1)

REGION_ALIAS("GLOBAL_DATA_LMU0", lmu0)
REGION_ALIAS("GLOBAL_DATA_LMU1", lmu1)
REGION_ALIAS("GLOBAL_DATA_LMU2", lmu2)
REGION_ALIAS("GLOBAL_BSS_LMU0", lmu0)
REGION_ALIAS("GLOBAL_BSS_LMU1", lmu1)
REGION_ALIAS("GLOBAL_BSS_LMU2", lmu2)

REGION_ALIAS("GLOBAL_DATA_EMEM0", emem0)
REGION_ALIAS("GLOBAL_DATA_EMEM1", emem1)
REGION_ALIAS("GLOBAL_DATA_EMEM2", emem2)
REGION_ALIAS("GLOBAL_DATA_EMEM3", emem3)
REGION_ALIAS("GLOBAL_BSS_EMEM0", emem0)
REGION_ALIAS("GLOBAL_BSS_EMEM1", emem1)
REGION_ALIAS("GLOBAL_BSS_EMEM2", emem2)
REGION_ALIAS("GLOBAL_BSS_EMEM3", emem3)

/* Peripheral segments */
REGION_ALIAS("PERIPHERY_BASE_", periphery_base)
REGION_ALIAS("PERIPHERY_END_",  periphery_end)

/* XRAM SCR */
REGION_ALIAS("XRAM_SCR", xramscr)

/***********************************************************************************************************************
 * Memory address ranges
 **********************************************************************************************************************/

/* Notice that for the _END address all of the below address ranges use the last valid address within the defined
 * memory PLUS ONE. This is required for the bus MPU setup (protection ranges use this range definition). */

/* Data Flash */
DF0_MEM_START =  ORIGIN(dflash0);
DF0_MEM_END   =  DF0_MEM_START + LENGTH(dflash0);
DF1_MEM_START =  ORIGIN(dflash1);
DF1_MEM_END   =  DF1_MEM_START + LENGTH(dflash1);

/* CPU PSPRs */
PSPR_MEM_CPU0_START =  ORIGIN(psprcpu0);
PSPR_MEM_CPU0_END   =  PSPR_MEM_CPU0_START + LENGTH(psprcpu0);
PSPR_MEM_CPU1_START =  ORIGIN(psprcpu1);
PSPR_MEM_CPU1_END   =  PSPR_MEM_CPU1_START + LENGTH(psprcpu1);
PSPR_MEM_CPU2_START =  ORIGIN(psprcpu2);
PSPR_MEM_CPU2_END   =  PSPR_MEM_CPU2_START + LENGTH(psprcpu2);
PSPR_MEM_CPU3_START =  ORIGIN(psprcpu3);
PSPR_MEM_CPU3_END   =  PSPR_MEM_CPU3_START + LENGTH(psprcpu3);
PSPR_MEM_CPU4_START =  ORIGIN(psprcpu4);
PSPR_MEM_CPU4_END   =  PSPR_MEM_CPU4_START + LENGTH(psprcpu4);
PSPR_MEM_CPU5_START =  ORIGIN(psprcpu5);
PSPR_MEM_CPU5_END   =  PSPR_MEM_CPU5_START + LENGTH(psprcpu5);

/* CPU DSPRs */
DSPR_MEM_CPU0_START =  ORIGIN(dsprcpu0);
DSPR_MEM_CPU0_END   =  DSPR_MEM_CPU0_START + LENGTH(dsprcpu0);
DSPR_MEM_CPU1_START =  ORIGIN(dsprcpu1);
DSPR_MEM_CPU1_END   =  DSPR_MEM_CPU1_START + LENGTH(dsprcpu1);
DSPR_MEM_CPU2_START =  ORIGIN(dsprcpu2);
DSPR_MEM_CPU2_END   =  DSPR_MEM_CPU2_START + LENGTH(dsprcpu2);
DSPR_MEM_CPU3_START =  ORIGIN(dsprcpu3);
DSPR_MEM_CPU3_END   =  DSPR_MEM_CPU3_START + LENGTH(dsprcpu3);
DSPR_MEM_CPU4_START =  ORIGIN(dsprcpu4);
DSPR_MEM_CPU4_END   =  DSPR_MEM_CPU4_START + LENGTH(dsprcpu4);
DSPR_MEM_CPU5_START =  ORIGIN(dsprcpu5);
DSPR_MEM_CPU5_END   =  DSPR_MEM_CPU5_START + LENGTH(dsprcpu5);

/* CPU DLMUs */
DLMU_MEM_CPU0_START =  ORIGIN(dlmucpu0);
DLMU_MEM_CPU0_END   =  DLMU_MEM_CPU0_START + LENGTH(dlmucpu0);
DLMU_MEM_CPU1_START =  ORIGIN(dlmucpu1);
DLMU_MEM_CPU1_END   =  DLMU_MEM_CPU1_START + LENGTH(dlmucpu1);
DLMU_MEM_CPU2_START =  ORIGIN(dlmucpu2);
DLMU_MEM_CPU2_END   =  DLMU_MEM_CPU2_START + LENGTH(dlmucpu2);
DLMU_MEM_CPU3_START =  ORIGIN(dlmucpu3);
DLMU_MEM_CPU3_END   =  DLMU_MEM_CPU3_START + LENGTH(dlmucpu3);
DLMU_MEM_CPU4_START =  ORIGIN(dlmucpu4);
DLMU_MEM_CPU4_END   =  DLMU_MEM_CPU4_START + LENGTH(dlmucpu4);
DLMU_MEM_CPU5_START =  ORIGIN(dlmucpu5);
DLMU_MEM_CPU5_END   =  DLMU_MEM_CPU5_START + LENGTH(dlmucpu5);

/* LMUs */
LMU_MEM_0_START =  ORIGIN(lmu0);
LMU_MEM_0_END   =  LMU_MEM_0_START + LENGTH(lmu0);
LMU_MEM_1_START =  ORIGIN(lmu1);
LMU_MEM_1_END   =  LMU_MEM_1_START + LENGTH(lmu1);
LMU_MEM_2_START =  ORIGIN(lmu2);
LMU_MEM_2_END   =  LMU_MEM_2_START + LENGTH(lmu2);

/* DAMs */
DAM_MEM_00_START =  ORIGIN(dam0_ram0);
DAM_MEM_00_END   =  DAM_MEM_00_START + LENGTH(dam0_ram0);
DAM_MEM_01_START =  ORIGIN(dam0_ram1);
DAM_MEM_01_END   =  DAM_MEM_01_START + LENGTH(dam0_ram1);

DAM_MEM_10_START =  ORIGIN(dam1_ram0);
DAM_MEM_10_END   =  DAM_MEM_10_START + LENGTH(dam1_ram0);
DAM_MEM_11_START =  ORIGIN(dam1_ram1);
DAM_MEM_11_END   =  DAM_MEM_11_START + LENGTH(dam1_ram1);

/* EMEMs */
EMEM_0_START =  ORIGIN(emem0);
EMEM_0_END   =  EMEM_0_START + LENGTH(emem0);
EMEM_1_START =  ORIGIN(emem1);
EMEM_1_END   =  EMEM_1_START + LENGTH(emem1);
EMEM_2_START =  ORIGIN(emem2);
EMEM_2_END   =  EMEM_2_START + LENGTH(emem2);
EMEM_3_START =  ORIGIN(emem3);
EMEM_3_END   =  EMEM_3_START + LENGTH(emem3);

/* XRAM SCR */
XRAM_SCR_START =  ORIGIN(xramscr);
XRAM_SCR_END   =  XRAM_SCR_START + LENGTH(xramscr);
