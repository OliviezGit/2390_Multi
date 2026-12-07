//**************************************************************************************************
//! @file ManageSwitchToBootloader.h
//! @brief App01 authorization policy for native MATCH AUTO_SA bootloader entry.
//! @note The protocol stack verifies the key and performs the configured shutdown.
//**************************************************************************************************
#ifndef MANAGESWITCHTOBOOTLOADER_H
#define MANAGESWITCHTOBOOTLOADER_H

#include <ItfTypes.h>
#include <ItfPtcUds.h>

//! @brief Check the inherited programming security level whitelist.
//! @param[in] u8Level UDS request-seed value (odd level, without suppression bit).
//! @return TRUE for Service, OEM, Integrator, Engineering and Development only.
extern TBoolean boUdsProgrammingLevelAllowed(TUint8 u8Level);

//! @brief Authorize requests that can lead to native AUTO_SA transition.
//! @param[in] boReady Complete BRBL/key/callback setup and AUTO_SA configured.
//! @param[in] u8Session Current UDS session.
//! @param[in] u16ServiceId UDS service identifier.
//! @param[in] pcu8Data Readable request bytes, NULL allowed for unrelated services.
//! @param[in] u16DataLen Request length in bytes.
//! @retval UDS_COM_PR Request may be processed by MATCH; this is not authentication.
//! @retval UDS_COM_CNC Setup is not ready for session control.
//! @retval UDS_COM_SAD Security setup or programming level not permitted.
//! @retval UDS_COM_IMLOIF Unsupported request layout in Programming Session.
//! @note For $27 in Programming Session, accepts standard one-byte seed or
//!       nine-byte send-key payload, with or without leading SID $27.
//!       Target callback layout must be confirmed on the bench.
//! @pre A non-null buffer contains at least u16DataLen readable bytes.
extern EUdsResponseCode eUdsBootloaderRequestCondition(TBoolean boReady, TUint8 u8Session,
    TUint16 u16ServiceId, const TUint8 *pcu8Data, TUint16 u16DataLen);

//! @brief Recognize an ECUReset softReset request ($11 $03) before native processing.
//! @param[in] u16ServiceId UDS service identifier.
//! @param[in] pcu8Data Readable request bytes, NULL allowed.
//! @param[in] u16DataLen Request length in bytes.
//! @retval TRUE Request is $11 with subfunction $03, with or without the
//!         suppress-positive-response bit and with or without leading SID $11.
//! @retval FALSE Any other service, subfunction or request length.
//! @note Pure classification: performs no reset and does not decide authorization.
//! @pre A non-null buffer contains at least u16DataLen readable bytes.
extern TBoolean boUdsWarmResetRequest(TUint16 u16ServiceId, const TUint8 *pcu8Data,
    TUint16 u16DataLen);
#endif
