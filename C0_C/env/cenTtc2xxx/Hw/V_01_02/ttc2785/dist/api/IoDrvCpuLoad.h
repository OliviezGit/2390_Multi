/**
 * \file IoDrvCpuLoad.h
 *
 * \brief General I/O Driver subsystem, CPU load measurement.
 *
 * \attention This CPU load measurement is only suitable for \b estimates. It is \b not suitable to determine the
 *            schedulability of a set of tasks. A set of tasks may not be schedulable even though the CPU load indicated
 *            by this measurement is still well below 100 %.
 *
 * \e IoDrv is developed as a \b safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_DRV_CPU_LOAD_H_FILE
#define IO_DRV_CPU_LOAD_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtError.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{7219810, Comment}
 * Lower limit in us for the CPU load time base.
 */
#define IO_DRV_CPU_LOAD_TIMEBASE_MIN 10000U

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{7219802, Specification} \sis
 * \brief Initializes and calibrates the CPU load measurement on the executing core.
 *
 * Determines a reference measure for a system with nearly no load, which is used for the calculation of the permanent
 * load. In the running system the argument \e timeBase is the time interval in microseconds for the measurement.
 *
 *  This function must be called very early in a system when there is no load:
 *   - after initialisation of PXROS and after installation and start of PXROS timer service via #IoDrvOsTimebaseInit,
 *   - before the activation of other tasks and handlers, e.g. inside the initialization task.
 *
 * The minimal \e timeBase is #IO_DRV_CPU_LOAD_TIMEBASE_MIN. The value set for \e timeBase must be a multiple of the
 * time base configured for the operating system tick with #IoDrvOsTimebaseInit.
 *
 * \param [in] timeBase  Interval in microseconds for the measurement.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED      OS tick has not been initialized by calling #IoDrvOsTimebaseInit before.
 * \retval #TT_E_ALREADY_INITIALIZED  CPU load measurement already initialized.
 * \retval #TT_E_SEQUENCE_ERROR       The calling task is not the PXROS initialization task or the driver task have
 *                                    been already initialized before by calling #IoDrvTasksInit.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \note This function blocks for the number of microseconds given in the parameter \e timeBase plus the duration of one
 *       operating system tick.
 */
TtErrorType IoDrvCpuLoadInit(uint32 timeBase);

/**
 * \tracehead{7219804, Specification} \sis
 * \brief Runs the CPU load measurement on the executing core.
 *
 * Starts the measurement of the CPU load. This function does not return (except the measurement is stopped) and
 * therefore blocks all other activities of tasks with a lower priority than the task executing this function.
 *
 * The measurement runs continuously and calculates load and average load values.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NOT_INITIALIZED  #IoDrvCpuLoadInit has not been called.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \note This function is intended to be called in the endless loop of the idle task. The results of the measurement
 *       can be read out by using the function #IoDrvCpuLoadGet.
 */
TtErrorType IoDrvCpuLoadRun(void);

/**
 * \tracehead{7219806, Specification} \sis
 * \brief Returns the average CPU load of the executing core.
 *
 * \param [out] avgLoad  The average CPU load in permille.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NOT_INITIALIZED  #IoDrvCpuLoadInit has not been called.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoDrvCpuLoadGet(uint32 *const avgLoad);

#ifdef __cplusplus
}
#endif

#endif /* IO_DRV_CPU_LOAD_H_FILE */
