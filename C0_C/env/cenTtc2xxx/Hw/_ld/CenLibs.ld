/* shared match task memory on core0, used mainly to avoid crash for c lib stuff(internal data like errno does not matter, unlikely to cause collisions?) */
CORE_ID = CPU0;


SECTIONS
{
    .CENLIBS.bss (NOLOAD) : FLAGS(aw)
    {
      . = ALIGN(8);
      . += 1;
      . = ALIGN(8);
        LIB_CODE_DATA_START = .;

        *(.bss.sec_hand)
        *(.bss.sec_hand.*)
        *(.bss._Errno)
        *(.bss._Errno.*)
        *(.bss_global)
        *(.bss_global.*)
        *(.bss.cloc_o)
        *(.bss.cloc_o.*)
        . = ALIGN(8);
    } > CORE_SYM(DLMU_BSS)

    .CENLIBS.data :
    {
      . = ALIGN(8);
        *(.data._Locale)
        *(.data._Locale.*)
        *(.data._Clocale)
        *(.data._Clocale.*)
        *(.data_global)
        *(.data_global.*)
        . = ALIGN(8);
        LIB_CODE_DATA_END = .;
      . += 1;
      . = ALIGN(8);
    } > CORE_SYM(DLMU_DATA) AT> CORE_SYM(RODATA_MEM)

    /* copy section entries */
    CORE_SEC(.copy_sec) :
    {
        LONG(LOADADDR(.CENLIBS.data)); LONG(ADDR(.CENLIBS.data)); LONG(SIZEOF(.CENLIBS.data));
    } > CORE_SYM(RODATA_MEM)

    /* clear section entries */
    CORE_SEC(.clear_sec) :
    {
        LONG(ADDR(.CENLIBS.bss)); LONG(SIZEOF(.CENLIBS.bss));
    } > CORE_SYM(RODATA_MEM)
}