####################################################################################################
#
# Makefile for general setting 
# (c) Copyright by Hydac Software GmbH, all rights reserved
#
# PROJECT: 		Over all
# Hardware: 	Windows 10
#
# FILE VERSION INFORMATION:
#	$Filename:	general_setting.mk
#   $Version:	1.0 
#   $Date:		26.03.2019
#
####################################################################################################

SHELL=cmd.exe

####################################################################################################
# TTC3X compiler path
####################################################################################################
export TSK_3X_PATH	    = C:\Program Files (x86)\TASKING\C166-VX v3.0r3

####################################################################################################
# TTC5X compiler path
####################################################################################################
export TSK_5X_PATH	    = C:\Program Files (x86)\TASKING\C166-VX v3.0r3

####################################################################################################
# TTC7X compiler path
####################################################################################################
export TSK_7X_PATH	    = C:\Program Files (x86)\TASKING\C166-VX v3.0r3

####################################################################################################
# TTC5XX compiler path
####################################################################################################
export TI_5XX_PATH	    = C:\ti\ccsv5\tools\compiler\arm_5.1.6

####################################################################################################
# OBE/ICU compiler path
####################################################################################################
export IAR_OBE_PATH	    = C:\Program Files (x86)\IAR Systems\Embedded Workbench 7.8\arm

####################################################################################################
# OBE/ICU compiler path
####################################################################################################
export IAR_ICU_PATH	    = C:\Program Files (x86)\IAR Systems\Embedded Workbench 8.3\arm

####################################################################################################
# OBE/ICU/MEB compiler path
####################################################################################################
export GCC_ARM_PATH	    = C:\Program Files (x86)\GNU Tools ARM Embedded\5.4 2016q3

####################################################################################################
# HiTec compiler path
####################################################################################################
export HI_TRICORE_PATH      = C:\HIGHTEC\toolchains\tricore\v4.9.4.1\bin
export HI_TRICORE_INC_PATH  = C:\HighTec\toolchains\tricore\v4.9.4.1\tricore\include

####################################################################################################
# PATH to PxROS-HR V8.2.0 kernel 
####################################################################################################
export PXROS_PATH  =C:/HighTec/pxros-hr/tricore/v8.2.0/kernel

####################################################################################################
# Emulation compiler path - for all Targets 
####################################################################################################
export MINGW_PATH = C:\Match\Tools\MinGW

####################################################################################################
# Pc-Lint path
####################################################################################################
export PCLINT_PATH = C:\Match\Tools\Lint

export LINT_INC             = $(MINGW_PATH)\include

export PCLINT               = $(PCLINT_PATH)\lint-nt.exe
export PCLINTPLUS           = $(PCLINT_PATH)\pclp64.exe

####################################################################################################
# SpLint path
####################################################################################################
export SPLINT_PATH      = L:\Splint

####################################################################################################
# HYDAC tool expansion
####################################################################################################
HYPATH = env\_utility
export HYDEL           = $(HYPATH)\HyDel.exe
export HYTILINK        = $(HYPATH)\HyTiBuildLink.exe
export HYREBUILD       = $(HYPATH)\HyRebuild.exe
export HYMAPSCAN       = $(HYPATH)\HyMapScan.exe
export HYTESTSUITE     = $(HYPATH)\HyTestSuite.exe
export HYVALIDATE      = $(HYPATH)\HyValidate.exe
export HYEND           = $(HYPATH)\HyEnd.exe
export HYENDFAIL       = $(HYPATH)\HyEndFail.exe
export HYTERMINAT      = $(HYPATH)\HyTerminat.exe
export HYALIGN2APP	   = $(HYPATH)\HyMpuMemAlign.exe
export HYPARSER        = $(HYPATH)\HyParser.exe
export HYTASKCREATOR   = $(HYPATH)\HyTaskCreator.exe
export HYDEPCLEANER    = $(HYPATH)\HyDependencyCleaner.exe
export HYAPICHECKER    = $(HYPATH)\HyApiChecker.exe

