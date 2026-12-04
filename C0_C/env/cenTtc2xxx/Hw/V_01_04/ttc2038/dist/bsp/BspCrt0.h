/**
 * \file BspCrt0.h
 *
 * \brief C runtime environment startup.
 *
 * \trace{10912759, Specification} \process
 * \e Bsp is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef BSP_CRT0_H_FILE
#define BSP_CRT0_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

// parasoft-begin-suppress MISRAC2012-RULE_8_6-a-2
// "The function is implemented in assembly and therefore has no definition according to Parasoft."
/**
 * \tracehead{8019926, Specification} \sis
 * \brief C runtime environment startup, assembly part.
 *
 * This function is the entry point for program execution. It performs the following actions:
 *
 * - Sets up the early trap table that is active during the early startup phase (until overridden by higher-level SW).
 * - Sets up the user stack and interrupt stack including the corresponding stack pointers.
 * - Sets up the context save areas (CSAs).
 * - Initializes the small addressing registers _A0, A1, A8 and A9_.
 * - Calls the C function #BspCrt0c.
 */
void BspCrt0Reset(void);
// parasoft-end-suppress MISRAC2012-RULE_8_6-a-2

/**
 * \tracehead{10912761, Specification} \sis
 * \brief C runtime environment startup, C part.
 *
 * - Sets up the PCACHE and DCACHE.
 * - Deactivates the \e WDTCPUn of the corresponding core and the \e WDTS.
 * - Executes the MCU tests when called from the bootloader.
 * - Executes the clear and copy tables provided by the linker.
 * - Calls the C function \e main.
 */
void BspCrt0c(void);

#ifdef __cplusplus
}
#endif

#endif /* BSP_CRT0_H_FILE */
