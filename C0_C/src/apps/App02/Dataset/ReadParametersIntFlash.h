//**************************************************************************************************
//! @file     ReadParametersIntFlash.h
//! @brief    Interface de validation d'un bloc local de calibration BMSD.
//! @details  Le lecteur traite un instantane fourni par la tache proprietaire.
//**************************************************************************************************

#ifndef READ_PARAMETERS_INT_FLASH_H
#define READ_PARAMETERS_INT_FLASH_H

/* STANDARD INCLUDES ============================================================================== */
#include <ItfCoreDb.h>

/* MODULE DEFINES ================================================================================= */
enum
{
    DATASET_BLOCK_SIZE = 4096,          //!< [octets] Taille utile d'un bloc.
    DATASET_HEADER_SIZE = 96,           //!< [bytes] Offset of the first parameter.
    DATASET_SLOT_SIZE = 4,              //!< [bytes] Encoded word per scalar or array element.
    DATASET_SCHEMA_SIZE = 32,           //!< [octets] Empreinte de schema.
    DATASET_MAX_PARAMETERS = (DATASET_BLOCK_SIZE - DATASET_HEADER_SIZE) / DATASET_SLOT_SIZE
};

// Pair and schema have equal width but independent protocol meanings.
#define DATASET_PAIR_SIZE (32U)

/* MODULE STRUCTURES ============================================================================== */
typedef TVoid (*TDatasetValueWriter)(TVoid *pvDestination, TUint32 u32Value);

typedef struct
{
    EVarTyp eType;                      //!< Native MATCH data type for one value.
    TUint32 u32Minimum;                 //!< Lower bound encoded as a slot word.
    TUint32 u32Maximum;                 //!< Upper bound encoded as a slot word.
    const TUint32 *pcu32Allowed;         //!< NULL for native range-only values; discrete enum slot words otherwise.
    TUint16 u16AllowedCount;             //!< Zero for native types; number of allowed enum words otherwise.
    TUint32 u32NativeSize;              //!< Actual generated C field size, checked before any write.
    TDatasetValueWriter pfWrite;          //!< NULL for native types; generated typed assignment for enums.
} TDatasetValueCfg;

typedef struct
{
    TUint32 u32Compatibility;           //!< Identifiant PDT attendu, non nul.
    TUint8 u8Owner;                     //!< Proprietaire, 0 pour App01 et 1 pour App02.
    TUint16 u16Count;                   //!< Nombre de slots, 1..DATASET_MAX_PARAMETERS.
    const TUint8 *pcu8Schema;           //!< Empreinte du schema sur DATASET_SCHEMA_SIZE octets.
    const TDatasetValueCfg *pctValues; //!< Native type, encoded bounds and optional discrete domain for each slot.
} TDatasetBlockCfg;

typedef struct
{
    TUint32 u32Crc;                     //!< CRC-32 du bloc valide.
    TUint32 u32Revision;                //!< Revision non nulle du fichier livre.
    TUint8 au8Pair[DATASET_PAIR_SIZE];   //!< Identite commune aux deux blocs de la livraison.
} TDatasetBlockInfo;

/* FUNCTIONS PROTOTYPES =========================================================================== */

//! @brief Valide tout le bloc avant de publier son identite et ses valeurs decodees.
//! @param[in] pctCfg Configuration attendue avec schema et bornes accessibles.
//! @param[in] pcu8Block Instantane stable des octets lus par la tache proprietaire.
//! @param[in] u32Length Taille accessible, DATASET_BLOCK_SIZE octets.
//! @param[out] ptInfo Identite validee, conservee en cas de rejet.
//! @param[out] pu32Values Validated slot words, pctCfg->u16Count entries. Preserved on rejection.
//! @retval R_OKAY Bloc accepte.
//! @retval R_NULL_POINTER Une entree ou sortie obligatoire est nulle.
//! @retval R_PARAMETER Taille, configuration ou bornes invalides.
//! @retval R_EMPTY Bloc lisible uniformement nul ou a 0xFF.
//! @retval R_DB_CRC CRC-32 incoherent.
//! @retval R_DB_TYPE En-tete incompatible avec l'application ou son schema.
//! @retval R_RANGE Une valeur est hors de sa plage PDT ou de son domaine enum.
//! @pre Les buffers d'entree et de sortie ne se chevauchent pas.
//! @note Appele pendant l'initialisation locale. Les sorties sont propres a la tache.
//! @param[out] pu16InvalidRow Optional Excel row 2..1001 on R_RANGE, zero otherwise.
extern ERetVal eReadParametersIntFlashDetailed(const TDatasetBlockCfg *pctCfg,
    const TUint8 *pcu8Block, TUint32 u32Length, TDatasetBlockInfo *ptInfo, TUint32 *pu32Values,
    TUint16 *pu16InvalidRow);

#if defined(COMPILER_SWITCH_TAR_PC)
//! @brief Validate a local Dataset block using the same contract as eReadParametersIntFlashDetailed.
//! @see eReadParametersIntFlashDetailed
extern ERetVal eReadParametersIntFlash(const TDatasetBlockCfg *pctCfg,
    const TUint8 *pcu8Block, TUint32 u32Length, TDatasetBlockInfo *ptInfo, TUint32 *pu32Values);
#endif

#if defined(COMPILER_SWITCH_TAR_PC)
//! @brief Write one validated slot word using the destination's native storage width.
//! @param[out] pvDestination Pointer to the mapped PDT scalar or array element.
//! @param[in] eType Native MATCH type checked during block validation.
//! @param[in] u32Value Validated encoded word, with IEEE 754 bits for F32.
//! @pre The mapped object has the declared native MATCH type and the word already passed validation.
//! @warning Use vDatasetWriteConfiguredValue for generated C enums.
extern TVoid vDatasetWriteValue(TVoid *pvDestination, EVarTyp eType, TUint32 u32Value);
#endif

//! @brief Write a validated slot using the generated enum writer or native byte-copy path.
//! @pre pctValue and destination are valid and the complete block passed validation.
extern TVoid vDatasetWriteConfiguredValue(TVoid *pvDestination, const TDatasetValueCfg *pctValue, TUint32 u32Value);

#endif /* READ_PARAMETERS_INT_FLASH_H */
