####################################################################################################
#
# Makefile for MinGw 
# (c) Copyright by Hydac System GmbH, all rights reserved
#
# PROJECT: 		Emulation platform
# Hardware: 	Windows
#
# FILE VERSION INFORMATION:
#	$Filename:	pc_compiler_setting.mk
#   $Version:	2.0 
#   $Date:		17.02.2014
#   $Author:	Norman Pagel $
#
####################################################################################################
SHELL=cmd.exe

####################################################################################################
# General path setting
####################################################################################################
include env/general_setting.mk

####################################################################################################
# Tools for the complete projekt
####################################################################################################
export CC           = $(MINGW_PATH)\bin\gcc
export RM           = $(MINGW_PATH)\bin\rm
export COPY         = $(MINGW_PATH)\bin\cp
export PCLINT_INC   = $(MINGW_PATH)\include 
export PCLINT_LIB   = $(MINGW_PATH)\lib\gcc-lib\mingw32\3.2.3\include

####################################################################################################
# Flags for Assembler, Compiler and Linker for the complete projekt
# For verification if the linker flags are really passed to the linker use the linker option -v and
# compare the specified flags.
####################################################################################################
export WARNINGS     = 
export AS_FLAGS     =
export CC_FLAGS     = 
export LINKER_FLAGS = 
