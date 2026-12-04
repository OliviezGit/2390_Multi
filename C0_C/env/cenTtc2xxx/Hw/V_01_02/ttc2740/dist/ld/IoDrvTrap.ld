/*
 * I/O Driver trap memory area.
 *
 * This linker file describes the sections used by the I/O Driver to store trap information. The I/O Driver uses the
 * linker symbols IO_DRV_TRAP_SAFE_START and IO_DRV_TRAP_SAFE_END to define the memory area to which it needs write access.
 *
 * Write access to this memory area must also be provided to the system and kernel in the system protection
 * configuration. I.e., the PXROS exception handler must be allowed to write to this memory area.
 *
 * The output section of the trap memory area can be chosen by the application software. It must, however, use a memory
 * that is not used by the bootloader and I/O Driver, since otherwise the uninitialized memory sections
 * .noinit.drv.io.safe.drv.trap will be overwritten on reboot. Currently, the DLMU0 is used by the bootloader and can
 * thus not be used for the trap data.
 *
 * ATTENTION: Except for the output section, modifications to this file are not allowed. This file must be included on
 *            a lockstep core.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

IO_DRV_TRAP_ASSERT_ONCE = DEFINED(IO_DRV_TRAP_ASSERT_ONCE)? IO_DRV_TRAP_ASSERT_ONCE + 1 : 0;
ASSERT(IO_DRV_TRAP_ASSERT_ONCE == 0, "IoDrvTrap.ld: Linker script must only be included once.");

SECTIONS
{
    /* Uninitialized memory. This memory must not be placed in any clear or copy table. */
    CORE_SEC(.noinit.drv.io.safe.drv.trap) (NOLOAD) :
    {
        . = ALIGN(8);
        IO_DRV_TRAP_SAFE_START = .;
        *(.noinit.*.drv.io.safe.drv.trap*)
        . = ALIGN(8);
    } > CORE_SYM(DLMU_DATA)

    CORE_SEC(.bss.drv.io.safe.drv.trap) (NOLOAD) :
    {
        . = ALIGN(8);
        *(.bss.*.drv.io.safe.drv.trap*)
        . = ALIGN(8);
    } > CORE_SYM(DLMU_DATA)

    CORE_SEC(.data.drv.io.safe.drv.trap) :
    {
        . = ALIGN(8);
        *(.data.*.drv.io.safe.drv.trap*)
        . = ALIGN(8);
        IO_DRV_TRAP_SAFE_END = .;
    } > CORE_SYM(DLMU_DATA) AT> RODATA_MEM

    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.safe.drv.trap))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.safe.drv.trap)));
    } > RODATA_MEM

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.data.drv.io.safe.drv.trap))); LONG(0 + ADDR(CORE_SEC(.data.drv.io.safe.drv.trap))); LONG(SIZEOF(CORE_SEC(.data.drv.io.safe.drv.trap)));
    } > RODATA_MEM
}

ASSERT(IO_DRV_TRAP_SAFE_START % 8 == 0, "IoDrvTrap.ld: Invalid symbol alignment.");
ASSERT(IO_DRV_TRAP_SAFE_END % 8 == 0,   "IoDrvTrap.ld: Invalid symbol alignment.");
