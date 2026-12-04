/* match system tasks, that are available on all controller types */
CORE_ID = CPU0;

INCLUDE SystemTask.ld
INCLUDE NvMemTask.ld
INCLUDE IoTask.ld


INCLUDE TaskCfg.ld

CORE_ID = CPU1;
INCLUDE CanTask.ld

INCLUDE CenLibs.ld
CORE_ID = GLOBAL;