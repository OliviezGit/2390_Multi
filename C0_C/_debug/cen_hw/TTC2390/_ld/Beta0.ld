
SECTIONS
{
    .APPTASK_Beta0.text :
    {
        *(.text)
        *(.text.*)
        *(.text*)
    }

    .APPTASK_Beta0.rodata :
    {
        *(.rodata)
        *(.rodata.*)
        *(.rodata*)
    }

    .APPTASK_Beta0.data :
    {
        *(.data.a8*)
        *(.data.a4*)
        *(.data.a2*)
        *(.data.a1*)
        *(.data.*)
        *(.data)
    }

    .APPTASK_Beta0.bss :
    {
        *(.bss.a8*)
        *(.bss.a4*)
        *(.bss.a2*)
        *(.bss.a1*)
        *(.bss.*)
        *(.bss)
    }

    .APPTASK_Beta0.data_dlmu :
    {
        *(.data_dlmu.a8*)
        *(.data_dlmu.a4*)
        *(.data_dlmu.a2*)
        *(.data_dlmu.a1*)
        *(.data_dlmu.*)
        *(.data_dlmu)
    }

    .APPTASK_Beta0.bss_dlmu :
    {
        *(.bss_dlmu.a8*)
        *(.bss_dlmu.a4*)
        *(.bss_dlmu.a2*)
        *(.bss_dlmu.a1*)
        *(.bss_dlmu.*)
        *(.bss_dlmu)
    }

    .APPTASK_Beta0.data_dam :
    {
        *(.data_dam.a8*)
        *(.data_dam.a4*)
        *(.data_dam.a2*)
        *(.data_dam.a1*)
        *(.data_dam.*)
        *(.data_dam)
    }

    .APPTASK_Beta0.bss_dam :
    {
        *(.bss_dam.a8*)
        *(.bss_dam.a4*)
        *(.bss_dam.a2*)
        *(.bss_dam.a1*)
        *(.bss_dam.*)
        *(.bss_dam)
    }

    .APPTASK_Beta0.data_lmu :
    {
        *(.data_lmu.a8*)
        *(.data_lmu.a4*)
        *(.data_lmu.a2*)
        *(.data_lmu.a1*)
        *(.data_lmu.*)
        *(.data_lmu)
    }

    .APPTASK_Beta0.bss_lmu :
    {
        *(.bss_lmu.a8*)
        *(.bss_lmu.a4*)
        *(.bss_lmu.a2*)
        *(.bss_lmu.a1*)
        *(.bss_lmu.*)
        *(.bss_lmu)
    }

    .APPTASK_Beta0.data_emem :
    {
        *(.data_emem.a8*)
        *(.data_emem.a4*)
        *(.data_emem.a2*)
        *(.data_emem.a1*)
        *(.data_emem.*)
        *(.data_emem)
    }

    .APPTASK_Beta0.bss_emem :
    {
        *(.bss_emem.a8*)
        *(.bss_emem.a4*)
        *(.bss_emem.a2*)
        *(.bss_emem.a1*)
        *(.bss_emem.*)
        *(.bss_emem)
    }

}
