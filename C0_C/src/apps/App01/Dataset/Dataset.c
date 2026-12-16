/**
 * @file     Dataset.c
 * @brief    Validate the local DST block and save its parameter lists in NvMem.
 * @details  The owning task advances one accepted MATCH NvMem request at a time.
 *           Also provides the lifecycle announcement/acknowledgement helpers shared by
 *           App01 and App02 (K15 Shutdown, $11 $03 Warm Reset, accidental loss).
 */

/* INCLUDES ======================================================================================== */
#include "Dataset.h"
#include <ItfCore.h>
#include <string.h>

/* LOCAL VARIABLE DEFINITIONS ===================================================================== */
// Chaque DLL ou partition dispose de son tampon de lecture distinct.
static TUint8 m_au8Block[DATASET_BLOCK_SIZE];

/* SOURCE CODE ===================================================================================== */

/**
 * @brief Traduit le retour du lecteur en classe de diagnostic Dataset.
 * @param[in] eResult Retour de lecture, de validation ou de configuration.
 * @return Etat publie dans le diagnostic local.
 */
static EDatasetStatus eDatasetStatus(ERetVal eResult)
{
    switch (eResult)
    {
        case R_OKAY:    return DATASET_VALID;
        case R_EMPTY:   return DATASET_MISSING;
        case R_DB_CRC:  return DATASET_CRC_ERROR;
        case R_DB_TYPE: return DATASET_COMPAT_ERROR;
        case R_RANGE:   return DATASET_RANGE_ERROR;
        default:        return DATASET_READ_ERROR;
    }
}

/**
 * @brief Check that every DST slot belongs to a configured NvMem list with identity fields.
 * @param[in] pctCfg Static PDT mapping for the owning application.
 * @return TRUE when the nonempty list spans cover the block and the slot pointers are present.
 */
static TBoolean boDatasetListMappingValid(const TDatasetCfg *pctCfg)
{
    TUint16 u16ListIndex;
    TUint16 u16Previous;
    TUint16 u16ValueIndex;
    TUint16 u16Remaining = pctCfg->tFormat.u16Count;

    // Bound the walk by the number of slots physically available in this flash block.
    if ((pctCfg->pctLists == NULL) || (pctCfg->cppvParameters == NULL)
        || (pctCfg->u16ListCount == 0U) || (pctCfg->u16ListCount > u16Remaining)
        || (u16Remaining > DATASET_MAX_PARAMETERS))
    {
        return FALSE;
    }

    // Subtract each span before processing the next one so an oversized span cannot wrap.
    for (u16ListIndex = 0U; u16ListIndex < pctCfg->u16ListCount; ++u16ListIndex)
    {
        const TDatasetListCfg * const pctList = &pctCfg->pctLists[u16ListIndex];

        // Both markers must be in the list which is saved for this span.
        if ((pctList->ptList == NULL) || (pctList->pu32StoredCrc == NULL) || (pctList->pu32StoredRevision == NULL)
            || (pctList->u16Count == 0U) || (pctList->u16Count > u16Remaining))
        {
            return FALSE;
        }
        // A duplicate list could inherit the marker written for an earlier span.
        for (u16Previous = 0U; u16Previous < u16ListIndex; ++u16Previous)
        {
            if (pctCfg->pctLists[u16Previous].ptList == pctList->ptList)
            {
                return FALSE;
            }
        }
        u16Remaining -= pctList->u16Count;
    }

    // Reject a gap between the last list and the end of the declared block values.
    if (u16Remaining != 0U)
    {
        return FALSE;
    }

    // Missing slot pointers are a configuration fault before any flash or NvMem access.
    for (u16ValueIndex = 0U; u16ValueIndex < pctCfg->tFormat.u16Count; ++u16ValueIndex)
    {
        if (pctCfg->cppvParameters[u16ValueIndex] == NULL)
        {
            return FALSE;
        }
    }
    return TRUE;
}

/** @details Check list spans and identity fields before reading the owner's flash block. */
TVoid vDatasetInit(TDataset *ptDataset, const TDatasetCfg *pctCfg)
{
    ERetVal eResult;

    // Fast T15 starts a fresh validation and discards request state from the previous cycle.
    (TVoid)memset(ptDataset, 0, sizeof(*ptDataset));
    ptDataset->pctCfg = pctCfg;
    ptDataset->eReadResult = R_CONFIG;
    if ((pctCfg == NULL) || (boDatasetListMappingValid(pctCfg) != TRUE))
    {
        // Reject the complete mapping before any list can be changed.
        ptDataset->eStatus = DATASET_READ_ERROR;
        return;
    }

#if defined(COMPILER_SWITCH_TAR_PC)
    // Utiliser la Flash simulee du Core MATCH sans branche CUnit.
    eResult = eCoreSimFlashRead(pctCfg->u32FlashAddress, sizeof(m_au8Block), m_au8Block);
#else
    // Lire seulement le bloc local. Un acces PFlash effacee reste a qualifier sur cible.
    (TVoid)memcpy(m_au8Block, (const TUint8 *)pctCfg->u32FlashAddress, sizeof(m_au8Block));
    eResult = R_OKAY;
#endif
    if (eResult == R_OKAY)
    {
        // Aucune ecriture PDT avant l'accord de paire.
        eResult = eReadParametersIntFlashDetailed(&pctCfg->tFormat, m_au8Block,
            sizeof(m_au8Block), &ptDataset->tBlock, ptDataset->au32Values, &ptDataset->u16InvalidRow);
    }
    ptDataset->eReadResult = eResult;
    ptDataset->eStatus = eDatasetStatus(eResult);
}

/**
 * @brief Submit one list to the owning task's asynchronous NvMem server.
 * @param[in,out] ptDataset Owner context with the current list already populated in RAM.
 * @param[in,out] ptList Owner list submitted to the native NvMem server.
 * @retval R_BUSY The server is busy or has accepted an asynchronous store.
 * @retval R_RD_WR The server rejected the request.
 */
static ERetVal eDatasetRequestStore(TDataset *ptDataset, TDbListRoot *ptList)
{
    const ERetVal eResult = eCoreDbStoreList(ptList);

    // Capture the request number at acceptance so the next cycle can confirm this exact store.
    if (eResult == R_OKAY)
    {
        ptDataset->u16StoreRequest = u16CoreNvmServerReqNo();
        ptDataset->boStorePending = TRUE;
    }
    else if (eResult != R_BUSY)
    {
        // A terminal submission error keeps the Dataset gate closed.
        ptDataset->eStatus = DATASET_STORE_ERROR;
        return R_RD_WR;
    }
    return R_BUSY;
}

/**
 * @brief Apply one list span and its block identity in RAM before submitting the store.
 * @param[in,out] ptDataset Owner context with the validated DST values.
 * @param[in] pctList Current list and its validated span in the block.
 */
static TVoid vDatasetMapList(TDataset *ptDataset, const TDatasetListCfg *pctList)
{
    TUint16 u16Index;
    const TUint16 u16End = ptDataset->u16FirstValue + pctList->u16Count;

    // The full mapping was checked at init. No value outside this list's span is affected.
    for (u16Index = ptDataset->u16FirstValue; u16Index < u16End; ++u16Index)
    {
        // Store exactly the width declared by the PDT mapping for this slot.
        vDatasetWriteConfiguredValue(ptDataset->pctCfg->cppvParameters[u16Index],
            &ptDataset->pctCfg->tFormat.pctValues[u16Index], ptDataset->au32Values[u16Index]);
    }

    // Persist identity and values together in the same list protected by MATCH.
    *pctList->pu32StoredCrc = ptDataset->tBlock.u32Crc;
    *pctList->pu32StoredRevision = ptDataset->tBlock.u32Revision;
    ptDataset->boMapped = TRUE;
}

/**
 * @brief Confirm completion of the current list store.
 * @param[in,out] ptDataset Owner context holding the number of the accepted request.
 * @retval R_OKAY The matching store completed successfully.
 * @retval R_BUSY The matching store is still active.
 * @retval R_RD_WR The matching completion could not be confirmed. Sets the Dataset store error.
 */
static ERetVal eDatasetConfirmStore(TDataset *ptDataset)
{
    TUint16 u16ReqNo = 0U;
    ERetVal eResult = R_BUSY;
    const ENvmServerSta eServer = eCoreNvmServerStatus(&eResult, &u16ReqNo);

    // Check both the request number and result. A free server alone is insufficient.
    if ((u16ReqNo == ptDataset->u16StoreRequest) && (eResult == R_BUSY))
    {
        // Keep ownership of the current list while MATCH may still be reading it.
        return R_BUSY;
    }
    if ((u16ReqNo != ptDataset->u16StoreRequest) || (eServer != NVM_SERVER_STA_FREE) || (eResult != R_OKAY))
    {
        ptDataset->eStatus = DATASET_STORE_ERROR;
        return R_RD_WR;
    }
    return R_OKAY;
}

/**
 * @brief Retire a confirmed list and move to the next span.
 * @param[in,out] ptDataset Owner context, with no pending work for the current list.
 * @param[in] u16Count Size of the confirmed list span in block slots.
 */
static TVoid vDatasetAdvanceList(TDataset *ptDataset, TUint16 u16Count)
{
    // Reset per-list state so a busy server retries only the next list.
    ptDataset->u16FirstValue += u16Count;
    ++ptDataset->u16ListIndex;
    ptDataset->boMapped = FALSE;
    ptDataset->boStorePending = FALSE;
}

/** @details Handle the current list before advancing to the next range of block values. */
ERetVal eDatasetLoadParameters(TDataset *ptDataset)
{
    const TDatasetCfg * const pctCfg = ptDataset->pctCfg;
    if (ptDataset->eStatus != DATASET_VALID)
    {
        return R_CONFIG;
    }

    while (ptDataset->u16ListIndex < pctCfg->u16ListCount)
    {
        const TDatasetListCfg * const pctList = &pctCfg->pctLists[ptDataset->u16ListIndex];
        if (ptDataset->boMapped == FALSE)
        {
            // MATCH already recovered this list with the current identity. Preserve its UDS changes.
            if ((*pctList->pu32StoredRevision == ptDataset->tBlock.u32Revision)
                && (*pctList->pu32StoredCrc == ptDataset->tBlock.u32Crc))
            {
                vDatasetAdvanceList(ptDataset, pctList->u16Count);
                continue;
            }

            // Map only this list. The next list is untouched until its predecessor is confirmed.
            vDatasetMapList(ptDataset, pctList);
        }

        // The markers in RAM cannot prove persistence. Check the original request before advancing.
        const ERetVal eResult = (ptDataset->boStorePending == TRUE)
            ? eDatasetConfirmStore(ptDataset) : eDatasetRequestStore(ptDataset, pctList->ptList);
        if (eResult != R_OKAY)
        {
            return eResult;
        }
        vDatasetAdvanceList(ptDataset, pctList->u16Count);
    }

    // Only a complete set of confirmed or recovered lists may release the application gate.
    ptDataset->boReady = TRUE;
    return R_OKAY;
}

/** @details Releve le compteur avant l'appel asynchrone et n'utilise la liste qu'apres une copie. */
ERetVal eDatasetSync(TDatasetSync *ptSync)
{
    TDbSyncListStatus tStatus;
    ERetVal eResult = eCoreDbSyncListStatusGet(ptSync->pvList, &tStatus);

    if (eResult != R_OKAY)
    {
        return eResult;
    }
    if (tStatus.boTriggerActive == TRUE)
    {
        return R_BUSY;
    }
    if (ptSync->boRequested == TRUE)
    {
        // Une difference de compteur est valable meme si le compteur U8 est repasse par zero.
        ptSync->boRequested = FALSE;
        return (tStatus.u8UpdateCount != ptSync->u8UpdateCount) ? R_OKAY : R_BUSY;
    }

    ptSync->u8UpdateCount = tStatus.u8UpdateCount;
    eResult = eCoreDbSyncList(ptSync->pvList);
    if (eResult == R_OKAY)
    {
        // Le serveur a accepte la demande. Les donnees restent anciennes pour ce rappel.
        ptSync->boRequested = TRUE;
        return R_BUSY;
    }
    return eResult;
}

/** @details Compare la revision et chaque demi-empreinte dans l'ordre du format BMSD. */
TBoolean boDatasetMatches(const TDatasetBlockInfo *pctLocal, TUint32 u32Revision,
    const TUint8 *pcu8Part1, const TUint8 *pcu8Part2)
{
    const TUint32 u32Half = DATASET_PAIR_SIZE / 2U;
    // Le zero est reserve aux publications non autorisees.
    return ((u32Revision != 0U) && (pctLocal->u32Revision == u32Revision)
        && (memcmp(pctLocal->au8Pair, pcu8Part1, u32Half) == 0)
        && (memcmp(&pctLocal->au8Pair[u32Half], pcu8Part2, u32Half) == 0)) ? TRUE : FALSE;
}

/** @details NONE rearme la detection ; les valeurs inconnues et la retrogradation sont ignorees. */
#if defined(COMPILER_SWITCH_TAR_HW)
static
#endif
TBoolean boDatasetLifecycleAccept(EDatasetLifecycle *pePeerHandled, TUint8 u8Request)
{
    // Sans marqueur, aucune annonce ne peut declencher d'arret.
    if (pePeerHandled == NULL)
    {
        return FALSE;
    }
    // Une valeur hors plage (corruption, version PDT differente) ne change pas l'etat.
    if (u8Request > (TUint8)DATASET_LIFECYCLE_WARM_RESET)
    {
        return FALSE;
    }
    if (u8Request == (TUint8)DATASET_LIFECYCLE_NONE)
    {
        // Le pair a retire son annonce apres son redemarrage : la suivante sera nouvelle.
        *pePeerHandled = DATASET_LIFECYCLE_NONE;
        return FALSE;
    }
    // Une annonce deja traitee, ou un SHUTDOWN apres un WARM_RESET, n'est pas reexecutee.
    if ((u8Request == (TUint8)*pePeerHandled) || (*pePeerHandled == DATASET_LIFECYCLE_WARM_RESET))
    {
        return FALSE;
    }
    *pePeerHandled = (EDatasetLifecycle)u8Request;
    return TRUE;
}

/** @details Toute perte non annoncee par le pair arme le verrou. */
TBoolean boDatasetLossLatched(TBoolean boWasReady, TBoolean boReady, TBoolean boAnnounced)
{
    return ((boWasReady == TRUE) && (boReady != TRUE) && (boAnnounced != TRUE)) ? TRUE : FALSE;
}

/** @details Le Soft Reset MATCH rappelle StartUp sans liberer les objets SigDelay crees. */
ERetVal eDatasetLifecycleCreate(TDatasetLifecycle *ptLife, const TChar *pcchName)
{
    if (ptLife == NULL)
    {
        return R_NULL_POINTER;
    }
    // Conserver le premier resultat, comme les autres objets SigDelay du projet.
    if (ptLife->boCreateAttempted == FALSE)
    {
        ptLife->boCreateAttempted = TRUE;
        ptLife->eCreateResult = eSigDelayCreate(&ptLife->tTimer, pcchName);
    }
    return ptLife->eCreateResult;
}

/** @details Seule l'etape ACKED avance : les autres etapes attendent le pair. */
TVoid vDatasetLifecycleInit(TDatasetLifecycle *ptLife)
{
    if (ptLife == NULL)
    {
        return;
    }
    // L'acquittement recu pendant l'arret autorise le retrait de l'annonce a cet AppInit.
    if (ptLife->eStep == DATASET_EXCHANGE_ACKED)
    {
        ptLife->eStep = DATASET_EXCHANGE_CLOSING;
    }
    // Rearmer le TON a sortie FALSE. Une erreur laisse seule la butee d'appels active.
    ptLife->eTimerResult = (ptLife->eCreateResult == R_OKAY)
        ? eSigDelayInit(&ptLife->tTimer, DELAY_TYPE0_TON, DATASET_LIFECYCLE_TIMEOUT_MS, FALSE)
        : ptLife->eCreateResult;
    ptLife->u16Calls = 0U;
    ptLife->boWaitDone = FALSE;
}

/** @details L'annonce reste visible jusqu'a la preuve de sa reception par le pair. */
EDatasetLifecycle eDatasetLifecyclePublished(const TDatasetLifecycle *pctLife)
{
    if ((pctLife != NULL) && ((pctLife->eStep == DATASET_EXCHANGE_REQUEST)
        || (pctLife->eStep == DATASET_EXCHANGE_ACKED)))
    {
        return pctLife->eRequest;
    }
    return DATASET_LIFECYCLE_NONE;
}

/** @details L'ouverture n'a lieu qu'au premier appel du Shutdown courant. */
TBoolean boDatasetLifecycleOpen(TDatasetLifecycle *ptLife, EDatasetLifecycle eRequest,
    TBoolean boPublishedValid)
{
    if ((ptLife == NULL) || (ptLife->boWaitDone == TRUE))
    {
        return FALSE;
    }
    if (ptLife->eStep == DATASET_EXCHANGE_IDLE)
    {
        // Un WARM_RESET doit toujours etre transmis : le pair doit redemarrer.
        // Un SHUTDOWN n'est utile que si le pair peut encore exploiter l'autorisation.
        if ((eRequest == DATASET_LIFECYCLE_WARM_RESET) || ((eRequest == DATASET_LIFECYCLE_SHUTDOWN)
            && (boPublishedValid == TRUE) && (ptLife->ePeerHandled == DATASET_LIFECYCLE_NONE)))
        {
            ptLife->eRequest = eRequest;
            ptLife->eStep = DATASET_EXCHANGE_REQUEST;
        }
    }
    // Une annonce restee sans acquittement (delai precedent) est attendue a nouveau.
    if (ptLife->eStep != DATASET_EXCHANGE_REQUEST)
    {
        ptLife->boWaitDone = TRUE;
        return FALSE;
    }
    return TRUE;
}

/** @details L'acquittement est la derniere annonce prise en compte par le pair. */
TBoolean boDatasetLifecycleTrack(TDatasetLifecycle *ptLife, TUint8 u8PeerRequest,
    TUint8 u8PeerAck, TBoolean boShutdown)
{
    TBoolean boNew;

    if (ptLife == NULL)
    {
        return FALSE;
    }
    boNew = boDatasetLifecycleAccept(&ptLife->ePeerHandled, u8PeerRequest);
    if ((ptLife->eStep == DATASET_EXCHANGE_REQUEST) && (u8PeerAck == (TUint8)ptLife->eRequest))
    {
        // Le pair a recu l'annonce avant tout retrait : il ne peut plus y voir une perte.
        // En Run (apres un delai depasse), l'application a deja redemarre : retrait immediat.
        ptLife->eStep = (boShutdown == TRUE) ? DATASET_EXCHANGE_ACKED : DATASET_EXCHANGE_CLOSING;
    }
    else if ((ptLife->eStep == DATASET_EXCHANGE_CLOSING)
        && (u8PeerAck == (TUint8)DATASET_LIFECYCLE_NONE))
    {
        // Le pair a vu le retrait : l'echange est clos et un nouveau peut s'ouvrir.
        ptLife->eStep = DATASET_EXCHANGE_IDLE;
    }
    else
    {
        // Attente de l'acquittement ou de son retrait.
    }
    return boNew;
}

/** @details Round up to full task cycles and saturate the independent timeout budget. */
TUint16 u16DatasetCallsForMs(TUint32 u32TimeoutMs)
{
    const TUint16 u16Cycle = u16CoreGetCycleTime();
    TUint32 u32Calls;
    if (u16Cycle == 0U)
    {
        return 2U; // Invalid configuration: expire promptly rather than wait forever.
    }
    u32Calls = (u32TimeoutMs / u16Cycle) + ((u32TimeoutMs % u16Cycle) != 0U ? 1U : 0U);
    if (u32Calls < 2U) { u32Calls = 2U; }
    return (u32Calls > 65535UL) ? 65535U : (TUint16)u32Calls;
}

/** @details Le TON et la butee d'appels bornent independamment l'attente. */
ERetVal eDatasetLifecycleWait(TDatasetLifecycle *ptLife)
{
    const TUint16 u16MaxCalls = u16DatasetCallsForMs(DATASET_LIFECYCLE_FALLBACK_MS);
    TBoolean boTimerDone = FALSE;
    ERetVal eTimer;

    if (ptLife == NULL)
    {
        return R_OKAY;
    }
    if ((ptLife->boWaitDone == FALSE) && (ptLife->eStep == DATASET_EXCHANGE_REQUEST))
    {
        // Sans acquittement : faire avancer le TON et la butee independante.
        if (ptLife->u16Calls < u16MaxCalls)
        {
            ++ptLife->u16Calls;
        }
        eTimer = (ptLife->eTimerResult == R_OKAY)
            ? eSigDelay(&ptLife->tTimer, TRUE, &boTimerDone) : ptLife->eTimerResult;
        // Une erreur SigDelay n'est pas une expiration : la butee d'appels reste active.
        if (((eTimer != R_OKAY) || (boTimerDone != TRUE))
            && (ptLife->u16Calls < u16MaxCalls))
        {
            return R_BUSY;
        }
    }
    // Acquittement recu ou delai maximal atteint : l'annonce non acquittee reste publiee.
    ptLife->boWaitDone = TRUE;
    return R_OKAY;
}
