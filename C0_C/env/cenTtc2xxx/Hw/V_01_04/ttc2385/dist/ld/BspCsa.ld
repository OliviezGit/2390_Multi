/*
 * Context save areas.
 *
 * This file contains the declarations of the context save areas.
 *
 * ATTENTION: Do not modify this file. Modifications to this file should only be necessary without OS context.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

ASSERT((__NO_OF_CORES > 0), "BspCsa.ld: Missing or invalid symbol __NO_OF_CORES");

BSP_CSA_ASSERT_ONCE = DEFINED(BSP_CSA_ASSERT_ONCE)? BSP_CSA_ASSERT_ONCE + 1 : 0;
ASSERT(BSP_CSA_ASSERT_ONCE == 0, "BspCsa.ld: Linker script must only be included once.");

/* If PXROS-HR is active on the corresponding core then PXROS-HR defines __CSA_SIZE_CPUx_.
 * Only if the core is inactive (see SystemCfg.h) a default is provided. */
__CSA_SIZE_DEFAULT_CPU0_ = (__NO_OF_CORES < 1) ? 0 : 64 * 64;
__CSA_SIZE_DEFAULT_CPU1_ = (__NO_OF_CORES < 2) ? 0 : 64 * 64;
__CSA_SIZE_DEFAULT_CPU2_ = (__NO_OF_CORES < 3) ? 0 : 64 * 64;
__CSA_SIZE_DEFAULT_CPU3_ = (__NO_OF_CORES < 4) ? 0 : 64 * 64;
__CSA_SIZE_DEFAULT_CPU4_ = (__NO_OF_CORES < 5) ? 0 : 64 * 64;
__CSA_SIZE_DEFAULT_CPU5_ = (__NO_OF_CORES < 6) ? 0 : 64 * 64;


/***********************************************************************************************************************
 * CORE[x] CSA region segments
 **********************************************************************************************************************/
SECTIONS
{
    /* CORE 0 */
    /* Default CSA size when not defined earlier, i.e. by PXROS (core not under PXROS control) */
    __CSA_SIZE_CPU0_ = DEFINED(__CSA_SIZE_CPU0_) ? __CSA_SIZE_CPU0_ : __CSA_SIZE_DEFAULT_CPU0_;

    /* CSA output section */
    .CPU0.csa (NOLOAD) :
    {
        . = ALIGN(64);
        __CSA_BEGIN_CPU0_ = .;
        . += __CSA_SIZE_CPU0_;
        . = ALIGN(64);
        __CSA_END_CPU0_ = .;
    } > CSA_MEM_CPU0_

    /* CSA size after alignment */
    __CSA_SIZE_ALIGNED_CPU0_ = __CSA_END_CPU0_ - __CSA_BEGIN_CPU0_;


    /* CORE 1 */
    /* Default CSA size when not defined earlier, i.e. by PXROS (core not under PXROS control) */
    __CSA_SIZE_CPU1_ = DEFINED(__CSA_SIZE_CPU1_) ? __CSA_SIZE_CPU1_ : __CSA_SIZE_DEFAULT_CPU1_;

    /* CSA output section */
    .CPU1.csa (NOLOAD) :
    {
        . = ALIGN(64);
        __CSA_BEGIN_CPU1_ = .;
        . += __CSA_SIZE_CPU1_;
        . = ALIGN(64);
        __CSA_END_CPU1_ = .;
    } > CSA_MEM_CPU1_

    /* CSA size after alignment */
    __CSA_SIZE_ALIGNED_CPU1_ = __CSA_END_CPU1_ - __CSA_BEGIN_CPU1_;


    /* CORE 2 */
    /* Default CSA size when not defined earlier, i.e. by PXROS (core not under PXROS control) */
    __CSA_SIZE_CPU2_ = DEFINED(__CSA_SIZE_CPU2_) ? __CSA_SIZE_CPU2_ : __CSA_SIZE_DEFAULT_CPU2_;

    /* CSA output section */
    .CPU2.csa (NOLOAD) :
    {
        . = ALIGN(64);
        __CSA_BEGIN_CPU2_ = .;
        . += __CSA_SIZE_CPU2_;
        . = ALIGN(64);
        __CSA_END_CPU2_ = .;
    } > CSA_MEM_CPU2_

    /* CSA size after alignment */
    __CSA_SIZE_ALIGNED_CPU2_ = __CSA_END_CPU2_ - __CSA_BEGIN_CPU2_;


    /* CORE 3 */
    /* Default CSA size when not defined earlier, i.e. by PXROS (core not under PXROS control) */
    __CSA_SIZE_CPU3_ = DEFINED(__CSA_SIZE_CPU3_) ? __CSA_SIZE_CPU3_ : __CSA_SIZE_DEFAULT_CPU3_;

    /* CSA output section */
    .CPU3.csa (NOLOAD) :
    {
        . = ALIGN(64);
        __CSA_BEGIN_CPU3_ = .;
        . += __CSA_SIZE_CPU3_;
        . = ALIGN(64);
        __CSA_END_CPU3_ = .;
    } > CSA_MEM_CPU3_

    /* CSA size after alignment */
    __CSA_SIZE_ALIGNED_CPU3_ = __CSA_END_CPU3_ - __CSA_BEGIN_CPU3_;


    /* CORE 4 */
    /* Default CSA size when not defined earlier, i.e. by PXROS (core not under PXROS control) */
    __CSA_SIZE_CPU4_ = DEFINED(__CSA_SIZE_CPU4_) ? __CSA_SIZE_CPU4_ : __CSA_SIZE_DEFAULT_CPU4_;

    /* CSA output section */
    .CPU4.csa (NOLOAD) :
    {
        . = ALIGN(64);
        __CSA_BEGIN_CPU4_ = .;
        . += __CSA_SIZE_CPU4_;
        . = ALIGN(64);
        __CSA_END_CPU4_ = .;
    } > CSA_MEM_CPU4_

    /* CSA size after alignment */
    __CSA_SIZE_ALIGNED_CPU4_ = __CSA_END_CPU4_ - __CSA_BEGIN_CPU4_;


    /* CORE 5 */
    /* Default CSA size when not defined earlier, i.e. by PXROS (core not under PXROS control) */
    __CSA_SIZE_CPU5_ = DEFINED(__CSA_SIZE_CPU5_) ? __CSA_SIZE_CPU5_ : __CSA_SIZE_DEFAULT_CPU5_;

    /* CSA output section */
    .CPU5.csa (NOLOAD) :
    {
        . = ALIGN(64);
        __CSA_BEGIN_CPU5_ = .;
        . += __CSA_SIZE_CPU5_;
        . = ALIGN(64);
        __CSA_END_CPU5_ = .;
    } > CSA_MEM_CPU5_

    /* CSA size after alignment */
    __CSA_SIZE_ALIGNED_CPU5_ = __CSA_END_CPU5_ - __CSA_BEGIN_CPU5_;
}
