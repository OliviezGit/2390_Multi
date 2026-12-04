/*
 * Linker file for I/O Driver default symbols.
 *
 * This file defines symbols which are used in the following optional software modules:
 * - IoHsm
 *
 * The default symbols allow you not to include the respective linker files in Mapping.ld if
 * the modules is not needed.
 *
 * ATTENTION: Modifications to this file are not allowed."
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

IO_DRV_DEFAULTS_ASSERT_ONCE = DEFINED(IO_DRV_DEFAULTS_ASSERT_ONCE)? IO_DRV_DEFAULTS_ASSERT_ONCE + 1 : 0;
ASSERT(IO_DRV_DEFAULTS_ASSERT_ONCE == 0, "IoDrvDefaults.ld: Linker script must only be included once.");

/* Symbols from IoHsm.ld */
IO_HSM_SHARED_MEM_START = DEFINED(IO_HSM_SHARED_MEM_START) ? IO_HSM_SHARED_MEM_START : 0;
IO_HSM_SHARED_MEM_END   = DEFINED(IO_HSM_SHARED_MEM_END) ? IO_HSM_SHARED_MEM_END : 0;
