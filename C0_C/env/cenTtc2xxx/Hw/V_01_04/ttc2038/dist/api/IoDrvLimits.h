/**
 * \file IoDrvLimits.h
 *
 * \brief General I/O Driver subsystem, limits.
 *
 * \e IoDrv is developed as a \b safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_DRV_LIMITS_H_FILE
#define IO_DRV_LIMITS_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{10847625, Comment}
 * \name Limits for the task priority of application tasks.
 *
 * Application tasks can use priorities in the range [#IO_DRV_APP_TASKS_PRIO_MIN, #IO_DRV_APP_TASKS_PRIO_MAX].
 * \{ */
#define IO_DRV_APP_TASKS_PRIO_MIN 10U
#define IO_DRV_APP_TASKS_PRIO_MAX 31U
/** \} */

/**
 * \tracehead{10847627, Comment}
 * \name Limits for the cycle time of timer inputs in ms.
 * \{ */
#define IO_DRV_TIN_CYCLE_TIME_MIN 2U
#define IO_DRV_TIN_CYCLE_TIME_MAX 1000U
/** \} */

/**
 * \tracehead{10847629, Comment}
 * \name Limits for the cycle time of low power outputs in ms.
 * \{ */
#define IO_DRV_LPO_CYCLE_TIME_MIN 2U
#define IO_DRV_LPO_CYCLE_TIME_MAX 1000U
/** \} */

/**
 * \tracehead{10847631, Comment}
 * \brief I/O Driver time base.
 *
 * This time base is used by the I/O Driver to configure the PXROS ticks. The time base is fixed to exactly one
 * millisecond, i.e,. one PXROS tick is _1 ms). Therefore, also all PXROS tick functions have a maximum resolution of
 * 1 ms, e.g., \e PxTickGetCount.
 */
#define IO_DRV_TIMEBASE_US 1000UL

#ifdef __cplusplus
}
#endif

#endif /* IO_DRV_LIMITS_H_FILE */