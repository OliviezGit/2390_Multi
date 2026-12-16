/**
 * @file     ReadParametersIntFlash.c
 * @brief    Validate and decode typed values from the local calibration block.
 * @details  The owning task controls flash acquisition and NvMem storage.
 */

/* INCLUDES ======================================================================================== */
#include "ReadParametersIntFlash.h"
#include <string.h>

/* LOCAL DEFINES =================================================================================== */
enum
{
    DATASET_FORMAT_VERSION = 2,
    DATASET_CRC_SIZE = 4, //!< Prefix immediately before the BMSD magic.
    DATASET_FORMAT_OFFSET = 8,
    DATASET_OWNER_OFFSET = 12,
    DATASET_COUNT_OFFSET = 16,
    DATASET_REVISION_OFFSET = 20,
    DATASET_SCHEMA_OFFSET = 24,
    DATASET_PAIR_OFFSET = 56,
    DATASET_COMPATIBILITY_OFFSET = 88
};

/* SOURCE CODE ===================================================================================== */

/**
 * @brief Lit un entier U32 au format little endian.
 * @param[in] pcu8Data Quatre octets accessibles, a un alignement quelconque.
 * @return Entier non signe decode.
 */
static TUint32 u32ReadDatasetLe(const TUint8 *pcu8Data)
{
    // Construire la valeur explicitement pour eviter tout acces U32 non aligne.
    return (TUint32)pcu8Data[0] | ((TUint32)pcu8Data[1] << 8U)
        | ((TUint32)pcu8Data[2] << 16U) | ((TUint32)pcu8Data[3] << 24U);
}

/**
 * @brief Calcule le CRC-32/ISO-HDLC du bloc, hors champ CRC.
 * @param[in] pcu8Block Bloc lisible de DATASET_BLOCK_SIZE octets.
 * @return CRC defini par le format BMSD et le generateur du DST.
 */
static TUint32 u32DatasetBlockCrc(const TUint8 *pcu8Block)
{
    TUint32 u32Crc = 0xFFFFFFFFUL;
    TUint32 u32Index;
    TUint8 u8Bit;

    // Le CRC couvre l'en-tete, les slots et le remplissage de la fenetre utile.
    for (u32Index = DATASET_CRC_SIZE; u32Index < DATASET_BLOCK_SIZE; ++u32Index)
    {
        u32Crc ^= (TUint32)pcu8Block[u32Index];
        for (u8Bit = 0U; u8Bit < 8U; ++u8Bit)
        {
            // Le polynome reflechi est applique lorsque le bit sortant vaut un.
            if ((u32Crc & 1U) != 0U)
            {
                u32Crc = (u32Crc >> 1U) ^ 0xEDB88320UL;
            }
            else
            {
                u32Crc >>= 1U;
            }
        }
    }

    // Le XOR final conserve le contrat exact du CRC sur les 32 bits.
    return u32Crc ^ 0xFFFFFFFFUL;
}

/**
 * @brief Classe les deux representations uniformes d'un bloc absent lisible.
 * @param[in] pcu8Block Bloc lisible complet.
 * @return TRUE si les octets sont tous a zero ou tous a 0xFF.
 */
static TBoolean boDatasetBlockEmpty(const TUint8 *pcu8Block)
{
    const TUint8 u8First = pcu8Block[0];
    TUint32 u32Index;

    // La lecture d'une Flash effacee reste du ressort de l'acquisition.
    if ((u8First != 0U) && (u8First != 0xFFU))
    {
        return FALSE;
    }

    // Pour un bloc normal, le premier octet different termine le controle.
    for (u32Index = 1U; u32Index < DATASET_BLOCK_SIZE; ++u32Index)
    {
        if (pcu8Block[u32Index] != u8First)
        {
            return FALSE;
        }
    }
    return TRUE;
}

/**
 * @brief Return the native size of a scalar stored in a calibration slot.
 * @param[in] eType MATCH database type of a scalar or array element.
 * @return Byte size of a supported type, or zero for an unsupported database type.
 */
static TUint8 u8DatasetValueSize(EVarTyp eType)
{
    switch (eType)
    {
        // Boolean, bit fields and characters occupy one byte in a MATCH database list.
        case TBOOLEAN: case TBIT2: case TBIT3: case TBIT4: case TBIT5: case TBIT6: case TBIT7:
        case TCHAR: case TINT8: case TUINT8:
            return (TUint8)sizeof(TUint8);
        case TINT16: case TUINT16:
            return (TUint8)sizeof(TUint16);
        case TINT32: case TUINT32: case TFLOAT32:
            return (TUint8)sizeof(TUint32);
        default:
            return 0U;
    }
}

/** @details Copy the native byte representation without aliasing the generated field. */
#if defined(COMPILER_SWITCH_TAR_HW)
static
#endif
TVoid vDatasetWriteValue(TVoid *pvDestination, EVarTyp eType, TUint32 u32Value)
{
    // Use a width-matched temporary so the numerical low bits are kept before copying.
    switch (u8DatasetValueSize(eType))
    {
        case sizeof(TUint8):
        {
            const TUint8 u8Value = (TUint8)u32Value;
            (TVoid)memcpy(pvDestination, &u8Value, sizeof(u8Value));
            break;
        }
        case sizeof(TUint16):
        {
            const TUint16 u16Value = (TUint16)u32Value;
            (TVoid)memcpy(pvDestination, &u16Value, sizeof(u16Value));
            break;
        }
        case sizeof(TUint32):
            // This also copies the exact IEEE 754 representation to a F32 field.
            (TVoid)memcpy(pvDestination, &u32Value, sizeof(u32Value));
            break;
        default:
            // No write if the declared type was not recognized.
            break;
    }
}

/**
 * @brief Convert a finite IEEE 754 word to an unsigned key in numerical order.
 * @param[in] u32Word Finite F32 representation, including signed zeros.
 * @return Sort key with identical keys for both zeros.
 */
static TUint32 u32DatasetFloatOrder(TUint32 u32Word)
{
    const TUint32 u32SignMask = 0x80000000UL;

    // Compare representations so the FPU mode cannot flush subnormal bounds or values to zero.
    if ((u32Word & 0x7FFFFFFFUL) == 0U)
    {
        return u32SignMask;
    }
    return ((u32Word & u32SignMask) != 0U) ? ~u32Word : (u32Word ^ u32SignMask);
}

/**
 * @brief Validate one F32 slot and its configured bounds.
 * @param[in] pctValue F32 metadata with IEEE 754 encoded bounds.
 * @param[in] u32Value IEEE 754 representation of the calibration value.
 * @retval R_OKAY The finite value is inside the inclusive bounds.
 * @retval R_PARAMETER A bound is nonfinite or the range is reversed.
 * @retval R_RANGE The value is nonfinite or out of range.
 */
static ERetVal eDatasetCheckFloat(const TDatasetValueCfg *pctValue, TUint32 u32Value)
{
    const TUint32 u32ExponentMask = 0x7F800000UL;
    TUint32 u32Min;
    TUint32 u32Max;
    TUint32 u32Key;

    // NaNs and infinities are invalid in both the calibration data and its configured bounds.
    if (((pctValue->u32Minimum & u32ExponentMask) == u32ExponentMask)
        || ((pctValue->u32Maximum & u32ExponentMask) == u32ExponentMask))
    {
        return R_PARAMETER;
    }
    u32Min = u32DatasetFloatOrder(pctValue->u32Minimum);
    u32Max = u32DatasetFloatOrder(pctValue->u32Maximum);
    if (u32Min > u32Max)
    {
        return R_PARAMETER;
    }
    if ((u32Value & u32ExponentMask) == u32ExponentMask)
    {
        return R_RANGE;
    }

    // Use the rounded F32 bounds emitted by the generator, including signed zeros.
    u32Key = u32DatasetFloatOrder(u32Value);
    return ((u32Key >= u32Min) && (u32Key <= u32Max)) ? R_OKAY : R_RANGE;
}

/**
 * @brief Check the representation and configured range of a typed slot.
 * @param[in] pctValue Native data type and inclusive bounds.
 * @param[in] u32Value Slot word. Signed values are extended to 32 bits.
 * @retval R_OKAY The word fits its native type and its configured range.
 * @retval R_PARAMETER Unsupported type or invalid bounds.
 * @retval R_RANGE The word is outside the configured range.
 */
static ERetVal eDatasetCheckValue(const TDatasetValueCfg *pctValue, TUint32 u32Value)
{
    TUint32 u32TypeMin = 0U;
    TUint32 u32TypeMax;
    TUint32 u32Sign = 0U;
    TUint32 u32Min;
    TUint32 u32Max;

    switch (pctValue->eType)
    {
        case TBOOLEAN: u32TypeMax = 1U; break;
        case TBIT2: u32TypeMax = 3U; break;
        case TBIT3: u32TypeMax = 7U; break;
        case TBIT4: u32TypeMax = 15U; break;
        case TBIT5: u32TypeMax = 31U; break;
        case TBIT6: u32TypeMax = 63U; break;
        case TBIT7: u32TypeMax = 127U; break;
        case TUINT8: u32TypeMax = 255U; break;
        case TUINT16: u32TypeMax = 65535U; break;
        case TUINT32: u32TypeMax = 0xFFFFFFFFUL; break;

        // Flipping the sign bit orders two's-complement words without an out-of-range C cast.
        case TCHAR:  u32TypeMin = 0xFFFFFF81UL; u32TypeMax = 127U; u32Sign = 0x80000000UL; break;
        case TINT8:  u32TypeMin = 0xFFFFFF80UL; u32TypeMax = 127U; u32Sign = 0x80000000UL; break;
        case TINT16: u32TypeMin = 0xFFFF8000UL; u32TypeMax = 32767U; u32Sign = 0x80000000UL; break;
        case TINT32: u32TypeMin = 0x80000000UL; u32TypeMax = 0x7FFFFFFFUL; u32Sign = 0x80000000UL; break;
        case TFLOAT32:
            return eDatasetCheckFloat(pctValue, u32Value);
        default:
            return R_PARAMETER;
    }

    // Reject malformed bounds before trusting them to prevent truncation on a narrower target.
    u32Min = pctValue->u32Minimum ^ u32Sign;
    u32Max = pctValue->u32Maximum ^ u32Sign;
    if ((u32Min < (u32TypeMin ^ u32Sign)) || (u32Max > (u32TypeMax ^ u32Sign)) || (u32Min > u32Max))
    {
        return R_PARAMETER;
    }
    return (((u32Value ^ u32Sign) >= u32Min) && ((u32Value ^ u32Sign) <= u32Max)) ? R_OKAY : R_RANGE;
}

/**
 * @brief Check the enum contract in addition to the native MATCH representation.
 * @details Allowed words are canonical BMSD slot words, not native enum object bytes.
 *          The mapping generator must resolve the enum in the owning application,
 *          validate its ABI separately, and include the domain in the schema.
 */
static ERetVal eDatasetCheckDiscrete(const TDatasetValueCfg *pctValue, TUint32 u32Value)
{
    TUint32 u32Index;
    TBoolean boFound = FALSE;
    ERetVal eResult;

    if (pctValue->u32NativeSize != (TUint32)u8DatasetValueSize(pctValue->eType))
    {
        return R_PARAMETER;
    }
    eResult = eDatasetCheckValue(pctValue, u32Value);

    if (eResult != R_OKAY)
    {
        return eResult;
    }
    if (pctValue->u16AllowedCount == 0U)
    {
        return ((pctValue->pcu32Allowed == NULL) && (pctValue->pfWrite == NULL)) ? R_OKAY : R_PARAMETER;
    }
    if ((pctValue->pcu32Allowed == NULL) || (pctValue->pfWrite == NULL) || (pctValue->eType == TFLOAT32))
    {
        return R_PARAMETER;
    }

    // Validate the entire declared domain, even if a matching word appears first.
    // The generator emits the intersection of PDT bounds and enum values.
    for (u32Index = 0U; u32Index < (TUint32)pctValue->u16AllowedCount; ++u32Index)
    {
        const TUint32 u32Allowed = pctValue->pcu32Allowed[u32Index];
        if (eDatasetCheckValue(pctValue, u32Allowed) != R_OKAY)
        {
            return R_PARAMETER;
        }
        if (u32Allowed == u32Value)
        {
            boFound = TRUE;
        }
    }
    return (boFound == TRUE) ? R_OKAY : R_RANGE;
}

/** @details Decode the block only after every typed value passes validation. */
ERetVal eReadParametersIntFlashDetailed(const TDatasetBlockCfg *pctCfg,
    const TUint8 *pcu8Block, TUint32 u32Length, TDatasetBlockInfo *ptInfo, TUint32 *pu32Values,
    TUint16 *pu16InvalidRow)
{
    TUint32 u32Crc;
    TUint32 u32Revision;
    TUint32 u32Index;

    if (pu16InvalidRow != NULL) { *pu16InvalidRow = 0U; }
    // Check mandatory input and output buffers before consulting the configuration.
    if ((pctCfg == NULL) || (pcu8Block == NULL) || (ptInfo == NULL) || (pu32Values == NULL))
    {
        return R_NULL_POINTER;
    }
    if ((pctCfg->pcu8Schema == NULL) || (pctCfg->pctValues == NULL))
    {
        return R_NULL_POINTER;
    }

    // Borne chaque offset de slot et impose l'identite de la tache configuree.
    if ((u32Length != DATASET_BLOCK_SIZE) || (pctCfg->u8Owner > 1U) || (pctCfg->u16Count == 0U)
        || (pctCfg->u16Count > DATASET_MAX_PARAMETERS) || (pctCfg->u32Compatibility == 0U))
    {
        return R_PARAMETER;
    }
    if (boDatasetBlockEmpty(pcu8Block) == TRUE)
    {
        return R_EMPTY;
    }

    // Ecarter une corruption avant d'interpreter les champs du format.
    u32Crc = u32ReadDatasetLe(pcu8Block);
    if (u32Crc != u32DatasetBlockCrc(pcu8Block))
    {
        return R_DB_CRC;
    }
    u32Revision = u32ReadDatasetLe(&pcu8Block[DATASET_REVISION_OFFSET]);
    if ((memcmp(&pcu8Block[DATASET_CRC_SIZE], "BMSD", 4U) != 0)
        || (u32ReadDatasetLe(&pcu8Block[DATASET_FORMAT_OFFSET]) != DATASET_FORMAT_VERSION)
        || (u32ReadDatasetLe(&pcu8Block[DATASET_OWNER_OFFSET]) != pctCfg->u8Owner)
        || (u32ReadDatasetLe(&pcu8Block[DATASET_COUNT_OFFSET]) != pctCfg->u16Count)
        || (u32Revision == 0U)
        || (memcmp(&pcu8Block[DATASET_SCHEMA_OFFSET], pctCfg->pcu8Schema, DATASET_SCHEMA_SIZE) != 0)
        || (u32ReadDatasetLe(&pcu8Block[DATASET_COMPATIBILITY_OFFSET]) != pctCfg->u32Compatibility))
    {
        return R_DB_TYPE;
    }

    // Validate every slot before changing either output, including the configured type and bounds.
    for (u32Index = 0U; u32Index < pctCfg->u16Count; ++u32Index)
    {
        const TUint32 u32Word = u32ReadDatasetLe(&pcu8Block[DATASET_HEADER_SIZE + (DATASET_SLOT_SIZE * u32Index)]);
        const ERetVal eResult = eDatasetCheckDiscrete(&pctCfg->pctValues[u32Index], u32Word);
        if (eResult != R_OKAY)
        {
            if ((eResult == R_RANGE) && (pu16InvalidRow != NULL))
            {
                *pu16InvalidRow = (TUint16)(u32Index + 2U);
            }
            return eResult;
        }
    }

    // Publish the identity with the original words, preserving F32 bits and full integer widths.
    ptInfo->u32Crc = u32Crc;
    ptInfo->u32Revision = u32Revision;
    (TVoid)memcpy(ptInfo->au8Pair, &pcu8Block[DATASET_PAIR_OFFSET], DATASET_PAIR_SIZE);
    for (u32Index = 0U; u32Index < pctCfg->u16Count; ++u32Index)
    {
        pu32Values[u32Index] = u32ReadDatasetLe(&pcu8Block[DATASET_HEADER_SIZE + (DATASET_SLOT_SIZE * u32Index)]);
    }
    return R_OKAY;
}


#if defined(COMPILER_SWITCH_TAR_PC)
/** @details Legacy callers do not require the Excel row on rejection. */
ERetVal eReadParametersIntFlash(const TDatasetBlockCfg *pctCfg,
    const TUint8 *pcu8Block, TUint32 u32Length, TDatasetBlockInfo *ptInfo, TUint32 *pu32Values)
{
    return eReadParametersIntFlashDetailed(pctCfg, pcu8Block, u32Length, ptInfo, pu32Values, NULL);
}
#endif

/** @details Width and enum domain were checked before the mapping was accepted. */
TVoid vDatasetWriteConfiguredValue(TVoid *pvDestination, const TDatasetValueCfg *pctValue, TUint32 u32Value)
{
    if (pctValue->pfWrite != NULL)
    {
        pctValue->pfWrite(pvDestination, u32Value);
    }
    else
    {
        vDatasetWriteValue(pvDestination, pctValue->eType, u32Value);
    }
}
