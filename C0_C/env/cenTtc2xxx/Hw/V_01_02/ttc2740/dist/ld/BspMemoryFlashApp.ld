/*
 * BspMemoryFlashApp.ld
 *
 * Memory layout definitions for TC3xx standard applications with bootloader.
 *
 * 0x80000000 - 0x8005FFFF    Bootloader area (including PDB)
 * 0x80060000 - 0x80063FFF    APDB
 * 0x80064000 - <PFLASH-size> Application code (size is ECU specific)
 *
 * ATTENTION: Do not modify this file.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

MEMORY
{
    pflash_bl   (r!w): org = ORIGIN(pflash0),                                  len = 0x54000 /* 0x80000000 -- 0x80053FFF */
    pflash_bldb (r!w): org = ORIGIN(pflash0) + 0x2FF00,                        len = 0x100   /* 0x8002FF00 -- 0x80030000 */
    pflash_pdb  (r!w): org = ORIGIN(pflash0) + LENGTH(pflash_bl) + 0x00008000, len = 0x4000  /* 0x8005C000 -- 0x8005FFFF */
    pflash_apdb (r!x): org = ORIGIN(pflash_pdb) + LENGTH(pflash_pdb),          len = 0x4000  /* 0x80060000 -- 0x80063FFF */

    /* 0x80064000 -- end of Pflash0 */
    /* original
    pflash_app0 (rx): org = ORIGIN(pflash_apdb) + LENGTH(pflash_apdb), len = LENGTH(pflash0) + ORIGIN(pflash0) - ORIGIN(pflash_app0)
    pflash_app1 (rx): org = ORIGIN(pflash1), len = LENGTH(pflash1)
    pflash_app2 (rx): org = ORIGIN(pflash2), len = LENGTH(pflash2)
    pflash_app3 (rx): org = ORIGIN(pflash3), len = LENGTH(pflash3)
    pflash_app4 (rx): org = ORIGIN(pflash4), len = LENGTH(pflash4)
    pflash_app5 (rx): org = ORIGIN(pflash5), len = LENGTH(pflash5)
    */
/*HSW*/

/* reserved flash for factory default settings */
    pflash_fds0 (r!x): org = ORIGIN(pflash0) + LENGTH(pflash0) - 0x4000, len = 0x4000
    pflash_fds1 (r!x): org = ORIGIN(pflash1) + LENGTH(pflash1) - 0x4000, len = 0x4000
    pflash_fds2 (r!x): org = ORIGIN(pflash2) + LENGTH(pflash2) - 0x4000, len = 0x4000
    pflash_fds3 (r!x): org = ORIGIN(pflash3) + LENGTH(pflash3) - 0x4000, len = 0x4000
    pflash_fds4 (r!x): org = ORIGIN(pflash4) + LENGTH(pflash4) - 0x4000, len = 0x4000
    pflash_fds5 (r!x): org = ORIGIN(pflash5) + LENGTH(pflash5) - 0x4000, len = 0x4000
/* task configuration lists */
    pflash_taskcfg0 (r!x): org = ORIGIN(pflash_fds0) - 0x4000, len = 0x4000
    pflash_taskcfg1 (r!x): org = ORIGIN(pflash_fds1) - 0x4000, len = 0x4000
    pflash_taskcfg2 (r!x): org = ORIGIN(pflash_fds2) - 0x4000, len = 0x4000
    pflash_taskcfg3 (r!x): org = ORIGIN(pflash_fds3) - 0x4000, len = 0x4000
    pflash_taskcfg4 (r!x): org = ORIGIN(pflash_fds4) - 0x4000, len = 0x4000
    pflash_taskcfg5 (r!x): org = ORIGIN(pflash_fds5) - 0x4000, len = 0x4000
/* app flash */
    pflash_app  (rx): org = ORIGIN(pflash_apdb) + LENGTH(pflash_apdb), len = LENGTH(pflash0) + ORIGIN(pflash0) - ORIGIN(pflash_app) - LENGTH(pflash_fds0) - LENGTH(pflash_taskcfg0)
    pflash_app0  (rx): org = ORIGIN(pflash_apdb) + LENGTH(pflash_apdb), len = LENGTH(pflash0) + ORIGIN(pflash0) - ORIGIN(pflash_app0) - LENGTH(pflash_fds0) - LENGTH(pflash_taskcfg0)
    pflash_app1 (rx): org = ORIGIN(pflash1), len = LENGTH(pflash1) - LENGTH(pflash_taskcfg1) - LENGTH(pflash_fds1)
    pflash_app2 (rx): org = ORIGIN(pflash2), len = LENGTH(pflash2) - LENGTH(pflash_taskcfg2) - LENGTH(pflash_fds2)
    pflash_app3 (rx): org = ORIGIN(pflash3), len = LENGTH(pflash3) - LENGTH(pflash_taskcfg3) - LENGTH(pflash_fds3)
    pflash_app4 (rx): org = ORIGIN(pflash4), len = LENGTH(pflash4) - LENGTH(pflash_taskcfg4) - LENGTH(pflash_fds4)
    pflash_app5 (rx): org = ORIGIN(pflash5), len = LENGTH(pflash5) - LENGTH(pflash_taskcfg5) - LENGTH(pflash_fds5)
}

/* INCLUDE BspMemoryFlash.ld */
/* BspMemoryFlash.ld not used, symbol definitions below, pflash_app above */ 

/* Create linker symbols for known memory areas */

PDB_START = ORIGIN(pflash_pdb);
PDB_SIZE  = LENGTH(pflash_pdb);

APDB_START = ORIGIN(pflash_apdb);
APDB_SIZE  = LENGTH(pflash_apdb);

BLDB_START = ORIGIN(pflash_bldb);
BLDB_SIZE  = LENGTH(pflash_bldb);
