####################################################################################################
#
# Makefile for project nameing
# (c) Copyright by Hydac Software GmbH, all rights reserved
#
# DESCRIPTION:  project.mk 
# PROJECT:      Hydac Project 
#
# FILE VERSION INFORMATION:
#	$Filename:  project.mk
#	$Version:   9.0
#	$Build No:  0
#	$Date:      09.02.2023
#
####################################################################################################

# Output file name
OUTPUT_NAME     =$(ECU_TYPE)

# Enable Paralell build (1..8)
BUILD_PARALLEL  =8

# Is a Release YES, or it isn't a Release-Version NO
RELEASE			=NO

# Debug info is active YES, or it is inactiv NO [only for the hardware - No effect on the TTC5xx, use on the TTC5xx the compiler switch: COMPILER_SWITCH_DEBUG_ON]
DEBUG_INFO      =YES

# Optimization level for Compiler [ Og | O0 | O3(default) ] - Only for 2xxx HW ! 
# TTC2xxx: [ Og | O0 | O3(default) ]
# TTC5XX:  if COMP_OPT_LEVEL==Og|O0 : opt_level=O0 is used for compilation otherwise opt_level=O2
# others: currently ignored
COMP_OPT_LEVEL  =O3

# Lint Checker isactive YES, or isn't active NO 
LINT_CHECK      =NO

# Lint Checker Program  PCLINT or SPLINT
LINT_PROGRAM    =PCLINT

# PCLintPlus in use (YES) or not (NO)
LINT_PLUS       =NO

# Lint add to the existing rules [LINT_RULE +=...] over write the existing rules [LINT_RULE =...]
LINT_RULE       +=-v 

# Hy-Parser is in use YES, or isn't in use NO  [ignore row: //HyParser -irow | ignore block: //HyParser -istart ... //HyParser -iend]
HY_PARSER       =NO

# Hy-Parser error causes make abort YES/NO
HY_PARSER_EXIT  =NO

# Check of MCC files for compatibility YES/NO
MCC_CHECK       =YES

# HyDependencyCleaner is active YES, or isn't active NO 
DEPCLEAN        =NO

# Python Suite is active YES, or it is inactiv NO 
PYTHON_SUITE    =NO

# Python Version PYH324(Python 3.2.4) or PYH387(Python 3.8.7)
PYTHON_VER      =PYH387

# Peak Lin bus driver, is active YES, or isn't active NO 
PEAK_LIN_BUS    =NO

# Activate Match LFS feature, YES=active/libs loaded, NO=inactive  
LFS_FEATURE_ACTIVE=NO

# use MPU is active YES, or isn't active NO  [TTC5xx only]
MPU_LIB_USE     =NO

# set used HW generation to be generated to AppDB(1-> HW Version <=1.05,  2 -> HW Version >= 1.08)
TTC5XX_HW_GEN   =2

# C++ warnings report, is active YES, or isn't active NO (need for the tasking compiler)
CPP_TSK_WARN    =NO

# Pre make command for the hw build 
HW_PRE_MAKE     = 
# Post make command for the hw build
HW_POST_MAKE    =

# Pre make command for the pc build 
PC_PRE_MAKE     = 
# Post make command for the pc build
PC_POST_MAKE    =

# Directory for global external h- and a-/lib-files (linked to the project)
# *.a for PC-Simulation, *.lib for HW
# e.g. C:\oem\lib, .\oem\lib (next to env) or .\..\oem\lib (next to the project folder)
# these libs will be linked globally, cannot use most match functionality
# code should not have static/global variables unless explicitly linked to shared mem 
EXTERN_LIB_DIR  =

# Directory for per app external h- and a-/lib-files (linked to the project)
# *.a for PC-Simulation, *.lib for HW
# e.g. C:\oem\lib, .\oem\lib (next to env) or .\..\oem\lib (next to the project folder)
# these libs will be linked to all apps separately with own state
EXTERN_APP_LIB_DIR  =

# Directory for shared h- and c-files (copied into the project's src/_share folder [read-only])
# e.g. C:\oem\src, .\oem\src (next to the env) or .\..\oem\src (next to the project folder)
# Note: Select the project folder and press 'Refresh' or 'F5' after executing the 'Clear' command
# these sources will be compiled and linked globally(not per app) and cannot use most match functionality 
# lib should not use static/global variables unless explicitly linked to shared mem
# manually remove shared code if no longer needed
SHARED_SRC_DIR  =

# Directory for shared h- and c-files (copied into the project's src/apps/<app>/_share_app folder [read-only])
# e.g. C:\oem\src, .\oem\src (next to the env) or .\..\oem\src (next to the project folder)
# Note: Select the project folder and press 'Refresh' or 'F5' after executing the 'Clear' command
# currently these sources will be copied and linked to all apps separately with own state
# manually remove shared code from all apps if no longer needed
SHARED_APP_SRC_DIR  =

# automatically use DLMU memory for app variables YES/NO 
MEM_DLMU_AUTO_USE=YES
