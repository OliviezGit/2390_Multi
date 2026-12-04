/**
 * \file IoDdiBrbl.h
 *
 * \brief I/O Device Data Interface (DDI) subsystem, branding block (BRBL).
 *
 * Please refer to the branding block documentation for details about all available fields and allowed values.
 *
 * Shared usage with \e IoFee.h
 * ----------------------------
 *
 * The Flash EEPROM Emulation \e IoFee is sharing its space with the branding block (BRBL): 8 KiB at the end of the
 * the DFlash are reserved for the BRBL and are not available for the FEE.
 *
 * \attention The BRBL update function #IoDdiBrblUpdate uses the same tasks as this FEE subsystem for accessing the
 *            DFlash. These subsystems should therefore not be used concurrently, since a call to a read or write
 *            function in \ref IoFee.h can cause #IoDdiBrblUpdate to fail with the error code #TT_E_SEQUENCE_ERROR.
 *
 *
 * Initialization and reading BRBL data
 * ------------------------------------
 *
 * The branding block is loaded into RAM during the initialization of the non-safety (QM) I/O Driver task. The \e Get
 * functions in this subsystem can be used to safely read the data stored in the RAM buffer at any time once the
 * I/O Driver task has been initialized.
 *
 * \attention Branding blocks are optional. If no branding block is available on the device, any of the \e Get functions
 *            will return #TT_E_SEQUENCE_ERROR; the function #IoDdiBrblExists must be used to determine whether or not
 *            a BRBL is present on the device and thus whether any of the functions from this subsystem may be used.
 *            The same holds for the update functions (see \ref io_ddi_brbl_update): It is \b not possible to create a
 *            new BRBL, it is only allowed to \b update an existing BRBL. The functions will return #TT_E_SEQUENCE_ERROR
 *            if no BRBL could be loaded on startup.
 *
 *
 * Modifying the data in the BRBL
 * ------------------------------
 * \anchor io_ddi_brbl_update
 *
 * If a BRBL is present on the device, its content can be modified using the procedure described below. If \b no BRBL
 * is present, the functions cannot be used, i.e., it is not possible to \e create a BRBL using the functions in this
 * subsystem, it is only possible to \e update an existing BRBL.
 *
 * To avoid inconsistencies and unnecessary writes to the memory area of the BRBL, the following update procedure must
 * be followed when changing the data in the BRBL:
 *
 *  1. First, all necessary changes are written to the RAM buffer of the BRBL using the \e Set functions.
 *  2. Only once all changes have been written to the buffer, the #IoDdiBrblUpdate function is called to attempt
 *     to persist the changes to the memory area of the BRBL.
 *
 * \attention Changes to the RAM buffer are also visible when calling the corresponding \e Get function, e.g., when
 *            updating the CAN parameters using #IoDdiBrblCanCfgSet, these changes will also be provided with the
 *            function #IoDdiBrblCanCfgGet even if the changes have not been persisted using #IoDdiBrblUpdate.
 *
 * \attention #IoDdiBrblUpdate uses IoFee for accessing the memory where the BRBL is stored. In order for it to
 *            succeed #IoFeeInit has to be called first.
 *
 *
 * Handing failed BRBL updates and fetching the BRBL
 * -------------------------------------------------
 * \anchor io_ddi_brbl_fetch
 *
 * In case the call to #IoDdiBrblUpdate fails, the I/O Driver will \b not reset the RAM buffer, i.e., the changes
 * performed using the \e Set functions will still be present in the RAM buffer (and therefore still retrieved when
 * using the \e Get functions).
 *
 * Calling #IoDdiBrblFetch will discard all current changes in the RAM buffer and fetches the configuration from the
 * BRBL again.
 *
 *
 * \e IoDdi is developed as a \b safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_DDI_BRBL_H_FILE
#define IO_DDI_BRBL_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtDdi.h"
#include "TtError.h"
#include "TtVersion.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Functions for reading from/the BRBL
 **********************************************************************************************************************/

/**
 * \tracehead{10473256, Specification} \sis
 * \brief Checks if a valid BRBL is present on the device.
 *
 * \param [out] exists  BRBL presence:
 *                      - #TT_TRUE:  A valid BRBL is present on the device and has been loaded into RAM on start.
 *                      - #TT_FALSE: No BRBL could be loaded on start.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed for parameter \e exists.
 * \retval #TT_E_NOT_INITIALIZED  Driver task has not been initialized.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Sends a synchronous PXROS message to read the BRBL status from the underlying driver task.
 *
 * \attention If \e exists indicates that no BRBL is present on the device, then all other functions of this
 *            subsystem will return #TT_E_SEQUENCE_ERROR since it is not possible to read from the BRBL, nor is it
 *            possible to create a BRBL (only updates to an existing BRBL are allowed).
 */
TtErrorType IoDdiBrblExists(boolean *const exists);

/**
 * \tracehead{10473258, Specification} \sis
 * \brief Retrieves the branding block version.
 *
 * \param [out] version  Branding block version information.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed for parameter \e version.
 * \retval #TT_E_NOT_INITIALIZED  Driver task has not been initialized.
 * \retval #TT_E_SEQUENCE_ERROR   No BRBL present on the device, see #IoDdiBrblExists.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Sends a synchronous PXROS message to read the BRBL version from the underlying driver task.
 */
TtErrorType IoDdiBrblVersionGet(TtVersionType *const version);

/**
 * \tracehead{10473260, Specification} \sis
 * \brief Retrieves the specified secret key from the secret key table in the BRBL.
 *
 * \param [in]  idx  Key index.
 * \param [out] key  Buffer for the secret key.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed for parameter \e key.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter \e idx.
 * \retval #TT_E_NOT_INITIALIZED    Driver task has not been initialized.
 * \retval #TT_E_SEQUENCE_ERROR     No BRBL present on the device, see #IoDdiBrblExists.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Sends a synchronous PXROS message to read the secret key from the underlying driver task.
 */
TtErrorType IoDdiBrblSecKeyGet(uint8 idx, TtDdiSecKeyType *const key);

/**
 * \tracehead{10473262, Specification} \sis
 * \brief Retrieves the specified data identifier (DID) from the DID table in the BRBL.
 *
 * \param [in]  idx  DID index.
 * \param [out] did  Buffer for the DID.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed for parameter \e did.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter \e idx.
 * \retval #TT_E_NOT_INITIALIZED    Driver task has not been initialized.
 * \retval #TT_E_SEQUENCE_ERROR     No BRBL present on the device, see #IoDdiBrblExists.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Sends a synchronous PXROS message to read the DID from the underlying driver task.
 */
TtErrorType IoDdiBrblDidGet(uint8 idx, TtDdiUdsDidType *const did);

/**
 * \tracehead{10473264, Specification} \sis
 * \brief Retrieves the CAN configuration stored in the BRBL.
 *
 * \param [out] cfg     CAN configuration.
 * \param [out] exists  Presence of \e cfg:
 *                         - #TT_TRUE:  A valid CAN configuration is stored in the BRBL.
 *                         - #TT_FALSE: No CAN configuration found in the BRBL.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed for parameter \e cfg or \e exists
 * \retval #TT_E_NOT_INITIALIZED  Driver task has not been initialized.
 * \retval #TT_E_SEQUENCE_ERROR   No BRBL present on the device, see #IoDdiBrblExists.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Sends a synchronous PXROS message to read the CAN configuration from the underlying driver task.
 */
TtErrorType IoDdiBrblCanCfgGet(TtDdiCanCfgType *const cfg, boolean *const exists);

/**
 * \tracehead{10473266, Specification} \sis
 * \brief Retrieves the CAN identifiers used by the bootloader for UDS on CAN stored in the BRBL.
 *
 * \param [out] canIds  Identifiers used for UDS on CAN.
 * \param [out] exists  Presence of \e canIds:
 *                         - #TT_TRUE:  A valid set of CAN IDs could be loaded from the BRBL.
 *                         - #TT_FALSE: No CAN IDs found in the BRBL.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed for parameter \e canIds or \e exists
 * \retval #TT_E_NOT_INITIALIZED  Driver task has not been initialized.
 * \retval #TT_E_SEQUENCE_ERROR   No BRBL present on the device, see #IoDdiBrblExists.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Sends a synchronous PXROS message to read the CAN identifiers from the underlying driver task.
 */
TtErrorType IoDdiBrblUdsOnCanIdsGet(TtDdiUdsOnCanIdsType *const canIds, boolean *const exists);

/**
 * \tracehead{10473268, Specification} \sis
 * \brief Retrieves the node ID stored in the BRBL.
 *
 * \param [out] nodeId  Node ID.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED  Driver task has not been initialized.
 * \retval #TT_E_SEQUENCE_ERROR   No BRBL present on the device, see #IoDdiBrblExists.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Sends a synchronous PXROS message to read the node ID from the underlying driver task.
 *
 * \note Please refer to the branding block documentation for the interpretation/use of the node ID parameter by the
 *       bootloader. The application may use the \e nodeId as it sees fit, but the bootloader may change its
 *       communication parameter based on a valid node ID. The application must ensure to use matching parameters.
 *
 * \note The value zero is used for an invalid node ID, i.e., the value is not used or has not been set in the BRBL.
 */
TtErrorType IoDdiBrblNodeIdGet(uint8 *const nodeId);

/***********************************************************************************************************************
 * Functions for modifying the BRBL RAM buffer
 **********************************************************************************************************************/

/**
 * \tracehead{10473270, Specification} \sis
 * \brief Sets the CAN configuration in the RAM buffer of the BRBL.
 *
 * \param [in] cfg  CAN configuration.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed for parameter \e cfg.
 * \retval #TT_E_INVALID_PARAMETER  Invalid configuration in parameter \e cfg (see #TtDdiCanCfgType).
 * \retval #TT_E_NOT_INITIALIZED    Driver task has not been initialized.
 * \retval #TT_E_SEQUENCE_ERROR     No BRBL present on the device, see #IoDdiBrblExists.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The function call is synchronous: The execution of this function pauses the calling task until the
 *       operation has been completed by I/O Driver QM task.
 *
 * \note If, prior to a call to this function, no CAN configuration was stored in the BRBL, this function \b creates a
 *       new CAN configuration for the BRBL.
 *
 * \attention It is \b not possible to \b clear the configuration with this function, i.e., once a custom configuration
 *            exists in the BRBL, this existing configuration can only be updated, but not removed. It is
 *            only possible to remove a custom configuration by downloading a new branding block.
 */
TtErrorType IoDdiBrblCanCfgSet(TtDdiCanCfgType const *const cfg);

/**
 * \tracehead{10473272, Specification} \sis
 * \brief Sets the CAN identifiers used by the bootloader for UDS on CAN in the RAM buffer of the BRBL.
 *
 * \param [in] canIds  Identifiers used for UDS on CAN.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid configuration in parameter \e canIds (see #TtDdiUdsOnCanIdsType).
 * \retval #TT_E_NOT_INITIALIZED    Driver task has not been initialized.
 * \retval #TT_E_SEQUENCE_ERROR     No BRBL present on the device, see #IoDdiBrblExists.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The function call is synchronous: The execution of this function pauses the calling task until the
 *       operation has been completed by I/O Driver QM task.
 *
 * \note If, prior to a call to this function, no CAN ID configuration was stored in the BRBL, this function \b creates
 *       a new CAN ID configuration for the BRBL.
 *
 * \attention It is \b not possible to \b clear the configuration with this function, i.e., once a custom configuration
 *            exists in the BRBL, this existing configuration can only be updated, but not removed. It is
 *            only possible to remove a custom configuration by downloading a new branding block.
 */
TtErrorType IoDdiBrblUdsOnCanIdsSet(TtDdiUdsOnCanIdsType const *const canIds);

/**
 * \tracehead{10473274, Specification} \sis
 * \brief Sets the node ID in the RAM buffer of the BRBL.
 *
 * \param [in] nodeId  Node ID.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Driver task has not been initialized.
 * \retval #TT_E_SEQUENCE_ERROR     No BRBL present on the device, see #IoDdiBrblExists.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The function call is synchronous: The execution of this function pauses the calling task until the
 *       operation has been completed by I/O Driver QM task.
 *
 * \note Please refer to the branding block documentation for the interpretation/use of the node ID parameter by the
 *       bootloader. The application may use the \e nodeId as it sees fit, but the bootloader may change its
 *       communication parameter based on a valid node ID. The application must ensure to use matching parameters.
 *
 * \note Writing the value zero for \e nodeId invalidates the entry.
 */
TtErrorType IoDdiBrblNodeIdSet(uint8 nodeId);

/***********************************************************************************************************************
 * Functions for persisting the BRBL RAM buffer and for fetching the current BRBL into the RAM buffer
 **********************************************************************************************************************/

/**
 * \tracehead{10473276, Specification} \sis
 * \brief Updates the BRBL with the information in the RAM buffer.
 *
 * This function attempts to write the current RAM buffer to non-volatile memory such that upon the next reboot the
 * updated BRBL is also used by the bootloader.
 *
 * \param [out] success  Result of the operation: [optional]
 *                       - #TT_TRUE:  Update procedure was successful.
 *                       - #TT_FALSE: Update failed.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NOT_INITIALIZED  Driver task has not been initialized.
 * \retval #TT_E_SEQUENCE_ERROR   No BRBL present on the device, see #IoDdiBrblExists.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The function call is synchronous: The execution of this function pauses the calling task until the
 *       operation has been completed by I/O Driver QM task.
 *
 * \note This function does not check whether or not the BRBL RAM buffer has been modified using any of the \e Set
 *       functions, i.e., the function always attempts to persist the BRBL to the non-volatile memory.
 *
 * \attention Avoid updating the BRBL frequently, this operation will wear out the non-volatile memory of the ECU. Do
 *            not use application specific fields to store information that changes frequently.
 */
TtErrorType IoDdiBrblUpdate(boolean *const success);

/**
 * \tracehead{10473278, Specification} \sis
 * \brief Fetches the BRBL from memory and loads its contents into the RAM buffer.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NOT_INITIALIZED  Driver task has not been initialized.
 * \retval #TT_E_SEQUENCE_ERROR   No BRBL present on the device, see #IoDdiBrblExists.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The function call is synchronous: The execution of this function pauses the calling task until the
 *       operation has been completed by I/O Driver QM task.
 *
 * \note The BRBL update procedure includes a backup mechanism to ensure that a BRBL update will never lead to an
 *       invalid BRBL (refer to the BRBL documentation for details).
 */
TtErrorType IoDdiBrblFetch(void);

#ifdef __cplusplus
}
#endif

#endif /* IO_DDI_BRBL_H_FILE */
