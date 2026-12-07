/**
 * @file     DatasetApp.c
 * @brief    Controle de la paire Dataset et etats de calibration d'App01.
 * @details  Le cycle de vie de chaque application est annonce au pair avant tout retrait
 *           de l'autorisation Dataset : u8DatasetLifecycleRequest (SHUTDOWN pour un arret
 *           K15 natif, WARM_RESET pour un ECUReset softReset $11 $03 accepte) est publie
 *           dans RamSharedParameters, l'acquittement d'App02 est lu dans
 *           RamDatasetStatusApp02.u8DatasetLifecycleAck. L'autorisation n'est retiree
 *           qu'apres cet acquittement ou le delai maximal DATASET_LIFECYCLE_TIMEOUT_MS :
 *           la coherence ne suppose donc pas une copie DB MATCH atomique.
 *           Les annonces d'App02 sont acquittees de la meme maniere. Toute autre perte
 *           d'autorisation en Run arme le verrou m_boRevoked.
 *           Recuperation apres trap ECC (docs/Design_Trap_ECC_FDS.md) : eAppPreStart lit le
 *           trap record MATCH. Un trap C4/T6 DIE inhibe la lecture locale ou distante jusqu'au prochain demarrage C.
 *           Les 17 DM natifs PDT sont pilotes dans App01; aucun SPN code en dur.
 *           Le DID 0xFD10 publie le record conserve, sans nouvelle lecture MATCH.
 *           Le premier trap et son reset ne sont pas evites ; la recuperation reste a qualifier sur cible.
 */

/* INCLUDES ======================================================================================== */
#include "Dataset.h"
#include "../UDS/UdsMngt.h"
#include <App_Db.h>
#include <App_Db_Acc.h>
#include <App_ErrBitPos.h>
#include <App_LibTab.h>
#include <ItfBloErr.h>
#include <ItfCoreApp.h>
#include <string.h>

/* LOCAL DEFINES =================================================================================== */
// Reprend le budget existant de 200 appels programmes de la tache App01.
enum { DATASET_RETURN_TIMEOUT_MS = 2000, DATASET_PEER_CPU = 2 }; // App02 generated App_Cfg.c; review on target change.


/* LOCAL VARIABLE DEFINITIONS ===================================================================== */
static TDataset m_tDataset;
static TDatasetSync m_tSync;
static TUint16 m_u16Age;
static TUint8 m_u8PeerStatus;
static EDatasetSyncState m_ePeerSync;
static TBoolean m_boSyncConfigured;
static TBoolean m_boPeerMatched;
static TBoolean m_boPeerReady;
static TBoolean m_boReturnTimeout;
static TBoolean m_boReturnInvalid;
static TBoolean m_boReady;
// Les variables suivantes survivent au Soft Reset et au Fast T15 MATCH (RAM conservee).
static TBoolean m_boRevoked;           //!< Verrou de perte accidentelle en Run.
static TBoolean m_boIntegrityLost;     //!< Echec de la restauration de la calibration RAM.
static TDatasetLifecycle m_tLife;      //!< Echange de cycle de vie avec App02.
// Seul le demarrage C (K30, watchdog, reset apres trap) efface ces variables de trap.
#if defined(COMPILER_SWITCH_TAR_HW)
// Native records remain observable in the debugger. Their retained type, CPU and
// TTC trap determine the actual lock; no synthetic diagnostic reads.
static TTrapStatus m_tTrapStatus;
static TTrapInfoType m_tTrapInfo;
#endif
typedef enum
{
    DATASET_TRAP_NOT_READ = 0,
    DATASET_TRAP_EMPTY,
    DATASET_TRAP_RECORD,
    DATASET_TRAP_READ_FAILED
} EDatasetTrapRead;
static EDatasetTrapRead m_eTrapRead = DATASET_TRAP_NOT_READ;
static TUint8 m_u8TrapLock = 0U;

/* SOURCE CODE ===================================================================================== */

/** Read the native MATCH trap record exactly once per C startup. */
TVoid vDatasetAppTrapCheck(TVoid)
{
#if defined(COMPILER_SWITCH_TAR_HW)
    ERetVal eResult;
    if (m_eTrapRead != DATASET_TRAP_NOT_READ) { return; }
    (TVoid)memset(&m_tTrapStatus, 0, sizeof(m_tTrapStatus));
    (TVoid)memset(&m_tTrapInfo, 0, sizeof(m_tTrapInfo));
    eResult = eCoreGetEcuTrapInfo(&m_tTrapStatus, &m_tTrapInfo);
    if (eResult == R_EMPTY)
    {
        m_eTrapRead = DATASET_TRAP_EMPTY;
    }
    else if (eResult != R_OKAY)
    {
        m_eTrapRead = DATASET_TRAP_READ_FAILED;
    }
    else
    {
        m_eTrapRead = DATASET_TRAP_RECORD;
        if (((TUint8)m_tTrapStatus.eTrapType != DATASET_TRAP_TYPE_NONE)
            && ((TUint8)m_tTrapStatus.eTrapType != DATASET_TRAP_TYPE_UNKNOWN)
            && ((TUint8)m_tTrapInfo.eTtcTrap == DATASET_TRAP_TTC_C4_T6_DIE))
        {
            if (m_tTrapStatus.u8Core == gApp_tCfg.tSetting.u8Partition)
            {
                m_u8TrapLock |= (TUint8)DATASET_TRAP_LOCK_FDS0;
            }
            else if (m_tTrapStatus.u8Core == (TUint8)DATASET_PEER_CPU)
            {
                m_u8TrapLock |= (TUint8)DATASET_TRAP_LOCK_FDS1;
            }
            else
            {
                // A system core is not an application Dataset owner.
            }
        }
    }
#else
    // Simulation PC : aucun record de trap materiel disponible.
    m_eTrapRead = DATASET_TRAP_EMPTY;
#endif
}

#if defined(COMPILER_SWITCH_TAR_HW)
/**
 * @brief Encode un mot U32 en big-endian pour le DID 0xFD10.
 */
static TVoid vDatasetTrapPutU32(TUint8 *pu8Target, TUint32 u32Value)
{
    pu8Target[0] = (TUint8)(u32Value >> 24U);
    pu8Target[1] = (TUint8)(u32Value >> 16U);
    pu8Target[2] = (TUint8)(u32Value >> 8U);
    pu8Target[3] = (TUint8)u32Value;
}
#endif

/**
 * @brief Publie le dernier trap MATCH dans RamEcuDiagnostic (DID 0xFD10).
 * @details Le record retenu est lu une seule fois par demarrage C.
 *          La publication en Run intervient apres l'initialisation DB MATCH.
 *          DEADD, DSTR et DATR sont des informations brutes de diagnostic.
 */
static TVoid vDatasetTrapPublish(TVoid)
{
    TUint8 * const pu8Did = gDb_tRamEcuDiagnostic.au8EcuTrapInfo;

    pu8Did[0] = m_u8TrapLock;
    pu8Did[1] = (TUint8)m_eTrapRead;
#if defined(COMPILER_SWITCH_TAR_HW)
    if (m_eTrapRead == DATASET_TRAP_RECORD)
    {
        pu8Did[2] = (TUint8)m_tTrapStatus.eTrapType;
        pu8Did[3] = (TUint8)m_tTrapStatus.eTrapOrigin;
        pu8Did[4] = m_tTrapStatus.u8Core;
        pu8Did[5] = m_tTrapInfo.u8Tcn;
        pu8Did[6] = m_tTrapInfo.u8Tin;
        pu8Did[7] = (TUint8)m_tTrapInfo.eTtcTrap;
        vDatasetTrapPutU32(&pu8Did[8], m_tTrapInfo.u32AddrOfAccess);
        vDatasetTrapPutU32(&pu8Did[12], m_tTrapInfo.uDstr.u32UnsignedAccess);
        vDatasetTrapPutU32(&pu8Did[16], m_tTrapInfo.uDatr.u32UnsignedAccess);
    }
    else
#endif
    {
        (TVoid)memset(&pu8Did[2], 0, 18U);
    }
}

/**
 * @brief Publie l'annonce locale et l'acquittement de la derniere annonce d'App02.
 * @details N'ecrit que les deux champs U8 de cycle de vie, jamais l'autorisation : pendant
 *          l'attente du Shutdown, App02 lit toujours l'ancienne autorisation avec l'annonce.
 * @pre Appele exclusivement par App01, proprietaire de RamSharedParameters.
 */
static TVoid vDatasetPublishLifecycle(TVoid)
{
    gDb_tRamSharedParameters.u8DatasetLifecycleRequest = (TUint8)eDatasetLifecyclePublished(&m_tLife);
    gDb_tRamSharedParameters.u8DatasetLifecycleAck = (TUint8)m_tLife.ePeerHandled;
}

/**
 * @brief Publie l'identite candidate ou confirme la calibration effectivement chargee.
 * @param[in] boCandidate TRUE uniquement apres validation du bloc App01.
 * @param[in] boApplied TRUE uniquement apres reprise ou sauvegarde locale confirmee.
 * @details Les champs de cycle de vie sont ecrits en premier et independamment : un
 *          changement d'annonce ne retire jamais l'autorisation, meme transitoirement.
 * @pre Appele exclusivement par App01, proprietaire de RamSharedParameters.
 */
static TVoid vDatasetPublish(TBoolean boCandidate, TBoolean boApplied)
{
    const TUint32 u32Revision = (boCandidate == TRUE) ? m_tDataset.tBlock.u32Revision : 0U;
    const TUint32 u32Half = DATASET_PAIR_SIZE / 2U;

    vDatasetPublishLifecycle();
    if ((gDb_tRamSharedParameters.u32DatasetVersion == u32Revision)
        && (gDb_tRamSharedParameters.boDatasetValid == boApplied))
    {
        return;
    }

    // Retirer d'abord l'autorisation pendant la mise a jour de la publication.
    gDb_tRamSharedParameters.boDatasetValid = FALSE;
    gDb_tRamSharedParameters.u32DatasetVersion = 0U;
    if (boCandidate == TRUE)
    {
        // La revision non nulle autorise App02 a lire son bloc, sans demarrer son metier.
        (TVoid)memcpy(gDb_tRamSharedParameters.au8DatasetPairSHA256_1, m_tDataset.tBlock.au8Pair, u32Half);
        (TVoid)memcpy(gDb_tRamSharedParameters.au8DatasetPairSHA256_2, &m_tDataset.tBlock.au8Pair[u32Half], u32Half);
        gDb_tRamSharedParameters.u32DatasetVersion = u32Revision;
    }
    else
    {
        // Une publication retiree ne porte plus d'identite de paire exploitable.
        (TVoid)memset(gDb_tRamSharedParameters.au8DatasetPairSHA256_1, 0, u32Half);
        (TVoid)memset(gDb_tRamSharedParameters.au8DatasetPairSHA256_2, 0, u32Half);
    }
    gDb_tRamSharedParameters.boDatasetValid = boApplied;
}

/** @details Retire immediatement l'autorisation metier et la candidature publiee. */
TVoid vDatasetAppInvalidate(TVoid)
{
    m_boIntegrityLost = TRUE;
    m_boReady = FALSE;
    m_tDataset.boReady = FALSE;
    gDb_tRamReturnValues.boIntFlashParamCopied = FALSE;
    vDatasetPublish(FALSE, FALSE);
}

/**
 * @details Alloue une seule fois le TON d'acquittement : le Soft Reset MATCH rappelle
 *          StartUp sans liberer les objets SigDelay deja crees.
 */
ERetVal eDatasetAppStartUp(TVoid)
{
    // Le TON doit exister avant le premier Shutdown ; le premier resultat est conserve.
    return eDatasetLifecycleCreate(&m_tLife, "DstLifeApp01");
}

/**
 * @details Lit le bloc App01 seulement si aucun verrou local de trap n'est actif.
 */
TVoid vDatasetAppInit(TVoid)
{
    // Un acquittement recu pendant l'arret autorise le retrait de l'annonce a cet AppInit.
    // Une annonce encore non acquittee reste publiee jusqu'a l'acquittement en Run.
    vDatasetLifecycleInit(&m_tLife);
    vDatasetPublish(FALSE, FALSE);
    (TVoid)memset(&m_tDataset, 0, sizeof(m_tDataset));
    m_tSync.pvList = &gDbSync_tRamDatasetStatusApp02;
    m_tSync.boRequested = FALSE;
    m_boSyncConfigured = (eCoreDbSyncModeSet(m_tSync.pvList, DB_SYNC_MANUAL) == R_OKAY) ? TRUE : FALSE;

    // Le verrou de perte en Run reste en RAM pendant un Soft Reset ou un Fast T15.
    m_u16Age = 0U;
    m_u8PeerStatus = (TUint8)DATASET_UNCHECKED;
    m_ePeerSync = DATASET_SYNC_WAIT;
    m_boPeerMatched = FALSE;
    m_boPeerReady = FALSE;
    m_boReturnTimeout = FALSE;
    m_boReturnInvalid = FALSE;
    m_boReady = FALSE;
    if ((m_u8TrapLock & DATASET_TRAP_LOCK_FDS0) != 0U)
    {
        // FDS0 a deja provoque un trap ECC : toute relecture reproduirait le reset.
        // L'erreur de lecture interdit le candidat, le chargement NvMem et le metier.
        m_tDataset.pctCfg = &g_ctDatasetCfg;
        m_tDataset.eStatus = DATASET_READ_ERROR;
        m_tDataset.eReadResult = R_RD_WR;
    }
    else
    {
        vDatasetInit(&m_tDataset, &g_ctDatasetCfg);
    }
    gDb_tRamReturnValues.i16RetValReadParameters = (TInt16)m_tDataset.eReadResult;
    gDb_tRamReturnValues.u16IndexParamValueInvalid = m_tDataset.u16InvalidRow;
    gDb_tRamReturnValues.boIntFlashParamCopied = FALSE;
}

/**
 * @brief Releve une confirmation fraiche de la paire ou retire une confirmation expiree.
 * @param[in] boShutdown TRUE lorsqu'il est appele pendant l'attente du Shutdown.
 * @details Une copie fraiche fait aussi avancer l'echange de cycle de vie. La cloture
 *          d'un echange WARM_RESET (acquittement App02 revenu a NONE) prouve qu'App02 a
 *          redemarre apres sa commande d'arret : le verrou local est alors efface et la
 *          paire est entierement revalidee. Une annonce d'App02 rend sa publication
 *          inexploitable sans armer le verrou.
 * @pre Appele une fois par cycle de la tache App01.
 */
static TVoid vDatasetReceive(TBoolean boShutdown)
{
    const ERetVal eResult = (m_boSyncConfigured == TRUE) ? eDatasetSync(&m_tSync) : R_CONFIG;
    EDatasetExchangeStep eStepBefore;
    const TUint16 u16MaxCalls = u16DatasetCallsForMs(DATASET_RETURN_TIMEOUT_MS);

    // Une demande en cours conserve le dernier resultat seulement pendant le delai prevu.
    if (m_u16Age < u16MaxCalls)
    {
        ++m_u16Age;
    }
    if ((eResult != R_BUSY) && (eResult != R_OKAY))
    {
        m_boReturnInvalid = TRUE;
        m_u16Age = u16MaxCalls;
    }
    if (eResult == R_OKAY)
    {
        // Les champs ne sont lus qu'apres la fin d'une copie MATCH effectivement nouvelle.
        m_u16Age = 0U;
        m_boReturnTimeout = FALSE;
        m_boReturnInvalid = FALSE;
        eStepBefore = m_tLife.eStep;
        (TVoid)boDatasetLifecycleTrack(&m_tLife, gDbSync_tRamDatasetStatusApp02.u8DatasetLifecycleRequest,
            gDbSync_tRamDatasetStatusApp02.u8DatasetLifecycleAck, boShutdown);
        if ((eStepBefore == DATASET_EXCHANGE_CLOSING) && (m_tLife.eStep == DATASET_EXCHANGE_IDLE)
            && (m_tLife.eRequest == DATASET_LIFECYCLE_WARM_RESET))
        {
            // Redemarrage coordonne complet : seule cette cloture rearme le controle de paire.
            m_boRevoked = FALSE;
        }
        m_u8PeerStatus = gDbSync_tRamDatasetStatusApp02.u8DatasetStatus;
        m_ePeerSync = (gDbSync_tRamDatasetStatusApp02.u8DatasetSyncState <= (TUint8)DATASET_SYNC_VERSION)
            ? (EDatasetSyncState)gDbSync_tRamDatasetStatusApp02.u8DatasetSyncState : DATASET_SYNC_INVALID;
        // Une annonce d'App02 en cours interdit d'exploiter sa publication.
        m_boPeerMatched = ((m_tLife.ePeerHandled == DATASET_LIFECYCLE_NONE)
            && (m_u8PeerStatus == (TUint8)DATASET_VALID)
            && (m_ePeerSync == DATASET_SYNC_OK)
            && (boDatasetMatches(&m_tDataset.tBlock, gDbSync_tRamDatasetStatusApp02.u32DatasetVersion,
                gDbSync_tRamDatasetStatusApp02.au8DatasetPairSHA256_1,
                gDbSync_tRamDatasetStatusApp02.au8DatasetPairSHA256_2) == TRUE)) ? TRUE : FALSE;
        // La confirmation candidate ouvre le chargement NvMem. Le bit valide ouvre le metier.
        m_boPeerReady = ((m_boPeerMatched == TRUE)
            && (gDbSync_tRamDatasetStatusApp02.boDatasetValid == TRUE)) ? TRUE : FALSE;
    }
    if (m_u16Age >= u16MaxCalls)
    {
        m_boReturnTimeout = (m_boReturnInvalid == FALSE) ? TRUE : FALSE;
        m_boPeerMatched = FALSE;
        m_boPeerReady = FALSE;
    }
}



/**
 * @details Publie l'acceptation maitre, puis attend la confirmation finale d'App02.
 *          Un echange de cycle de vie non clos interdit toute nouvelle autorisation.
 */
/** Report current Dataset states through native MATCH ERR objects. */
static TVoid vDatasetReport(TVoid)
{
    const TUint8 eLocal = (TUint8)m_tDataset.eStatus;
    const TUint8 ePeer = ((m_u8TrapLock & DATASET_TRAP_LOCK_FDS1) != 0U)
        ? (TUint8)DATASET_READ_ERROR : m_u8PeerStatus;
    vBloErrSetInpBit(&gErr_tDST_InvalidApp01Err, DM_APP01_DST_MISSING,
        (eLocal == (TUint8)DATASET_MISSING) ? TRUE : FALSE);
    vBloErrSetInpBit(&gErr_tDST_InvalidApp01Err, DM_APP01_DST_READ,
        (eLocal == (TUint8)DATASET_READ_ERROR) ? TRUE : FALSE);
    vBloErrSetInpBit(&gErr_tDST_InvalidApp01Err, DM_APP01_DST_CRC,
        (eLocal == (TUint8)DATASET_CRC_ERROR) ? TRUE : FALSE);
    vBloErrSetInpBit(&gErr_tDST_InvalidApp01Err, DM_APP01_DST_COMPAT,
        (eLocal == (TUint8)DATASET_COMPAT_ERROR) ? TRUE : FALSE);
    vBloErrSetInpBit(&gErr_tDST_InvalidApp01Err, DM_APP01_DST_RANGE,
        (eLocal == (TUint8)DATASET_RANGE_ERROR) ? TRUE : FALSE);
    vBloErrSetInpBit(&gErr_tDST_InvalidApp01Err, DM_APP01_DST_STORE,
        (eLocal == (TUint8)DATASET_STORE_ERROR) ? TRUE : FALSE);
    vBloErrSetInpBit(&gErr_tDST_Bank1_InvalidApp02Err, DM_APP02_DST_MISSING,
        (ePeer == (TUint8)DATASET_MISSING) ? TRUE : FALSE);
    vBloErrSetInpBit(&gErr_tDST_Bank1_InvalidApp02Err, DM_APP02_DST_READ,
        (ePeer == (TUint8)DATASET_READ_ERROR) ? TRUE : FALSE);
    vBloErrSetInpBit(&gErr_tDST_Bank1_InvalidApp02Err, DM_APP02_DST_CRC,
        (ePeer == (TUint8)DATASET_CRC_ERROR) ? TRUE : FALSE);
    vBloErrSetInpBit(&gErr_tDST_Bank1_InvalidApp02Err, DM_APP02_DST_COMPAT,
        (ePeer == (TUint8)DATASET_COMPAT_ERROR) ? TRUE : FALSE);
    vBloErrSetInpBit(&gErr_tDST_Bank1_InvalidApp02Err, DM_APP02_DST_RANGE,
        (ePeer == (TUint8)DATASET_RANGE_ERROR) ? TRUE : FALSE);
    vBloErrSetInpBit(&gErr_tDST_Bank1_InvalidApp02Err, DM_APP02_DST_STORE,
        (ePeer == (TUint8)DATASET_STORE_ERROR) ? TRUE : FALSE);
    vBloErrSetInpBit(&gErr_tDST_Bank2_InvalidApp02Err, DM_APP02_DST_SYNC_TIMEOUT,
        ((m_boReturnTimeout == TRUE) || (m_ePeerSync == DATASET_SYNC_TIMEOUT)) ? TRUE : FALSE);
    vBloErrSetInpBit(&gErr_tDST_Bank2_InvalidApp02Err, DM_APP02_DST_SYNC_INVALID,
        ((m_boReturnInvalid == TRUE) || (m_ePeerSync == DATASET_SYNC_INVALID) || (m_boRevoked == TRUE)) ? TRUE : FALSE);
    vBloErrSetInpBit(&gErr_tDST_Bank2_InvalidApp02Err, DM_APP02_DST_SYNC_VERSION,
        (m_ePeerSync == DATASET_SYNC_VERSION) ? TRUE : FALSE);
    vBloErrSetInpBit(&gErr_tSYS_TrapApp01Err, DM_APP01_TRAP_DETECTED,
        ((m_u8TrapLock & DATASET_TRAP_LOCK_FDS0) != 0U) ? TRUE : FALSE);
    vBloErrSetInpBit(&gErr_tSYS_TrapApp01Err, DM_APP02_TRAP_DETECTED,
        ((m_u8TrapLock & DATASET_TRAP_LOCK_FDS1) != 0U) ? TRUE : FALSE);
    (TVoid)eBloErr(&gErr_tDST_InvalidApp01Err);
    (TVoid)eBloErr(&gErr_tDST_Bank1_InvalidApp02Err);
    (TVoid)eBloErr(&gErr_tDST_Bank2_InvalidApp02Err);
    (TVoid)eBloErr(&gErr_tSYS_TrapApp01Err);
    vDatasetTrapPublish();
}

TVoid vDatasetAppRun(TVoid)
{
    const TBoolean boWasReady = m_boReady;
    TBoolean boCandidate;

    // Etat distant d'App02 lu avant toute decision locale.
    vDatasetReceive(FALSE);
    // Seule une paire lue et valide des deux cotes peut commencer a modifier la NvMem.
    // FDS1 verrouillee : aucune revision publiee, App02 ne lit donc jamais son bloc.
    boCandidate = ((m_tDataset.eStatus == DATASET_VALID)
        && (m_boRevoked != TRUE) && (m_boIntegrityLost != TRUE) && (m_boSyncConfigured == TRUE)
        && ((m_u8TrapLock & DATASET_TRAP_LOCK_FDS1) == 0U)
        && (m_tLife.eStep == DATASET_EXCHANGE_IDLE)) ? TRUE : FALSE;
    if ((boCandidate == TRUE) && (m_boPeerMatched == TRUE))
    {
        // Chargement uniquement apres accord des deux revisions ; un echec retire la candidature.
        (TVoid)eDatasetLoadParameters(&m_tDataset);
        boCandidate = (m_tDataset.eStatus == DATASET_VALID) ? TRUE : FALSE;
    }

    // La confirmation finale de chaque tache inclut ses valeurs pretes a etre utilisees.
    m_boReady = ((boCandidate == TRUE) && (m_boPeerReady == TRUE)
        && (m_tDataset.boReady == TRUE)) ? TRUE : FALSE;
    // Seule une annonce d'App02 deja prise en compte exempte la perte du verrou.
    if (boDatasetLossLatched(boWasReady, m_boReady,
        (m_tLife.ePeerHandled != DATASET_LIFECYCLE_NONE) ? TRUE : FALSE) == TRUE)
    {
        m_boRevoked = TRUE;
        boCandidate = FALSE;
    }
    // Publication vers App02 et retour de calibration PDT.
    vDatasetPublish(boCandidate,
        ((boCandidate == TRUE) && (m_tDataset.boReady == TRUE)) ? TRUE : FALSE);
    gDb_tRamReturnValues.boIntFlashParamCopied = m_tDataset.boReady;
    vDatasetReport();
}

/**
 * @details Annonce SHUTDOWN (arret K15) ou WARM_RESET ($11 $03 accepte) sans retirer
 *          l'autorisation, recoit et acquitte les annonces d'App02 a chaque rappel pour
 *          eviter tout interblocage, puis retire l'autorisation apres l'acquittement ou
 *          le delai maximal. MATCH n'impose aucune limite a eAppShutDown : le TON SigDelay
 *          et la butee DATASET_LIFECYCLE_MAX_CALLS bornent l'attente. Aucun arret
 *          commande supplementaire n'est demande : MATCH reste maitre du cycle K15.
 */
ERetVal eDatasetAppShutDown(TVoid)
{
    // Un $11 $03 accepte demande le redemarrage d'App02. Sinon l'arret est natif K15.
    const EDatasetLifecycle eRequest = (boUdsMngtWarmResetRequested() == TRUE)
        ? DATASET_LIFECYCLE_WARM_RESET : DATASET_LIFECYCLE_SHUTDOWN;

    // Le code metier local s'arrete des le premier appel de la phase d'arret.
    m_boReady = FALSE;
    if (boDatasetLifecycleOpen(&m_tLife, eRequest, gDb_tRamSharedParameters.boDatasetValid) == TRUE)
    {
        // Publier seulement l'annonce : l'autorisation inchangee ne peut pas etre lue
        // par App02 comme une perte, quel que soit l'ordre de copie des champs.
        vDatasetPublishLifecycle();
        vDatasetReceive(TRUE);
        // Acquitter aussitot une annonce d'App02 relevee dans cette copie.
        vDatasetPublishLifecycle();
        if (eDatasetLifecycleWait(&m_tLife) == R_BUSY)
        {
            return R_BUSY;
        }
    }
    // Retirer l'autorisation. Apres expiration, App02 non reactive peut armer son verrou.
    vDatasetPublish(FALSE, FALSE);
    return R_OKAY;
}


/** @details Retourne le droit d'utiliser la calibration pour le cycle courant d'App01. */
TBoolean boDatasetAppReady(TVoid)
{
    return m_boReady;
}

/** @details Reject a new reset until the preceding lifecycle exchange is closed. */
TBoolean boDatasetAppWarmResetAllowed(TVoid)
{
    return (m_tLife.eStep == DATASET_EXCHANGE_IDLE) ? TRUE : FALSE;
}
