/**
 * @file DatasetWriteValidation.inc
 * @brief Shared Dataset enum validation for the local and remote UDS write owners.
 * @details Included by each owner with its local Dataset mapping and the write limits in scope.
 */

/** @brief Compare a Motorola-ordered value with the native-width bits of the DST enum members. */
static TBoolean boDatasetWriteEnumContains(const TDatasetValueCfg *pctValue,
    const TUint8 *pcu8Data, TUint8 u8ByteCount)
{
    const TUint32 u32Mask = (TUint32)0xFFFFFFFFUL >> (8U * (DATASET_WRITE_ELEMENT_BYTES - u8ByteCount));
    TUint32 u32Word = 0U;
    TUint16 u16Member;
    TUint8 u8Byte;

    for (u8Byte = 0U; u8Byte < u8ByteCount; ++u8Byte)
    {
        u32Word = (u32Word << 8U) | (TUint32)pcu8Data[u8Byte];
    }
    for (u16Member = 0U; u16Member < pctValue->u16AllowedCount; ++u16Member)
    {
        if ((pctValue->pcu32Allowed[u16Member] & u32Mask) == u32Word)
        {
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * @brief Check the generated enum domains before writing any element of the DID.
 * @pre The caller has validated the DID dimensions, element width and request length.
 * @retval R_RANGE A requested element is outside its generated enum domain.
 * @retval R_CONFIG The generated enum description is inconsistent with the native DB.
 */
static ERetVal eDatasetWriteCheckDomains(const TDatasetCfg *pctCfg, const TVoid *pcvParameter,
    const TUint8 *pcu8Data, TUint8 u8Dim, TUint8 u8ByteCount)
{
    const TDatasetBlockCfg *pctFormat = &pctCfg->tFormat;
    TUint16 u16Slot = 0U;
    TUint16 u16Element;

    // The generated mapping stores a slot per element, starting at the native DB address.
    while ((u16Slot < pctFormat->u16Count) && (pctCfg->cppvParameters[u16Slot] != pcvParameter))
    {
        ++u16Slot;
    }
    if (u16Slot == pctFormat->u16Count)
    {
        return R_OKAY;
    }
    if (((TUint32)u16Slot + (TUint32)u8Dim) > (TUint32)pctFormat->u16Count)
    {
        return R_CONFIG;
    }
    for (u16Element = 0U; u16Element < u8Dim; ++u16Element)
    {
        const TDatasetValueCfg *pctValue = &pctFormat->pctValues[u16Slot + u16Element];
        if (pctValue->u16AllowedCount != 0U)
        {
            if ((pctValue->pcu32Allowed == NULL) || (pctValue->u32NativeSize != (TUint32)u8ByteCount))
            {
                return R_CONFIG;
            }
            if (boDatasetWriteEnumContains(pctValue, &pcu8Data[u16Element * u8ByteCount], u8ByteCount) != TRUE)
            {
                return R_RANGE;
            }
        }
    }
    return R_OKAY;
}
