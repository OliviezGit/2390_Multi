/**
 * \file LfsUtil.c
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "LfsUtil.h"
#include "LfsChk.h" // parasoft-suppress OPT-41-4 TTC-STYLE-OPT_41-4 "Header for compile-time checks"

#define LFS_MEM_MAP
#include "LfsMemMap.h" // parasoft-suppress OPT-41-4 TTC-STYLE-OPT_41-4 "include used for MemMap mechanism"

// parasoft-begin-suppress TTC-STYLE-NAMING_101-3 "Naming convention not applicable for LFS functions"

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

TT_MEM_MAP_SEC_START(TEXT)

uint32_t lfs_crc(uint32_t crc, const void *buffer, size_t size)
{
    uint32_t crc32 = 0U;

    /**
     * LittleFs uses a CRC-32 with a polynomial of 0x04c11db7 initialized with 0xffffffff. This is the same polynomial
     * as specified in IEEE 802.3 and thus hardware accellerated CPU instructions can be used. The following
     * functions are compatible with the default software CRC implementation provided by \c lfs_util.c.
     */

    // parasoft-begin-suppress MISRAC2012-RULE_11_6-a-2 "Casting void pointer to type to check memory alignment."
    if ((((uint32) buffer % TT_CPU_WORD_ALIGN) == 0U) && (((uint32) size % TT_CPU_WORD_ALIGN) == 0U))
    // parasoft-end-suppress MISRAC2012-RULE_11_6-a-2
    {
        crc32 = BspCpuCrc32Calc((uint32 const *) buffer, (uint32) size, crc ^ 0xFFFFFFFFUL, 0xFFFFFFFFUL);
    }
    else
    {
        crc32 = BspCpuCrc32ByteCalc((uint8 const *) buffer, (uint32) size, crc ^ 0xFFFFFFFFUL, 0xFFFFFFFFUL);
    }

    return crc32;
}

TT_MEM_MAP_SEC_END()

// parasoft-end-suppress TTC-STYLE-NAMING_101-3
