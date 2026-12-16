/**
 * @file     DatasetApp.c
 * @brief    Validation et acquittement du bloc Dataset d'App02.
 * @details  App02 acquitte dans RamDatasetStatusApp02.u8DatasetLifecycleAck la derniere
 *           annonce de cycle de vie d'App01 (RamSharedParameters.u8DatasetLifecycleRequest).
 *           Une annonce rend la publication d'App01 inexploitable sans armer le verrou de
 *           perte. Seul WARM_RESET ($11 $03 accepte par App01), recu en Run, declenche la
 *           sequence native vCoreShutDownByCommand() ; SHUTDOWN laisse MATCH maitre du
 *           cycle K15. Symetriquement, App02 annonce SHUTDOWN avant de retirer sa propre
 *           autorisation, pour qu'App01 encore en Run n'arme pas son verrou.
 */

/* INCLUDES ======================================================================================== */
#include "Dataset.h"
#include "DatasetProject.h"
#include <App_Db.h>
#include <App_Db_Acc.h>
#include <ItfCore.h>
#include <string.h>

/* LOCAL DEFINES =================================================================================== */
enum { DATASET_FORWARD_TIMEOUT_MS = 1000 };  //!< Budget existant d'appels programmes d'App02.

/* LOCAL VARIABLE DEFINITIONS ===================================================================== */
static TDataset m_tDataset;
static TDatasetSync m_tSync;
static EDatasetSyncState m_eSyncState;
static TUint16 m_u16Age;
static TBoolean m_boSyncConfigured;
static TBoolean m_boOwnerApplied;
static TBoolean m_boReady;
static TBoolean m_boRestartRequested;  //!< Nouveau WARM_RESET recu en Run pendant ce cycle.
// Les variables suivantes survivent au Soft Reset et au Fast T15 MATCH (RAM conservee).
static TBoolean m_boRevoked;           //!< Verrou de perte accidentelle en Run.
static TBoolean m_boIntegrityLost;     //!< Echec de la restauration de la calibration RAM.
static TDatasetLifecycle m_tLife;      //!< Echange de cycle de vie avec App01.

/* SOURCE CODE ===================================================================================== */

/**
 * @brief Publie l'annonce locale et l'acquittement de la derniere annonce d'App01.
 * @details N'ecrit que les deux champs U8 de cycle de vie, jamais l'autorisation.
 * @pre Appele exclusivement par App02, proprietaire de RamDatasetStatusApp02.
 */
static TVoid vDatasetPublishLifecycle(TVoid)
{
    gDb_tRamDatasetStatusApp02.u8DatasetLifecycleRequest = (TUint8)eDatasetLifecyclePublished(&m_tLife);
    gDb_tRamDatasetStatusApp02.u8DatasetLifecycleAck = (TUint8)m_tLife.ePeerHandled;
}

/**
 * @brief Envoie l'etat local et acquitte la paire uniquement lorsqu'elle correspond.
 * @details Les champs de cycle de vie sont ecrits en premier et independamment : un
 *          changement d'acquittement ne retire jamais l'autorisation, meme transitoirement.
 * @pre Appele exclusivement par App02, proprietaire de RamDatasetStatusApp02.
 */
static TVoid vDatasetPublish(TVoid)
{
    const TUint32 u32Half = DATASET_PAIR_SIZE / 2U;
    const TUint32 u32Revision = ((m_eSyncState == DATASET_SYNC_OK)
        && (m_tDataset.eStatus == DATASET_VALID)) ? m_tDataset.tBlock.u32Revision : 0U;

    vDatasetPublishLifecycle();
    // Les diagnostics restent lisibles avant que la paire autorise le calcul.
    gDb_tRamDatasetStatusApp02.u8DatasetStatus = (TUint8)m_tDataset.eStatus;
    gDb_tRamDatasetStatusApp02.u8DatasetSyncState = (TUint8)m_eSyncState;
    if ((gDb_tRamDatasetStatusApp02.u32DatasetVersion == u32Revision)
        && (gDb_tRamDatasetStatusApp02.boDatasetValid == m_boReady))
    {
        return;
    }
    gDb_tRamDatasetStatusApp02.boDatasetValid = FALSE;
    gDb_tRamDatasetStatusApp02.u32DatasetVersion = 0U;
    if (u32Revision != 0U)
    {
        // Une paire candidate permet a App01 de charger sa propre liste NvMem.
        (TVoid)memcpy(gDb_tRamDatasetStatusApp02.au8DatasetPairSHA256_1, m_tDataset.tBlock.au8Pair, u32Half);
        (TVoid)memcpy(gDb_tRamDatasetStatusApp02.au8DatasetPairSHA256_2, &m_tDataset.tBlock.au8Pair[u32Half], u32Half);
        gDb_tRamDatasetStatusApp02.u32DatasetVersion = u32Revision;
    }
    else
    {
        (TVoid)memset(gDb_tRamDatasetStatusApp02.au8DatasetPairSHA256_1, 0, u32Half);
        (TVoid)memset(gDb_tRamDatasetStatusApp02.au8DatasetPairSHA256_2, 0, u32Half);
    }
    gDb_tRamDatasetStatusApp02.boDatasetValid = m_boReady;
}

/** @details Retire immediatement l'autorisation metier et la candidature publiee. */
TVoid vDatasetAppInvalidate(TVoid)
{
    m_boIntegrityLost = TRUE;
    m_boReady = FALSE;
    m_eSyncState = DATASET_SYNC_INVALID;
    vDatasetPublish();
}

/**
 * @details Alloue une seule fois le TON d'acquittement : le Soft Reset MATCH rappelle
 *          StartUp sans liberer les objets SigDelay deja crees.
 */
ERetVal eDatasetAppStartUp(TVoid)
{
    // Le TON doit exister avant le premier Shutdown ; le premier resultat est conserve.
    return eDatasetLifecycleCreate(&m_tLife, "DstLifeApp02");
}

/** @details Configure la reception sans lire la Flash avant l'autorisation d'App01. */
TVoid vDatasetAppInit(TVoid)
{
    // ACKED devient CLOSING : l'annonce SHUTDOWN est retiree par la publication ci-dessous.
    vDatasetLifecycleInit(&m_tLife);
    (TVoid)memset(&m_tDataset, 0, sizeof(m_tDataset));
    m_tSync.pvList = &gDbSync_tRamSharedParameters;
    m_tSync.boRequested = FALSE;
    m_boSyncConfigured = (eCoreDbSyncModeSet(m_tSync.pvList, DB_SYNC_MANUAL) == R_OKAY) ? TRUE : FALSE;
    // Les verrous restent actifs tant que la RAM est conservee.
    m_eSyncState = ((m_boRevoked == TRUE) || (m_boIntegrityLost == TRUE))
        ? DATASET_SYNC_INVALID : DATASET_SYNC_WAIT;
    m_u16Age = 0U;
    m_boOwnerApplied = FALSE;
    m_boReady = FALSE;
    // ePeerHandled est conserve : seule une copie fraiche sans annonce le retire.
    m_boRestartRequested = FALSE;
    vDatasetPublish();
}

/**
 * @brief Attend une publication fraiche d'App01 puis valide le bloc local et la paire.
 * @param[in] boShutdown TRUE lorsqu'il est appele pendant l'attente du Shutdown.
 * @details Une annonce d'App01 est relevee meme si le verrou est arme. Le verrou n'est
 *          efface qu'au retrait d'un WARM_RESET deja traite : App01 a alors redemarre,
 *          App02 a execute sa commande d'arret, et la paire est entierement revalidee.
 *          En Shutdown, seul l'echange est traite : aucune lecture Flash n'est lancee.
 * @pre Appele une fois par cycle d'App02 apres l'initialisation de la copie MATCH.
 */
static TVoid vDatasetReceive(TBoolean boShutdown)
{
    ERetVal eResult;
    EDatasetLifecycle ePeerBefore;
    TBoolean boNew;
    const TUint16 u16MaxCalls = u16DatasetCallsForMs(DATASET_FORWARD_TIMEOUT_MS);

    m_boRestartRequested = FALSE;
    if (m_boSyncConfigured != TRUE)
    {
        m_eSyncState = DATASET_SYNC_INVALID;
        return;
    }

    eResult = eDatasetSync(&m_tSync);
    if (eResult == R_OKAY)
    {
        // Seule une copie terminee renouvelle l'age et peut porter une annonce d'App01.
        m_u16Age = 0U;
        ePeerBefore = m_tLife.ePeerHandled;
        boNew = boDatasetLifecycleTrack(&m_tLife, gDbSync_tRamSharedParameters.u8DatasetLifecycleRequest,
            gDbSync_tRamSharedParameters.u8DatasetLifecycleAck, boShutdown);
        if ((ePeerBefore == DATASET_LIFECYCLE_WARM_RESET)
            && (m_tLife.ePeerHandled == DATASET_LIFECYCLE_NONE))
        {
            // Redemarrage coordonne complet : seule cette cloture rearme le controle de paire.
            m_boRevoked = FALSE;
        }
        // Un SHUTDOWN, ou une annonce relevee pendant l'arret local, ne commande aucun arret.
        m_boRestartRequested = ((boNew == TRUE) && (boShutdown != TRUE)
            && (m_tLife.ePeerHandled == DATASET_LIFECYCLE_WARM_RESET)) ? TRUE : FALSE;
    }
    if (boShutdown == TRUE)
    {
        return;
    }
    if (m_boIntegrityLost == TRUE)
    {
        // Continue l'echange de cycle de vie, mais interdis tout chargement de calibration.
        m_eSyncState = DATASET_SYNC_INVALID;
        return;
    }
    if (m_boRevoked == TRUE)
    {
        // The authorization stays revoked. The project selects its existing DTC policy.
#if DATASET_RETAIN_PEER_SYNC_CAUSE
        if ((m_eSyncState != DATASET_SYNC_TIMEOUT) && (m_eSyncState != DATASET_SYNC_VERSION))
#endif
        {
            m_eSyncState = DATASET_SYNC_INVALID;
        }
        return;
    }
    if (eResult != R_OKAY)
    {
        // Seule une copie terminee renouvelle l'age de la publication distante.
        if (m_u16Age < u16MaxCalls)
        {
            ++m_u16Age;
        }
        if (eResult != R_BUSY)
        {
            m_eSyncState = DATASET_SYNC_INVALID;
        }
        else if (m_u16Age >= u16MaxCalls)
        {
            m_eSyncState = DATASET_SYNC_TIMEOUT;
        }
        return;
    }
    if (m_tLife.ePeerHandled != DATASET_LIFECYCLE_NONE)
    {
        // App01 s'arrete ou redemarre : sa publication reste inexploitable jusqu'au retrait.
        m_eSyncState = DATASET_SYNC_WAIT;
        m_boOwnerApplied = FALSE;
        return;
    }
    if (gDbSync_tRamSharedParameters.u32DatasetVersion == 0U)
    {
        // La revision zero signifie que le bloc App01 ne permet pas de continuer.
        m_eSyncState = (m_boReady == TRUE) ? DATASET_SYNC_INVALID : DATASET_SYNC_WAIT;
        m_boOwnerApplied = FALSE;
        return;
    }
    if (m_tDataset.eStatus == DATASET_UNCHECKED)
    {
        // Une identite candidate non nulle atteste la validation locale dans App01.
        vDatasetInit(&m_tDataset, &g_ctDatasetCfg);
    }
    if (m_tDataset.eStatus != DATASET_VALID)
    {
        m_eSyncState = DATASET_SYNC_WAIT;
        m_boOwnerApplied = FALSE;
        return;
    }

    // L'identite complete doit correspondre. Le bit separe confirme le chargement d'App01.
    m_eSyncState = (boDatasetMatches(&m_tDataset.tBlock, gDbSync_tRamSharedParameters.u32DatasetVersion,
        gDbSync_tRamSharedParameters.au8DatasetPairSHA256_1,
        gDbSync_tRamSharedParameters.au8DatasetPairSHA256_2) == TRUE)
        ? DATASET_SYNC_OK : DATASET_SYNC_VERSION;
    m_boOwnerApplied = gDbSync_tRamSharedParameters.boDatasetValid;
}

/**
 * @details Attend le chargement App01, applique la liste App02, puis confirme l'autorisation.
 *          Une annonce d'App01 retire l'autorisation sans armer le verrou. Un nouveau
 *          WARM_RESET publie d'abord l'acquittement puis demande une seule fois l'arret
 *          natif MATCH d'App02. Un echange local non clos interdit toute autorisation.
 */
TVoid vDatasetAppRun(TVoid)
{
    const TBoolean boWasReady = m_boReady;
    ERetVal eLoad = R_BUSY;

    vDatasetReceive(FALSE);
    if ((m_eSyncState == DATASET_SYNC_OK) && (m_boOwnerApplied == TRUE)
        && (m_tLife.eStep == DATASET_EXCHANGE_IDLE))
    {
        // La paire identique est connue et App01 confirme ses valeurs NvMem.
        eLoad = eDatasetLoadParameters(&m_tDataset);
    }
    m_boReady = (eLoad == R_OKAY) ? TRUE : FALSE;
    // Seule une annonce d'App01 deja prise en compte exempte la perte du verrou.
    if (boDatasetLossLatched(boWasReady, m_boReady,
        (m_tLife.ePeerHandled != DATASET_LIFECYCLE_NONE) ? TRUE : FALSE) == TRUE)
    {
        // Ne pas reprendre le traitement a la suite d'un simple retour de publication.
        m_boRevoked = TRUE;
        // Preserve the native project reporting of the cycle that revoked authorization.
#if DATASET_RETAIN_PEER_SYNC_CAUSE
        if ((m_eSyncState != DATASET_SYNC_TIMEOUT) && (m_eSyncState != DATASET_SYNC_VERSION))
#endif
        {
            m_eSyncState = DATASET_SYNC_INVALID;
        }
    }
    vDatasetPublish();
    if (m_boRestartRequested == TRUE)
    {
        /* Redemarrage coordonne : l'acquittement vient d'etre publie. K15 reste actif,
         * donc MATCH execute eAppShutDown (fin des stockages NvMem acceptes, listes DB,
         * erreurs) puis un Soft Reset d'App02 en vAppSafetyInit. Aucun reset ECU ni BSP. */
        vCoreShutDownByCommand();
    }
}

/**
 * @details Annonce SHUTDOWN sans retirer l'autorisation si App01 peut encore l'exploiter,
 *          recoit et acquitte les annonces d'App01 a chaque rappel, puis retire
 *          l'autorisation apres l'acquittement ou le delai maximal borne. Un arret
 *          commande par WARM_RESET n'attend pas : l'autorisation est deja retiree.
 */
ERetVal eDatasetAppShutDown(TVoid)
{
    // Le code metier local s'arrete des le premier appel de la phase d'arret.
    m_boReady = FALSE;
    if (boDatasetLifecycleOpen(&m_tLife, DATASET_LIFECYCLE_SHUTDOWN,
        gDb_tRamDatasetStatusApp02.boDatasetValid) == TRUE)
    {
        // Publier seulement l'annonce, puis acquitter une annonce d'App01 de la meme copie.
        vDatasetPublishLifecycle();
        vDatasetReceive(TRUE);
        vDatasetPublishLifecycle();
        if (eDatasetLifecycleWait(&m_tLife) == R_BUSY)
        {
            return R_BUSY;
        }
    }
    // Retirer l'autorisation. Apres expiration, App01 non reactive peut armer son verrou.
    m_eSyncState = (m_boIntegrityLost == TRUE) ? DATASET_SYNC_INVALID : DATASET_SYNC_WAIT;
    vDatasetPublish();
    return R_OKAY;
}

/** @details Retourne le droit d'utiliser la calibration pour le cycle courant d'App02. */
TBoolean boDatasetAppReady(TVoid)
{
    return m_boReady;
}
