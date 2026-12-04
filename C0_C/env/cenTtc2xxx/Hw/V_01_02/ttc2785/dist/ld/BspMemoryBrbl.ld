/*
 * BspMemory.ld
 *
 * Memory definitions for the Branding Block (BRBL) on the TC39x
 *
 * ATTENTION: Do not modify this file.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

MEMORY
{
    dflash_brbl_a : org = ORIGIN(dflash0) + 0xFE000, len = 0x1000
    dflash_brbl_b : org = ORIGIN(dflash0) + 0xFF000, len = 0x1000
}

BRBL_START    = ORIGIN(dflash_brbl_a);
BRBL_BU_START = ORIGIN(dflash_brbl_b);
BRBL_SIZE     = LENGTH(dflash_brbl_a);
BRBL_BU_SIZE  = LENGTH(dflash_brbl_b);