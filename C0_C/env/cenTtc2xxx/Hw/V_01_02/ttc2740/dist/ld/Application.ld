/*
 * Application.ld
 *
 * General Application linker file.
 *
 * Complete system linker file placing all necessary sections of PXROS-HR kernel and user tasks together with all
 * other system parts.
 *
 * This file is intended to be modified according to the application's needs.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

INCLUDE BspStart.ld
EXTERN(AppApdb)

/***********************************************************************************************************************
 * uC Target MEMORY REGIONS
 **********************************************************************************************************************/

INCLUDE BspMemoryApp.ld

/***********************************************************************************************************************
 * DEFAULT VALUES
 **********************************************************************************************************************/

/* HEAP for stdlib functions */
__HEAP_SIZE = DEFINED(__HEAP_SIZE) ? __HEAP_SIZE : 4K;

/* Definition for the master core. The master core is fixed to CPU0. */
_MASTER_CORE_ = DEFINED(_MASTER_CORE_) ? _MASTER_CORE_ : 0;
ASSERT(_MASTER_CORE_ == 0, "Application.ld: Unsupported master core configuration. _MASTER_CORE_ must be core 0.");

/***********************************************************************************************************************
 * BSP sections and CSA declaration
 **********************************************************************************************************************/

CORE_ID = CPU0;
/* BspSections is included at the beginning to ensure the correct placement of the BSP sections independent
 * of application specific linker scripts. */
INCLUDE BspSections.ld
INCLUDE BspCsa.ld

/***********************************************************************************************************************
 * CORE[x] Clear & Copy table opening
 **********************************************************************************************************************/

INCLUDE BspTablesBegin.ld

/***********************************************************************************************************************
 * CORE[x] local memory - CAUTION: Must be mapped into an address area that is available on all cores and should also
 *                                 be placed in the beginning of the DSPR (e.g., by including the relevant .ld file
 *                                 first) since the objects will exist in the DSPR and PSPR of each core.
 **********************************************************************************************************************/

INCLUDE IoDrvLocal.ld
INCLUDE IoCanLocal.ld

/***********************************************************************************************************************
 * CORE[x] PXROS-HR SYSTEM DISTRIBUTION
 *    Here, PXROS-HR kernel and Tasks are distributed in memory
 **********************************************************************************************************************/

/* Mapping of the PXROS-HR kernel image. */
INCLUDE pxros-image.ld

/*
 * Mapping.ld contains:
 * - Mapping of I/O Driver tasks
 * - Mapping of user tasks.
 *
 * The PXROS-HR kernel mapping is required to fulfil GNR-LD-CONF of the PXROS Safety Manual.
 */
INCLUDE Mapping.ld

/***********************************************************************************************************************
 * CORE[x] stack area definitions
 **********************************************************************************************************************/

__NO_OF_CORES = DEFINED(__NO_OF_CORES) ? __NO_OF_CORES : 0;

__STACK_SIZE_DEFAULT_CPU0_ = (__NO_OF_CORES < 1) ? 0 : 4K;
__STACK_SIZE_DEFAULT_CPU1_ = (__NO_OF_CORES < 2) ? 0 : 4K;
__STACK_SIZE_DEFAULT_CPU2_ = (__NO_OF_CORES < 3) ? 0 : 4K;
__STACK_SIZE_DEFAULT_CPU3_ = (__NO_OF_CORES < 4) ? 0 : 4K;
__STACK_SIZE_DEFAULT_CPU4_ = (__NO_OF_CORES < 5) ? 0 : 4K;
__STACK_SIZE_DEFAULT_CPU5_ = (__NO_OF_CORES < 6) ? 0 : 4K;

SECTIONS
{
    /* CORE 0 */
    /* non-PXROS stack section */
    .CPU0.nonpxros.stack (NOLOAD) :
    {
        . += DEFINED(PXROS_SYSTEM_STACK_SIZE_CPU0_) ? 0 : __STACK_SIZE_DEFAULT_CPU0_;
    } > BSS_CPU0_

    /* Selection of Core[0] stack area : PXROS / NON-PXROS */
    STACK_CPU0_      = DEFINED(PXROS_SYSTEM_STACK_SIZE_CPU0_) ? PXROS_SYSTEM_STACK_BEGIN_CPU0_ : ADDR(.CPU0.nonpxros.stack);
    STACK_SIZE_CPU0_ = DEFINED(PXROS_SYSTEM_STACK_SIZE_CPU0_) ? PXROS_SYSTEM_STACK_SIZE_CPU0_  : SIZEOF(.CPU0.nonpxros.stack);

    /* CORE 1 */
    /* non-PXROS stack section */
    .CPU1.nonpxros.stack (NOLOAD) :
    {
        . += DEFINED(PXROS_SYSTEM_STACK_SIZE_CPU1_) ? 0 : __STACK_SIZE_DEFAULT_CPU1_;
    } > BSS_CPU1_

    /* Selection of Core[1] stack area : PXROS / NON-PXROS */
    STACK_CPU1_      = DEFINED(PXROS_SYSTEM_STACK_SIZE_CPU1_) ? PXROS_SYSTEM_STACK_BEGIN_CPU1_ : ADDR(.CPU1.nonpxros.stack);
    STACK_SIZE_CPU1_ = DEFINED(PXROS_SYSTEM_STACK_SIZE_CPU1_) ? PXROS_SYSTEM_STACK_SIZE_CPU1_  : SIZEOF(.CPU1.nonpxros.stack);

    /* CORE 2 */
    /* non-PXROS stack section */
    .CPU2.nonpxros.stack (NOLOAD) :
    {
        . += DEFINED(PXROS_SYSTEM_STACK_SIZE_CPU2_) ? 0 : __STACK_SIZE_DEFAULT_CPU2_;
    } > BSS_CPU2_

    /* Selection of Core[2] stack area : PXROS / NON-PXROS */
    STACK_CPU2_      = DEFINED(PXROS_SYSTEM_STACK_SIZE_CPU2_) ? PXROS_SYSTEM_STACK_BEGIN_CPU2_ : ADDR(.CPU2.nonpxros.stack);
    STACK_SIZE_CPU2_ = DEFINED(PXROS_SYSTEM_STACK_SIZE_CPU2_) ? PXROS_SYSTEM_STACK_SIZE_CPU2_  : SIZEOF(.CPU2.nonpxros.stack);

    /* CORE 3 */
    /* non-PXROS stack section */
    .CPU3.nonpxros.stack (NOLOAD) :
    {
        . += DEFINED(PXROS_SYSTEM_STACK_SIZE_CPU3_) ? 0 : __STACK_SIZE_DEFAULT_CPU3_;
    } > BSS_CPU3_

    /* Selection of Core[3] stack area : PXROS / NON-PXROS */
    STACK_CPU3_      = DEFINED(PXROS_SYSTEM_STACK_SIZE_CPU3_) ? PXROS_SYSTEM_STACK_BEGIN_CPU3_ : ADDR(.CPU3.nonpxros.stack);
    STACK_SIZE_CPU3_ = DEFINED(PXROS_SYSTEM_STACK_SIZE_CPU3_) ? PXROS_SYSTEM_STACK_SIZE_CPU3_  : SIZEOF(.CPU3.nonpxros.stack);

    /* CORE 4 */
    /* non-PXROS stack section */
    .CPU4.nonpxros.stack (NOLOAD) :
    {
        . += DEFINED(PXROS_SYSTEM_STACK_SIZE_CPU4_) ? 0 : __STACK_SIZE_DEFAULT_CPU4_;
    } > BSS_CPU4_

    /* Selection of Core[3] stack area : PXROS / NON-PXROS */
    STACK_CPU4_      = DEFINED(PXROS_SYSTEM_STACK_SIZE_CPU4_) ? PXROS_SYSTEM_STACK_BEGIN_CPU4_ : ADDR(.CPU4.nonpxros.stack);
    STACK_SIZE_CPU4_ = DEFINED(PXROS_SYSTEM_STACK_SIZE_CPU4_) ? PXROS_SYSTEM_STACK_SIZE_CPU4_  : SIZEOF(.CPU4.nonpxros.stack);

    /* CORE 5 */
    /* non-PXROS stack section */
    .CPU5.nonpxros.stack (NOLOAD) :
    {
        . += DEFINED(PXROS_SYSTEM_STACK_SIZE_CPU5_) ? 0 : __STACK_SIZE_DEFAULT_CPU5_;
    } > BSS_CPU5_

    /* Selection of Core[3] stack area : PXROS / NON-PXROS */
    STACK_CPU5_      = DEFINED(PXROS_SYSTEM_STACK_SIZE_CPU5_) ? PXROS_SYSTEM_STACK_BEGIN_CPU5_ : ADDR(.CPU5.nonpxros.stack);
    STACK_SIZE_CPU5_ = DEFINED(PXROS_SYSTEM_STACK_SIZE_CPU5_) ? PXROS_SYSTEM_STACK_SIZE_CPU5_  : SIZEOF(.CPU5.nonpxros.stack);
}

/***********************************************************************************************************************
 * TEXT and RODATA sections
 **********************************************************************************************************************/

/* Shared resources are placed in Core[0] (the RESET core) */
CORE_ID = CPU0;

SECTIONS
{
    /* Application descriptor block. Do not modify this section and selector. */
    .section_apdb :
    {
        KEEP(*(.rodata.a4.app.apdb));
    } > APDB

    /* PXROS trap table */
    .traptab : FLAGS(axl)
    {
        . = ALIGN(0x100);
        __TRAP_TAB_BEGIN = .;
        KEEP(*(.traptab))
        . = ALIGN(8);
        __TRAP_TAB_END = .;
    } > CODE_MEM

    /* PXROS-HR Interrupt tables */
    .inttab :
    {
        . = ALIGN(32);
        __INT_TAB_BEGIN = .;
        *(.inttab)
        . = ALIGN(32);
        __INT_TAB_END = .;
    } > CODE_MEM
}

/* Place core specific TEXT and RODATA. */
CORE_ID = CPU0;
INCLUDE RomCpuX.ld
CORE_ID = CPU1;
INCLUDE RomCpuX.ld
CORE_ID = CPU2;
INCLUDE RomCpuX.ld
CORE_ID = CPU3;
INCLUDE RomCpuX.ld
CORE_ID = CPU4;
INCLUDE RomCpuX.ld
CORE_ID = CPU5;
INCLUDE RomCpuX.ld

/* Place common TEXT and RODATA. */
CORE_ID = GLOBAL;
INCLUDE RomDefault.ld

/***********************************************************************************************************************
 * General DATA sections
 **********************************************************************************************************************/
CORE_ID = CPU0;

SECTIONS
{
    CORE_SEC(.data) :
    {
        . = ALIGN(8);
        CORE_SYM(__DATA_BASE) = .;
        *(.data.a32*)
        *(.data.a16*)
        *(.data.a8*)
        *(.data.a4*)
        *(.data.a2*)
        *(.data*)
        . = ALIGN(8);
        CORE_SYM(__DATA_END) = .;
    } > CORE_SYM(DATA) AT> RODATA_MEM

    CORE_SEC(.bss) (NOLOAD) :
    {
        . = ALIGN(8);
        CORE_SYM(__BSS_BASE) = .;
        *(.bss.a32*)
        *(.bss.a16*)
        *(.bss.a8*)
        *(.bss.a4*)
        *(.bss.a2*)
        *(.bss*)
        . = ALIGN(8);
        CORE_SYM(__BSS_END) = .;
    } > CORE_SYM(BSS)

    /* uninitialized memory */
    CORE_SEC(.noinit) (NOLOAD) :
    {
        . = ALIGN(8);
        CORE_SYM(__NOINIT_BASE) = .;
        *(.noinit.a32*)
        *(.noinit.a16*)
        *(.noinit.a8*)
        *(.noinit.a4*)
        *(.noinit.a2*)
        *(.noinit*)
        . = ALIGN(8);
        CORE_SYM(__NOINIT_END) = .;
    } > CORE_SYM(NOINIT)

    CORE_SEC(.heap) (NOLOAD) :
    {
        . = ALIGN(8);
        /* HEAP is required for libos, stdlib and the Parasoft runtime */
        __HEAP = .;
        CORE_SYM(__HEAP_BASE) = .;
        . += __HEAP_SIZE;
        . = ALIGN(8);
        CORE_SYM(__HEAP_END) = .;
        __HEAP_END = .;
    } > CORE_SYM(BSS)

    CORE_SEC(.clear_sec) :
    {
        LONG(0 + ADDR(CORE_SEC(.bss))); LONG(SIZEOF(CORE_SEC(.bss)));
        /* The HEAP is a shared resource and thus placed into the clear section of the RESET core. */
        LONG(0 + ADDR(CORE_SEC(.heap))); LONG(SIZEOF(CORE_SEC(.heap)));
    } > RODATA_MEM

    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(CORE_SEC(.data))); LONG(0 + ADDR(CORE_SEC(.data))); LONG(SIZEOF(CORE_SEC(.data)));
    } > RODATA_MEM
}

/***********************************************************************************************************************
 * CORE[x] SMALL_DATA4 base pointer definitions
 **********************************************************************************************************************/

 /*
  * If PXROS-HR is used, pxros-core.ld defines the _SMALL_DATA4 base pointer setup for all cores according to the
  * PXROS-HR kernel use. The pxros-core.ld linker script is included for each core by the Mapping.ld script.
  */
_SMALL_DATA4_CPU0_ = DEFINED(_SMALL_DATA4_CPU0_) ? _SMALL_DATA4_CPU0_ : 0;
_SMALL_DATA4_CPU1_ = DEFINED(_SMALL_DATA4_CPU1_) ? _SMALL_DATA4_CPU1_ : 0;
_SMALL_DATA4_CPU2_ = DEFINED(_SMALL_DATA4_CPU2_) ? _SMALL_DATA4_CPU2_ : 0;
_SMALL_DATA4_CPU3_ = DEFINED(_SMALL_DATA4_CPU3_) ? _SMALL_DATA4_CPU3_ : 0;
_SMALL_DATA4_CPU4_ = DEFINED(_SMALL_DATA4_CPU4_) ? _SMALL_DATA4_CPU4_ : 0;
_SMALL_DATA4_CPU5_ = DEFINED(_SMALL_DATA4_CPU5_) ? _SMALL_DATA4_CPU5_ : 0;

/***********************************************************************************************************************
 * CORE[x] Clear & Copy table closing
 **********************************************************************************************************************/

CORE_ID = GLOBAL;
INCLUDE BspTablesEnd.ld

/***********************************************************************************************************************
 * C++ support
 *
 * Remark on C++ support: This default linker script allocates all read-only and text sections to CORE0.
 * This is in line with the default linker scripts provided by HIGHTEC. For any other use-case or
 * optimizations it is the responsibility of the integrator to provide a corresponding linker script.
 *
 * Notice that `gnu.linkonce` content is not supported by this default linker script.
 * Please check the examples in your compiler installation, e.g., the "targetSection.lsf" or "coreN.ld" files.
 *
 **********************************************************************************************************************/

CORE_ID = CPU0;

SECTIONS
{
    /* Initializer lists */
    .init : ALIGN(8) FLAGS(axl)
    {
        /* KEEP the sections since the linker should not discard these sections with --gc-sections */
        KEEP(*(.init))
        KEEP(*(.fini))
        . = ALIGN(8);
    } > CODE_MEM

    .jcr  :
    {
        /* .jcr contains information necessary for registering compiled Java classes. The contents are
         * compiler-specific and used by compiler initialization functions. Used by GCCs crtend.o */
        KEEP(*(.jcr))
    } > CODE_MEM

    /* Constructors */
    .ctors :  ALIGN(8) FLAGS(arl)
    {
        __CTOR_LIST__ = .;
        LONG((__CTOR_END__ - __CTOR_LIST__) / 4 - 2);
        KEEP(*crtbegin.o(.ctors))
        KEEP(*(EXCLUDE_FILE(*crtend.o) .ctors))
        KEEP(*(SORT(.ctors.*)))
        KEEP(*(.ctors))
        LONG(0);
        __CTOR_END__ = .;
        . = ALIGN(8);
    } > CODE_MEM

    /* Destructors */
    .dtors :  ALIGN(8) FLAGS(arl)
    {
        __DTOR_LIST__ = .;
        LONG((__DTOR_END__ - __DTOR_LIST__) / 4 - 2);
        KEEP(*crtbegin.o(.dtors))
        KEEP(*(EXCLUDE_FILE(*crtend.o) .dtors))
        KEEP(*(SORT(.dtors.*)))
        KEEP(*(.dtors))
        LONG(0);
        __DTOR_END__ = .;
        . = ALIGN(8);
    } > CODE_MEM

    /*
     * C++ exception handling tables. NOTE: gcc emits .eh_frame sections when compiling C sources with
     * debugging enabled (-g). If you can be sure that your final application consists exclusively of C objects
     * (i.e., no C++ objects), you may use the -R option of the "strip" and "objcopy" utilities to remove the
     * .eh_frame section from the executable.
     */
    .eh_frame :
    {
        *(.gcc_except_table)
        __EH_FRAME_BEGIN__ = .;
        KEEP(*(.eh_frame))
        __EH_FRAME_END__ = .;
        . = ALIGN(8);
    } > CODE_MEM

    /* https://gcc.gnu.org/wiki/TransactionalMemory */
    .tm_clone_table : ALIGN(4) FLAGS(awl)
    {
       *(.tm_clone_table);
    } > DATA_CPU0_
}

/***********************************************************************************************************************
 * Startup code configuration table
 **********************************************************************************************************************/

CORE_ID = GLOBAL;
INCLUDE BspTablesFinalize.ld

/***********************************************************************************************************************
 * SYMBOLS & Other sections
 **********************************************************************************************************************/

SECTIONS
{
    LOCAL_MEM_START = ORIGIN(LOCAL_MEM);
    LOCAL_MEM_END  = ORIGIN(LOCAL_MEM) + LENGTH(LOCAL_MEM);

    MEM_START_0 = ORIGIN(BSS_CPU0_);
    MEM_END_0  = ORIGIN(BSS_CPU0_) + LENGTH(BSS_CPU0_);

    MEM_START_1 = ORIGIN(BSS_CPU1_);
    MEM_END_1  = ORIGIN(BSS_CPU1_) + LENGTH(BSS_CPU1_);

    MEM_START_2 = ORIGIN(BSS_CPU2_);
    MEM_END_2  = ORIGIN(BSS_CPU2_) + LENGTH(BSS_CPU2_);

    MEM_START_3 = ORIGIN(BSS_CPU3_);
    MEM_END_3  = ORIGIN(BSS_CPU3_) + LENGTH(BSS_CPU3_);

    MEM_START_4 = ORIGIN(BSS_CPU4_);
    MEM_END_4  = ORIGIN(BSS_CPU4_) + LENGTH(BSS_CPU4_);

    MEM_START_5 = ORIGIN(BSS_CPU5_);
    MEM_END_5  = ORIGIN(BSS_CPU5_) + LENGTH(BSS_CPU5_);

    PERIPHERAL_MEM_START = ORIGIN(PERIPHERY_BASE_);
    PERIPHERAL_MEM_END = ORIGIN(PERIPHERY_END_);

    LOCAL_FASTCODE_MEM_START = ORIGIN(LOCAL_FASTCODE_MEM);
    LOCAL_FASTCODE_MEM_END = ORIGIN(LOCAL_FASTCODE_MEM) + LENGTH(LOCAL_FASTCODE_MEM);

    _end = __HEAP_END_CPU0_;
    PROVIDE(end = _end);

    NULL = DEFINED (NULL) ? NULL : 0;

    .comment 0 : { *(.comment) }
    .debug 0 : { *(.debug) }
    .line 0 : { *(.line) }
    .debug_srcinfo 0 : { *(.debug_srcinfo) }
    .debug_sfnames 0 : { *(.debug_sfnames) }
    .debug_aranges 0 : { *(.debug_aranges) }
    .debug_pubnames 0 : { *(.debug_pubnames) }
    .debug_info 0 : { *(.debug_info) }
    .debug_abbrev 0 : { *(.debug_abbrev) }
    .debug_line 0 : { *(.debug_line) }
    .debug_frame 0 : { *(.debug_frame) }
    .debug_str 0 : { *(.debug_str) }
    .debug_loc 0 : { *(.debug_loc) }
    .debug_macinfo 0 : { *(.debug_macinfo) }
    .debug_ranges 0 : { *(.debug_ranges) }
    .debug_control_flow 0 : { *(.debug_control_flow) }
    .debug_weaknames 0 : { *(.debug_weaknames) }
    .debug_funcnames 0 : { *(.debug_funcnames) }
    .debug_typenames 0 : { *(.debug_typenames) }
    .debug_varnames 0 : { *(.debug_varnames) }
    .version_info 0 : { *(.version_info) }
}
