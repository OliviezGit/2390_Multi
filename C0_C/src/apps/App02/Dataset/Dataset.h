//**************************************************************************************************
//! @file     Dataset.h
//! @brief    Manage the local calibration block and its NvMem parameter lists.
//**************************************************************************************************

#ifndef DATASET_H
#define DATASET_H

/* STANDARD INCLUDES ============================================================================== */
#include <ItfCoreDb.h>
#include <ItfSigDelay.h>
#include "ReadParametersIntFlash.h"
#if defined(COMPILER_SWITCH_TAR_HW)
#include <ItfCoreBoard.h>
#endif

/* MODULE DEFINES ================================================================================== */
//! Delai maximal d'attente d'un acquittement de cycle de vie pendant le Shutdown, en ms.
//! Environ 10 fois l'aller-retour estime (taches 10 ms, une liste DB synchronisee par cycle).
#define DATASET_LIFECYCLE_TIMEOUT_MS (1000UL)
//! Butee independante de SigDelay, dont l'usage en Shutdown n'est pas documente par MATCH :
//! 200 appels, soit 2 s a 10 ms. Garantit qu'aucune attente de Shutdown n'est infinie.
#define DATASET_LIFECYCLE_FALLBACK_MS (2000UL)

//! Verrou de trap : lecture du bloc App01 inhibee jusqu'au prochain demarrage C.
#define DATASET_TRAP_LOCK_FDS0 (0x01U)
//! Verrou de trap : lecture du bloc App02 inhibee jusqu'au prochain demarrage C.
#define DATASET_TRAP_LOCK_FDS1 (0x02U)
#if defined(COMPILER_SWITCH_TAR_HW)
//! En HW, valeurs prises directement dans EMatchTrapType et ETtcTrapType (ItfBoardCenTtc2xxxAll.h).
#define DATASET_TRAP_TYPE_NONE ((TUint8)TRAP_TYPE_NONE)             //!< Aucun trap enregistre.
#define DATASET_TRAP_TYPE_UNKNOWN ((TUint8)TRAP_TYPE_UNKNOWN)       //!< Trap sans information detaillee.
#define DATASET_TRAP_TTC_C4_T6_DIE ((TUint8)E_TTC_TRAP_C4_T6_DIE)   //!< Data Memory Integrity Error.
#else
//! Sur PC, l'API de trap n'existe pas : copies des valeurs MATCH V_01_04 pour les tests CUnit.
#define DATASET_TRAP_TYPE_NONE ((TUint8)0U)         //!< TRAP_TYPE_NONE.
#define DATASET_TRAP_TYPE_UNKNOWN ((TUint8)13U)     //!< TRAP_TYPE_UNKNOWN.
#define DATASET_TRAP_TTC_C4_T6_DIE ((TUint8)27U)    //!< E_TTC_TRAP_C4_T6_DIE.
#endif

/* MODULE ENUMS ==================================================================================== */
typedef enum
{
    DATASET_UNCHECKED = 0,
    DATASET_VALID,
    DATASET_MISSING,
    DATASET_READ_ERROR,
    DATASET_CRC_ERROR,
    DATASET_COMPAT_ERROR,
    DATASET_RANGE_ERROR,
    DATASET_STORE_ERROR
} EDatasetStatus;

// Shared protocol: each owner uses a subset of the states.
//lint -esym(756, EDatasetSyncState)
//lint -esym(769, EDatasetSyncState::DATASET_SYNC_TIMEOUT, EDatasetSyncState::DATASET_SYNC_INVALID, EDatasetSyncState::DATASET_SYNC_VERSION)
typedef enum
{
    DATASET_SYNC_WAIT = 0,
    DATASET_SYNC_OK,
    DATASET_SYNC_TIMEOUT,
    DATASET_SYNC_INVALID,
    DATASET_SYNC_VERSION
} EDatasetSyncState;

//! Annonce de cycle de vie publiee dans les champs PDT U8 u8DatasetLifecycleRequest/Ack.
typedef enum
{
    DATASET_LIFECYCLE_NONE = 0,         //!< Aucune annonce : un retrait de validite est une perte.
    DATASET_LIFECYCLE_SHUTDOWN = 1,     //!< Arret K15 natif MATCH : aucun arret commande du pair.
    DATASET_LIFECYCLE_WARM_RESET = 2    //!< $11 $03 accepte par App01 : le pair redemarre aussi.
} EDatasetLifecycle;

//! Etape locale de l'echange annonce/acquittement. Conservee pendant le Soft Reset et Fast T15.
typedef enum
{
    DATASET_EXCHANGE_IDLE = 0,      //!< Aucun echange : la paire peut etre validee.
    DATASET_EXCHANGE_REQUEST,       //!< Annonce publiee, acquittement du pair attendu.
    DATASET_EXCHANGE_ACKED,         //!< Acquitte en Shutdown : annonce retiree a l'AppInit suivant.
    DATASET_EXCHANGE_CLOSING        //!< Annonce retiree, retour de l'acquittement a NONE attendu.
} EDatasetExchangeStep;

//! Resultat de la lecture du trap record MATCH, publie dans l'octet 1 du DID 0xFD10.
// Trap record is owned by App01; shared header also serves App02.
//lint -esym(756, EDatasetTrapRead, TDatasetTrapRecord)
//lint -esym(769, EDatasetTrapRead::DATASET_TRAP_NOT_READ, EDatasetTrapRead::DATASET_TRAP_EMPTY, EDatasetTrapRead::DATASET_TRAP_RECORD, EDatasetTrapRead::DATASET_TRAP_READ_FAILED)
//lint -esym(755, DATASET_TRAP_LOCK_FDS0, DATASET_TRAP_LOCK_FDS1, DATASET_TRAP_TYPE_NONE, DATASET_TRAP_TYPE_UNKNOWN, DATASET_TRAP_TTC_C4_T6_DIE)
//lint -esym(759, vDatasetAppTrapCheck)
//lint -esym(757, vDatasetAppTrapCheck)
//lint -esym(768, TDatasetTrapRecord::u32Deadd, TDatasetTrapRecord::u32Dstr, TDatasetTrapRecord::u32Datr, TDatasetTrapRecord::u8Type, TDatasetTrapRecord::u8Origin, TDatasetTrapRecord::u8Core, TDatasetTrapRecord::u8Tcn, TDatasetTrapRecord::u8Tin, TDatasetTrapRecord::u8TtcTrap)
typedef enum
{
    DATASET_TRAP_NOT_READ = 0,      //!< Record pas encore lu depuis le demarrage C.
    DATASET_TRAP_EMPTY = 1,         //!< R_EMPTY : aucun trap enregistre.
    DATASET_TRAP_RECORD = 2,        //!< R_OKAY : record lu et efface par MATCH.
    DATASET_TRAP_READ_FAILED = 3    //!< Autre code de retour : record inexploitable.
} EDatasetTrapRead;

/* MODULE STRUCTURES ============================================================================== */
typedef struct
{
    TDbListRoot *ptList;            //!< Owner list saved by MATCH.
    TUint32 *pu32StoredCrc;         //!< CRC32 of the block applied to this list.
    TUint32 *pu32StoredRevision;    //!< Revision of the applied block, zero after loading defaults.
    TUint16 u16Count;               //!< Number of consecutive DST values owned by this list.
} TDatasetListCfg;

typedef struct
{
    TDatasetBlockCfg tFormat;       //!< Format and value count of the complete application block.
    TUint32 u32FlashAddress;        //!< Start address of the block in its FDS sector.
    const TDatasetListCfg *pctLists; //!< Lists in block order, with persistent identity fields.
    TUint16 u16ListCount;           //!< Number of owner lists in pctLists.
    TVoid * const *cppvParameters;  //!< Native parameter addresses in block order.
    // Reserved for the optional identification service, populated by the mapping.
    //lint -esym(768, TDatasetCfg::pcu8PartNumber, TDatasetCfg::u16PartNumberSize)
    const TUint8 *pcu8PartNumber;    //!< Configured DST part number used by DID F182 on App01.
    TUint16 u16PartNumberSize;      //!< Size of the part number in bytes, zero if absent.
} TDatasetCfg;

typedef struct
{
    const TDatasetCfg *pctCfg;
    TDatasetBlockInfo tBlock;
    TUint32 au32Values[DATASET_MAX_PARAMETERS]; //!< Validated encoded words in block order.
    EDatasetStatus eStatus;
    ERetVal eReadResult;            //!< Exact reader return, R_BUSY before reading.
    TUint16 u16InvalidRow;          //!< Excel row (2..1001), zero if no rejected slot.
    TUint16 u16StoreRequest;        //!< Number of the pending MATCH NvMem request.
    TUint16 u16ListIndex;           //!< List being applied, or list count after completion.
    TUint16 u16FirstValue;          //!< First slot of the current list in the block.
    TBoolean boMapped;              //!< The current list was populated in RAM for this request.
    TBoolean boStorePending;
    TBoolean boReady;
} TDataset;

typedef struct
{
    TVoid *pvList;                  //!< Copie MATCH locale de la liste proprietaire distante.
    TUint8 u8UpdateCount;           //!< Compteur releve avant soumission.
    TBoolean boRequested;          //!< Une seule demande native en cours.
} TDatasetSync;

//! Contexte statique de cycle de vie. Aucun champ n'est remis a zero par AppInit :
//! seule une mise sous tension complete (RAM effacee) reinitialise l'echange.
typedef struct
{
    TSigDelayAdr tTimer;            //!< TON MATCH du delai maximal d'acquittement.
    ERetVal eCreateResult;          //!< Resultat conserve de eSigDelayCreate.
    ERetVal eTimerResult;           //!< Etat du TON pour le cycle applicatif courant.
    EDatasetExchangeStep eStep;     //!< Etape de l'annonce locale.
    EDatasetLifecycle eRequest;     //!< Annonce locale, significative hors IDLE.
    EDatasetLifecycle ePeerHandled; //!< Derniere annonce du pair prise en compte, publiee en acquittement.
    TUint16 u16Calls;               //!< Appels d'attente du Shutdown courant, sature.
    TBoolean boCreateAttempted;     //!< Une seule allocation SigDelay par execution.
    TBoolean boWaitDone;            //!< Attente du Shutdown courant terminee.
} TDatasetLifecycle;

//! Copie portable du trap record MATCH (TTrapStatus et TTrapInfoType n'existent qu'en HW).
//! Les champs U8 reprennent les valeurs numeriques des enumerations MATCH sans conversion.
typedef struct
{
    TUint32 u32Deadd;               //!< TTrapInfoType.u32AddrOfAccess (registre DEADD).
    TUint32 u32Dstr;                //!< TTrapInfoType.uDstr.u32UnsignedAccess (registre DSTR).
    TUint32 u32Datr;                //!< TTrapInfoType.uDatr.u32UnsignedAccess (registre DATR).
    TUint8 u8Type;                  //!< TTrapStatus.eTrapType (EMatchTrapType).
    TUint8 u8Origin;                //!< TTrapStatus.eTrapOrigin (EMatchTrapOrigin).
    TUint8 u8Core;                  //!< TTrapStatus.u8Core : coeur ayant subi le trap.
    TUint8 u8Tcn;                   //!< TTrapInfoType.u8Tcn : classe materielle du trap.
    TUint8 u8Tin;                   //!< TTrapInfoType.u8Tin : identifiant materiel du trap.
    TUint8 u8TtcTrap;               //!< TTrapInfoType.eTtcTrap (ETtcTrapType).
} TDatasetTrapRecord;

/* GLOBAL VARIABLES DECLARATIONS ================================================================== */
extern const TDatasetCfg g_ctDatasetCfg;  //!< Mapping genere a partir de C0.dbmx, dans chaque App.

/* FUNCTIONS PROTOTYPES =========================================================================== */

//! @brief Reset the owner context, verify the list mapping and validate the local flash block.
//! @param[out] ptDataset Static context used exclusively by the owning task.
//! @param[in] pctCfg PDT mapping and local flash address kept valid for the lifetime of the context.
//! @note AppInit resets the context. NvMem stores are deferred until the pair is validated.
extern TVoid vDatasetInit(TDataset *ptDataset, const TDatasetCfg *pctCfg);

//! @brief Resume matching NvMem lists and save the remaining lists from the local DST block.
//! @param[in,out] ptDataset Initialized owner context, called once per owner task cycle.
//! @retval R_OKAY Every list has matching identity or a confirmed NvMem store.
//! @retval R_BUSY The NvMem server or the current list store is busy. Retry on the next cycle.
//! @retval R_CONFIG The block or its list mapping is invalid.
//! @retval R_RD_WR A store request was rejected or its matching completion could not be confirmed.
//! @pre The owning task has validated the local block and confirmed the pair with the other task.
extern ERetVal eDatasetLoadParameters(TDataset *ptDataset);

//! @brief Demande puis releve une actualisation de la liste MATCH distante.
//! @param[in,out] ptSync Contexte de requete local initialise avec la liste en DB_SYNC_MANUAL.
//! @retval R_OKAY Une copie distincte et terminee est disponible.
//! @retval R_BUSY Demande en attente ou sans nouvelle copie.
//! @return Les autres retours natifs MATCH sont propages.
//! @pre Un seul demandeur est autorise pour cette liste.
extern ERetVal eDatasetSync(TDatasetSync *ptSync);

//! @brief Compare la revision et tous les octets d'une paire validee.
//! @param[in] pctLocal Identite locale validee.
//! @param[in] u32Revision Revision publiee par le pair.
//! @param[in] pcu8Part1 Premiere moitie de l'empreinte distante, 16 octets.
//! @param[in] pcu8Part2 Seconde moitie de l'empreinte distante, 16 octets.
//! @return TRUE uniquement si les deux identites correspondent.
//! @pre La copie distante a termine sa synchronisation MATCH.
extern TBoolean boDatasetMatches(const TDatasetBlockInfo *pctLocal, TUint32 u32Revision,
    const TUint8 *pcu8Part1, const TUint8 *pcu8Part2);

//! @brief Prend en compte une annonce de cycle de vie lue chez le pair.
//! @param[in,out] pePeerHandled Derniere annonce prise en compte, conservee en RAM.
//! @param[in] u8Request Annonce brute lue dans une copie MATCH fraiche.
//! @retval TRUE Nouvelle annonce SHUTDOWN ou WARM_RESET a traiter une seule fois.
//! @retval FALSE Aucune annonce, annonce deja traitee, valeur hors plage ou pointeur NULL.
//! @pre Appele uniquement apres un retour R_OKAY de eDatasetSync.
//! @note NONE rearme la detection. Une valeur hors plage ne modifie rien. WARM_RESET n'est
//!       jamais retrograde en SHUTDOWN : un redemarrage deja traite ne peut pas etre perdu.


//! @brief Indique si la perte d'autorisation doit armer le verrou Dataset.
//! @param[in] boWasReady Autorisation du cycle precedent.
//! @param[in] boReady Autorisation du cycle courant.
//! @param[in] boAnnounced TRUE tant qu'une annonce de cycle de vie du pair est prise en compte.
//! @return TRUE pour toute perte non annoncee : timeout, publication invalide ou retrait.
extern TBoolean boDatasetLossLatched(TBoolean boWasReady, TBoolean boReady, TBoolean boAnnounced);

//! @brief Cree une seule fois le TON MATCH du contexte de cycle de vie pendant AppStartUp.
//! @param[in,out] ptLife Contexte statique. NULL retourne R_NULL_POINTER.
//! @param[in] pcchName Nom de l'objet SigDelay.
//! @return R_OKAY ou le premier resultat natif de eSigDelayCreate, conserve apres Soft Reset.
extern ERetVal eDatasetLifecycleCreate(TDatasetLifecycle *ptLife, const TChar *pcchName);

//! @brief Prepare le contexte au debut d'AppInit, sans perdre l'echange en cours.
//! @param[in,out] ptLife Contexte statique, ignore si NULL.
//! @details ACKED devient CLOSING : l'annonce est retiree par la publication suivante.
//!          REQUEST reste publie jusqu'a l'acquittement. Le TON et la butee sont rearmes.
extern TVoid vDatasetLifecycleInit(TDatasetLifecycle *ptLife);

//! @brief Retourne l'annonce locale a publier.
//! @param[in] pctLife Contexte, NULL retourne NONE.
//! @return eRequest pendant REQUEST et ACKED, sinon DATASET_LIFECYCLE_NONE.
extern EDatasetLifecycle eDatasetLifecyclePublished(const TDatasetLifecycle *pctLife);

//! @brief Ouvre au besoin l'annonce du Shutdown courant et indique si l'attente continue.
//! @param[in,out] ptLife Contexte statique, NULL retourne FALSE.
//! @param[in] eRequest SHUTDOWN pour un arret K15, WARM_RESET pour un $11 $03 accepte.
//! @param[in] boPublishedValid Autorisation actuellement publiee vers le pair.
//! @retval TRUE Annonce en attente d'acquittement : ne pas retirer la validite.
//! @retval FALSE Aucune attente : la validite peut etre retiree.
//! @details SHUTDOWN n'est annonce que si l'autorisation publiee est TRUE et qu'aucune
//!          annonce du pair n'est en cours : sinon le pair ne peut pas armer son verrou.
extern TBoolean boDatasetLifecycleOpen(TDatasetLifecycle *ptLife, EDatasetLifecycle eRequest,
    TBoolean boPublishedValid);

//! @brief Fait avancer l'echange d'apres une copie MATCH fraiche du pair.
//! @param[in,out] ptLife Contexte statique, NULL retourne FALSE.
//! @param[in] u8PeerRequest Annonce brute du pair.
//! @param[in] u8PeerAck Acquittement brut du pair.
//! @param[in] boShutdown TRUE si la copie est relevee pendant le Shutdown local.
//! @retval TRUE Nouvelle annonce du pair prise en compte (voir boDatasetLifecycleAccept).
//! @retval FALSE Aucune nouvelle annonce du pair.
//! @details REQUEST acquitte devient ACKED en Shutdown, CLOSING en Run. CLOSING avec un
//!          acquittement NONE devient IDLE. eRequest est conserve pour identifier l'echange clos.
//! @pre Appele uniquement apres un retour R_OKAY de eDatasetSync.
extern TBoolean boDatasetLifecycleTrack(TDatasetLifecycle *ptLife, TUint8 u8PeerRequest,
    TUint8 u8PeerAck, TBoolean boShutdown);

//! @brief Fait avancer l'attente bornee du Shutdown apres reception.
//! @param[in,out] ptLife Contexte statique, NULL retourne R_OKAY.
//! @retval R_BUSY Acquittement attendu, delai et butee non atteints.
//! @retval R_OKAY Acquittement recu, attente inutile ou delai maximal atteint.
//! @note Une erreur SigDelay n'est pas une expiration : seule la butee d'appels s'applique.
extern ERetVal eDatasetLifecycleWait(TDatasetLifecycle *ptLife);
//! @brief Convert a timeout to a bounded number of native application cycles.
extern TUint16 u16DatasetCallsForMs(TUint32 u32TimeoutMs);

//! @brief Classe le resultat d'une lecture du trap record et pose au besoin le verrou FDS.
//! @param[in] eResult Code retourne par eCoreGetEcuTrapInfo (R_OKAY, R_EMPTY ou autre).
//! @param[in] pctRecord Record converti, lu seulement si eResult vaut R_OKAY ; NULL accepte.
//! @details Un trap DIE detaille sur le CPU local verrouille App01 ; tout autre CPU
//!          verrouille prudemment App02 faute d'une affectation distante native accessible. Le verrou n'est jamais
//!          efface : seul un demarrage C (RAM effacee) le remet a zero. Le dernier resultat
//!          et le dernier record R_OKAY alimentent le DID 0xFD10.
//! @pre App01 uniquement, avant AppInit (eAppPreStart) ; non reentrante.

//! @brief Lit une fois par demarrage C le trap record MATCH (App01).
//! @details En HW, appelle eCoreGetEcuTrapInfo, qui efface le record. Sur PC, l'API
//!          n'existe pas : le resultat R_EMPTY est applique.
//! @pre Appelee uniquement depuis eAppPreStart d'App01, avant toute lecture FDS.
extern TVoid vDatasetAppTrapCheck(TVoid);
//! @brief Cree les ressources natives MATCH du controle Dataset pendant AppStartUp.
//! @return R_OKAY si les ressources sont disponibles, sinon le code MATCH inchange.
//! @note Rappelable apres un Soft Reset : l'allocation n'est tentee qu'une fois.
extern ERetVal eDatasetAppStartUp(TVoid);
//! @brief Initialise le controle Dataset de l'application proprietaire pendant AppInit.
extern TVoid vDatasetAppInit(TVoid);
//! @brief Met a jour l'autorisation, la publication locale et le diagnostic pendant AppRun.
extern TVoid vDatasetAppRun(TVoid);
//! @brief Annonce l'arret au pair puis retire l'autorisation pendant Shutdown.
//! @retval R_OKAY Publication retiree : la phase d'arret peut se poursuivre.
//! @retval R_BUSY Acquittement du pair attendu, dans un delai borne.
//! @note Rappelee par eAppShutDown tant que R_BUSY est retourne.
extern ERetVal eDatasetAppShutDown(TVoid);
//! @brief Indique si le code metier peut utiliser la calibration.
//! @return TRUE une fois les conditions de la tache proprietaire confirmees.
extern TBoolean boDatasetAppReady(TVoid);
//! @brief Indique si un nouveau $11 $03 peut ouvrir un echange de redemarrage (App01).
//! @retval FALSE Un echange de cycle de vie precedent n'est pas clos.


#endif /* DATASET_H */
