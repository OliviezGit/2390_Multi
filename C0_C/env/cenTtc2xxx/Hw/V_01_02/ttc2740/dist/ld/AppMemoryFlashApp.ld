/*
 * AppMemoryFlashApp.ld
 */

MEMORY
{
    /*HSW*/

   /* pflash (rx) : org = 0x80000000, len = 16M */

    /* reserved flash for factory default settings */
    pflash_fds (r!x): org = ORIGIN(pflash5) + LENGTH(pflash5) - 0x4000, len = 0x4000

    /* reserved flash for user task configurations */
/*    pflash_taskcfg1 (r!x): org = ORIGIN(pflash5) + LENGTH(pflash5) - LENGTH(pflash_fds) - 0x400, len = 0x400
    pflash_taskcfg2 (r!x): org = ORIGIN(pflash5) + LENGTH(pflash5) - LENGTH(pflash_fds) - LENGTH(pflash_taskcfg1) - 0x400, len = 0x400
    pflash_taskcfg3 (r!x): org = ORIGIN(pflash5) + LENGTH(pflash5) - LENGTH(pflash_fds) - LENGTH(pflash_taskcfg1) - LENGTH(pflash_taskcfg2) - 0x400, len = 0x400
    pflash_taskcfg4 (r!x): org = ORIGIN(pflash5) + LENGTH(pflash5) - LENGTH(pflash_fds) - LENGTH(pflash_taskcfg1) - LENGTH(pflash_taskcfg2) - LENGTH(pflash_taskcfg3) - 0x400, len = 0x400
    pflash_taskcfg5 (r!x): org = ORIGIN(pflash5) + LENGTH(pflash5) - LENGTH(pflash_fds) - LENGTH(pflash_taskcfg1) - LENGTH(pflash_taskcfg2) - LENGTH(pflash_taskcfg3) - LENGTH(pflash_taskcfg4) - 0x400, len = 0x400
  */  
    /* app flash  override BspMemoryFlashApp.ld configuration*/
    /*pflash_app  (rx): org = ORIGIN(pflash_apdb) + LENGTH(pflash_apdb), len = LENGTH(pflash) + ORIGIN(pflash0) - ORIGIN(pflash_apdb) - LENGTH(pflash_apdb) - LENGTH(pflash_fds) */
    pflash_app0 (rx): org = ORIGIN(pflash_apdb) + LENGTH(pflash_apdb), len = LENGTH(pflash0) + ORIGIN(pflash0) - ORIGIN(pflash_apdb) - LENGTH(pflash_apdb)
    pflash_app1 (rx): org = ORIGIN(pflash1), len = LENGTH(pflash1)
    pflash_app2 (rx): org = ORIGIN(pflash2), len = LENGTH(pflash2)
    pflash_app3 (rx): org = ORIGIN(pflash3), len = LENGTH(pflash3)
    pflash_app4 (rx): org = ORIGIN(pflash4), len = LENGTH(pflash4)
    pflash_app5 (rx): org = ORIGIN(pflash5), len = LENGTH(pflash5) - LENGTH(pflash_fds)
    /*pflash_app5 (rx): org = ORIGIN(pflash5), len = LENGTH(pflash5) - LENGTH(pflash_fds) - LENGTH(pflash_taskcfg1) - LENGTH(pflash_taskcfg2) - LENGTH(pflash_taskcfg3) - LENGTH(pflash_taskcfg4) - LENGTH(pflash_taskcfg5)*/
    /* end of flash */
}
/* Create linker symbols for known memory areas */

FDS_START  = ORIGIN(pflash_fds);
FDS_SIZE   = LENGTH(pflash_fds);

/*TASK_CFG_SIZE = LENGTH(pflash_taskcfg1);*/
