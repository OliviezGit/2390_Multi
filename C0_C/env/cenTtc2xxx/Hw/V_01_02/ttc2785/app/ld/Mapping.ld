/*
 * This file is typically included by ApplicationGeneral.ld and allows a user-specific mapping of tasks to cores.
 * The mapping must match with the mapping of application tasks as configured, e.g., in CoreMap.c
 */

INCLUDE MatchMemory.ld

/* ----- Core 0 resources ----- */
CORE_ID = CPU0;
INCLUDE pxros-core.ld
INCLUDE SystemCfg.ld
INCLUDE InitTask.ld
INCLUDE IoDrv.ld
INCLUDE IoFee.ld
INCLUDE IoLin.ld
INCLUDE IoUart.ld
INCLUDE IoDrvShared.ld

INCLUDE IoCan.ld
INCLUDE TcpIp.ld

INCLUDE SystemTasks.ld

/* ----- Core 1 resources ----- */
CORE_ID = CPU1;
INCLUDE pxros-core.ld
INCLUDE SystemCfg.ld
INCLUDE InitTask.ld

INCLUDE IoDrvQm.ld
INCLUDE IoDrvTrap.ld
INCLUDE IoSam.ld
INCLUDE Lfs.ld


/* ----- Core 2 resources ------ */
CORE_ID = CPU2;
INCLUDE pxros-core.ld
INCLUDE SystemCfg.ld
INCLUDE InitTask.ld

/* ----- Core 3 resources ------ */
CORE_ID = CPU3;
INCLUDE pxros-core.ld
INCLUDE SystemCfg.ld
INCLUDE InitTask.ld


INCLUDE LfsTask.ld /* put LfsTask on last lockstep core for the moment */

/* ----- Core 4 resources (non-lockstep) ------ */
CORE_ID = CPU4;
INCLUDE pxros-core.ld
INCLUDE SystemCfg.ld
INCLUDE InitTask.ld

INCLUDE IoDrvTrapNonsafe.ld

/* ----- Core 5 resources (non-lockstep) ------ */
CORE_ID = CPU5;
INCLUDE pxros-core.ld
INCLUDE SystemCfg.ld
INCLUDE InitTask.ld


INCLUDE AppPlacement.ld








/* workaround to remove execution protection for specifically linked code */
INT_FLASH_MEMORY_BASE = ORIGIN(pflash0);
INT_FLASH_MEMORY_SIZE = 16M;

__TEXT_ALL_BEGIN = INT_FLASH_MEMORY_BASE;
__TEXT_ALL_END   = INT_FLASH_MEMORY_BASE + INT_FLASH_MEMORY_SIZE;