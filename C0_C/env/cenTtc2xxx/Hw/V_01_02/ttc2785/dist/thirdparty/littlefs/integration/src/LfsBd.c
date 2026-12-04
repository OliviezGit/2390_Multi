/**
 * \file LfsBd.c
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "LfsBd.h"
#include "IoSam.h"
#include "LfsChk.h" // parasoft-suppress OPT-41-4 TTC-STYLE-OPT_41-4 "Header for compile-time checks"

#include "pxdef.h"

#define LFS_MEM_MAP
#include "LfsMemMap.h" // parasoft-suppress OPT-41-4 TTC-STYLE-OPT_41-4 "include used for MemMap mechanism"

// parasoft-begin-suppress MISRA2004-6_3_b-3 MISRAC2012-DIR_4_6-b-4
// "Basic type 'int' is used by LFS"

// parasoft-begin-suppress MISRAC2012-RULE_10_3-b-2 MISRAC2012-RULE_10_4-a-2 MISRAC2012-RULE_10_4-b-2
// "Using implicit conversion of enum lfs_error_t to int since LFS uses int as return value (and not its enum)"

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

TT_STATIC_ASSERT(sizeof(lfs_size_t) == sizeof(uint32), "unsupported element size for block device driver");

/***********************************************************************************************************************
 * Function Prototypes
 **********************************************************************************************************************/

static uint32 lfsBdGetAddress(const struct lfs_config *c, lfs_block_t block, lfs_off_t off);

/***********************************************************************************************************************
 * Internal Functions
 **********************************************************************************************************************/

TT_MEM_MAP_SEC_START(TEXT)

static uint32 lfsBdGetAddress(const struct lfs_config *c, lfs_block_t block, lfs_off_t off)
{
    /* Calculate the the absolute address within the memory. */
    return ((uint32) block * c->block_size) + off + LfsBdGetContext(c)->offset;
}

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

// parasoft-begin-suppress MISRAC2012-RULE_8_7-a-4 "warning triggered due to locally used API function"
LfsContextType *LfsBdGetContext(const struct lfs_config *c)
{
    // parasoft-begin-suppress MISRAC2012-RULE_11_6-a-2 "Using typecast from void"
#pragma GCC diagnostic ignored "-Wpointer-to-int-cast"
#pragma GCC diagnostic push
    // the corresponding SAM interface is stored as context parameter in the LFS configuration
    return ((LfsContextType *) c->context);
#pragma GCC diagnostic pop
    // parasoft-end-suppress MISRAC2012-RULE_11_6-a-2
}
// parasoft-end-suppress MISRAC2012-RULE_8_7-a-4

// parasoft-begin-suppress METRICS-37-3 METRICS-15-3
// "This function calls more functions and has more parameters than typically allowed"
// parasoft-begin-suppress MISRAC2012-RULE_8_7-a-4
// "Ignoring warning that is triggered due to local use of API function."
TtRetType LfsBdPollStatus(TtSamIfcType ifc)
{
    TtStatusType ttStatus = TT_S_SAM_BUSY;
    TtRetType ttRet       = TT_RET_NOT_OK;

    PxPe_t peHnd = PxPeIdInvalidate();
    (void) ifc; // unused parameter

    // provide a short exit if the status is already OK (don't even request the PxPe object)
    ttRet = (IoSamStatusGet(&ttStatus) != TT_E_OK) ? TT_RET_NOT_OK : TT_RET_OK;

    // only if a period has been specified we create a periodic timer to put this task to sleep in between calls
    // parasoft-begin-suppress MISRAC2012-RULE_14_3-i-2 "A part of the condition might always be false"
    if ((ttRet == TT_RET_OK) && (ttStatus == TT_S_SAM_BUSY) && (LFS_BD_POLL_MS > 0U))
    // parasoft-end-suppress MISRAC2012-RULE_14_3-i-2
    {
        // TODO: TTC2000-9452 allocate the periodic object in RAM
        peHnd = PxPeRequest(
            PXOpoolTaskdefault, PxTickGetTicksFromMilliSeconds(LFS_BD_POLL_MS), (PxEvents_t) LFS_BD_POLL_EVENT);
        ttRet = (PxPeStart(peHnd) != PXERR_NOERROR) ? TT_RET_NOT_OK : TT_RET_OK;
    }

    while ((ttStatus == TT_S_SAM_BUSY) && (ttRet == TT_RET_OK))
    {
        ttRet |= (IoSamStatusGet(&ttStatus) != TT_E_OK) ? TT_RET_NOT_OK : ttRet;
        ttRet |= (ttStatus == TT_S_SAM_OPERATION_FAILED) ? TT_RET_NOT_OK : ttRet;

        // parasoft-begin-suppress MISRAC2012-RULE_14_3-i-2 "A part of the condition might always be false"
        if ((LFS_BD_POLL_MS > 0U) && (ttStatus == TT_S_SAM_BUSY))
        // parasoft-end-suppress MISRAC2012-RULE_14_3-i-2
        {
            // Block this task for the desired cycle time
            // Cast to void: PXROS only unblocks for the specified mask.
            (void) PxAwaitEvents((PxEvents_t) LFS_BD_POLL_EVENT);
        }
    }

    if (LFS_BD_POLL_MS > 0U) // parasoft-suppress MISRAC2012-RULE_14_3-i-2 "Condition might always be false"
    {
        // in every case try to stop and release the periodic event handler
        (void) PxPeStop(peHnd);
        (void) PxPeRelease(peHnd);
    }

    return (ttRet == TT_RET_OK) ? ttRet : TT_RET_NOT_OK;
}
// parasoft-end-suppress METRICS-37-3 METRICS-15-3
// parasoft-end-suppress MISRAC2012-RULE_8_7-a-4

// parasoft-begin-suppress METRICS-41-3 "Wrapper functions need no code comments"
int LfsBdRead(const struct lfs_config *c, lfs_block_t block, lfs_off_t off, void *buffer, lfs_size_t size)
{
    LfsContextType const *context = LfsBdGetContext(c);

    TtErrorType ttErr = TT_E_OK;
    uint32 opAddress  = lfsBdGetAddress(c, block, off);

    uint8 *opData = (uint8 *) buffer;

    // All function calls to LFS are synchronous, wait for the interface to be ready. Notice that this function is
    // subject to race conditions of other modules use the SAM concurrently.
    int ret = (LfsBdPollStatus(context->ifc) != TT_RET_OK) ? LFS_ERR_IO : LFS_ERR_OK;

    if ((ret == LFS_ERR_OK) && (size > 0U))
    {
        // except for the actual function the handling of read and write is the same
        ttErr = IoSamReadWait(context->ifc, opAddress, opData, (uint32) size);
        ret   = (ttErr != TT_E_OK) ? LFS_ERR_IO : ret;
    }

    if ((ret == LFS_ERR_OK) && (size > 0U))
    {
        ret = (LfsBdPollStatus(context->ifc) != TT_RET_OK) ? LFS_ERR_IO : ret;
    }
    return ret;
}

int LfsBdProg(const struct lfs_config *c, lfs_block_t block, lfs_off_t off, const void *buffer, lfs_size_t size)
{
    LfsContextType const *context = LfsBdGetContext(c);

    TtErrorType ttErr = TT_E_OK;
    uint32 opAddress  = lfsBdGetAddress(c, block, off);

    uint8 const *const opData = (const uint8 *) buffer;

    // All function calls to LFS are synchronous, wait for the interface to be ready. Notice that this function is
    // subject to race conditions of other modules use the SAM concurrently.
    int ret = (LfsBdPollStatus(context->ifc) != TT_RET_OK) ? LFS_ERR_IO : LFS_ERR_OK;

    if ((ret == LFS_ERR_OK) && (size > 0U))
    {
        // except for the actual function the handling of read and write is the same
        ttErr = IoSamWriteWait(context->ifc, opAddress, opData, (uint32) size);
        ret   = (ttErr != TT_E_OK) ? LFS_ERR_IO : ret;
    }

    if ((ret == LFS_ERR_OK) && (size > 0U))
    {
        ret = (LfsBdPollStatus(context->ifc) != TT_RET_OK) ? LFS_ERR_IO : ret;
    }
    return ret;
}
// parasoft-end-suppress METRICS-41-3

int LfsBdErase(const struct lfs_config *c, lfs_block_t block)
{
    LfsContextType const *context = LfsBdGetContext(c);

    TtErrorType ttErr = TT_E_NOT_OK;
    uint32 opAddress  = lfsBdGetAddress(c, block, 0U);

    // This function could be optimized for blocks that have been already erased: The block could be read upon
    // invocation, if it is already erased we don't execute any erase commands (which take significant time).

    int ret = (LfsBdPollStatus(context->ifc) != TT_RET_OK) ? LFS_ERR_IO : LFS_ERR_OK;

    if (ret == LFS_ERR_OK)
    {
        // cast to from (lfs_size_t) to (uint32) is valid due to TT_STATIC_ASSERT
        ttErr = IoSamEraseWait(context->ifc, opAddress, (uint32) c->block_size);
        ret   = (ttErr != TT_E_OK) ? LFS_ERR_IO : ret;
    }

    if (ret == LFS_ERR_OK)
    {
        ret = (LfsBdPollStatus(context->ifc) != TT_RET_OK) ? LFS_ERR_IO : ret;
    }
    return ret;
}

int LfsBdSync(const struct lfs_config *c)
{
    // there's nothing to be done on SYNC since the write access is immediate
    (void) c;
    return LFS_ERR_OK;
}

TT_MEM_MAP_SEC_END()

// parasoft-end-suppress MISRA2004-6_3_b-3 MISRAC2012-DIR_4_6-b-4
// parasoft-end-suppress MISRAC2012-RULE_10_3-b-2 MISRAC2012-RULE_10_4-a-2 MISRAC2012-RULE_10_4-b-2