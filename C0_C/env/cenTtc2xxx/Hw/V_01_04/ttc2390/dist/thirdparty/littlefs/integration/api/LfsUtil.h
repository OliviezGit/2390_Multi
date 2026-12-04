/**
 * \file LfsUtil.h
 *
 * \brief LFS integration - utilities.
 *
 * This file replaces the default "lfs_util.h" for an optimized CRC32 calculation #lfs_crc. Other inline functions
 * remain as provided by the default implementation, only for #lfs_max and #lfs_min the content of the inline
 * functions has been replaced with the corresponding CPU instructions.
 *
 * \e LfsTc3xx is developed as a \b non-safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef LFS_UTIL_H_FILE
#define LFS_UTIL_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "BspCpu.h"

// parasoft-begin-suppress MISRA2004-6_3_b-3 MISRAC2012-DIR_4_6-b-4 "Basic type 'int' is used by LFS"

#ifdef __cplusplus
extern "C" {
#endif

// parasoft-begin-suppress TTC-STYLE-NAMING_101-3 TTC-CONVENTION-OPT_25-3 TTC-STYLE-NAMING_100-3
// "Naming convention not applicable for LFS functions"
// parasoft-begin-suppress MISRAC2012-RULE_8_13-a-4 MISRA2004-10_1_e-3
// "Cannot change LFS prototypes"

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

// Disable logging functions
#ifndef LFS_TRACE
#define LFS_TRACE(...)
#endif

#ifndef LFS_DEBUG
#define LFS_DEBUG(...)
#endif

#ifndef LFS_WARN
#define LFS_WARN(...)
#endif

#ifndef LFS_ERROR
#define LFS_ERROR(...)
#endif

// Disable runtime assertions
#ifndef LFS_ASSERT
#define LFS_ASSERT(test)
#endif

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

// Max function for unsigned 32-bit numbers
static inline uint32_t lfs_max(uint32_t a, uint32_t b)
{
    uint32_t max;
    BSP_CPU_MAXU_GET(max, a, b);
    return max;
}

// Min function for unsigned 32-bit numbers
static inline uint32_t lfs_min(uint32_t a, uint32_t b)
{
    uint32_t min;
    BSP_CPU_MINU_GET(min, a, b);
    return min;
}

// Align to nearest multiple of a size
static inline uint32_t lfs_aligndown(uint32_t a, uint32_t alignment)
{
    return a - (a % alignment);
}

static inline uint32_t lfs_alignup(uint32_t a, uint32_t alignment)
{
    // parasoft-begin-suppress MISRA2004-10_1_a-3 MISRAC2012-RULE_10_4-a-2 MISRAC2012-RULE_12_1-a-4 "Default"
    return lfs_aligndown(a + alignment - 1, alignment);
    // parasoft-end-suppress MISRA2004-10_1_a-3 MISRAC2012-RULE_10_4-a-2 MISRAC2012-RULE_12_1-a-4
}

// Find the smallest power of 2 greater than or equal to a
static inline uint32_t lfs_npw2(uint32_t a)
{
    // parasoft-begin-suppress MISRA2004-10_1_a-3 MISRAC2012-RULE_10_4-a-2 MISRAC2012-RULE_10_3-b "Default"
    return 32 - __builtin_clz(a - 1);
    // parasoft-end-suppress MISRA2004-10_1_a-3 MISRAC2012-RULE_10_4-a-2 MISRAC2012-RULE_10_3-b
}

// Count the number of trailing binary zeros in a
// lfs_ctz(0) may be undefined
static inline uint32_t lfs_ctz(uint32_t a) // parasoft-suppress MISRAC2012-RULE_5_7-a-2
{
    return __builtin_ctz(a); // parasoft-suppress MISRAC2012-RULE_10_3-b-2
}

// Count the number of binary ones in a
static inline uint32_t lfs_popc(uint32_t a)
{
    return __builtin_popcount(a); // parasoft-suppress MISRAC2012-RULE_10_3-b-2
}

// Find the sequence comparison of a and b, this is the distance
// between a and b ignoring overflow
static inline int lfs_scmp(uint32_t a, uint32_t b)
{
    return (int) (unsigned) (a - b);
}

// Convert between 32-bit little-endian and native order
static inline uint32_t lfs_fromle32(uint32_t a)
{
    // clang-format off
#if !defined(LFS_NO_INTRINSICS) && ( \
    (defined(  BYTE_ORDER  ) && defined(  ORDER_LITTLE_ENDIAN  ) &&   BYTE_ORDER   ==   ORDER_LITTLE_ENDIAN  ) || \
    (defined(__BYTE_ORDER  ) && defined(__ORDER_LITTLE_ENDIAN  ) && __BYTE_ORDER   == __ORDER_LITTLE_ENDIAN  ) || \
    (defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__))
    return a;
#elif !defined(LFS_NO_INTRINSICS) && ( \
    (defined(  BYTE_ORDER  ) && defined(  ORDER_BIG_ENDIAN  ) &&   BYTE_ORDER   ==   ORDER_BIG_ENDIAN  ) || \
    (defined(__BYTE_ORDER  ) && defined(__ORDER_BIG_ENDIAN  ) && __BYTE_ORDER   == __ORDER_BIG_ENDIAN  ) || \
    (defined(__BYTE_ORDER__) && defined(__ORDER_BIG_ENDIAN__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__))
    return __builtin_bswap32(a);
#else
#error "Unknown byte order"
#endif
    // clang-format on
}

// Convert between 32-bit native order and little-endian
static inline uint32_t lfs_tole32(uint32_t a)
{
    return lfs_fromle32(a);
}

// Convert between 32-bit big-endian and native order
static inline uint32_t lfs_frombe32(uint32_t a)
{
    // clang-format off
#if !defined(LFS_NO_INTRINSICS) && ( \
    (defined(  BYTE_ORDER  ) && defined(  ORDER_LITTLE_ENDIAN  ) &&   BYTE_ORDER   ==   ORDER_LITTLE_ENDIAN  ) || \
    (defined(__BYTE_ORDER  ) && defined(__ORDER_LITTLE_ENDIAN  ) && __BYTE_ORDER   == __ORDER_LITTLE_ENDIAN  ) || \
    (defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__))
    return __builtin_bswap32(a);
#elif !defined(LFS_NO_INTRINSICS) && ( \
    (defined(  BYTE_ORDER  ) && defined(  ORDER_BIG_ENDIAN  ) &&   BYTE_ORDER   ==   ORDER_BIG_ENDIAN  ) || \
    (defined(__BYTE_ORDER  ) && defined(__ORDER_BIG_ENDIAN  ) && __BYTE_ORDER   == __ORDER_BIG_ENDIAN  ) || \
    (defined(__BYTE_ORDER__) && defined(__ORDER_BIG_ENDIAN__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__))
    return a;
#else
#error "Unknown byte order"
#endif
    // clang-format on
}

// Convert between 32-bit native order and big-endian
static inline uint32_t lfs_tobe32(uint32_t a)
{
    return lfs_frombe32(a);
}

// Calculate CRC-32 with polynomial = 0x04c11db7
uint32_t lfs_crc(uint32_t crc, const void *buffer, size_t size);

// Allocate memory, only used if buffers are not provided to littlefs
// Note, memory must be 64-bit aligned
static inline void *lfs_malloc(size_t size)
{
    (void) size;
    return NULL;
}

// Deallocate memory, only used if buffers are not provided to littlefs
static inline void lfs_free(void *p) // parasoft-suppress MISRAC2012-RULE_5_7-a-2
{
    (void) p;
}

#ifdef __cplusplus
}
#endif

// parasoft-end-suppress MISRA2004-6_3_b-3 MISRAC2012-DIR_4_6-b-4

#endif /* LFS_UTIL_H_FILE */

// parasoft-end-suppress TTC-STYLE-NAMING_101-3 TTC-CONVENTION-OPT_25-3 TTC-STYLE-NAMING_100-3
// parasoft-end-suppress MISRAC2012-RULE_8_13-a-4 MISRA2004-10_1_e-3
