/*
 * I/O Driver trap memory area for nonsafe cores (non-lockstep cores).
 *
 * Refer to IoDrvTrap.ld for additional information.
 *
 * This linker script exists since non-lockstep cores are completely isolated from lockstep cores and do not have accses
 * to (shared) memory areas. If an application uses a non-lockstep core, this linker script must be mapped to any of
 * the non-lockstep cores to provide a memory area for the I/O Driver trap mechanism.
 *
 * On CPUs without a non-lockstep core, this linker script must be mapped to a lockstep core, e.g., to the same core
 * that is used for IoDrvTrap.ld.
 *
 * ATTENTION: Except for the output section, modifications to this file are not allowed. This file must be included on
 *            a non-lockstep core. If no non-lockstep core exists on the ECU, then this file must be included on the
 *            same core as IoDrvTrap.ld.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

IO_DRV_TRAP_NONSAFE_ASSERT_ONCE = DEFINED(IO_DRV_TRAP_NONSAFE_ASSERT_ONCE)? IO_DRV_TRAP_NONSAFE_ASSERT_ONCE + 1 : 0;
ASSERT(IO_DRV_TRAP_NONSAFE_ASSERT_ONCE == 0, "IoDrvTrapNonsafe.ld: Linker script must only be included once.");

SECTIONS
{
    /* Uninitialized memory. This memory must not be placed in any clear or copy table. */
    CORE_SEC(.noinit.drv.io.nonsafe.drv.trap) (NOLOAD) :
    {
        . = ALIGN(8);
        IO_DRV_TRAP_NONSAFE_START = .;
        *(.noinit.*.drv.io.nonsafe.drv.trap*)
        . = ALIGN(8);
    } > CORE_SYM(DLMU_DATA)

    CORE_SEC(.bss.drv.io.nonsafe.drv.trap) (NOLOAD) :
    {
        . = ALIGN(8);
        *(.bss.*.drv.io.nonsafe.drv.trap*)
        . = ALIGN(8);
    } > CORE_SYM(DLMU_DATA)

    CORE_SEC(.data.drv.io.nonsafe.drv.trap) :
    {
        . = ALIGN(8);
        *(.data.*.drv.io.nonsafe.drv.trap*)
        . = ALIGN(8);
        IO_DRV_TRAP_NONSAFE_END = .;
    } > CORE_SYM(DLMU_DATA) AT> RODATA_MEM

    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.nonsafe.drv.trap))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.nonsafe.drv.trap)));
    } > RODATA_MEM

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.data.drv.io.nonsafe.drv.trap))); LONG(0 + ADDR(CORE_SEC(.data.drv.io.nonsafe.drv.trap))); LONG(SIZEOF(CORE_SEC(.data.drv.io.nonsafe.drv.trap)));
    } > RODATA_MEM
}

ASSERT(IO_DRV_TRAP_NONSAFE_START % 8 == 0, "IoDrvTrapNonsafe.ld: Invalid symbol alignment.");
ASSERT(IO_DRV_TRAP_NONSAFE_END % 8 == 0,   "IoDrvTrapNonsafe.ld: Invalid symbol alignment.");
