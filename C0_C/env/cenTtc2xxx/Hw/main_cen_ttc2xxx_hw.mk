####################################################################################################
#
# Makefile for MinGw
# (c) Copyright by Hydac Software GmbH, all rights reserved
#
# DESCRIPTION:  makefile
# PROJECT:      Hydac Project
# Hardware:     Windows 10
# Note:         for windows commands '\' and for the pur make process '/'
#
# FILE VERSION INFORMATION:
#	$Filename:  main_cen_ttc2xxx_hw.mk
#	$Version:   2.0
#	$Build No:  0
#	$Date:      05.03.2026
#	$Author:    Norman Pagel $
#
####################################################################################################

FAMILY_BIG =TTC2XXX
CEN_GENERAL_SYSTEM =HW


include env/project.mk
include env/general_setting.mk
include env/_com/general.mk


ROOT_PATH =.
LINT_PATH =$(ROOT_PATH)


CC_PATH = $(HI_TRICORE_PATH)

OUT_PATH = _debug/cen_hw/$(ECU_TYPE)

#relative paths for auto generated files/folders
APP_LD_GEN_PATH := $(OUT_PATH)/_ld
APP_MK_GEN_FILE := $(OUT_PATH)/_mk/appcfg.mk
APP_TASKCFG_GEN_PATH := src/system/AUTO_TASKS
APPS_SOURCE_FOLDER := src/apps

#include auto generated list of app folders, in minproject "-" to ignore error during first clean
-include $(APP_MK_GEN_FILE)

# pflash block size on ttc2xxx ecus
PFLASH_BLOCK_SIZE=0x4000

# defaut LFS not supported, overwritten if HW supports it and LFS_FEATURE_ACTIVE is set in project.mk
LFS_FEATURE_ACTIVE_AND_SUPPORTED =NO

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
ifeq ($(ECU_TYPE),TTC2310)

	TARGET_SMA  =ttc2310
	TARGET_BIG	=TTC2310

	BSP_SUBDIR =V_01_04

	AUTOCODE_FOLDER =AUTO_CEN_TTC2310

	_variant_cpu    :=Tc37x
	_variant_hwtype :=0x0020080D

	_flag_mcpu :=tc37xx
	_core_count:=3

	TTC_LIB_FILES = \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2310.a \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2310Mbedtls.a
	TTC_BSP_FILE = \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/bsp/libTtc2310Bsp.a

	TASKLIST0_START_ADDR = 0x802F8000
	TASKLIST0_CRC_END    = 0x802F8004
	TASKLIST0_END_ADDR   = 0x802FC000
	TASKLIST1_START_ADDR = 0x804F8000
	TASKLIST1_CRC_END    = 0x804F8004
	TASKLIST1_END_ADDR   = 0x804FC000
	TASKLIST2_START_ADDR = 0x805F8000
	TASKLIST2_CRC_END    = 0x805F8004
	TASKLIST2_END_ADDR   = 0x805FC000

	FLASH_START_CORE0    = 0x80000000
	FLASH_END_CORE0      = 0x80300000

	FLASH_START_CORE1    = 0x80300000
	FLASH_END_CORE1      = 0x80500000

	FLASH_START_CORE2    = 0x80500000
	FLASH_END_CORE2      = 0x80600000

	core0_app_region=0x80060000@0x2A0000
# HSM:	core0_app_region=0x80090000@0x270000
	core1_app_region=0x80300000@0x300000
	variant_CORE_APP_REGIONS:=core0:$(core0_app_region),core1:$(core1_app_region)	


else# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
ifeq ($(ECU_TYPE),TTC2380)

	TARGET_SMA  =ttc2380
	TARGET_BIG	=TTC2380

	BSP_SUBDIR =V_01_04

	AUTOCODE_FOLDER =AUTO_CEN_TTC2380

	_variant_cpu    :=Tc37x
	_variant_hwtype :=0x0040080D

	_flag_mcpu :=tc37xx
	_core_count:=3

	TTC_LIB_FILES = \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2380.a \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2380Mbedtls.a
#		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2380TcpIp.a
	TTC_BSP_FILE = \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/bsp/libTtc2380Bsp.a

	TASKLIST0_START_ADDR = 0x802F8000
	TASKLIST0_CRC_END    = 0x802F8004
	TASKLIST0_END_ADDR   = 0x802FC000
	TASKLIST1_START_ADDR = 0x804F8000
	TASKLIST1_CRC_END    = 0x804F8004
	TASKLIST1_END_ADDR   = 0x804FC000
	TASKLIST2_START_ADDR = 0x805F8000
	TASKLIST2_CRC_END    = 0x805F8004
	TASKLIST2_END_ADDR   = 0x805FC000

	FLASH_START_CORE0    = 0x80000000
	FLASH_END_CORE0      = 0x80300000

	FLASH_START_CORE1    = 0x80300000
	FLASH_END_CORE1      = 0x80500000

	FLASH_START_CORE2    = 0x80500000
	FLASH_END_CORE2      = 0x80600000
	
	core0_app_region=0x80060000@0x2A0000
# HSM:	core0_app_region=0x80090000@0x270000
	core1_app_region=0x80300000@0x300000
	variant_CORE_APP_REGIONS:=core0:$(core0_app_region),core1:$(core1_app_region)	

else
# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
ifeq ($(ECU_TYPE),TTC2385)

	TARGET_SMA  =ttc2385
	TARGET_BIG	=TTC2385

	BSP_SUBDIR =V_01_04

	AUTOCODE_FOLDER =AUTO_CEN_TTC2385

	_variant_cpu    :=Tc37x
	_variant_hwtype :=0x0060080D

	_flag_mcpu :=tc37xx
	_core_count:=3

	TTC_LIB_FILES = \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2385.a \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2385Mbedtls.a
#		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2385TcpIp.a
	TTC_BSP_FILE = \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/bsp/libTtc2385Bsp.a

	TASKLIST0_START_ADDR = 0x802F8000
	TASKLIST0_CRC_END    = 0x802F8004
	TASKLIST0_END_ADDR   = 0x802FC000
	TASKLIST1_START_ADDR = 0x804F8000
	TASKLIST1_CRC_END    = 0x804F8004
	TASKLIST1_END_ADDR   = 0x804FC000
	TASKLIST2_START_ADDR = 0x805F8000
	TASKLIST2_CRC_END    = 0x805F8004
	TASKLIST2_END_ADDR   = 0x805FC000

	FLASH_START_CORE0    = 0x80000000
	FLASH_END_CORE0      = 0x80300000

	FLASH_START_CORE1    = 0x80300000
	FLASH_END_CORE1      = 0x80500000

	FLASH_START_CORE2    = 0x80500000
	FLASH_END_CORE2      = 0x80600000

	core0_app_region=0x80060000@0x2A0000
# HSM:	core0_app_region=0x80090000@0x270000
	core1_app_region=0x80300000@0x300000
	variant_CORE_APP_REGIONS:=core0:$(core0_app_region),core1:$(core1_app_region)	

else
# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
ifeq ($(ECU_TYPE),TTC2390)
	TARGET_SMA  =ttc2390
	TARGET_BIG	=TTC2390

	BSP_SUBDIR =V_01_04

	AUTOCODE_FOLDER =AUTO_CEN_TTC2390

	_variant_cpu    :=Tc39x
	_variant_hwtype :=0x00200C0D

	_flag_mcpu :=tc39xx
	_core_count:=6

	TTC_LIB_FILES = \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2390.a \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2390Lfs.a \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2390Mbedtls.a \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2390TcpIp.a
	TTC_BSP_FILE = \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/bsp/libTtc2390Bsp.a

	LFS_CREATE_LIBS=TRUE

	TASKLIST0_START_ADDR = 0x802F8000
	TASKLIST0_CRC_END    = 0x802F8004
	TASKLIST0_END_ADDR   = 0x802FC000
	TASKLIST1_START_ADDR = 0x805F8000
	TASKLIST1_CRC_END    = 0x805F8004
	TASKLIST1_END_ADDR   = 0x805FC000
	TASKLIST2_START_ADDR = 0x808F8000
	TASKLIST2_CRC_END    = 0x808F8004
	TASKLIST2_END_ADDR   = 0x808FC000
	TASKLIST3_START_ADDR = 0x80BF8000
	TASKLIST3_CRC_END    = 0x80BF8004
	TASKLIST3_END_ADDR   = 0x80BFC000
	TASKLIST4_START_ADDR = 0x80EF8000
	TASKLIST4_CRC_END    = 0x80EF8004
	TASKLIST4_END_ADDR   = 0x80EFC000
	TASKLIST5_START_ADDR = 0x80FF8000
	TASKLIST5_CRC_END    = 0x80FF8004
	TASKLIST5_END_ADDR   = 0x80FFC000

	FLASH_START_CORE0    = 0x80000000
	FLASH_END_CORE0      = 0x80300000

	FLASH_START_CORE1    = 0x80300000
	FLASH_END_CORE1      = 0x80600000

	FLASH_START_CORE2    = 0x80600000
	FLASH_END_CORE2      = 0x80900000

	FLASH_START_CORE3    = 0x80900000
	FLASH_END_CORE3      = 0x80c00000

	FLASH_START_CORE4    = 0x80c00000
	FLASH_END_CORE4      = 0x80f00000

	FLASH_START_CORE5    = 0x80f00000
	FLASH_END_CORE5      = 0x81000000
	
	
	core0_app_region=0x80060000@0x2A0000
# HSM:	core0_app_region=0x80090000@0x270000
	core1_app_region=0x80300000@0x300000
	core2_app_region=0x80600000@0x300000
	core3_app_region=0x80900000@0x300000
	core4_app_region=0x80C00000@0x300000
	core5_app_region=0x80F00000@0x100000
	variant_CORE_APP_REGIONS:=core0:$(core0_app_region),core1:$(core1_app_region),core2:$(core2_app_region),core3:$(core3_app_region),core4:$(core4_app_region),core5:$(core5_app_region)

	
	ifeq ($(LFS_FEATURE_ACTIVE),YES)
		LFS_FEATURE_ACTIVE_AND_SUPPORTED :=YES
	endif
else
# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
ifeq ($(ECU_TYPE),TTC2740)
	TARGET_SMA  =ttc2740
	TARGET_BIG	=TTC2740

	BSP_SUBDIR =V_01_02

	AUTOCODE_FOLDER =AUTO_CEN_TTC2740

	_variant_cpu    :=Tc39x
	_variant_hwtype :=0x00400C0D

	_flag_mcpu :=tc39xx
	_core_count:=6

	TTC_LIB_FILES = \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2740.a \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2740Lfs.a \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2740Mbedtls.a \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2740TcpIp.a
	TTC_BSP_FILE = \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/bsp/libTtc2740Bsp.a

	LFS_CREATE_LIBS=TRUE

	TASKLIST0_START_ADDR = 0x802F8000
	TASKLIST0_CRC_END    = 0x802F8004
	TASKLIST0_END_ADDR   = 0x802FC000
	TASKLIST1_START_ADDR = 0x805F8000
	TASKLIST1_CRC_END    = 0x805F8004
	TASKLIST1_END_ADDR   = 0x805FC000
	TASKLIST2_START_ADDR = 0x808F8000
	TASKLIST2_CRC_END    = 0x808F8004
	TASKLIST2_END_ADDR   = 0x808FC000
	TASKLIST3_START_ADDR = 0x80BF8000
	TASKLIST3_CRC_END    = 0x80BF8004
	TASKLIST3_END_ADDR   = 0x80BFC000
	TASKLIST4_START_ADDR = 0x80EF8000
	TASKLIST4_CRC_END    = 0x80EF8004
	TASKLIST4_END_ADDR   = 0x80EFC000
	TASKLIST5_START_ADDR = 0x80FF8000
	TASKLIST5_CRC_END    = 0x80FF8004
	TASKLIST5_END_ADDR   = 0x80FFC000

	FLASH_START_CORE0    = 0x80000000
	FLASH_END_CORE0      = 0x80300000

	FLASH_START_CORE1    = 0x80300000
	FLASH_END_CORE1      = 0x80600000

	FLASH_START_CORE2    = 0x80600000
	FLASH_END_CORE2      = 0x80900000

	FLASH_START_CORE3    = 0x80900000
	FLASH_END_CORE3      = 0x80c00000

	FLASH_START_CORE4    = 0x80c00000
	FLASH_END_CORE4      = 0x80f00000

	FLASH_START_CORE5    = 0x80f00000
	FLASH_END_CORE5      = 0x81000000
	
	
	core0_app_region=0x80060000@0x2A0000
# HSM:	core0_app_region=0x80090000@0x270000
	core1_app_region=0x80300000@0x300000
	core2_app_region=0x80600000@0x300000
	core3_app_region=0x80900000@0x300000
	core4_app_region=0x80C00000@0x300000
	core5_app_region=0x80F00000@0x100000
	#keep undefined variable as long as we use old V1.2 addapdb 
	#variant_CORE_APP_REGIONS:=core0:$(core0_app_region),core1:$(core1_app_region),core2:$(core2_app_region),core3:$(core3_app_region),core4:$(core4_app_region),core5:$(core5_app_region)

	
	ifeq ($(LFS_FEATURE_ACTIVE),YES)
		LFS_FEATURE_ACTIVE_AND_SUPPORTED :=YES
	endif
else
# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
ifeq ($(ECU_TYPE),TTC2785)
	TARGET_SMA  =ttc2785
	TARGET_BIG	=TTC2785

	BSP_SUBDIR =V_01_02

	AUTOCODE_FOLDER =AUTO_CEN_TTC2785

	_variant_cpu    :=Tc39x
	_variant_hwtype :=0x00600C0D

	_flag_mcpu :=tc39xx
	_core_count:=6

	TTC_LIB_FILES = \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2785.a \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2785Lfs.a \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2785Mbedtls.a \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2785TcpIp.a
	TTC_BSP_FILE = \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/bsp/libTtc2785Bsp.a

	LFS_CREATE_LIBS=TRUE

	TASKLIST0_START_ADDR = 0x802F8000
	TASKLIST0_CRC_END    = 0x802F8004
	TASKLIST0_END_ADDR   = 0x802FC000
	TASKLIST1_START_ADDR = 0x805F8000
	TASKLIST1_CRC_END    = 0x805F8004
	TASKLIST1_END_ADDR   = 0x805FC000
	TASKLIST2_START_ADDR = 0x808F8000
	TASKLIST2_CRC_END    = 0x808F8004
	TASKLIST2_END_ADDR   = 0x808FC000
	TASKLIST3_START_ADDR = 0x80BF8000
	TASKLIST3_CRC_END    = 0x80BF8004
	TASKLIST3_END_ADDR   = 0x80BFC000
	TASKLIST4_START_ADDR = 0x80EF8000
	TASKLIST4_CRC_END    = 0x80EF8004
	TASKLIST4_END_ADDR   = 0x80EFC000
	TASKLIST5_START_ADDR = 0x80FF8000
	TASKLIST5_CRC_END    = 0x80FF8004
	TASKLIST5_END_ADDR   = 0x80FFC000

	FLASH_START_CORE0    = 0x80000000
	FLASH_END_CORE0      = 0x80300000

	FLASH_START_CORE1    = 0x80300000
	FLASH_END_CORE1      = 0x80600000

	FLASH_START_CORE2    = 0x80600000
	FLASH_END_CORE2      = 0x80900000

	FLASH_START_CORE3    = 0x80900000
	FLASH_END_CORE3      = 0x80c00000

	FLASH_START_CORE4    = 0x80c00000
	FLASH_END_CORE4      = 0x80f00000

	FLASH_START_CORE5    = 0x80f00000
	FLASH_END_CORE5      = 0x81000000
	
	
	core0_app_region=0x80060000@0x2A0000
# HSM:	core0_app_region=0x80090000@0x270000
	core1_app_region=0x80300000@0x300000
	core2_app_region=0x80600000@0x300000
	core3_app_region=0x80900000@0x300000
	core4_app_region=0x80C00000@0x300000
	core5_app_region=0x80F00000@0x100000
	#keep undefined variable as long as we use old V1.2 addapdb 
	#variant_CORE_APP_REGIONS:=core0:$(core0_app_region),core1:$(core1_app_region),core2:$(core2_app_region),core3:$(core3_app_region),core4:$(core4_app_region),core5:$(core5_app_region)

	
	ifeq ($(LFS_FEATURE_ACTIVE),YES)
		LFS_FEATURE_ACTIVE_AND_SUPPORTED :=YES
	endif
else
# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
ifeq ($(ECU_TYPE),TTC2038)

	TARGET_SMA  =ttc2038
	TARGET_BIG	=TTC2038

	BSP_SUBDIR =V_01_04

	AUTOCODE_FOLDER =AUTO_CEN_TTC2038

	_variant_cpu    :=Tc36x
	_variant_hwtype :=0x0020040D

	_flag_mcpu :=tc36xx
	_core_count:=2

	TTC_LIB_FILES = \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2038.a \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/lib/libTtc2038Mbedtls.a
	TTC_BSP_FILE = \
		$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/bsp/libTtc2038Bsp.a

	TASKLIST0_START_ADDR = 0x801F8000
	TASKLIST0_CRC_END    = 0x801F8004
	TASKLIST0_END_ADDR   = 0x801FC000
	TASKLIST1_START_ADDR = 0x804F8000
	TASKLIST1_CRC_END    = 0x804F8004
	TASKLIST1_END_ADDR   = 0x804FC000
	TASKLIST1_END_ADDR   = 0x804FC000

	FLASH_START_CORE0    = 0x80000000
	FLASH_END_CORE0      = 0x80200000

	FLASH_START_CORE1    = 0x80300000
	FLASH_END_CORE1      = 0x80500000
	
	core0_app_region=0x80060000@0x200000
# HSM:	core0_app_region=0x80090000@0x170000
	core1_app_region=0x80300000@0x200000
	variant_CORE_APP_REGIONS:=core0:$(core0_app_region),core1:$(core1_app_region)


else
# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
$(error Unknown target variant '$(ECU_TYPE)'.)
endif # TTC2038
endif # TTC2785
endif # TTC2740
endif # TTC2390
endif # TTC2385
endif # TTC2380
endif # TTC2310



TARGET = $(OUT_PATH)/$(OUTPUT_NAME)





## TOOL Paths
# compiler tools
CC       := $(CC_PATH)\tricore-gcc
CXX      := $(CC_PATH)\tricore-g++
LD       := $(CC_PATH)\tricore-gcc
LDX      := $(CC_PATH)\tricore-ld
AR       := $(CC_PATH)\tricore-ar
OBJ_COPY := $(CC_PATH)\tricore-objcopy

# copy/remove
ECHO    := @echo
RM      := $(MINGW_PATH)\bin\rm
CP      := $(MINGW_PATH)\bin\cp

# srecord for CRC generation
TOOL_PATH := env\cenTtc2xxx\Hw\$(BSP_SUBDIR)\build\Tools
SREC_PATH := env/_com/srecord
SREC := $(SREC_PATH)/srec_cat.exe

# apdb files
ADDAPDB_PATH := $(TOOL_PATH)/AddAPDB

ADDAPDB    := $(ADDAPDB_PATH)/AddAPDB.exe
TARGET_XML := $(ADDAPDB_PATH)/targets.xml
PUB_KEY    := $(ADDAPDB_PATH)/public.key

BUILDDATE := $(TOOL_PATH)/builddate/getbuilddate.exe


BUILD_DIR := $(OUT_PATH)

_HW_TYPE_  := $(_variant_hwtype)

### output/intermediate files
_elf_file = $(BUILD_DIR)/$(OUTPUT_NAME).elf
_map_file = $(patsubst %$(suffix $(_elf_file)),%.map,$(_elf_file))
_hex_file = $(BUILD_DIR)/$(OUTPUT_NAME).hex
_hex_file_temp = $(BUILD_DIR)/$(OUTPUT_NAME)_temp.hex
_hex_file_core0 = $(BUILD_DIR)/$(OUTPUT_NAME)_core0.hex
_hex_file_core0_apdb = $(BUILD_DIR)/$(OUTPUT_NAME)_core0_apdb.hex
_hex_file_nosuffix = $(BUILD_DIR)/$(OUTPUT_NAME)
_hex_file_filled = $(_hex_file_nosuffix)_filled.hex
_hex_file_part = $(_hex_file_nosuffix)_apponly.hex
_hex_file_apdb = $(_hex_file_nosuffix)_apdb.hex
_hex_file_apdb_emptyfds = $(_hex_file_nosuffix)_apdb_emptyfds.hex

###################################################################################################
# Compiler, assembler and linker options
###################################################################################################
# insert the build date
DATE_S 			:= $(shell $(BUILDDATE))

BUILD_DAY 		= $(word 1, $(DATE_S))
BUILD_MONTH 	= $(word 2, $(DATE_S))
BUILD_YEAR 		= $(word 3, $(DATE_S))
BUILD_HOUR 		= $(word 4, $(DATE_S))
BUILD_MIN 		= $(word 5, $(DATE_S))


_ISO_OPT_:=c99
_ISO_CPP_OPT_:=c++14

ifeq ($(COMP_OPT_LEVEL),O3)
BUILD_OPT?=-O3
else
BUILD_OPT?=-Og
endif

ifeq ($(DEBUG_INFO),NO)
BUILD_DBG?=-g0
else
BUILD_DBG?=-g3
endif

_cflags_common := \
    -mcpu=$(_flag_mcpu)                     \
    -save-temps=obj                         \
    -D_TTC_BUILD_DATE_YEAR_=$(BUILD_YEAR)   \
    -D_TTC_BUILD_DATE_MONTH_=$(BUILD_MONTH) \
    -D_TTC_BUILD_DATE_DAY_=$(BUILD_DAY)     \
    -D_TTC_BUILD_DATE_HOUR_=$(BUILD_HOUR)   \
    -D_TTC_BUILD_DATE_MINUTE_=$(BUILD_MIN)  \
    -D_MAKE_CORE_COUNT_=$(_core_count)      \
    -Werror

_cflags_common += \
    -DLFS_NO_MALLOC=1                       \
    -DLFS_NO_DEBUG=1                        \
    -DLFS_NO_WARN=1                         \
    -DLFS_NO_ERROR=1                        \
    -DLFS_THREADSAFE=1
#    -D'LFS_ASSERT(test)'='do { if(!(test)) {return -1;} } while(0)' \


C_FLAGS := \
    $(_cflags_common)                       \
    -fgcse                                  \
    -fgcse-sm                               \
    -fgcse-lm                               \
    -fgcse-after-reload                     \
    -ffast-math                             \
    -funswitch-loops                        \
    -fpredictive-commoning                  \
    -fipa-cp-clone                          \
    -fpeel-loops                            \
    -fmove-loop-invariants                  \
    -funroll-loops                          \
    -finline-is-always-inline               \
    -Wundef                                 \
    -Wshadow                                \
    -Wdouble-promotion                      \
    -Werror-implicit-function-declaration   \
    -Wno-missing-field-initializers         \
    -Wno-type-limits                        \
    -fno-strict-aliasing                    \
    -fno-builtin                            \
    -fno-common                             \
    $(BUILD_OPT)                            \
    $(BUILD_DBG)                            \
    -iquote                                 \
    -fdata-sections                         \
    -ffunction-sections                     \
    -mpragma-data-sections                  \
    -mpragma-function-sections              \
    -maligned-data-sections                 \
    -mtc162                                 \
    -Wno-error                              \
    -Wno-unused-parameter                   \
    -fstrict-volatile-bitfields
    #-Wmissing-prototypes                    \
    #-Wno-unused-parameter                   \
    #-Wno-error                              \
    #-Wuninitialized                         \
    #-Wall                                   \
    #-Wextra                                 \

C_FLAG_ISO := -std=$(_ISO_OPT_)
CPP_FLAG_ISO := -std=$(_ISO_CPP_OPT_)

L_FLAGS := \
    -mcpu=$(_flag_mcpu)  \
    -mtc162              \
    -nocrt0              \
    -lgcc                \
    -Wl,--fatal-warnings \
    -Wl,--mem-holes      \
    -Wl,--gc-sections    \
    -Wl,--warn-orphan    \
    -Wl,--extmap='a'

# until C2.3:
#    -nostartfiles        \


# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #

# The APDB is defined as .json file which can also be generated as part of this build process.
# This template makefile only specifies the application version, the build_epoch field is
# filled out by the AddAPDB tool.

# use apdb file with fixed location that user can manipulate, alternative: generate apdb.json based on make input?
_apdb_path    :=$(ROOT_PATH)/src/system/apdb.json

# TODO: The new Logistic Data Information is still an experimental feature and subject to change.
# TODO: currently this is not used, TTC example, we just use apdb.json directly, create/update it with Version?
BUILD_V_MAJOR := 1
BUILD_V_MINOR := 2
BUILD_V_PATCH := 3
#_apdb_path    :=$(CURDIR)/apdb.json
_apdb_content := \
{ \
  "application_version": { \
    "major": $(BUILD_V_MAJOR), \
    "minor": $(BUILD_V_MINOR), \
    "patch": $(BUILD_V_PATCH)  \
  } \
}

#$(file >$(_apdb_path),$(_apdb_content))

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #

CC_BSP_INCLUDES := \
	-I$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/api \
	-I$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/bsp \
	-I$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/types
ifeq ($(LFS_CREATE_LIBS),TTC2390)
CC_BSP_INCLUDES += \
	-I$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/thirdparty/littlefs/integration/api \
	-I$(ROOT_PATH)/env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/thirdparty/littlefs
endif

CC_INCLUDES =\
	 $(CC_BSP_INCLUDES) \

CC_INCLUDES_GLOBAL = -I$(ROOT_PATH)/src




_LIB_FILES = $(TTC_LIB_FILES)


LINKER_INCLUDE = \
	 -L./env/cenTtc2xxx/Hw/_ld -L./env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/app/ld \
 	-L$(APP_LD_GEN_PATH) \
 	-L./env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/ld \
 	-L./env/cenTtc2xxx/Hw/$(BSP_SUBDIR)/$(TARGET_SMA)/dist/thirdparty/littlefs/integration\ld

# currently not used, system stuff is in system.lib derived from HyRebuilder output
OBJ_BSPMEM = $(OUT_PATH)/src/system/SysBsp.obj

# additional objects to be linked only once, currently empty
_GLOBAL_OBJECTS  =


#the main linker script that includes also the app task placement script
L_FILE := application.ld

# clear _APP_LIBS will be filled with build_applib
_APP_LIBS =


# GNU ARM C Compiler
$(OUT_PATH)/%.obj: %.c
#generate necessary directories, but outputs general make warning if they already exists...linux mkdir would be better...
#in min project we have hyrebuilder for that -> now we also have it in core
#	@-mkdir "$(@D)" > nul 2> nul
	@echo compiling: $<
	@$(CC) $(C_FLAGS) $(C_FLAG_ISO) $(_COMPILE_INCLUDE) $(CC_INCLUDES) -c -o "$@" "$<"


# GNU ARM C++ Compiler, TODO: check parameters for C++
$(OUT_PATH)/%.obj: %.cpp
#generate necessary directories, but outputs general make warning if they already exists...linux mkdir would be better...
#in min project we have hyrebuilder for that -> now we also have it in core
#	@-mkdir "$(@D)" > nul 2> nul
	@echo compiling: $<
	@$(CC) $(C_FLAGS) $(CPP_FLAG_ISO) $(_COMPILE_INCLUDE) $(CC_INCLUDES) -c -o "$@" "$<"

# submakefile generated by HyRebuild.exe(MC)
-include env\cenTtc2xxx\Hw\sub_cen_ttc2xxx_hw.mk


# base core lib files
MATCH_MASTER_LIB_FILE = CEN_$(TARGET_BIG)_$(CEN_GENERAL_SYSTEM)_MasterLib.lib
CORE_BAS_STD_LIB_FILE = CEN_$(TARGET_BIG)_$(CEN_GENERAL_SYSTEM)_CoreBasStd.lib

MATCH_MASTER_LIB = $(filter %$(MATCH_MASTER_LIB_FILE),$(SUB_LIB_EXT))
CORE_BAS_STD_LIB = $(filter %$(CORE_BAS_STD_LIB_FILE),$(SUB_LIB_EXT))

# match lfs extension
CORE_LFS_SERVER_LIB_FILE :=CEN_$(TARGET_BIG)_$(CEN_GENERAL_SYSTEM)_CoreLfsServer.lib
CORE_LFS_CLIENT_LIB_FILE :=CEN_$(TARGET_BIG)_$(CEN_GENERAL_SYSTEM)_CoreLfsClient.lib

CORE_LFS_SERVER_LIB = $(filter %$(CORE_LFS_SERVER_LIB_FILE),$(SUB_LIB_EXT))
CORE_LFS_CLIENT_LIB = $(filter %$(CORE_LFS_CLIENT_LIB_FILE),$(SUB_LIB_EXT))
LFS_COMPILER_FLAG = -DCORE_LFS_FEATURE_ACTIVE

# remove master/server libs, only keep app clients/libs
_COMPILE_APP_LIBS := $(filter-out %$(MATCH_MASTER_LIB_FILE),$(SUB_LIB_EXT))
_COMPILE_APP_LIBS := $(filter-out %$(CORE_LFS_SERVER_LIB_FILE),$(_COMPILE_APP_LIBS))

_COMPILE_MASTER_LIBS := $(MATCH_MASTER_LIB)

# LFS lib - only for supported platforms and only set libs if project.mk flag activates lfs
# otherwise flags and libs variables should be empty

ifeq ($(LFS_FEATURE_ACTIVE_AND_SUPPORTED),YES)
# LFS used/supported
C_FLAGS += $(LFS_COMPILER_FLAG)
#add LFS server LIB
_COMPILE_MASTER_LIBS +=$(CORE_LFS_SERVER_LIB)
else
#LFS not used/supported
LFS_COMPILER_FLAG :=
#remove it from _COMPILE_APP_LIBS
_COMPILE_APP_LIBS := $(filter-out %$(CORE_LFS_CLIENT_LIB_FILE),$(_COMPILE_APP_LIBS))
endif


USER_SYSTEM_CODE_LIB = $(OUT_PATH)/src/system/system.lib
#create temporary lib for user system code
$(USER_SYSTEM_CODE_LIB): _COMPILE_INCLUDE = $(SUB_CC_INCLUDES_SYSTEM) $(SUB_CC_INCLUDES_ITF) $(SUB_CC_INCLUDES_GLOBAL) $(CC_INCLUDES_GLOBAL)
$(USER_SYSTEM_CODE_LIB): $(SUB_OBJECTS_SYSTEM)
	@echo Create $@
	$(AR) -r $@ $^

#lint parameter
#LINT_ENV_INC := -I$(MINGW_PATH)\include
LINT_RULE += -e835 -e19 -d__attribute__(x) -d__TC162__ -d_MAKE_CORE_COUNT_=$(_core_count)
ADD_BSP_INC +=$(CC_BSP_INCLUDES)
# run lint/hyparser for specific app
# parameter-1 is the app name
define lint_app
	@echo Run lint/hyparser for App $1
	@$(LINT) -Isrc $(SUB_CC_INCLUDES_SYSTEM) $(SUB_LINT_ITF) $(SUB_CC_INCLUDES_GLOBAL) $(SUB_LINT_APP_$1)
	@$(HYPARSER) ./src/apps/$1 env\_com\lint\hyparser\hydac_prefix.txt -$(HY_PARSER) -ap_tol -const_tol -pv_tol -pct_tol -pf_tol -hyRule

endef

# run release check(hyvalidate) for specific app autocode
# parameter-1 is the app name
define releasecheck_app
	@echo Run HyValidate for App $1
	@$(HYVALIDATE) -$(RELEASE) -file -usrc\apps\$1\AUTO_CEN_$(TARGET_BIG)\_auto.ucc -usrc\apps\$1\AUTO_CEN_TTC2XXX\_auto.ucc

endef


# filter out AUTO_TASKS directory as long as no lint guard is used or hyrebuilder doesn't remove this from lists
AUTO_TASKS_DIR := AUTO_TASKS
SUB_LINT_system_filtered := $(filter-out %AppTaskCfg.c,$(filter-out %$(AUTO_TASKS_DIR),$(SUB_LINT_SYSTEM)))

# run lint/hyparser for core/global sources
define lint_core
	@echo Run lint for system files
	@$(LINT) -Isrc  $(SUB_LINT_ITF) $(SUB_LINT_system_filtered) $(SUB_LINT_GLOBAL)
	@$(HYPARSER) ./src/system env\_com\lint\hyparser\hydac_prefix.txt -$(HY_PARSER) -ap_tol -const_tol -pv_tol -pct_tol -pf_tol -hyRule
endef

#build targets for each application to build lib -> add dependency for output to _APP_LIBS to build all
# for core build_applib could be manually expanded instead and $(_OBJ_APPCODE) set based on fixed list?
# for app build rebuilder/tool output for each single app
define build_applib
# parameter-1 is the app name
# parameter-2 lists all dependencies(objects)
# parameter-3 lists all include paths
	_APP_LIBS += $(OUT_PATH)/src/apps/APP_$1.lib
#set includes used by compiler(target for object files)	, use autogenerated global/itf directories + app directories
$(OUT_PATH)/src/apps/APP_$1.lib:  _COMPILE_INCLUDE = $3 $(SUB_CC_INCLUDES_SYSTEM) $(SUB_CC_INCLUDES_ITF) $(SUB_CC_INCLUDES_GLOBAL) $(CC_INCLUDES_GLOBAL)
$(OUT_PATH)/src/apps/APP_$1.lib:  $2
ifdef OS
#läuft nur mit windows
	@$(RM) -f  "$(OUT_PATH)/src/apps/APP_OBJLIST_$1.txt"
	for %%f in ($2) do echo %%f >> "$(OUT_PATH)/src/apps/APP_OBJLIST_$1.txt"
	$(LDX) -r --mcpu=tc162 --export "$(APP_LD_GEN_PATH)/$1.export" -T $(APP_LD_GEN_PATH)/$1.ld -o "$(OUT_PATH)/src/apps/APP_$1.lib" --whole-archive @"$(OUT_PATH)/src/apps/APP_OBJLIST_$1.txt" $(_COMPILE_APP_LIBS)	
else
#default
	$(LDX) -r --mcpu=tc162 --export "$(APP_LD_GEN_PATH)/$1.export" -T $(APP_LD_GEN_PATH)/$1.ld -o "$(OUT_PATH)/src/apps/APP_$1.lib" --whole-archive $2 $(_COMPILE_APP_LIBS)
endif
	
	@echo Done linking APP_$1.lib
endef

# APP_DIRS is autogenerated by tool that also generates linker files/task config
APP_DIRS := $(notdir $(_APP_TASK_LIST))
# this generates build targets for each lib
$(foreach app,$(APP_DIRS),	$(eval $(call build_applib,$(app),$(SUB_OBJECTS_APP_$(app)),$(SUB_CC_INCLUDES_APP_$(app)))))





# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #


SKIP_GOALS := clean
.DEFAULT_GOAL := all
.PHONY: all prebuild postbuild clean

REBUILD_PARM  = -hw -$(TARGET_BIG) -rv$(BSP_SUBDIR) -pj$(OUTPUT_NAME) -s$(ROOT_PATH)\env\cenTtc2xxx\Hw\_setting\cen_$(TARGET_SMA)_hw_autoconfig.ach -t$(ROOT_PATH)\src\autoconfig.h
REBUILD_PARM += -objectlist -elib$(EXTERN_LIB_DIR) -ealib$(EXTERN_APP_LIB_DIR) -esrc$(SHARED_SRC_DIR) -easrc$(SHARED_APP_SRC_DIR)
ifeq ($(MEM_DLMU_AUTO_USE),YES)
REBUILD_PARM += -dlmu
endif

# clean object files and [re]generate app task list[s] and app task linker scripts
clean:
	$(HYDEL) $(OUT_PATH)
	$(HYREBUILD) $(REBUILD_PARM)
	$(CP) -f $(ROOT_PATH)\env\cenTtc2xxx\Hw\_setting\cen_$(TARGET_SMA)_hw_autoconfig.ach $(ROOT_PATH)\src\autoconfig.h
#	$(HYTASKCREATOR) -s $(APPS_SOURCE_FOLDER) -c $(_core_count) -a $(AUTOCODE_FOLDER) --genc $(APP_TASKCFG_GEN_PATH) --mk $(APP_MK_GEN_FILE) --ld $(APP_LD_GEN_PATH)


SKIP_GOALS := clean
.DEFAULT_GOAL := all
.PHONY: all clean




all:
	$(HYREBUILD) $(REBUILD_PARM) -check
	@$(HYVALIDATE) -$(RELEASE) -env    -uenv\_com
	@$(HYVALIDATE) -$(RELEASE) -env    -uenv\_utility
	@$(HYVALIDATE) -$(RELEASE) -env    -uenv\cenTtc2xxx\Hw
	@$(HYVALIDATE) -$(RELEASE) -lib    -uinclude\_lib\$(TARGET_BIG)\hw -iinclude -hw
	@$(HYVALIDATE) -$(RELEASE) -file -usrc\system\AUTO_CEN_$(TARGET_BIG)\_auto.ucc -usrc\system\AUTO_CEN_TTC2XXX\_auto.ucc
	$(foreach app,$(APP_DIRS),	$(call releasecheck_app,$(app)))
	$(HYAPICHECKER_CALL)
	@$(HYPARSER_CALL)
#	@$(HYDEPCLEANER) -p"$(ROOT_PATH)" -d"$(DEPCLEAN)"
	@$(HYREBUILD) $(REBUILD_PARM) -$(DEPCLEAN) -change
	@$(HW_PRE_MAKE)
	@echo Compiler optimization level: $(BUILD_OPT) $(BUILD_DFLT)
	@echo Compiler debugging info:     $(BUILD_DBG)
	@env\_com\make -s -f env\cenTtc2xxx\Hw\main_cen_ttc2xxx_hw.mk ECU_TYPE=$(ECU_TYPE) $(TARGET) -j$(BUILD_PARALLEL)
	@$(HW_POST_MAKE)
	@echo ***
ifeq ($(LINT_CHECK),YES)
	$(foreach app,$(APP_DIRS),	$(call lint_app,$(app)))
	$(call lint_core)
else
	@echo nolint
endif
	$(HYMAPSCAN) $(_map_file) $(TARGET_BIG)
	@$(HYEND) $(RELEASE)


$(TARGET) : $(_elf_file)
	@echo creating HEX file : $(_hex_file)
	@$(OBJ_COPY) -O ihex $< $(_hex_file)

#pad non-aligned holes
	$(SREC) $(_hex_file) -intel -fill 0x00 -within $(_hex_file) -intel -range-pad $(PFLASH_BLOCK_SIZE) -o $(_hex_file) -intel -obs=32

#TODO: for complete code(problem: not complete flash, just used app flash -> crc at fixed address at end of each core flash/in tasklist, at start caused problems)
#generate crc for tasklists
ifeq ($(_core_count),2)
	$(SREC) $(_hex_file)  -intel -fill 0x00 $(TASKLIST0_START_ADDR) $(TASKLIST0_END_ADDR) -crop $(TASKLIST0_CRC_END) $(TASKLIST0_END_ADDR)\
	                      -CRC32_Little_Endian $(TASKLIST0_START_ADDR) -crop $(TASKLIST0_START_ADDR) $(TASKLIST0_CRC_END) $(_hex_file)   \
	                      -intel -exclude $(TASKLIST0_START_ADDR) $(TASKLIST0_CRC_END) -o $(_hex_file) -intel -obs=32
	$(SREC) $(_hex_file)  -intel -fill 0x00 $(TASKLIST1_START_ADDR) $(TASKLIST1_END_ADDR) -crop $(TASKLIST1_CRC_END) $(TASKLIST1_END_ADDR)\
	                      -CRC32_Little_Endian $(TASKLIST1_START_ADDR) -crop $(TASKLIST1_START_ADDR) $(TASKLIST1_CRC_END) $(_hex_file)   \
	                      -intel -exclude $(TASKLIST1_START_ADDR) $(TASKLIST1_CRC_END) -o $(_hex_file) -intel -obs=32	
endif
ifeq ($(_core_count),3)
	$(SREC) $(_hex_file)  -intel -fill 0x00 $(TASKLIST0_START_ADDR) $(TASKLIST0_END_ADDR) -crop $(TASKLIST0_CRC_END) $(TASKLIST0_END_ADDR)\
	                      -CRC32_Little_Endian $(TASKLIST0_START_ADDR) -crop $(TASKLIST0_START_ADDR) $(TASKLIST0_CRC_END) $(_hex_file)   \
	                      -intel -exclude $(TASKLIST0_START_ADDR) $(TASKLIST0_CRC_END) -o $(_hex_file) -intel -obs=32
	$(SREC) $(_hex_file)  -intel -fill 0x00 $(TASKLIST1_START_ADDR) $(TASKLIST1_END_ADDR) -crop $(TASKLIST1_CRC_END) $(TASKLIST1_END_ADDR)\
	                      -CRC32_Little_Endian $(TASKLIST1_START_ADDR) -crop $(TASKLIST1_START_ADDR) $(TASKLIST1_CRC_END) $(_hex_file)   \
	                      -intel -exclude $(TASKLIST1_START_ADDR) $(TASKLIST1_CRC_END) -o $(_hex_file) -intel -obs=32
	$(SREC) $(_hex_file)  -intel -fill 0x00 $(TASKLIST2_START_ADDR) $(TASKLIST2_END_ADDR) -crop $(TASKLIST2_CRC_END) $(TASKLIST2_END_ADDR)\
	                      -CRC32_Little_Endian $(TASKLIST2_START_ADDR) -crop $(TASKLIST2_START_ADDR) $(TASKLIST2_CRC_END) $(_hex_file)   \
	                      -intel -exclude $(TASKLIST2_START_ADDR) $(TASKLIST2_CRC_END) -o $(_hex_file) -intel -obs=32
endif
ifeq ($(_core_count),6)
	$(SREC) $(_hex_file)  -intel -fill 0x00 $(TASKLIST0_START_ADDR) $(TASKLIST0_END_ADDR) -crop $(TASKLIST0_CRC_END) $(TASKLIST0_END_ADDR)\
	                      -CRC32_Little_Endian $(TASKLIST0_START_ADDR) -crop $(TASKLIST0_START_ADDR) $(TASKLIST0_CRC_END) $(_hex_file)   \
	                      -intel -exclude $(TASKLIST0_START_ADDR) $(TASKLIST0_CRC_END) -o $(_hex_file) -intel -obs=32
	$(SREC) $(_hex_file)  -intel -fill 0x00 $(TASKLIST1_START_ADDR) $(TASKLIST1_END_ADDR) -crop $(TASKLIST1_CRC_END) $(TASKLIST1_END_ADDR)\
	                      -CRC32_Little_Endian $(TASKLIST1_START_ADDR) -crop $(TASKLIST1_START_ADDR) $(TASKLIST1_CRC_END) $(_hex_file)   \
	                      -intel -exclude $(TASKLIST1_START_ADDR) $(TASKLIST1_CRC_END) -o $(_hex_file) -intel -obs=32
	$(SREC) $(_hex_file)  -intel -fill 0x00 $(TASKLIST2_START_ADDR) $(TASKLIST2_END_ADDR) -crop $(TASKLIST2_CRC_END) $(TASKLIST2_END_ADDR)\
	                      -CRC32_Little_Endian $(TASKLIST2_START_ADDR) -crop $(TASKLIST2_START_ADDR) $(TASKLIST2_CRC_END) $(_hex_file)   \
	                      -intel -exclude $(TASKLIST2_START_ADDR) $(TASKLIST2_CRC_END) -o $(_hex_file) -intel -obs=32
	$(SREC) $(_hex_file)  -intel -fill 0x00 $(TASKLIST3_START_ADDR) $(TASKLIST3_END_ADDR) -crop $(TASKLIST3_CRC_END) $(TASKLIST3_END_ADDR)\
	                      -CRC32_Little_Endian $(TASKLIST3_START_ADDR) -crop $(TASKLIST3_START_ADDR) $(TASKLIST3_CRC_END) $(_hex_file)   \
	                      -intel -exclude $(TASKLIST3_START_ADDR) $(TASKLIST3_CRC_END) -o $(_hex_file) -intel -obs=32
	$(SREC) $(_hex_file)  -intel -fill 0x00 $(TASKLIST4_START_ADDR) $(TASKLIST4_END_ADDR) -crop $(TASKLIST4_CRC_END) $(TASKLIST4_END_ADDR)\
	                      -CRC32_Little_Endian $(TASKLIST4_START_ADDR) -crop $(TASKLIST4_START_ADDR) $(TASKLIST4_CRC_END) $(_hex_file)   \
	                      -intel -exclude $(TASKLIST4_START_ADDR) $(TASKLIST4_CRC_END) -o $(_hex_file) -intel -obs=32
	$(SREC) $(_hex_file)  -intel -fill 0x00 $(TASKLIST5_START_ADDR) $(TASKLIST5_END_ADDR) -crop $(TASKLIST5_CRC_END) $(TASKLIST5_END_ADDR)\
	                      -CRC32_Little_Endian $(TASKLIST5_START_ADDR) -crop $(TASKLIST5_START_ADDR) $(TASKLIST5_CRC_END) $(_hex_file)   \
	                      -intel -exclude $(TASKLIST5_START_ADDR) $(TASKLIST5_CRC_END) -o $(_hex_file) -intel -obs=32	
endif

#create hex without tasklists
ifeq ($(_core_count),2)
	$(SREC)  '$(_hex_file)' -intel \
	-exclude $(TASKLIST0_START_ADDR) $(TASKLIST0_END_ADDR) -exclude $(TASKLIST1_START_ADDR) $(TASKLIST1_END_ADDR) \
	--o '$(_hex_file_part)' -intel -obs=32
endif
ifeq ($(_core_count),3)
# TTC2310/2385/2380 have only virtual Core2 flash(pflash2 is on last MB of pflash1),
#therefore we cannot exclude Tasklist1 because AddApdb seems to look at complete pflash1
	$(SREC)  '$(_hex_file)' -intel \
	-exclude $(TASKLIST0_START_ADDR) $(TASKLIST0_END_ADDR) \
	-exclude $(TASKLIST2_START_ADDR) $(TASKLIST2_END_ADDR) \
	--o '$(_hex_file_part)' -intel -obs=32
endif
ifeq ($(_core_count),6)
	$(SREC)  '$(_hex_file)' -intel \
	-exclude $(TASKLIST0_START_ADDR) $(TASKLIST0_END_ADDR) -exclude $(TASKLIST1_START_ADDR) $(TASKLIST1_END_ADDR) \
	-exclude $(TASKLIST2_START_ADDR) $(TASKLIST2_END_ADDR) -exclude $(TASKLIST3_START_ADDR) $(TASKLIST3_END_ADDR) \
	-exclude $(TASKLIST4_START_ADDR) $(TASKLIST4_END_ADDR) -exclude $(TASKLIST5_START_ADDR) $(TASKLIST5_END_ADDR) \
	--o '$(_hex_file_part)' -intel -obs=32
endif

#generate apdb over complete sys/app code
	@echo new HEX file (add the apdb sector): $(_hex_file_apdb)
	$(ADDAPDB) -t $(_HW_TYPE_) \
               -w 32 -f I -i $(_apdb_path) \
               $(if $(variant_CORE_APP_REGIONS),-a $(variant_CORE_APP_REGIONS), -v 5.0.0 -k $(PUB_KEY) $(TARGET_XML)) \
               $(_hex_file_part) $(_hex_file_apdb)	          

#merge tasklist and code+apdb back together
ifeq ($(_core_count),2)
	@$(SREC)  '$(_hex_file_apdb)' -intel \
	'$(_hex_file)' -intel -crop $(TASKLIST0_START_ADDR) $(TASKLIST0_END_ADDR) \
	'$(_hex_file)' -intel -crop $(TASKLIST1_START_ADDR) $(TASKLIST1_END_ADDR) \
	--o '$(_hex_file)' -intel -obs=32
endif

# TTC2310/2385/2380 have only virtual Core2 flash(pflash2 is on last MB of pflash1),
#therefore we cannot crop Tasklist1 because AddApdb seems to look at complete pflash1
ifeq ($(_core_count),3)
	$(SREC)  '$(_hex_file_apdb)' -intel \
	'$(_hex_file)' -intel -crop $(TASKLIST0_START_ADDR) $(TASKLIST0_END_ADDR) \
	'$(_hex_file)' -intel -crop $(TASKLIST2_START_ADDR) $(TASKLIST2_END_ADDR) \
	--o '$(_hex_file)' -intel -obs=32
endif

ifeq ($(_core_count),6)
	@$(SREC)  '$(_hex_file_apdb)' -intel \
	'$(_hex_file)' -intel -crop $(TASKLIST0_START_ADDR) $(TASKLIST0_END_ADDR) \
	'$(_hex_file)' -intel -crop $(TASKLIST1_START_ADDR) $(TASKLIST1_END_ADDR) \
	'$(_hex_file)' -intel -crop $(TASKLIST2_START_ADDR) $(TASKLIST2_END_ADDR) \
	'$(_hex_file)' -intel -crop $(TASKLIST3_START_ADDR) $(TASKLIST3_END_ADDR) \
	'$(_hex_file)' -intel -crop $(TASKLIST4_START_ADDR) $(TASKLIST4_END_ADDR) \
	'$(_hex_file)' -intel -crop $(TASKLIST5_START_ADDR) $(TASKLIST5_END_ADDR) \
	--o '$(_hex_file)' -intel -obs=32
endif


	$(ECHO) delete the normal HEX files (without the apdb)
	@$(RM) $(_hex_file_apdb)
	@$(RM) $(_hex_file_part)

# This is if we just calculate APDB over Core0
#crop hex to only include core0 for apdb calculation
#	$(SREC) '$(_hex_file)' -intel -crop $(FLASH_START_CORE0) $(FLASH_END_CORE0) -o  '$(_hex_file_core0)' -intel -obs=32
#use only core0 for apdb calculation
#	$(ADDAPDB) -t $(_HW_TYPE_) -v 5.0.0 -w 32 -f I -k '$(PUB_KEY)' -i '$(_apdb_path)' '$(TARGET_XML)' '$(_hex_file_core0)' '$(_hex_file_core0_apdb)'
#merge core0 hex with apdb back with complete hex
#	$(SREC)  '$(_hex_file_core0_apdb)' -intel '$(_hex_file)' -intel -exclude $(FLASH_START_CORE0) $(TASKLIST0_END_ADDR) -o '$(_hex_file_apdb)' -intel -obs=32




$(_elf_file): $(_GLOBAL_OBJECTS) $(_APP_LIBS) $(USER_SYSTEM_CODE_LIB) $(_COMPILE_MASTER_LIBS)
	@echo linking: $(_elf_file)
	@echo against: $(L_FILE)
	@echo Lib Files: $(_APP_LIBS) $(_COMPILE_MASTER_LIBS)
	$(LD) -o $@ $(_GLOBAL_OBJECTS) $(_APP_LIBS) -Wl,-Map=$(_map_file),--cref \
		-Wl,--start-group -Wl,--whole-archive $(TTC_BSP_FILE) \
		-Wl,--no-whole-archive $(TTC_LIB_FILES) \
		-Wl,--whole-archive $(USER_SYSTEM_CODE_LIB) $(_COMPILE_MASTER_LIBS) \
		-Wl,--no-whole-archive -lstdc++ -Wl,--end-group $(LINKER_INCLUDE) $(L_FLAGS) -T$(L_FILE)
