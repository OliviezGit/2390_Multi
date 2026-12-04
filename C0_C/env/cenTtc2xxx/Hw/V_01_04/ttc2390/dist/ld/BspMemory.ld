/*
 * BspMemory.ld
 *
 * Memory definitions for the TC39x
 *
 * The memory mapping is described in the Aurix Usermanual "Memory Maps (MEMMAP)"
 * The variant specific appendix describes which memories are available for the corresponding derivate.
 *
 * This linker script only contains memory definitions of the MCU, no external memories are considered.
 *
 * ATTENTION: Do not modify this file.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

/***********************************************************************************************************************
 * uC Target MEMORY REGIONS for TC39X
 **********************************************************************************************************************/

MEMORY
{
    /*
     * Core specific Program Flash (PF) banks, cached addresses (Segment 8)
     *
     * For this derivates it is possible to use a single memory definition for the entire available PFLASH area
     * since there are no gaps in the memory addresses. This is not possible for all derivates which is why no memory
     * definition is present in this linker script.
     *
     * Besides the global SRI bus, the memories `pflash<n>` have a direct path to the corresponding cpu<n>, e.g,.
     * `pflash1` has a direct path to cpu1 and therefore any memory access via cpu1 is more efficient than from other
     * cores which can only access the `pflash1` using the SRI bus.
     */
    pflash0 (rxc0) : org = 0x80000000, len = 3M
    pflash1 (rxc1) : org = 0x80300000, len = 3M
    pflash2 (rxc2) : org = 0x80600000, len = 3M
    pflash3 (rxc3) : org = 0x80900000, len = 3M
    pflash4 (rxc4) : org = 0x80c00000, len = 3M
    pflash5 (rxc5) : org = 0x80f00000, len = 1M

    /*
     * Program Scratch Pad Ram (PSPR), local addresses (uses reserved Segment 12)
     *
     * The PSPR is a single cycle memory for local code fetch. The following memory definitions use the local addresses
     * and therefore use the cache memories. For the PSPR (and DSPR), the cache memories behave identically to the
     * corresponding memory and can therefore be used as standard memory.
     *
     * The direct connection of psprcpu<n> to cpu<n> only exists for CODE fetch. If the PSPR is used to store data, then
     * the access from any core happens via the (slower) SRI bus.
     *
     * ATTENTION: Even though it is possible to access the PSPR of all lockstep cores from any core, i.e., not only
     *            the local PSPR of the executing core, this RAM must not be treated as a normal global RAM. Also,
     *            future I/O Driver releases may reserve a portion of the PSPR for performance optimizations.
     */
    loc_pspr       (rx) : org = 0xc0000000, len = 64K
    loc_psprcpu0 (rxc0) : org = 0xc0000000, len = 64K
    loc_psprcpu1 (rxc1) : org = 0xc0000000, len = 64K
    loc_psprcpu2 (rxc2) : org = 0xc0000000, len = 64K
    loc_psprcpu3 (rxc3) : org = 0xc0000000, len = 64K
    loc_psprcpu4 (rxc4) : org = 0xc0000000, len = 64K
    loc_psprcpu5 (rxc5) : org = 0xc0000000, len = 64K

    /* Program Scratch Pad Ram (PSPR), global addresses (non-cached) */
    psprcpu0 (rx) : org = 0x70100000, len = 64K /* Segment 7 */
    psprcpu1 (rx) : org = 0x60100000, len = 64K /* Segment 6 */
    psprcpu2 (rx) : org = 0x50100000, len = 64K /* Segment 5 */
    psprcpu3 (rx) : org = 0x40100000, len = 64K /* Segment 4 */
    psprcpu4 (rx) : org = 0x30100000, len = 64K /* Segment 3 */
    psprcpu5 (rx) : org = 0x10100000, len = 64K /* Segment 1 */

    /*
     * Data Scratch Pad Ram (DSPR), local addresses (uses reserved Segment 13)
     *
     * The DSPR is a single cycle memory for local data operations. The following memory definitions use the local
     * addresses and therefore use the cache memories. For the DSPR (and PSPR), the cache memories behave identically to
     * the corresponding memory and can therefore be used as standard memory.
     *
     * The memory definition `loc_dspr` specifies the address range that is available across all cores and is therefore
     * limited to the smallest available DSRP. This memory can, e.g,, be used for cloned data (variables that need to
     * be created on all cores).
     *
     * The direct connection of dsprcpu<n> to cpu<n> only exists for DATA load/store. If the DSPR is used to fetch code,
     * then this happens via the (slower) SRI bus.
     */
    loc_dspr       (w!x) : org = 0xd0000000, len = 96K
    loc_dsprcpu0 (wc0!x) : org = 0xd0000000, len = 240K
    loc_dsprcpu1 (wc1!x) : org = 0xd0000000, len = 240K
    loc_dsprcpu2 (wc2!x) : org = 0xd0000000, len = 96K
    loc_dsprcpu3 (wc3!x) : org = 0xd0000000, len = 96K
    loc_dsprcpu4 (wc4!x) : org = 0xd0000000, len = 96K
    loc_dsprcpu5 (wc5!x) : org = 0xd0000000, len = 96K

    /* Data Scratch Pad Ram (DSPR), global addresses (non-cached) */
    dsprcpu0 (w!x) : org = 0x70000000, len = 240K /* Segment 7 */
    dsprcpu1 (w!x) : org = 0x60000000, len = 240K /* Segment 6 */
    dsprcpu2 (w!x) : org = 0x50000000, len = 96K  /* Segment 5 */
    dsprcpu3 (w!x) : org = 0x40000000, len = 96K  /* Segment 4 */
    dsprcpu4 (w!x) : org = 0x30000000, len = 96K  /* Segment 3 */
    dsprcpu5 (w!x) : org = 0x10000000, len = 96K  /* Segment 1 */

    /*
     * Distributed LMU (DLMU), cached addresses (Segment 9)
     *
     * The DLMU is a single cycle memory for local data operations. It is contiguous with other LMU memories in the
     * system (see below).
     *
     * The direct connection of dlmucpu<n> to cpu<n> only exists for DATA load/store. If the DLMU is used to fetch code,
     * then this happens via the (slower) SRI bus.
     *
     * ATTENTION: The application must ensure cache coherency, this is not implemented by the MCU. If not implemented,
     *            e.g., accessing a cached RAM area on a different core may NOT provide the latest data. If cache
     *            coherency is not ensured by the application it is highly recommended to use the non-cached memory
     *            definitions.
     */
    dlmucpu0_cached (wxc0) : org = 0x90000000, len = 64K
    dlmucpu1_cached (wxc1) : org = 0x90010000, len = 64K
    dlmucpu2_cached (wxc2) : org = 0x90020000, len = 64K
    dlmucpu3_cached (wxc3) : org = 0x90030000, len = 64K
    /* gap, see lmu<n>_cached */
    dlmucpu4_cached (wxc4) : org = 0x90100000, len = 64K
    dlmucpu5_cached (wxc5) : org = 0x90110000, len = 64K

    /* Distributed LMU (DLMU), non-cached addresses (Segment 11) */
    dlmucpu0 (wxc0) : org = 0xb0000000, len = 64K
    dlmucpu1 (wxc1) : org = 0xb0010000, len = 64K
    dlmucpu2 (wxc2) : org = 0xb0020000, len = 64K
    dlmucpu3 (wxc3) : org = 0xb0030000, len = 64K
    /* gap, see lmu<n> */
    dlmucpu4 (wxc4) : org = 0xb0100000, len = 64K
    dlmucpu5 (wxc5) : org = 0xb0110000, len = 64K

    /*
     * Local Memory Unit (LMU) SRAM, cached addresses (Segment 9)
     *
     * The LMU is an SRI peripheral providing access to volatile memory resources. Its primary purpose is to provide
     * up to 256 KiB of local memory for general purpose usage. The LMU SRAM can be used for code execution, data
     * storage or overlay memory.
     *
     * ATTENTION: See remark in DLMU, the application must ensure cache coherency.
     */
    lmu0_cached (wx) : org = 0x90040000, len = 256K
    lmu1_cached (wx) : org = 0x90080000, len = 256K
    lmu2_cached (wx) : org = 0x900c0000, len = 256K

    /* Local Memory Unit (LMU) RAM, non-cached addresses (Segment 11) */
    lmu0 (wx) : org = 0xb0040000, len = 256K
    lmu1 (wx) : org = 0xb0080000, len = 256K
    lmu2 (wx) : org = 0xb00c0000, len = 256K

    /*
     * Default Application Memory (DAM) SRAM, cached addresses (Segment 9)
     *
     * The DAM is an SRI peripheral providing access to volatile memory resources. Its primary purpose is to provide 64
     * kBytes or 32 kBytes of local memory for general purpose usage. The DAM SRAM can be used for code execution or
     * data storage.
     *
     * ATTENTION: The DAM SRAM does not have hardware safety mechanisms in place to support use in ASIL B, ASIL C or
     *            ASIL D applications. Also, the application must ensure cache coherency for cached access (see DLMU).
     */
    dam0_ram0_cached (wx):  org = 0x90400000, len = 32K
    dam0_ram1_cached (wx):  org = 0x90408000, len = 32K
    dam1_ram0_cached (wx):  org = 0x90410000, len = 32K
    dam1_ram1_cached (wx):  org = 0x90418000, len = 32K

    /* Default Application Memory (DAM) SRAM, non-cached addresses (Segment 11) */
    dam0_ram0 (wx) : org = 0xb0400000, len = 32K
    dam0_ram1 (wx) : org = 0xb0408000, len = 32K
    dam1_ram0 (wx) : org = 0xb0410000, len = 32K
    dam1_ram1 (wx) : org = 0xb0418000, len = 32K

    /*
     * Extension Memory (EMEM), cached addresses (Segment 9)
     *
     * The EMEM contains RAM blocks (EMEM Tiles) which can be alternatively used for application (ADAS), calibration or
     * trace data storage. The EMEM has interfaces to MCDS, SEP, SRI and BBB.
     *
     * ATTENTION: By default, the drivers do not enable any SMU alarms for the EMEM. It can therefore not be used for
     *            safety critical applications (TTC2000-8131).
     */
    emem0_cached (wx) : org = 0x99000000, len = 1M
    emem1_cached (wx) : org = 0x99100000, len = 1M
    emem2_cached (wx) : org = 0x99200000, len = 1M
    emem3_cached (wx) : org = 0x99300000, len = 1M
    emem0        (wx) : org = 0xb9000000, len = 1M
    emem1        (wx) : org = 0xb9100000, len = 1M
    emem2        (wx) : org = 0xb9200000, len = 1M
    emem3        (wx) : org = 0xb9300000, len = 1M

    /* Data Flash Memory (DF), Segment 10 */
    dflash0 (w!x) : org = 0xaf000000, len = 1M
    /* Data Flash 0 User Configuration Block (UCB) */
    dflash0_ucb (rx!p) : org = 0xaf400000, len = 24K
    dflash1 (w!x) : org = 0xafc00000, len = 128K

    /* Memories for periphery memory space */
    periphery_base  : org = 0xF0000000, len = 0
    periphery_end   : org = 0xFFFF0000, len = 0

    /* XRAM of standby controller (XRAM SCR) */
    xramscr (w!x) : org = 0xF0240000, len = 8K

    /* HSM Data */
    hsm_data : org = ORIGIN(dflash1), len = 128K
}
