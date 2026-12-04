/*
 * MatchMemory.ld
 *
 * Combined memory regions for LMU/DAM/EMEM-segments with contiguous address ranges
 */
 
MEMORY
{
    /* lmu0/1/2 have contiguous addresses so make one big addressable region */
    lmu_all (wx) : org = ORIGIN(lmu0), len = LENGTH(lmu0)+LENGTH(lmu1)+LENGTH(lmu2) /* 768K */

    /* dam00/01/10/11 have contiguous addresses so make one big addressable region */
    dam_all (wx) : org = ORIGIN(dam0_ram0), len = LENGTH(dam0_ram0)+LENGTH(dam0_ram1)+LENGTH(dam1_ram0)+LENGTH(dam1_ram1)/* 128k */

    /* emem0/1/2/3 have contiguous addresses so make one big addressable region  */
    emem_all (wx) : org = ORIGIN(emem0), len = LENGTH(emem0)+LENGTH(emem1)+LENGTH(emem2)+LENGTH(emem3)/* 4*1MB */
}
REGION_MIRROR("lmu0", "lmu_all")
REGION_ALIAS("GLOBAL_DATA_LMU", lmu_all)
 
 
REGION_MIRROR("dam0_ram0", "dam_all")
REGION_ALIAS("GLOBAL_DATA_DAM", dam_all) 


REGION_MIRROR("emem0", "emem_all")
REGION_ALIAS("GLOBAL_DATA_EMEM", emem_all) 