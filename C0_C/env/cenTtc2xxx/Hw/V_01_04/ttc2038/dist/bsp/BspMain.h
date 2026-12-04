/**
 * \file BspMain.h
 *
 * \brief Main functions for Board Support Package.
 *
 * This headerfile includes the function prototypes for all supported CPU cores \e MainCore[n]. For all cores that
 * exist on the target hardware these functions must be implemented by the user application.
 *
 *
 * \trace{10963747, Specification} \process
 * \e BspApp is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef BSP_MAIN_H_FILE
#define BSP_MAIN_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{10963749, Specification} \sis
 * \brief Implementation hook for \e main function.
 *
 * This function is called by the entry point before executing any other actions.
 *
 * \note
 *    This function is implemented as a **weak** function by the driver and can thus be changed by the actual
 *    user application (e.g., to use a different strategy or a different wait timeout).
 *
 * \attention
 *    By default, i.e., in the weak implementation, the \e _init function (required for C++) is called if the executing
 *    core is the master core. For C++ applications overwriting this weak implementation, the \e _init function must
 *    be called within this hook according to the chosen memory mapping.
 */
void MainHook(void);

/**
 * \tracehead{10963751, Specification} \sis
 * \brief Declaration for \e main function called by the BSP for the CPU core with index 0.
 *
 * \note
 *    A **weak** implementation containing an infinite loop is provided by the BSP. The user application is expected
 *    to provide the corresponding implementation.
 */
void MainCore0(void);

/**
 * \tracehead{10963753, Specification} \sis
 * \brief Declaration for \e main function called by the BSP for the CPU core with index 1.
 *
 * \note
 *    A **weak** implementation containing an infinite loop is provided by the BSP. The user application is expected
 *    to provide the corresponding implementation.
 */
void MainCore1(void);

/**
 * \tracehead{10963755, Specification} \sis
 * \brief Declaration for \e main function called by the BSP for the CPU core with index 2.
 *
 * \note
 *    A **weak** implementation containing an infinite loop is provided by the BSP. The user application is expected
 *    to provide the corresponding implementation.
 */
void MainCore2(void);

/**
 * \tracehead{10963757, Specification} \sis
 * \brief Declaration for \e main function called by the BSP for the CPU core with index 3.
 *
 * \note
 *    A **weak** implementation containing an infinite loop is provided by the BSP. The user application is expected
 *    to provide the corresponding implementation.
 */
void MainCore3(void);

/**
 * \tracehead{10963759, Specification} \sis
 * \brief Declaration for \e main function called by the BSP for the CPU core with index 4.
 *
 * \note
 *    A **weak** implementation containing an infinite loop is provided by the BSP. The user application is expected
 *    to provide the corresponding implementation.
 */
void MainCore4(void);

/**
 * \tracehead{10963761, Specification} \sis
 * \brief Declaration for \e main function called by the BSP for the CPU core with index 5.
 *
 * \note
 *    A **weak** implementation containing an infinite loop is provided by the BSP. The user application is expected
 *    to provide the corresponding implementation.
 */
void MainCore5(void);

#ifdef __cplusplus
}
#endif

#endif /* BSP_MAIN_H_FILE */
