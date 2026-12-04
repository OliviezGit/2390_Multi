/**
 * \file TtPull.h
 *
 * \brief Common definitions for pull-up/down configurations.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_PULL_H_FILE
#define TT_PULL_H_FILE

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \brief Pull resistor definitions
 *
 * \note Not every of below definitions applies to all IOs. The possible configurations can be found in the respective
 *       driver API.
 */
typedef enum
{
    E_TT_PULL_WEAK_PULL_UP,     /**< Weak pull-up resistor. */
    E_TT_PULL_STRONG_PULL_UP,   /**< Strong pull-up resistor. */
    E_TT_PULL_WEAK_PULL_DOWN,   /**< Weak pull-down resistor. */
    E_TT_PULL_STRONG_PULL_DOWN, /**< Strong pull-down resistor. */
    E_TT_PULL_CURRENT_LOOP,     /**< Pull-down resistor for current loop mode. */
    E_TT_PULL_NO_PULL,          /**< No dedicated pull resistor (aka. default input impedance). */
    E_TT_PULL_NA,               /**< For IOs that do not have a switchable pull configuration. */
} TtPullType;

#ifdef __cplusplus
}
#endif

#endif /* TT_PULL_H_FILE */
