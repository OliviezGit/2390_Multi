//**************************************************************************************************
/*!
@file       AppMem.c
@brief      application block memory and init setting
@see        open
@created    11.03.2022  HYDAC/THU
*/
//**************************************************************************************************
#include <ItfCore.h>


// DEFINES =========================================================================================
#define MEM_KBYTE ( (TUint32)1024 )


#define MEMORY_SIZE ( MEM_KBYTE * (TUint32)30 )        // complete: 240Kb(intern) => value see left

const TUint32 g_cu32ObjMemMax = MEMORY_SIZE;
TUint8 g_au8ObjData[MEMORY_SIZE];

// how many blocks(basic, can, extended) are initialized per cycle
const TBloLoopStep g_ctBloLoopStep = { 10, 10,  6 };    // block step - u8Basic, u8Can, u8Extended
