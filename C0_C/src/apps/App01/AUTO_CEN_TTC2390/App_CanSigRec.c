//**************************************************************************************************
//! @crc        1427224099
//! @file       App_CanSigRec.c
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App01
//! @AppId      eb75cebe-9397-42e7-b4bc-9ca472c14832
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-08 21:12:59   HYDAC/HCP-CC
//**************************************************************************************************

#include <App_CanSigRec.h>

const TCanSigRecVal_Test_1 gCsr_ctRecDat_Test_1 =
{
    //!< Signal
    { { { DB_LINK_NA, 0, 0 }, SBSIG_MANUALLY }, ERSIG_DFLT, TUINT8, TBOOLEAN, 0, 1, 0, 0, 1, 1 }, 
     { 0, 1, 0, 0 }
};

static ESigSta mCsr_aeRecErr_tTest_1[1] =
{
    SIG_OKAY
};

static TCanSigRecOldValTest_1 mCsr_tOldDat_tTest_1 =
{
    0                                                       //!< boSignal [[-]] new signal
};

static const TRecDat mCsr_actRecDat_tTest_1[1] =
{
    {
        (TCanSigRecInf*)&gCsr_ctRecDat_Test_1.tCsrInfo_boSignal, (TVoid*)&gCsr_ctRecDat_Test_1.tCsrRng_boSignal,
        (TVoid*)&gCsr_tTest_1.boSignal, (TVoid*)&mCsr_tOldDat_tTest_1.u8Signal, &mCsr_aeRecErr_tTest_1[0],
        NULL, NULL
    }
};

static const TCanSigRecRoot mCsr_ctRoot_Test_1 =
{
    "Test_1",                                               //!< achName - [STR] Name Test_1
    8,                                                      //!< u8Dlc - [NUM] DLC of Can Message
    0xff,                                                   //!< u8CanByteDflt - [NUM] CAN Message default
    DATA_INTEL,                                             //!< eCanFormat - [NUM] CAN Format
    0xFF,                                                   //!< u8MasterReceiveId - [NUM] Receive Id
    1,                                                      //!< u8RecCnt - [NUM] Count of Recorde
    &mCsr_actRecDat_tTest_1[0],                             //!< ptRec - [NUM] Pointer to Record Values
    0,                                                      //!< u16RecNo - [NUM] Record Number
    CSR_STAMP                                               //!< u16Stamp - [NUM] Safety stamp
};

TCanSigRecTest_1 gCsr_tTest_1 =
{
    //lint -e{778,835}                                      //!< Suppress 0 result and operand warning
    &mCsr_ctRoot_Test_1,                                    //!< *cptRoot [POI] Root connection
    FALSE                                                   //!< boSignal [[-]] new signal
};

static TVoid* m_avpCanSigRecTable[1]=
{
    (TVoid*)&gCsr_tTest_1                                   //!< eCR_Test_1
};

const TCanSigRecRootTab g_ctCanSigRecRootTab=
{
    1,                                                      //!< u16CanSigRecCnt - Count of Can Records
    m_avpCanSigRecTable,                                    //!< vpFirstCanSigRec - First Can Record
    0,                                                      //!< u16CanSigRecMuxCnt - Mux: Count of Can Records
    NULL,                                                   //!< vpFirstCanSigMuxRec - Mux: First Can Record
    NULL                                                    //!< au16FirstCanMuxRecCnt - Mux: Count of Mux Member
};

