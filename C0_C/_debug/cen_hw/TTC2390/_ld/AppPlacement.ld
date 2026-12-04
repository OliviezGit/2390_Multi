
CORE_ID = CPU0;

/* Task stack size in bytes */
APPTASK_Alpha_STACK_SIZE_BYTES = DEFINED(APPTASK_Alpha_STACK_SIZE_BYTES) ? APPTASK_Alpha_STACK_SIZE_BYTES : 0x800; /* 0x800 */

/* Task stack size in words */
APPTASK_Alpha_STACK_SIZE_WORDS = APPTASK_Alpha_STACK_SIZE_BYTES / 4;

SECTIONS
{
    .APPTASK_Alpha.bss (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
      . += 1;
      . = ALIGN(8);
        APPTASK_Alpha_DATA_START = .;
        /* reserve stack size*/
        APPTASK_Alpha_STACK_TOP = .;
        . += APPTASK_Alpha_STACK_SIZE_BYTES;
        APPTASK_Alpha_STACK_BOTTOM = .;

        *(.APPTASK_Alpha.bss)
        . = ALIGN(8);
    } > CORE_SYM(BSS)

    .APPTASK_Alpha.data :
    {
      . = ALIGN(8);
        *(.APPTASK_Alpha.data)
        . = ALIGN(8);
        APPTASK_Alpha_DATA_END = .;
      . += 1;
      . = ALIGN(8);
    } > CORE_SYM(DATA) AT> CORE_SYM(RODATA_MEM)

    .APPTASK_Alpha.bss_dlmu (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
        APPTASK_Alpha_DLMU_START = .;
        *(.APPTASK_Alpha.bss_dlmu)
        *(.APPTASK_Alpha.bss)
        . = ALIGN(8);
    } > CORE_SYM(DLMU_DATA)

    .APPTASK_Alpha.data_dlmu :
    {
      . = ALIGN(8);
        *(.APPTASK_Alpha.data_dlmu)
        *(.APPTASK_Alpha.data)
        . = ALIGN(8);
        APPTASK_Alpha_DLMU_END = .;
    } > CORE_SYM(DLMU_DATA) AT> CORE_SYM(RODATA_MEM)

    .APPTASK_Alpha.bss_dam (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
        APPTASK_Alpha_DAM_START = .;
        *(.APPTASK_Alpha.bss_dam)
        . = ALIGN(8);
    } > GLOBAL_DATA_DAM

    .APPTASK_Alpha.data_dam :
    {
      . = ALIGN(8);
        *(.APPTASK_Alpha.data_dam)
        . = ALIGN(8);
        APPTASK_Alpha_DAM_END = .;
    } > GLOBAL_DATA_DAM AT> CORE_SYM(RODATA_MEM)

    .APPTASK_Alpha.bss_lmu (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
        APPTASK_Alpha_LMU_START = .;
        *(.APPTASK_Alpha.bss_lmu)
        . = ALIGN(8);
    } > GLOBAL_DATA_LMU

    .APPTASK_Alpha.data_lmu :
    {
      . = ALIGN(8);
        *(.APPTASK_Alpha.data_lmu)
        . = ALIGN(8);
        APPTASK_Alpha_LMU_END = .;
    } > GLOBAL_DATA_LMU AT> CORE_SYM(RODATA_MEM)

    .APPTASK_Alpha.bss_emem :
    {
      . = ALIGN(8);
        APPTASK_Alpha_EMEM_START = .;
        *(.APPTASK_Alpha.bss_emem)
        . = ALIGN(8);
    } > GLOBAL_DATA_EMEM

    .APPTASK_Alpha.data_emem :
    {
      . = ALIGN(8);
        *(.APPTASK_Alpha.data_emem)
        . = ALIGN(8);
        APPTASK_Alpha_EMEM_END = .;
    } > GLOBAL_DATA_EMEM AT> CORE_SYM(RODATA_MEM)

    .APPTASK_Alpha.text : ALIGN(8) FLAGS(axl)
    {
        *(.APPTASK_Alpha.text)
    } > CORE_SYM(CODE_MEM)

    .APPTASK_Alpha.rodata :
    {
        *(.APPTASK_Alpha.rodata)
    } > CORE_SYM(RODATA_MEM)



    /* copy section entries */
    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(.APPTASK_Alpha.data)); LONG(ADDR(.APPTASK_Alpha.data)); LONG(SIZEOF(.APPTASK_Alpha.data));
        LONG(LOADADDR(.APPTASK_Alpha.data_dlmu)); LONG(ADDR(.APPTASK_Alpha.data_dlmu)); LONG(SIZEOF(.APPTASK_Alpha.data_dlmu));
        LONG(LOADADDR(.APPTASK_Alpha.data_dam)); LONG(ADDR(.APPTASK_Alpha.data_dam)); LONG(SIZEOF(.APPTASK_Alpha.data_dam));
        LONG(LOADADDR(.APPTASK_Alpha.data_lmu)); LONG(ADDR(.APPTASK_Alpha.data_lmu)); LONG(SIZEOF(.APPTASK_Alpha.data_lmu));
        LONG(LOADADDR(.APPTASK_Alpha.data_emem)); LONG(ADDR(.APPTASK_Alpha.data_emem)); LONG(SIZEOF(.APPTASK_Alpha.data_emem));
    } > CORE_SYM(RODATA_MEM)

    /* clear section entries */
    CORE_SEC(.clear_sec) :
    {
        LONG(ADDR(.APPTASK_Alpha.bss)); LONG(SIZEOF(.APPTASK_Alpha.bss));
        LONG(ADDR(.APPTASK_Alpha.bss_dlmu)); LONG(SIZEOF(.APPTASK_Alpha.bss_dlmu));
        LONG(ADDR(.APPTASK_Alpha.bss_dam)); LONG(SIZEOF(.APPTASK_Alpha.bss_dam));
        LONG(ADDR(.APPTASK_Alpha.bss_lmu)); LONG(SIZEOF(.APPTASK_Alpha.bss_lmu));
        LONG(ADDR(.APPTASK_Alpha.bss_emem)); LONG(SIZEOF(.APPTASK_Alpha.bss_emem));
    } > CORE_SYM(RODATA_MEM)
}

CORE_ID = GLOBAL;

CORE_ID = CPU1;

/* Task stack size in bytes */
APPTASK_Beta0_STACK_SIZE_BYTES = DEFINED(APPTASK_Beta0_STACK_SIZE_BYTES) ? APPTASK_Beta0_STACK_SIZE_BYTES : 0x800; /* 0x800 */

/* Task stack size in words */
APPTASK_Beta0_STACK_SIZE_WORDS = APPTASK_Beta0_STACK_SIZE_BYTES / 4;

SECTIONS
{
    .APPTASK_Beta0.bss (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
      . += 1;
      . = ALIGN(8);
        APPTASK_Beta0_DATA_START = .;
        /* reserve stack size*/
        APPTASK_Beta0_STACK_TOP = .;
        . += APPTASK_Beta0_STACK_SIZE_BYTES;
        APPTASK_Beta0_STACK_BOTTOM = .;

        *(.APPTASK_Beta0.bss)
        . = ALIGN(8);
    } > CORE_SYM(BSS)

    .APPTASK_Beta0.data :
    {
      . = ALIGN(8);
        *(.APPTASK_Beta0.data)
        . = ALIGN(8);
        APPTASK_Beta0_DATA_END = .;
      . += 1;
      . = ALIGN(8);
    } > CORE_SYM(DATA) AT> CORE_SYM(RODATA_MEM)

    .APPTASK_Beta0.bss_dlmu (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
        APPTASK_Beta0_DLMU_START = .;
        *(.APPTASK_Beta0.bss_dlmu)
        *(.APPTASK_Beta0.bss)
        . = ALIGN(8);
    } > CORE_SYM(DLMU_DATA)

    .APPTASK_Beta0.data_dlmu :
    {
      . = ALIGN(8);
        *(.APPTASK_Beta0.data_dlmu)
        *(.APPTASK_Beta0.data)
        . = ALIGN(8);
        APPTASK_Beta0_DLMU_END = .;
    } > CORE_SYM(DLMU_DATA) AT> CORE_SYM(RODATA_MEM)

    .APPTASK_Beta0.bss_dam (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
        APPTASK_Beta0_DAM_START = .;
        *(.APPTASK_Beta0.bss_dam)
        . = ALIGN(8);
    } > GLOBAL_DATA_DAM

    .APPTASK_Beta0.data_dam :
    {
      . = ALIGN(8);
        *(.APPTASK_Beta0.data_dam)
        . = ALIGN(8);
        APPTASK_Beta0_DAM_END = .;
    } > GLOBAL_DATA_DAM AT> CORE_SYM(RODATA_MEM)

    .APPTASK_Beta0.bss_lmu (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
        APPTASK_Beta0_LMU_START = .;
        *(.APPTASK_Beta0.bss_lmu)
        . = ALIGN(8);
    } > GLOBAL_DATA_LMU

    .APPTASK_Beta0.data_lmu :
    {
      . = ALIGN(8);
        *(.APPTASK_Beta0.data_lmu)
        . = ALIGN(8);
        APPTASK_Beta0_LMU_END = .;
    } > GLOBAL_DATA_LMU AT> CORE_SYM(RODATA_MEM)

    .APPTASK_Beta0.bss_emem :
    {
      . = ALIGN(8);
        APPTASK_Beta0_EMEM_START = .;
        *(.APPTASK_Beta0.bss_emem)
        . = ALIGN(8);
    } > GLOBAL_DATA_EMEM

    .APPTASK_Beta0.data_emem :
    {
      . = ALIGN(8);
        *(.APPTASK_Beta0.data_emem)
        . = ALIGN(8);
        APPTASK_Beta0_EMEM_END = .;
    } > GLOBAL_DATA_EMEM AT> CORE_SYM(RODATA_MEM)

    .APPTASK_Beta0.text : ALIGN(8) FLAGS(axl)
    {
        *(.APPTASK_Beta0.text)
    } > CORE_SYM(CODE_MEM)

    .APPTASK_Beta0.rodata :
    {
        *(.APPTASK_Beta0.rodata)
    } > CORE_SYM(RODATA_MEM)



    /* copy section entries */
    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(.APPTASK_Beta0.data)); LONG(ADDR(.APPTASK_Beta0.data)); LONG(SIZEOF(.APPTASK_Beta0.data));
        LONG(LOADADDR(.APPTASK_Beta0.data_dlmu)); LONG(ADDR(.APPTASK_Beta0.data_dlmu)); LONG(SIZEOF(.APPTASK_Beta0.data_dlmu));
        LONG(LOADADDR(.APPTASK_Beta0.data_dam)); LONG(ADDR(.APPTASK_Beta0.data_dam)); LONG(SIZEOF(.APPTASK_Beta0.data_dam));
        LONG(LOADADDR(.APPTASK_Beta0.data_lmu)); LONG(ADDR(.APPTASK_Beta0.data_lmu)); LONG(SIZEOF(.APPTASK_Beta0.data_lmu));
        LONG(LOADADDR(.APPTASK_Beta0.data_emem)); LONG(ADDR(.APPTASK_Beta0.data_emem)); LONG(SIZEOF(.APPTASK_Beta0.data_emem));
    } > CORE_SYM(RODATA_MEM)

    /* clear section entries */
    CORE_SEC(.clear_sec) :
    {
        LONG(ADDR(.APPTASK_Beta0.bss)); LONG(SIZEOF(.APPTASK_Beta0.bss));
        LONG(ADDR(.APPTASK_Beta0.bss_dlmu)); LONG(SIZEOF(.APPTASK_Beta0.bss_dlmu));
        LONG(ADDR(.APPTASK_Beta0.bss_dam)); LONG(SIZEOF(.APPTASK_Beta0.bss_dam));
        LONG(ADDR(.APPTASK_Beta0.bss_lmu)); LONG(SIZEOF(.APPTASK_Beta0.bss_lmu));
        LONG(ADDR(.APPTASK_Beta0.bss_emem)); LONG(SIZEOF(.APPTASK_Beta0.bss_emem));
    } > CORE_SYM(RODATA_MEM)
}

CORE_ID = GLOBAL;

CORE_ID = CPU1;

/* Task stack size in bytes */
APPTASK_Beta1_STACK_SIZE_BYTES = DEFINED(APPTASK_Beta1_STACK_SIZE_BYTES) ? APPTASK_Beta1_STACK_SIZE_BYTES : 0x800; /* 0x800 */

/* Task stack size in words */
APPTASK_Beta1_STACK_SIZE_WORDS = APPTASK_Beta1_STACK_SIZE_BYTES / 4;

SECTIONS
{
    .APPTASK_Beta1.bss (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
      . += 1;
      . = ALIGN(8);
        APPTASK_Beta1_DATA_START = .;
        /* reserve stack size*/
        APPTASK_Beta1_STACK_TOP = .;
        . += APPTASK_Beta1_STACK_SIZE_BYTES;
        APPTASK_Beta1_STACK_BOTTOM = .;

        *(.APPTASK_Beta1.bss)
        . = ALIGN(8);
    } > CORE_SYM(BSS)

    .APPTASK_Beta1.data :
    {
      . = ALIGN(8);
        *(.APPTASK_Beta1.data)
        . = ALIGN(8);
        APPTASK_Beta1_DATA_END = .;
      . += 1;
      . = ALIGN(8);
    } > CORE_SYM(DATA) AT> CORE_SYM(RODATA_MEM)

    .APPTASK_Beta1.bss_dlmu (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
        APPTASK_Beta1_DLMU_START = .;
        *(.APPTASK_Beta1.bss_dlmu)
        *(.APPTASK_Beta1.bss)
        . = ALIGN(8);
    } > CORE_SYM(DLMU_DATA)

    .APPTASK_Beta1.data_dlmu :
    {
      . = ALIGN(8);
        *(.APPTASK_Beta1.data_dlmu)
        *(.APPTASK_Beta1.data)
        . = ALIGN(8);
        APPTASK_Beta1_DLMU_END = .;
    } > CORE_SYM(DLMU_DATA) AT> CORE_SYM(RODATA_MEM)

    .APPTASK_Beta1.bss_dam (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
        APPTASK_Beta1_DAM_START = .;
        *(.APPTASK_Beta1.bss_dam)
        . = ALIGN(8);
    } > GLOBAL_DATA_DAM

    .APPTASK_Beta1.data_dam :
    {
      . = ALIGN(8);
        *(.APPTASK_Beta1.data_dam)
        . = ALIGN(8);
        APPTASK_Beta1_DAM_END = .;
    } > GLOBAL_DATA_DAM AT> CORE_SYM(RODATA_MEM)

    .APPTASK_Beta1.bss_lmu (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
        APPTASK_Beta1_LMU_START = .;
        *(.APPTASK_Beta1.bss_lmu)
        . = ALIGN(8);
    } > GLOBAL_DATA_LMU

    .APPTASK_Beta1.data_lmu :
    {
      . = ALIGN(8);
        *(.APPTASK_Beta1.data_lmu)
        . = ALIGN(8);
        APPTASK_Beta1_LMU_END = .;
    } > GLOBAL_DATA_LMU AT> CORE_SYM(RODATA_MEM)

    .APPTASK_Beta1.bss_emem :
    {
      . = ALIGN(8);
        APPTASK_Beta1_EMEM_START = .;
        *(.APPTASK_Beta1.bss_emem)
        . = ALIGN(8);
    } > GLOBAL_DATA_EMEM

    .APPTASK_Beta1.data_emem :
    {
      . = ALIGN(8);
        *(.APPTASK_Beta1.data_emem)
        . = ALIGN(8);
        APPTASK_Beta1_EMEM_END = .;
    } > GLOBAL_DATA_EMEM AT> CORE_SYM(RODATA_MEM)

    .APPTASK_Beta1.text : ALIGN(8) FLAGS(axl)
    {
        *(.APPTASK_Beta1.text)
    } > CORE_SYM(CODE_MEM)

    .APPTASK_Beta1.rodata :
    {
        *(.APPTASK_Beta1.rodata)
    } > CORE_SYM(RODATA_MEM)



    /* copy section entries */
    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(.APPTASK_Beta1.data)); LONG(ADDR(.APPTASK_Beta1.data)); LONG(SIZEOF(.APPTASK_Beta1.data));
        LONG(LOADADDR(.APPTASK_Beta1.data_dlmu)); LONG(ADDR(.APPTASK_Beta1.data_dlmu)); LONG(SIZEOF(.APPTASK_Beta1.data_dlmu));
        LONG(LOADADDR(.APPTASK_Beta1.data_dam)); LONG(ADDR(.APPTASK_Beta1.data_dam)); LONG(SIZEOF(.APPTASK_Beta1.data_dam));
        LONG(LOADADDR(.APPTASK_Beta1.data_lmu)); LONG(ADDR(.APPTASK_Beta1.data_lmu)); LONG(SIZEOF(.APPTASK_Beta1.data_lmu));
        LONG(LOADADDR(.APPTASK_Beta1.data_emem)); LONG(ADDR(.APPTASK_Beta1.data_emem)); LONG(SIZEOF(.APPTASK_Beta1.data_emem));
    } > CORE_SYM(RODATA_MEM)

    /* clear section entries */
    CORE_SEC(.clear_sec) :
    {
        LONG(ADDR(.APPTASK_Beta1.bss)); LONG(SIZEOF(.APPTASK_Beta1.bss));
        LONG(ADDR(.APPTASK_Beta1.bss_dlmu)); LONG(SIZEOF(.APPTASK_Beta1.bss_dlmu));
        LONG(ADDR(.APPTASK_Beta1.bss_dam)); LONG(SIZEOF(.APPTASK_Beta1.bss_dam));
        LONG(ADDR(.APPTASK_Beta1.bss_lmu)); LONG(SIZEOF(.APPTASK_Beta1.bss_lmu));
        LONG(ADDR(.APPTASK_Beta1.bss_emem)); LONG(SIZEOF(.APPTASK_Beta1.bss_emem));
    } > CORE_SYM(RODATA_MEM)
}

CORE_ID = GLOBAL;
