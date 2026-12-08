/* Standalone host doubles of generated App01 copies; not MATCH. */
#include <stdint.h>
typedef uint8_t TUint8; typedef uint16_t TUint16; typedef uint32_t TUint32;
typedef void TVoid; typedef int TBoolean; typedef int ERetVal;
typedef int EUdsResponseCode; typedef int EVarTyp; typedef int EAccLevel;
typedef enum { ENUM_NEG=-2, ENUM_POS=3 } EEnum01;
typedef enum { ENUM_ZERO=0, ENUM_ONE=1 } EEnum02;
typedef struct { uint32_t u32CrcLastIntFlashParamStored,u32RevisionLastIntFlashParamStored; uint8_t u8NewVariable_2,u8NewVariable_3,u8NewVariable_4,u8NewVariable_5,u8NewVariable_6; } L1;
typedef struct { uint32_t u32CrcLastIntFlashParamStored,u32RevisionLastIntFlashParamStored; uint8_t u8NewVariable,u8NewVariable_1,u8NewVariable_2,u8NewVariable_3; EEnum01 eNewVariable_4; uint8_t bi2NewVariable_5,u8NewVariable_6; EEnum02 eNewVariable_7; } L2;
static L1 gDbSync_tNvParamGeneral_2;
static L2 gDbSync_tNvParamGeneral_2_2;
typedef struct { void *pvList; uint8_t u8UpdateCount; int boRequested; } TDatasetSync;
typedef struct { uint8_t u8ListIdx,u8VarIdx; } TDbLink;
enum { FALSE=0,TRUE=1,R_OKAY=0,R_BUSY=1,R_EMPTY=2,R_ERROR=3, UDS_IDX_PtcUds=0, ACC_DEVELOPMENT=0,ACC_CUSTOMER=7,VAR_ACCPERM_READ=1, UDS_COM_PR=0,UDS_COM_CNC=0x22,UDS_COM_SFNS=0x12,UDS_COM_SAD=0x33,UDS_COM_GPF=0x72,UDS_COM_RTL=0x14 };
static int ready=1, busy=0, allow=1, access=ACC_CUSTOMER, local=R_EMPTY, sync_ok=1, calls, gate_changes;
static TBoolean boDatasetAppReady(void) { return ready; }
static ERetVal eDatasetSync(TDatasetSync *s) { ++calls; if (!s->boRequested) { s->boRequested=1; return R_BUSY; } if (!sync_ok) return R_BUSY; s->boRequested=0; return R_OKAY; }
static ERetVal eCoreDbFindComIdx(TUint16 did,TUint8 *l,TUint8 *v,TUint8 *d,EVarTyp *t,TUint16 *a,TUint8 *b) { (void)did;(void)l;(void)v;(void)d;(void)t;(void)a;(void)b; return local; }
static EAccLevel ePtcUdsGetAccessLevel(TUint8 i) { (void)i; return access; }
static TBoolean boCoreCheckVarPermission(int mode,EAccLevel level,TUint16 mask) { (void)level; return mode==VAR_ACCPERM_READ && allow && (mask==0xffff || mask==0x5555); }
