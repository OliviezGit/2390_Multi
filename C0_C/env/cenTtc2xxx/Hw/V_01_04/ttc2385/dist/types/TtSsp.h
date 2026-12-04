/**
 * \file TtSsp.h
 *
 * \brief Common definitions for Sensor Supply (SSP) pins.
 *
 * \section tt_ssp_lpo_supply LPO supply settings and dependencies.
 *
 * Certain pin groups, e.g., \ref tt_dop_hs_4a_cs_lpo, have a configurable supply for the I/O function \e LPO_VOUT,
 * i.e., it is possible to select between the following settings for the supply voltage of the pin:
 *
 * - Battery voltage \ref tt_bat_cpu (default after power on).
 * - Voltage output of a variable sensor supply \ref tt_ssp_var (see #TtSspLpoSupplyType).
 *
 * The \e LpoSupplySet function of the \e SSP subsystem allows to explicitly configure the LPO supply of \b all
 * affected pin groups at the same time. It is \b not possible to change the LPO supply for each pin individually.
 *
 * Depending on the configuration of the affected pins it is also not possible to set the supply freely, since certain
 * I/O functions, e.g., \e DOP_HS_x, require a specific supply setting. Refer to \ref tt_ssp_lpo_vout_supply_switch for
 * a list of all pins that are affected by the configurable supply, and to the sections below for details.
 *
 *
 * Dependency for DOP_HS_x
 * -----------------------------
 * \anchor tt_ssp_lpo_supply_dop
 *
 * To initialize pins with a configurable LPO supply as \e DOP_HS_x, the LPO supply \b must be configured to \b battery
 * voltage. It is not possible to initialize affected pins as \e DOP_HS_x if the supply has been configured as the
 * variable sensor supply.
 *
 * After at least one of the pins with configurable supply has been initialized as \e DOP_HS_x, the supply setting is
 * \b locked to \b battery voltage. Calling \e LpoSupplySet for any other setting than #E_TT_SSP_LPO_SUPPLY_BAT will
 * fail. The lock on the supply setting is only released after all pins with a configurable supply that are configured
 * as \e DOP_HS_x are deinitialized.
 *
 * Notice that for \e DOP_HS_x, the supply setting #E_TT_SSP_LPO_SUPPLY_BAT (or #E_TT_SSP_LPO_SUPPLY_BAT_LOCKED) is
 * required for diagnosis, it does \b not affect the power supply that is used by the output. \e DOP_HS_x always uses
 * \ref tt_bat_power to drive the connected load.
 *
 *
 * Supply settings for the I/O function LPO_VOUT
 * ---------------------------------------------
 *
 * For the I/O function \e LPO_VOUT, any supply setting is acceptable, i.e., initializing a pin as \e LPO_VOUT will
 * not restrict the configuration options for the supply. The LPO supply setting for the I/O function \e LPO_VOUT
 * therefore depends on the initialization sequence:
 *
 * - In case \e LpoSupplySet is called explicitly, the configured supply is used by the LPO.
 * - In case \e LpoSupplySet is not called or an affected pin is initialized as \e DOP_HS_x, \b battery voltage
 *   is used as LPO supply: The default setting for the LPO supply after power on is #E_TT_SSP_LPO_SUPPLY_BAT, and in
 *   case a pin is initialized as \e DOP_HS_x the setting is automatically locked to #E_TT_SSP_LPO_SUPPLY_BAT_LOCKED.
 *
 * Thus, to change the \e LPO_VOUT supply to #E_TT_SSP_LPO_SUPPLY_SSP_VAR it is required to explicitly initialize the
 * LPO supply setting as described below.
 *
 *
 * Explicit configuration of the supply setting
 * --------------------------------------------
 *
 * The application may decide to explicitly configure the supply to a certain setting prior to calling any of the
 * I/O pin initialization functions using the \e LpoSupplySet function. This ensures that, e.g., a call to the
 * corresponding I/O pin initialization function fails for any pin and I/O function that does not support the given
 * supply setting.
 *
 * E.g., calling \e LpoSupplySet for #E_TT_SSP_LPO_SUPPLY_SSP_VAR will prevent the initialization of affected pins
 * for the pin function \e DOP_HS_x since for this I/O function the supply setting must be #E_TT_SSP_LPO_SUPPLY_BAT
 * (or the internally set #E_TT_SSP_LPO_SUPPLY_BAT_LOCKED). If \e LpoSupplySet is not called, the initialization of
 * an affected pin to \e DOP_HS_x locks the supply setting to #E_TT_SSP_LPO_SUPPLY_BAT_LOCKED.
 *
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_SSP_H_FILE
#define TT_SSP_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtPtypes.h"
#include "TtSspCfg.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \name Voltage range for variable sensor supplies in mV.
 *
 * The sensor supplies \ref tt_ssp_var only accept target voltages in the range
 * [#TT_SSP_VOLTAGE_MIN, #TT_SSP_VOLTAGE_MAX].
 *
 * \{ */
#define TT_SSP_VOLTAGE_MIN (5000U)  /**< Minimum voltage in mV. */
#define TT_SSP_VOLTAGE_MAX (12000U) /**< Maximum voltage in mV. */
/** \} */

/**
 * \brief LPO supply voltage type.
 *
 * The value #E_TT_SSP_LPO_SUPPLY_BAT_LOCKED cannot be used as setting for the LPO supply by the application software.
 * This value is set internally by the I/O Driver if at least of the pins configurable supply is initialized as
 * \e DOP_HS_x. See also, \ref tt_ssp_lpo_supply_dop "dependency for DOP_HS_x".
 *
 * \note The value of #E_TT_SSP_LPO_SUPPLY_BAT_LOCKED is intentionally set to _2^32 - 1_ to force the compiler to use
 *       a 32 bits type. Forcing this type to machine word size enables the possibility to use special atomic operations
 *       on variables of this type.
 *
 * \note If available, the variable sensor supply \e pin used for the setting #E_TT_SSP_LPO_SUPPLY_SSP_VAR is defined
 *       as #TT_SSP_LPO_SUPPLY_SSP_VAR_PIN. The definition is set to #TT_PIN_NA if no variable sensor supply
 *       is available for this setting.
 */
typedef enum
{
    E_TT_SSP_LPO_SUPPLY_SSP_VAR    = 0U,         /**< \ref tt_ssp_var is used as supply voltage. */
    E_TT_SSP_LPO_SUPPLY_BAT        = 1U,         /**< \ref tt_bat_cpu is used as supply voltage. */
    E_TT_SSP_LPO_SUPPLY_BAT_LOCKED = (uint32) -1 /**< \ref tt_bat_cpu is used as supply voltage. Setting is locked. */
} TtSspLpoSupplyType;

/**
 * \brief Sensor supply configuration parameters.
 *
 * ## Status sticky time
 *
 * The field \e statusStickyTime configures the time in ms for which a status persists until it is healed again.
 * The value must be within the range [0, #TT_STATUS_STICKY_TIME_MAX]. Please refer to \ref doc_ref "[FAM-SWM]" for
 * more information.
 */
typedef struct
{
    uint16 statusStickyTime; /**< Time in milliseconds a status persists until it is healed. */
} TtSspCfgType;

#ifdef __cplusplus
}
#endif

#endif /* TT_SSP_H_FILE */
