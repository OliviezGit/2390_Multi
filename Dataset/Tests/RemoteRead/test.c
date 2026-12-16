#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "RemoteDatasetRead.inc"
static TUint8 data[4]; static TUint16 len;
static int read_did(TUint16 did, TUint16 max) { len=99; memset(data,0xCC,sizeof(data)); return eReadRemoteDatasetDid(0,did,max,data,&len); }
static void tick(unsigned n) { while(n--) { int before=calls; vUdsDatasetReadRun(); assert(calls-before<=1); } }
/* Regression of the common encoder: Motorola order is per array element. */
static void test_array_encoding(void) {
    const TUint16 values[2]={0x1234,0xabcd};
    TRemoteDatasetRead item={0,0xffff,0,sizeof(values),sizeof(values[0]),values};
    TUint8 encoded[REMOTE_READ_MAX_BYTES];
    assert(boRemoteReadEncode(&item,encoded)==TRUE);
    assert(!memcmp(encoded,"\x12\x34\xab\xcd",4));
    item.u16Size=REMOTE_READ_MAX_BYTES+1U;
    assert(boRemoteReadEncode(&item,encoded)==FALSE);
    item.u16Size=4; item.u16ElementSize=0;
    assert(boRemoteReadEncode(&item,encoded)==FALSE);
}
int main(void) {
    test_array_encoding();
    gDbSync_tNvParamGeneral_2.u8NewVariable_2=21;
    gDbSync_tNvParamGeneral_2.u32CrcLastIntFlashParamStored=0x12345678;
    gDbSync_tNvParamGeneral_2_2.u8NewVariable=22;
    gDbSync_tNvParamGeneral_2_2.eNewVariable_4=ENUM_NEG;
    vUdsDatasetReadReset();
    assert(read_did(14,4)==UDS_COM_CNC && len==0);
    tick(4);
    assert(read_did(14,4)==UDS_COM_PR && len==1 && data[0]==21);
    assert(read_did(19,4)==UDS_COM_PR && len==1 && data[0]==22);
    assert(read_did(12,4)==UDS_COM_PR && len==4 && !memcmp(data,"\x12\x34\x56\x78",4));
    assert(read_did(23,4)==UDS_COM_PR && len==sizeof(EEnum01) && data[len-1]==0xfe);
    assert(read_did(12,3)==UDS_COM_RTL && len==0 && data[0]==0xcc);
    assert(read_did(999,4)==UDS_COM_SFNS && len==0);
    local=R_OKAY; assert(read_did(14,4)==UDS_COM_SFNS); local=R_ERROR; assert(read_did(14,4)==UDS_COM_GPF); local=R_EMPTY;
    allow=0; assert(read_did(14,4)==UDS_COM_SAD && len==0); allow=1;
    access=9; assert(read_did(14,4)==UDS_COM_SAD); access=ACC_CUSTOMER;
    busy=1; assert(read_did(14,4)==UDS_COM_CNC); tick(2);
    gDbSync_tNvParamGeneral_2.u8NewVariable_2=20; busy=0;
    assert(read_did(14,4)==UDS_COM_CNC && len==0);
    tick(4); assert(read_did(14,4)==UDS_COM_PR && len==1 && data[0]==20);
    sync_ok=0; tick(21); assert(read_did(14,4)==UDS_COM_CNC && len==0);
    ready=0; tick(1); assert(read_did(14,4)==UDS_COM_CNC); assert(gate_changes==0);
    ready=1; sync_ok=1; tick(4); assert(read_did(14,4)==UDS_COM_PR && data[0]==20);
    vUdsDatasetReadReset(); assert(read_did(14,4)==UDS_COM_CNC);
    puts("PASS remote DID 000E, 0013, U32, signed enum, capacity, permission, local precedence, write invalidation, stale copy, reinitialization, bounded scheduling");
    return 0;
}
