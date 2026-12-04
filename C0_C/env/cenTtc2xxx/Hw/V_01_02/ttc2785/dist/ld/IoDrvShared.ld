/*
 * Linker file for general I/O Driver shared/global memory.
 *
 * ATTENTION: Modifications to this file are not allowed. This file must be included on the master core.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

IO_DRV_SHARED_ASSERT_ONCE = DEFINED(IO_DRV_SHARED_ASSERT_ONCE)? IO_DRV_SHARED_ASSERT_ONCE + 1 : 0;
ASSERT(IO_DRV_SHARED_ASSERT_ONCE == 0, "IoDrvShared.ld: Linker script must only be included once.");

IO_DRV_SHARED_ASSERT_CORE_CPU0_ = 0;
ASSERT(DEFINED(CORE_SYM(IO_DRV_SHARED_ASSERT_CORE)) ? 1 : 0, "IoDrvShared.ld must be included on core 0.");

SECTIONS
{
    /*******************************************************************************************************************
     * Shared/global memory area of subsystem IoDrv
     ******************************************************************************************************************/

    CORE_SEC(.bss.drv.io.safe.drv.shared) (NOLOAD) :
    {
        IO_DRV_SHARED_MEM_START = .;
        /* The TCSs of TIN and SENT are adapted/setup during runtime. The driver tasks need access to it. */
        . = ALIGN(32);
        PCB_GENERAL_TCS_START = .;
        *(.bss.a32.drv.tcs.pcb.tin.dma*)
        *(.bss.a32.drv.tcs.pcb.sent.dma*)
        PCB_GENERAL_TCS_END = .;
        /* PCB */
        . = ALIGN(32);
        *(.bss.a32.drv.pcb*)
        *(.bss.a16.drv.pcb*)
        *(.bss.a8.drv.pcb*)
        *(.bss.a4.drv.pcb*)
        *(.bss.a2.drv.pcb*)
        *(.bss.a1.drv.pcb*)
        /* CDD */
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.mpq*)
        *(.bss.a4.drv.cdd.mpq*)
        *(.bss.a2.drv.cdd.mpq*)
        *(.bss.a1.drv.cdd.mpq*)
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.pin*)
        *(.bss.a4.drv.cdd.pin*)
        *(.bss.a2.drv.cdd.pin*)
        *(.bss.a1.drv.cdd.pin*)
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.sclk*)
        *(.bss.a4.drv.cdd.sclk*)
        *(.bss.a2.drv.cdd.sclk*)
        *(.bss.a1.drv.cdd.sclk*)
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.tja1145*)
        *(.bss.a4.drv.cdd.tja1145*)
        *(.bss.a2.drv.cdd.tja1145*)
        *(.bss.a1.drv.cdd.tja1145*)
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.tja1100*)
        *(.bss.a4.drv.cdd.tja1100*)
        *(.bss.a2.drv.cdd.tja1100*)
        *(.bss.a1.drv.cdd.tja1100*)
        /* IO & CDD */
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.adc*)
        *(.bss.a4.drv.cdd.adc*)
        *(.bss.a2.drv.cdd.adc*)
        *(.bss.a1.drv.cdd.adc*)
        *(.bss.a8.drv.io.adc*)
        *(.bss.a4.drv.io.adc*)
        *(.bss.a2.drv.io.adc*)
        *(.bss.a1.drv.io.adc*)
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.din*)
        *(.bss.a4.drv.cdd.din*)
        *(.bss.a2.drv.cdd.din*)
        *(.bss.a1.drv.cdd.din*)
        *(.bss.a8.drv.io.din*)
        *(.bss.a4.drv.io.din*)
        *(.bss.a2.drv.io.din*)
        *(.bss.a1.drv.io.din*)
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.dop*)
        *(.bss.a4.drv.cdd.dop*)
        *(.bss.a2.drv.cdd.dop*)
        *(.bss.a1.drv.cdd.dop*)
        *(.bss.a8.drv.io.dop*)
        *(.bss.a4.drv.io.dop*)
        *(.bss.a2.drv.io.dop*)
        *(.bss.a1.drv.io.dop*)
        . = ALIGN(8);
        *(.bss.a8.drv.io.safe.drv.all*)
        *(.bss.a4.drv.io.safe.drv.all*)
        *(.bss.a2.drv.io.safe.drv.all*)
        *(.bss.a1.drv.io.safe.drv.all*)
        . = ALIGN(8);
        *(.bss.a8.drv.io.int.srb*)
        *(.bss.a4.drv.io.int.srb*)
        *(.bss.a2.drv.io.int.srb*)
        *(.bss.a1.drv.io.int.srb*)
        . = ALIGN(8);
        *(.bss.a8.drv.io.wdt*)
        *(.bss.a4.drv.io.wdt*)
        *(.bss.a2.drv.io.wdt*)
        *(.bss.a1.drv.io.wdt*)
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.ecu*)
        *(.bss.a4.drv.cdd.ecu*)
        *(.bss.a2.drv.cdd.ecu*)
        *(.bss.a1.drv.cdd.ecu*)
        *(.bss.a8.drv.io.ecu*)
        *(.bss.a4.drv.io.ecu*)
        *(.bss.a2.drv.io.ecu*)
        *(.bss.a1.drv.io.ecu*)
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.lpo*)
        *(.bss.a4.drv.cdd.lpo*)
        *(.bss.a2.drv.cdd.lpo*)
        *(.bss.a1.drv.cdd.lpo*)
        *(.bss.a8.drv.io.lpo*)
        *(.bss.a4.drv.io.lpo*)
        *(.bss.a2.drv.io.lpo*)
        *(.bss.a1.drv.io.lpo*)
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.pwm*)
        *(.bss.a4.drv.cdd.pwm*)
        *(.bss.a2.drv.cdd.pwm*)
        *(.bss.a1.drv.cdd.pwm*)
        *(.bss.a8.drv.io.pwm*)
        *(.bss.a4.drv.io.pwm*)
        *(.bss.a2.drv.io.pwm*)
        *(.bss.a1.drv.io.pwm*)
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.rtc*)
        *(.bss.a4.drv.cdd.rtc*)
        *(.bss.a2.drv.cdd.rtc*)
        *(.bss.a1.drv.cdd.rtc*)
        *(.bss.a8.drv.io.rtc*)
        *(.bss.a4.drv.io.rtc*)
        *(.bss.a2.drv.io.rtc*)
        *(.bss.a1.drv.io.rtc*)
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.ssp*)
        *(.bss.a4.drv.cdd.ssp*)
        *(.bss.a2.drv.cdd.ssp*)
        *(.bss.a1.drv.cdd.ssp*)
        *(.bss.a8.drv.io.ssp*)
        *(.bss.a4.drv.io.ssp*)
        *(.bss.a2.drv.io.ssp*)
        *(.bss.a1.drv.io.ssp*)
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.ssw*)
        *(.bss.a4.drv.cdd.ssw*)
        *(.bss.a2.drv.cdd.ssw*)
        *(.bss.a1.drv.cdd.ssw*)
        *(.bss.a8.drv.io.ssw*)
        *(.bss.a4.drv.io.ssw*)
        *(.bss.a2.drv.io.ssw*)
        *(.bss.a1.drv.io.ssw*)
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.statusled*)
        *(.bss.a4.drv.cdd.statusled*)
        *(.bss.a2.drv.cdd.statusled*)
        *(.bss.a1.drv.cdd.statusled*)
        *(.bss.a8.drv.io.statusled*)
        *(.bss.a4.drv.io.statusled*)
        *(.bss.a2.drv.io.statusled*)
        *(.bss.a1.drv.io.statusled*)
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.stb*)
        *(.bss.a4.drv.cdd.stb*)
        *(.bss.a2.drv.cdd.stb*)
        *(.bss.a1.drv.cdd.stb*)
        *(.bss.a8.drv.io.stb*)
        *(.bss.a4.drv.io.stb*)
        *(.bss.a2.drv.io.stb*)
        *(.bss.a1.drv.io.stb*)
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.tin*)
        *(.bss.a4.drv.cdd.tin*)
        *(.bss.a2.drv.cdd.tin*)
        *(.bss.a1.drv.cdd.tin*)
        *(.bss.a8.drv.io.tin*)
        *(.bss.a4.drv.io.tin*)
        *(.bss.a2.drv.io.tin*)
        *(.bss.a1.drv.io.tin*)
        . = ALIGN(8);
        *(.bss.a8.drv.cdd.sent*)
        *(.bss.a4.drv.cdd.sent*)
        *(.bss.a2.drv.cdd.sent*)
        *(.bss.a1.drv.cdd.sent*)
        *(.bss.a8.drv.io.sent*)
        *(.bss.a4.drv.io.sent*)
        *(.bss.a2.drv.io.sent*)
        *(.bss.a1.drv.io.sent*)

        . = ALIGN(8);
    } > CORE_SYM(BSS)

    CORE_SEC(.data.drv.io.safe.drv.shared) :
    {
        /* PCB */
        . = ALIGN(32);
        *(.data.a32.drv.pcb*)
        *(.data.a16.drv.pcb*)
        *(.data.a8.drv.pcb*)
        *(.data.a4.drv.pcb*)
        *(.data.a2.drv.pcb*)
        *(.data.a1.drv.pcb*)
        /* CDD */
        . = ALIGN(8);
        *(.data.a8.drv.cdd.mpq*)
        *(.data.a4.drv.cdd.mpq*)
        *(.data.a2.drv.cdd.mpq*)
        *(.data.a1.drv.cdd.mpq*)
        . = ALIGN(8);
        *(.data.a8.drv.cdd.pin*)
        *(.data.a4.drv.cdd.pin*)
        *(.data.a2.drv.cdd.pin*)
        *(.data.a1.drv.cdd.pin*)
        . = ALIGN(8);
        *(.data.a8.drv.cdd.sclk*)
        *(.data.a4.drv.cdd.sclk*)
        *(.data.a2.drv.cdd.sclk*)
        *(.data.a1.drv.cdd.sclk*)
        . = ALIGN(8);
        *(.data.a8.drv.cdd.tja1145*)
        *(.data.a4.drv.cdd.tja1145*)
        *(.data.a2.drv.cdd.tja1145*)
        *(.data.a1.drv.cdd.tja1145*)
        . = ALIGN(8);
        *(.data.a8.drv.cdd.tja1100*)
        *(.data.a4.drv.cdd.tja1100*)
        *(.data.a2.drv.cdd.tja1100*)
        *(.data.a1.drv.cdd.tja1100*)
        /* IO & CDD */
        . = ALIGN(8);
        *(.data.a8.drv.cdd.adc*)
        *(.data.a4.drv.cdd.adc*)
        *(.data.a2.drv.cdd.adc*)
        *(.data.a1.drv.cdd.adc*)
        *(.data.a8.drv.io.adc*)
        *(.data.a4.drv.io.adc*)
        *(.data.a2.drv.io.adc*)
        *(.data.a1.drv.io.adc*)
        . = ALIGN(8);
        *(.data.a8.drv.cdd.din*)
        *(.data.a4.drv.cdd.din*)
        *(.data.a2.drv.cdd.din*)
        *(.data.a1.drv.cdd.din*)
        *(.data.a8.drv.io.din*)
        *(.data.a4.drv.io.din*)
        *(.data.a2.drv.io.din*)
        *(.data.a1.drv.io.din*)
        . = ALIGN(8);
        *(.data.a8.drv.cdd.dop*)
        *(.data.a4.drv.cdd.dop*)
        *(.data.a2.drv.cdd.dop*)
        *(.data.a1.drv.cdd.dop*)
        *(.data.a8.drv.io.dop*)
        *(.data.a4.drv.io.dop*)
        *(.data.a2.drv.io.dop*)
        *(.data.a1.drv.io.dop*)
        . = ALIGN(8);
        *(.data.a8.drv.io.safe.drv.all*)
        *(.data.a4.drv.io.safe.drv.all*)
        *(.data.a2.drv.io.safe.drv.all*)
        *(.data.a1.drv.io.safe.drv.all*)
        . = ALIGN(8);
        *(.data.a8.drv.io.int.srb*)
        *(.data.a4.drv.io.int.srb*)
        *(.data.a2.drv.io.int.srb*)
        *(.data.a1.drv.io.int.srb*)
        . = ALIGN(8);
        *(.data.a8.drv.io.wdt*)
        *(.data.a4.drv.io.wdt*)
        *(.data.a2.drv.io.wdt*)
        *(.data.a1.drv.io.wdt*)
        . = ALIGN(8);
        *(.data.a8.drv.cdd.ecu*)
        *(.data.a4.drv.cdd.ecu*)
        *(.data.a2.drv.cdd.ecu*)
        *(.data.a1.drv.cdd.ecu*)
        *(.data.a8.drv.io.ecu*)
        *(.data.a4.drv.io.ecu*)
        *(.data.a2.drv.io.ecu*)
        *(.data.a1.drv.io.ecu*)
        . = ALIGN(8);
        *(.data.a8.drv.cdd.lpo*)
        *(.data.a4.drv.cdd.lpo*)
        *(.data.a2.drv.cdd.lpo*)
        *(.data.a1.drv.cdd.lpo*)
        *(.data.a8.drv.io.lpo*)
        *(.data.a4.drv.io.lpo*)
        *(.data.a2.drv.io.lpo*)
        *(.data.a1.drv.io.lpo*)
        . = ALIGN(8);
        *(.data.a8.drv.cdd.pwm*)
        *(.data.a4.drv.cdd.pwm*)
        *(.data.a2.drv.cdd.pwm*)
        *(.data.a1.drv.cdd.pwm*)
        *(.data.a8.drv.io.pwm*)
        *(.data.a4.drv.io.pwm*)
        *(.data.a2.drv.io.pwm*)
        *(.data.a1.drv.io.pwm*)
        . = ALIGN(8);
        *(.data.a8.drv.cdd.rtc*)
        *(.data.a4.drv.cdd.rtc*)
        *(.data.a2.drv.cdd.rtc*)
        *(.data.a1.drv.cdd.rtc*)
        *(.data.a8.drv.io.rtc*)
        *(.data.a4.drv.io.rtc*)
        *(.data.a2.drv.io.rtc*)
        *(.data.a1.drv.io.rtc*)
        . = ALIGN(8);
        *(.data.a8.drv.cdd.ssp*)
        *(.data.a4.drv.cdd.ssp*)
        *(.data.a2.drv.cdd.ssp*)
        *(.data.a1.drv.cdd.ssp*)
        *(.data.a8.drv.io.ssp*)
        *(.data.a4.drv.io.ssp*)
        *(.data.a2.drv.io.ssp*)
        *(.data.a1.drv.io.ssp*)
        . = ALIGN(8);
        *(.data.a8.drv.cdd.ssw*)
        *(.data.a4.drv.cdd.ssw*)
        *(.data.a2.drv.cdd.ssw*)
        *(.data.a1.drv.cdd.ssw*)
        *(.data.a8.drv.io.ssw*)
        *(.data.a4.drv.io.ssw*)
        *(.data.a2.drv.io.ssw*)
        *(.data.a1.drv.io.ssw*)
        . = ALIGN(8);
        *(.data.a8.drv.cdd.statusled*)
        *(.data.a4.drv.cdd.statusled*)
        *(.data.a2.drv.cdd.statusled*)
        *(.data.a1.drv.cdd.statusled*)
        *(.data.a8.drv.io.statusled*)
        *(.data.a4.drv.io.statusled*)
        *(.data.a2.drv.io.statusled*)
        *(.data.a1.drv.io.statusled*)
        . = ALIGN(8);
        *(.data.a8.drv.cdd.stb*)
        *(.data.a4.drv.cdd.stb*)
        *(.data.a2.drv.cdd.stb*)
        *(.data.a1.drv.cdd.stb*)
        *(.data.a8.drv.io.stb*)
        *(.data.a4.drv.io.stb*)
        *(.data.a2.drv.io.stb*)
        *(.data.a1.drv.io.stb*)
        . = ALIGN(8);
        *(.data.a8.drv.cdd.tin*)
        *(.data.a4.drv.cdd.tin*)
        *(.data.a2.drv.cdd.tin*)
        *(.data.a1.drv.cdd.tin*)
        *(.data.a8.drv.io.tin*)
        *(.data.a4.drv.io.tin*)
        *(.data.a2.drv.io.tin*)
        *(.data.a1.drv.io.tin*)

        . = ALIGN(8);
        IO_DRV_SHARED_MEM_END = .;
    } > CORE_SYM(DATA) AT> RODATA_MEM

    /*******************************************************************************************************************
     * Shared/global memory area of MCAL
     ******************************************************************************************************************/

    CORE_SEC(.bss.mcal.shared) (NOLOAD) :
    {
        . = ALIGN(32);
        MCAL_SHARED_MEM_START = .;
        /* MCAL - Note that also *.CPU*.mcal.* is currently put to memory of a single core
         * Except for SPI and DMA (CPU1 allocated with IoSam) */
        *(.bss.a32.mcal*)
        *(.CPU0.bss.a32.mcal*)
        *(.bss.a16.mcal*)
        *(.CPU0.bss.a16.mcal*)
        *(.bss.a8.mcal*)
        *(.CPU0.bss.a8.mcal*)
        *(.bss.a4.mcal*)
        *(.CPU0.bss.a4.mcal*)
        *(.bss.a2.mcal*)
        *(.CPU0.bss.a2.mcal*)
        *(.bss.a1.mcal*)
        *(.CPU0.bss.a1.mcal*)
        *(.CPU2.bss.a1.mcal.dma*)
        *(.CPU3.bss.a1.mcal.dma*)
        *(.CPU4.bss.a1.mcal.dma*)
        *(.CPU5.bss.a1.mcal.dma*)
        *(.bss.mcal*)
        *(.CPU0.bss.mcal*)
        . = ALIGN(8);
    } > CORE_SYM(BSS)

    CORE_SEC(.data.mcal.shared) :
    {
        . = ALIGN(32);
        /* MCAL - Note that also *.CPU*.mcal.* is currently put to memory of a single core
         * Except for SPI and DMA (CPU1 allocated with IoSam) */
        *(.data.a32.mcal*)
        *(.CPU0.data.a32.mcal*)
        *(.data.a16.mcal*)
        *(.CPU0.data.a16.mcal*)
        *(.data.a8.mcal*)
        *(.CPU0.data.a8.mcal*)
        *(.data.a4.mcal*)
        *(.CPU0.data.a4.mcal*)
        *(.data.a2.mcal*)
        *(.CPU0.data.a2.mcal*)
        *(.data.a1.mcal*)
        *(.CPU0.data.a1.mcal*)
        *(.data.mcal*)
        *(.CPU0.data.mcal*)
        . = ALIGN(8);
        MCAL_SHARED_MEM_END = .;
    } > CORE_SYM(DATA) AT> RODATA_MEM

/***********************************************************************************************************************
 * Add sections to clear and copy table
 **********************************************************************************************************************/

    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss.drv.io.safe.drv.shared))); LONG(SIZEOF(CORE_SEC(.bss.drv.io.safe.drv.shared)));
        LONG(0 + ADDR(CORE_SEC(.bss.mcal.shared))); LONG(SIZEOF(CORE_SEC(.bss.mcal.shared)));
    } > RODATA_MEM

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.data.drv.io.safe.drv.shared))); LONG(0 + ADDR(CORE_SEC(.data.drv.io.safe.drv.shared))); LONG(SIZEOF(CORE_SEC(.data.drv.io.safe.drv.shared)));
        LONG(LOADADDR(CORE_SEC(.data.mcal.shared))); LONG(0 + ADDR(CORE_SEC(.data.mcal.shared))); LONG(SIZEOF(CORE_SEC(.data.mcal.shared)));
    } > RODATA_MEM
}

ASSERT(IO_DRV_SHARED_MEM_START % 8 == 0, "IoDrvShared.ld: Invalid symbol alignment.");
ASSERT(IO_DRV_SHARED_MEM_END % 8 == 0,   "IoDrvShared.ld: Invalid symbol alignment.");

ASSERT(MCAL_SHARED_MEM_START % 8 == 0, "IoDrvShared.ld: Invalid symbol alignment.");
ASSERT(MCAL_SHARED_MEM_END % 8 == 0,   "IoDrvShared.ld: Invalid symbol alignment.");

ASSERT(PCB_GENERAL_TCS_START % 8 == 0, "IoDrvShared.ld: Invalid symbol alignment.");
ASSERT(PCB_GENERAL_TCS_END % 8 == 0,   "IoDrvShared.ld: Invalid symbol alignment.");
