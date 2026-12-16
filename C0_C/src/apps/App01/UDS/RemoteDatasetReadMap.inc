/* Generated from App02 C0.dbmx + native App_Db.c. Do not edit by hand. */
#ifndef REMOTE_DATASET_READ_MAP_INC
#define REMOTE_DATASET_READ_MAP_INC
#define REMOTE_READ_LISTS 2U
#define REMOTE_READ_ROOTS \
    REMOTE_LIST(gDbSync_tNvParamGeneral_2), \
    REMOTE_LIST(gDbSync_tNvParamGeneral_2_2),
#define REMOTE_READ_FIELDS \
    REMOTE_READ(0x000CU, 0x5555U, 0U, gDbSync_tNvParamGeneral_2.u32CrcLastIntFlashParamStored), \
    REMOTE_READ(0x000DU, 0x5555U, 0U, gDbSync_tNvParamGeneral_2.u32RevisionLastIntFlashParamStored), \
    REMOTE_READ(0x000EU, 0xFFFFU, 0U, gDbSync_tNvParamGeneral_2.u8NewVariable_2), \
    REMOTE_READ(0x000FU, 0xFFFFU, 0U, gDbSync_tNvParamGeneral_2.u8NewVariable_3), \
    REMOTE_READ(0x0010U, 0xFFFFU, 0U, gDbSync_tNvParamGeneral_2.u8NewVariable_4), \
    REMOTE_READ(0x0011U, 0xFFFFU, 0U, gDbSync_tNvParamGeneral_2.u8NewVariable_5), \
    REMOTE_READ(0x0012U, 0xFFFFU, 0U, gDbSync_tNvParamGeneral_2.u8NewVariable_6), \
    REMOTE_READ(0x002DU, 0x5555U, 1U, gDbSync_tNvParamGeneral_2_2.u32CrcLastIntFlashParamStored), \
    REMOTE_READ(0x002EU, 0x5555U, 1U, gDbSync_tNvParamGeneral_2_2.u32RevisionLastIntFlashParamStored), \
    REMOTE_READ(0x0013U, 0xFFFFU, 1U, gDbSync_tNvParamGeneral_2_2.u8NewVariable), \
    REMOTE_READ(0x0014U, 0xFFFFU, 1U, gDbSync_tNvParamGeneral_2_2.u8NewVariable_1), \
    REMOTE_READ(0x0015U, 0xFFFFU, 1U, gDbSync_tNvParamGeneral_2_2.u8NewVariable_2), \
    REMOTE_READ(0x0016U, 0xFFFFU, 1U, gDbSync_tNvParamGeneral_2_2.u8NewVariable_3), \
    REMOTE_READ(0x0017U, 0xFFFFU, 1U, gDbSync_tNvParamGeneral_2_2.eNewVariable_4), \
    REMOTE_READ(0x0018U, 0xFFFFU, 1U, gDbSync_tNvParamGeneral_2_2.bi2NewVariable_5), \
    REMOTE_READ(0x0019U, 0xFFFFU, 1U, gDbSync_tNvParamGeneral_2_2.u8NewVariable_6), \
    REMOTE_READ(0x001AU, 0xFFFFU, 1U, gDbSync_tNvParamGeneral_2_2.eNewVariable_7),
#endif
