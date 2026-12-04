
CORE_ID = CPU0;

/* Task stack size in bytes */
APPTASK_App01_STACK_SIZE_BYTES = DEFINED(APPTASK_App01_STACK_SIZE_BYTES) ? APPTASK_App01_STACK_SIZE_BYTES : 0x800; /* 0x800 */

/* Task stack size in words */
APPTASK_App01_STACK_SIZE_WORDS = APPTASK_App01_STACK_SIZE_BYTES / 4;

SECTIONS
{
    .APPTASK_App01.bss (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
      . += 1;
      . = ALIGN(8);
        APPTASK_App01_DATA_START = .;
        /* reserve stack size*/
        APPTASK_App01_STACK_TOP = .;
        . += APPTASK_App01_STACK_SIZE_BYTES;
        APPTASK_App01_STACK_BOTTOM = .;

        *(.APPTASK_App01.bss)
        . = ALIGN(8);
    } > CORE_SYM(BSS)

    .APPTASK_App01.data :
    {
      . = ALIGN(8);
        *(.APPTASK_App01.data)
        . = ALIGN(8);
        APPTASK_App01_DATA_END = .;
      . += 1;
      . = ALIGN(8);
    } > CORE_SYM(DATA) AT> CORE_SYM(RODATA_MEM)

    .APPTASK_App01.bss_dlmu (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
        APPTASK_App01_DLMU_START = .;
        *(.APPTASK_App01.bss_dlmu)
        *(.APPTASK_App01.bss)
        . = ALIGN(8);
    } > CORE_SYM(DLMU_DATA)

    .APPTASK_App01.data_dlmu :
    {
      . = ALIGN(8);
        *(.APPTASK_App01.data_dlmu)
        *(.APPTASK_App01.data)
        . = ALIGN(8);
        APPTASK_App01_DLMU_END = .;
    } > CORE_SYM(DLMU_DATA) AT> CORE_SYM(RODATA_MEM)

    .APPTASK_App01.bss_dam (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
        APPTASK_App01_DAM_START = .;
        *(.APPTASK_App01.bss_dam)
        . = ALIGN(8);
    } > GLOBAL_DATA_DAM

    .APPTASK_App01.data_dam :
    {
      . = ALIGN(8);
        *(.APPTASK_App01.data_dam)
        . = ALIGN(8);
        APPTASK_App01_DAM_END = .;
    } > GLOBAL_DATA_DAM AT> CORE_SYM(RODATA_MEM)

    .APPTASK_App01.bss_lmu (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
        APPTASK_App01_LMU_START = .;
        *(.APPTASK_App01.bss_lmu)
        . = ALIGN(8);
    } > GLOBAL_DATA_LMU

    .APPTASK_App01.data_lmu :
    {
      . = ALIGN(8);
        *(.APPTASK_App01.data_lmu)
        . = ALIGN(8);
        APPTASK_App01_LMU_END = .;
    } > GLOBAL_DATA_LMU AT> CORE_SYM(RODATA_MEM)

    .APPTASK_App01.bss_emem :
    {
      . = ALIGN(8);
        APPTASK_App01_EMEM_START = .;
        *(.APPTASK_App01.bss_emem)
        . = ALIGN(8);
    } > GLOBAL_DATA_EMEM

    .APPTASK_App01.data_emem :
    {
      . = ALIGN(8);
        *(.APPTASK_App01.data_emem)
        . = ALIGN(8);
        APPTASK_App01_EMEM_END = .;
    } > GLOBAL_DATA_EMEM AT> CORE_SYM(RODATA_MEM)

    .APPTASK_App01.text : ALIGN(8) FLAGS(axl)
    {
        *(.APPTASK_App01.text)
    } > CORE_SYM(CODE_MEM)

    .APPTASK_App01.rodata :
    {
        *(.APPTASK_App01.rodata)
    } > CORE_SYM(RODATA_MEM)



    /* copy section entries */
    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(.APPTASK_App01.data)); LONG(ADDR(.APPTASK_App01.data)); LONG(SIZEOF(.APPTASK_App01.data));
        LONG(LOADADDR(.APPTASK_App01.data_dlmu)); LONG(ADDR(.APPTASK_App01.data_dlmu)); LONG(SIZEOF(.APPTASK_App01.data_dlmu));
        LONG(LOADADDR(.APPTASK_App01.data_dam)); LONG(ADDR(.APPTASK_App01.data_dam)); LONG(SIZEOF(.APPTASK_App01.data_dam));
        LONG(LOADADDR(.APPTASK_App01.data_lmu)); LONG(ADDR(.APPTASK_App01.data_lmu)); LONG(SIZEOF(.APPTASK_App01.data_lmu));
        LONG(LOADADDR(.APPTASK_App01.data_emem)); LONG(ADDR(.APPTASK_App01.data_emem)); LONG(SIZEOF(.APPTASK_App01.data_emem));
    } > CORE_SYM(RODATA_MEM)

    /* clear section entries */
    CORE_SEC(.clear_sec) :
    {
        LONG(ADDR(.APPTASK_App01.bss)); LONG(SIZEOF(.APPTASK_App01.bss));
        LONG(ADDR(.APPTASK_App01.bss_dlmu)); LONG(SIZEOF(.APPTASK_App01.bss_dlmu));
        LONG(ADDR(.APPTASK_App01.bss_dam)); LONG(SIZEOF(.APPTASK_App01.bss_dam));
        LONG(ADDR(.APPTASK_App01.bss_lmu)); LONG(SIZEOF(.APPTASK_App01.bss_lmu));
        LONG(ADDR(.APPTASK_App01.bss_emem)); LONG(SIZEOF(.APPTASK_App01.bss_emem));
    } > CORE_SYM(RODATA_MEM)
}

CORE_ID = GLOBAL;

CORE_ID = CPU2;

/* Task stack size in bytes */
APPTASK_App02_STACK_SIZE_BYTES = DEFINED(APPTASK_App02_STACK_SIZE_BYTES) ? APPTASK_App02_STACK_SIZE_BYTES : 0x800; /* 0x800 */

/* Task stack size in words */
APPTASK_App02_STACK_SIZE_WORDS = APPTASK_App02_STACK_SIZE_BYTES / 4;

SECTIONS
{
    .APPTASK_App02.bss (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
      . += 1;
      . = ALIGN(8);
        APPTASK_App02_DATA_START = .;
        /* reserve stack size*/
        APPTASK_App02_STACK_TOP = .;
        . += APPTASK_App02_STACK_SIZE_BYTES;
        APPTASK_App02_STACK_BOTTOM = .;

        *(.APPTASK_App02.bss)
        . = ALIGN(8);
    } > CORE_SYM(BSS)

    .APPTASK_App02.data :
    {
      . = ALIGN(8);
        *(.APPTASK_App02.data)
        . = ALIGN(8);
        APPTASK_App02_DATA_END = .;
      . += 1;
      . = ALIGN(8);
    } > CORE_SYM(DATA) AT> CORE_SYM(RODATA_MEM)

    .APPTASK_App02.bss_dlmu (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
        APPTASK_App02_DLMU_START = .;
        *(.APPTASK_App02.bss_dlmu)
        *(.APPTASK_App02.bss)
        . = ALIGN(8);
    } > CORE_SYM(DLMU_DATA)

    .APPTASK_App02.data_dlmu :
    {
      . = ALIGN(8);
        *(.APPTASK_App02.data_dlmu)
        *(.APPTASK_App02.data)
        . = ALIGN(8);
        APPTASK_App02_DLMU_END = .;
    } > CORE_SYM(DLMU_DATA) AT> CORE_SYM(RODATA_MEM)

    .APPTASK_App02.bss_dam (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
        APPTASK_App02_DAM_START = .;
        *(.APPTASK_App02.bss_dam)
        . = ALIGN(8);
    } > GLOBAL_DATA_DAM

    .APPTASK_App02.data_dam :
    {
      . = ALIGN(8);
        *(.APPTASK_App02.data_dam)
        . = ALIGN(8);
        APPTASK_App02_DAM_END = .;
    } > GLOBAL_DATA_DAM AT> CORE_SYM(RODATA_MEM)

    .APPTASK_App02.bss_lmu (NOLOAD) : FLAGS(aw) 
    {
      . = ALIGN(8);
        APPTASK_App02_LMU_START = .;
        *(.APPTASK_App02.bss_lmu)
        . = ALIGN(8);
    } > GLOBAL_DATA_LMU

    .APPTASK_App02.data_lmu :
    {
      . = ALIGN(8);
        *(.APPTASK_App02.data_lmu)
        . = ALIGN(8);
        APPTASK_App02_LMU_END = .;
    } > GLOBAL_DATA_LMU AT> CORE_SYM(RODATA_MEM)

    .APPTASK_App02.bss_emem :
    {
      . = ALIGN(8);
        APPTASK_App02_EMEM_START = .;
        *(.APPTASK_App02.bss_emem)
        . = ALIGN(8);
    } > GLOBAL_DATA_EMEM

    .APPTASK_App02.data_emem :
    {
      . = ALIGN(8);
        *(.APPTASK_App02.data_emem)
        . = ALIGN(8);
        APPTASK_App02_EMEM_END = .;
    } > GLOBAL_DATA_EMEM AT> CORE_SYM(RODATA_MEM)

    .APPTASK_App02.text : ALIGN(8) FLAGS(axl)
    {
        *(.APPTASK_App02.text)
    } > CORE_SYM(CODE_MEM)

    .APPTASK_App02.rodata :
    {
        *(.APPTASK_App02.rodata)
    } > CORE_SYM(RODATA_MEM)



    /* copy section entries */
    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(.APPTASK_App02.data)); LONG(ADDR(.APPTASK_App02.data)); LONG(SIZEOF(.APPTASK_App02.data));
        LONG(LOADADDR(.APPTASK_App02.data_dlmu)); LONG(ADDR(.APPTASK_App02.data_dlmu)); LONG(SIZEOF(.APPTASK_App02.data_dlmu));
        LONG(LOADADDR(.APPTASK_App02.data_dam)); LONG(ADDR(.APPTASK_App02.data_dam)); LONG(SIZEOF(.APPTASK_App02.data_dam));
        LONG(LOADADDR(.APPTASK_App02.data_lmu)); LONG(ADDR(.APPTASK_App02.data_lmu)); LONG(SIZEOF(.APPTASK_App02.data_lmu));
        LONG(LOADADDR(.APPTASK_App02.data_emem)); LONG(ADDR(.APPTASK_App02.data_emem)); LONG(SIZEOF(.APPTASK_App02.data_emem));
    } > CORE_SYM(RODATA_MEM)

    /* clear section entries */
    CORE_SEC(.clear_sec) :
    {
        LONG(ADDR(.APPTASK_App02.bss)); LONG(SIZEOF(.APPTASK_App02.bss));
        LONG(ADDR(.APPTASK_App02.bss_dlmu)); LONG(SIZEOF(.APPTASK_App02.bss_dlmu));
        LONG(ADDR(.APPTASK_App02.bss_dam)); LONG(SIZEOF(.APPTASK_App02.bss_dam));
        LONG(ADDR(.APPTASK_App02.bss_lmu)); LONG(SIZEOF(.APPTASK_App02.bss_lmu));
        LONG(ADDR(.APPTASK_App02.bss_emem)); LONG(SIZEOF(.APPTASK_App02.bss_emem));
    } > CORE_SYM(RODATA_MEM)
}

CORE_ID = GLOBAL;
