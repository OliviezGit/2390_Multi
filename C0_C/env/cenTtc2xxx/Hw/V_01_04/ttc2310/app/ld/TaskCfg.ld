/* HW specific? or dummysymbols for other flash areas?
/*TODO: replace extern Linkersymbols with dummy symbols on PC?*/

TASK_CFG_SIZE = 0x400;

SECTIONS
{
    .CPU0.app.taskcfg_list :
    {
        __TASK_CFG_CORE0_BEGIN = .;
        KEEP(*(.CPU0.app.taskconfiguration))
        KEEP(*(.CPU0.app.taskconfiguration.*))
        FILL(0x00)
        . = ALIGN(TASK_CFG_SIZE);
        __TASK_CFG_CORE0_END = .;
    } > pflash_taskcfg0 = 0x00
    

    .CPU1.app.taskcfg_list :
    {
        __TASK_CFG_CORE1_BEGIN = .;
        KEEP(*(.CPU1.app.taskconfiguration))
        KEEP(*(.CPU1.app.taskconfiguration.*))
        FILL(0x0)
        . = ALIGN(TASK_CFG_SIZE);
        __TASK_CFG_CORE1_END = .;
    } > pflash_taskcfg1 = 0x0

    .CPU2.app.taskcfg_list :
    {
        __TASK_CFG_CORE2_BEGIN = .;
        KEEP(*(.CPU2.app.taskconfiguration))
        KEEP(*(.CPU2.app.taskconfiguration.*))
        FILL(0x00)
        . = ALIGN(TASK_CFG_SIZE);
        __TASK_CFG_CORE2_END = .;
    } > pflash_taskcfg2 = 0x00


}