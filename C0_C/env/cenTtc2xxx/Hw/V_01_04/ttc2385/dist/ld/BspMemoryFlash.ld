/*
 * BspMemoryFlash.ld
 *
 * Pflash memory layout definitions for TC3xx standard applications with bootloader.
 * This script relies on definitions made by the linker script that includes it (eg. pflash_bldb, pflash_pdb, pflash_apdb).
 *
 * ATTENTION: Do not modify this file.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

MEMORY
{
    pflash_app0 (rx): org = ORIGIN(pflash_apdb) + LENGTH(pflash_apdb), len = LENGTH(pflash0) + ORIGIN(pflash0) - ORIGIN(pflash_app0)
    pflash_app1 (rx): org = ORIGIN(pflash1), len = LENGTH(pflash1)
    pflash_app2 (rx): org = ORIGIN(pflash2), len = LENGTH(pflash2)
    pflash_app3 (rx): org = ORIGIN(pflash3), len = LENGTH(pflash3)
    pflash_app4 (rx): org = ORIGIN(pflash4), len = LENGTH(pflash4)
    pflash_app5 (rx): org = ORIGIN(pflash5), len = LENGTH(pflash5)
}

/* Create linker symbols for known memory areas */

PDB_START = ORIGIN(pflash_pdb);
PDB_SIZE  = LENGTH(pflash_pdb);

APDB_START = ORIGIN(pflash_apdb);
APDB_SIZE  = LENGTH(pflash_apdb);

BLDB_START = ORIGIN(pflash_bldb);
BLDB_SIZE  = LENGTH(pflash_bldb);
