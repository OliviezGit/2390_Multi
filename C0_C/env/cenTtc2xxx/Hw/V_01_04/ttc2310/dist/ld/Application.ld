/*
 * Application.ld
 *
 * This linker file contains the specific parts needed for building an application for an ECU running in non-secure mode
 * (HSM is disabled). 
 * It combines all necessary sections of the PXROS-HR kernel and user tasks with other system parts. 
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

/***********************************************************************************************************************
 * uC Target MEMORY REGIONS
 **********************************************************************************************************************/

INCLUDE BspMemoryApp.ld

/***********************************************************************************************************************
 * DEFAULT VALUES
 **********************************************************************************************************************/
INCLUDE ApplicationDefault.ld
