/*
 * BSP start.
 *
 * Defines the architecture and entrypoints used by the Board Support Package (BSP).
 *
 * ATTENTION: Do not modify this file.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

BSP_START_ASSERT_ONCE = DEFINED(BSP_START_ASSERT_ONCE)? BSP_START_ASSERT_ONCE + 1 : 0;
ASSERT(BSP_START_ASSERT_ONCE == 0, "BspStart.ld: Linker script must only be included once.");

OUTPUT_FORMAT("elf32-tricore")
OUTPUT_ARCH(tricore)
ENTRY(BspCrt0Reset)
EXTERN(BspCrt0Reset)
