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
#	$Filename:  main_cen_ttc2xxx_pc.mk
#	$Version:   1.0
#	$Date:      30.10.2020
#	$Author:    Norman Pagel $
#
####################################################################################################

FAMILY_BIG =TTC2XXX
CEN_GENERAL_SYSTEM =PC



### ECU-TYPE ###

ifeq ($(ECU_TYPE),TTC2038)
TARGET_BIG = TTC2038
TARGET_SMA = ttc2038
AUTOCODE_FOLDER = AUTO_CEN_TTC2038
_core_count := 2
endif
ifeq ($(ECU_TYPE),TTC2310)
TARGET_BIG = TTC2310
TARGET_SMA = ttc2310
AUTOCODE_FOLDER = AUTO_CEN_TTC2310
_core_count := 3
endif
ifeq ($(ECU_TYPE),TTC2380)
TARGET_BIG = TTC2380
TARGET_SMA = ttc2380
AUTOCODE_FOLDER = AUTO_CEN_TTC2380
_core_count := 3
endif
ifeq ($(ECU_TYPE),TTC2385)
TARGET_BIG = TTC2385
TARGET_SMA = ttc2385
AUTOCODE_FOLDER = AUTO_CEN_TTC2385
_core_count := 3
endif
ifeq ($(ECU_TYPE),TTC2390)
TARGET_BIG = TTC2390
TARGET_SMA = ttc2390
AUTOCODE_FOLDER = AUTO_CEN_TTC2390
_core_count := 6
endif
ifeq ($(ECU_TYPE),TTC2740)
TARGET_BIG = TTC2740
TARGET_SMA = ttc2740
AUTOCODE_FOLDER = AUTO_CEN_TTC2740
_core_count := 6
endif
ifeq ($(ECU_TYPE),TTC2785)
TARGET_BIG = TTC2785
TARGET_SMA = ttc2785
AUTOCODE_FOLDER = AUTO_CEN_TTC2785
_core_count := 6
endif

include env/project.mk
include env/general_setting.mk
include env/_com/general.mk

# Compiler setting 
include env/cenTtc2xxx/Pc/_setting/cen_ttc2xxx_pc_compiler_settings.mk




OUT_PATH = ./_debug/cen_pc/$(TARGET_BIG)

APP_MK_GEN_FILE := $(OUT_PATH)/_mk/appcfg.mk
APP_TASKCFG_GEN_PATH := src/system/AUTO_TASKS
APPS_SOURCE_FOLDER := src/apps

#include auto generated list of app folders, in minproject "-" to ignore error during first clean
-include $(APP_MK_GEN_FILE)

ROOT_PATH =.
LINT_PATH =$(ROOT_PATH)

BSP_SUBDIR     = ./env/cenTtc2xxx/Hw/V_01_01
TTC_PATH       = $(BSP_SUBDIR)/$(TARGET_SMA)/dist
TTC_API_PATH   = $(TTC_PATH)/api
TTC_TYPES_PATH = $(TTC_PATH)/types

REBUILD_PARM  = -pc -$(TARGET_BIG) -rv$(BSP_SUBDIR) -pj$(OUTPUT_NAME) -s$(ROOT_PATH)\env\cenTtc2xxx\pc\_setting\cen_$(TARGET_SMA)_pc_autoconfig.ach -t$(ROOT_PATH)\src\autoconfig.h
REBUILD_PARM += -objectlist -elib$(EXTERN_LIB_DIR) -ealib$(EXTERN_APP_LIB_DIR) -esrc$(SHARED_SRC_DIR) -easrc$(SHARED_APP_SRC_DIR)

####################################################################################################
# Include paths to header filesDPDrv
####################################################################################################


####################################################################################################
# Path to libraries which should be included
####################################################################################################

LIBS = $(LIB_PC_INTERN)

USER_SYSTEM_CODE_LIB = $(OUT_PATH)/src/system/system.a

# submakefile copied from hw makefile
-include env\cenTtc2xxx\Pc\sub_cen_ttc2xxx_pc.mk


CORE_BAS_STD_LIB = CEN_$(TARGET_BIG)_PC_CoreBasStd.a
#MATCH_MASTER_LIB_FILE = CEN_$(TARGET_BIG)_PC_MasterLib.a
MATCH_MASTER_LIB_FILE = CEN_$(TARGET_BIG)_PC_MasterLib.dll
_COMPILE_LIBS = $(filter-out %$(MATCH_MASTER_LIB_FILE),$(SUB_LIB_EXT))
#MATCH_MASTER_LIB = $(filter %$(MATCH_MASTER_LIB_FILE),$(SUB_LIB_EXT))
MATCH_MASTER_LIB = ./include/_lib/$(TARGET_BIG)/pc/core/$(MATCH_MASTER_LIB_FILE)


###################################################################################################
# b. Compiler, assembler and linker options
###################################################################################################

CFLAGS        += -Wall -O0 -fshort-enums -std=c11 -DDEBUG  -D__TC162__ -D_MAKE_CORE_COUNT_=$(_core_count)
#disabling pxdef stuff:
CFLAGS        += -Wno-attributes -DPOSTPONED

AS_FLAGS        +=
LINKER_FLAGS    += -Wl,-Map,$(OUT_PATH)/$(OUTPUT_NAME).map

####################################################################################################
# c. DON'T EDIT SOMETHING BELOW THIS LINE
####################################################################################################

TARGET      = $(OUT_PATH)/$(OUTPUT_NAME).exe

LINT_RULE += -e835 -e19 -d__attribute__(x) -d__TC162__ -d_MAKE_CORE_COUNT_=$(_core_count)

# run lint/hyparser for specific app
# parameter-1 is the app name
define lint_app
	@echo Run lint/hyparser for App $1
	@$(LINT) -Isrc -Iinclude $(SUB_LINT_ITF) $(SUB_CC_INCLUDES_GLOBAL) $(SUB_LINT_APP_$1)
	@$(HYPARSER) ./src/apps/$1 env\_com\lint\hyparser\hydac_prefix.txt -$(HY_PARSER) -ap_tol -const_tol -pv_tol -pct_tol -pf_tol -hyRule

endef

# run release check(hyvalidate) for specific app autocode
# currently ignored if _auto.ucc does not exist
# parameter-1 is the app name
define releasecheck_app
	@echo Run HyValidate for App $1
	@$(HYVALIDATE) -$(RELEASE) -file -usrc\apps\$1\AUTO_CEN_$(TARGET_BIG)\_auto.ucc -usrc\apps\$1\AUTO_CEN_TTC2XXX\_auto.ucc

endef


# filter out AUTO_TASKS directory as long as no lint guard is used or hyrebuilder doesn't remove this from lists
AUTO_TASKS_DIR := AUTO_TASKS
SUB_LINT_system_filtered := $(filter-out %AppTaskCfg.c,$(filter-out %$(AUTO_TASKS_DIR),$(SUB_LINT_SYSTEM)))
define lint_core
	@echo Run lint for system files	
	@$(LINT) -Isrc  $(SUB_LINT_ITF) $(SUB_CC_INCLUDES_ITF) $(SUB_LINT_system_filtered) $(SUB_LINT_GLOBAL)
	@$(HYPARSER) ./src/system env\_com\lint\hyparser\hydac_prefix.txt -$(HY_PARSER) -ap_tol -const_tol -pv_tol -pct_tol -pf_tol -hyRule
endef


# clear _APP_LIBS will be filled with build_applib
_APP_DLLS =

#build targets for each application to build dlls -> add dependency for output to _APP_DLLS to build all
# for app build rebuilder/tool output for each single app 
define build_applib
# parameter-1 is the app name
# parameter-2 lists all dependencies(objects)
# parameter-3 lists all include paths
	_APP_DLLS += $(OUT_PATH)/APP_$1.dll 
#set includes used by compiler(target for object files)	, use autogenerated global/itf directories + app directories
$(OUT_PATH)/APP_$1.dll : _COMPILE_INCLUDE = $3 $(SUB_CC_INCLUDES_ITF) $(SUB_CC_INCLUDES_GLOBAL) $(SUB_CC_INCLUDES_SYSTEM)
$(OUT_PATH)/APP_$1.dll : $(_COMPILE_LIBS) $2 $(LIBS)
#	@echo Obj for $1: $2
#	@echo Includes $1: $3
#	$(CC) -O0 -shared -o $(OUT_PATH)/APP_$1.dll -Wl,--start-group $2 $(_COMPILE_LIBS) $(LIBS) $(MATCH_MASTER_LIB) -Wl,--end-group -Wl,--enable-auto-import
	
ifdef OS
#läuft nur mit windows
	@$(RM) -f  "$(OUT_PATH)/src/apps/APP_OBJLIST_$1.txt"
	for %%f in ($2) do echo %%f >> "$(OUT_PATH)/src/apps/APP_OBJLIST_$1.txt"
	$(CC) -O0 -shared -o $(OUT_PATH)/APP_$1.dll -Wl,--start-group @"$(OUT_PATH)/src/apps/APP_OBJLIST_$1.txt" $(_COMPILE_LIBS) $(LIBS) $(MATCH_MASTER_LIB) -Wl,--end-group -Wl,--enable-auto-import
		
else
#default
	$(CC) -O0 -shared -o $(OUT_PATH)/APP_$1.dll -Wl,--start-group $2 $(_COMPILE_LIBS) $(LIBS) $(MATCH_MASTER_LIB) -Wl,--end-group -Wl,--enable-auto-import
endif
	
	@echo Done linking APP_$1.dll
endef


# APP_DIRS is autogenerated by tool that also generates linker files/task config
APP_DIRS := $(notdir $(_APP_TASK_LIST)) 
# this generates build targets for each lib
$(foreach app,$(APP_DIRS),	$(eval $(call build_applib,$(app),$(SUB_OBJECTS_APP_$(app)),$(SUB_CC_INCLUDES_APP_$(app)))))




SKIP_GOALS := clean
.DEFAULT_GOAL := all
#.PHONY: all prebuild postbuild clean

.PHONY: all


all:
	$(HYREBUILD) $(REBUILD_PARM) -check
	@$(HYVALIDATE) -$(RELEASE) -env    -uenv\_com 
	@$(HYVALIDATE) -$(RELEASE) -env    -uenv\_utility 
	@$(HYVALIDATE) -$(RELEASE) -env    -uenv\cenTtc2xxx\Pc 
	@$(HYVALIDATE) -$(RELEASE) -lib    -uinclude\_lib\$(TARGET_BIG)\pc -iinclude -pc
	@$(HYVALIDATE) -$(RELEASE) -file -usrc\system\AUTO_CEN_$(TARGET_BIG)\_auto.ucc -usrc\system\AUTO_CEN_TTC2XXX\_auto.ucc
	$(foreach app,$(APP_DIRS),	$(call releasecheck_app,$(app)))
	$(HYAPICHECKER_CALL)
#	@$(HYDEPCLEANER) -p"$(ROOT_PATH)" -d"$(DEPCLEAN)"
	@$(HYREBUILD) $(REBUILD_PARM) -$(DEPCLEAN) -change
	@$(PC_PRE_MAKE)
	@echo Compiler optimization level: $(BUILD_OPT) $(BUILD_DFLT)
	@echo Compiler debugging info:     $(BUILD_DBG)
	@env\_com\make -s -f env\cenTtc2xxx\Pc\main_cen_ttc2xxx_pc.mk ECU_TYPE=$(ECU_TYPE) $(TARGET) -j$(BUILD_PARALLEL)  
	@$(PC_POST_MAKE)
	@$(HYMAPSCAN) $(TARGET).map PC 
	@echo ***
ifeq ($(LINT_CHECK),YES)   
	$(foreach app,$(APP_DIRS),	$(call lint_app,$(app)))
	$(call lint_core)
else
	@echo nolint
endif	
	@$(HYEND) $(RELEASE)



$(TARGET):  _COMPILE_INCLUDE = $(SUB_CC_INCLUDES_ITF) $(SUB_CC_INCLUDES_GLOBAL) $(SUB_CC_INCLUDES_SYSTEM)
$(TARGET):  $(SUB_OBJECTS_GLOBAL) $(USER_SYSTEM_CODE_LIB) $(LIBS) $(_APP_DLLS) $(MATCH_MASTER_LIB)
	$(COPY) $(MATCH_MASTER_LIB) $(OUT_PATH)/$(MATCH_MASTER_LIB_FILE)
	$(CC) -o $(TARGET)  -Wl,--start-group $(SUB_LIBS_GLOBAL) $^ -Wl,--end-group
	@$(MINGW_PATH)\bin\size $(TARGET) > $(TARGET).map


####################################################################################################
# d. Build rulee
####################################################################################################

#create temporary lib for user system code
$(USER_SYSTEM_CODE_LIB): _COMPILE_INCLUDE = $(SUB_CC_INCLUDES_ITF) $(SUB_CC_INCLUDES_SYSTEM) $(SUB_CC_INCLUDES_GLOBAL)
$(USER_SYSTEM_CODE_LIB): $(SUB_OBJECTS_SYSTEM)
	@echo Create $@
	$(MINGW_PATH)\bin\ar -r $@ $^ $(SUB_LIB_GLOBAL)



$(OUT_PATH)/%.o: %.c
	@echo Building object $@
	$(CC) -g -c -o $@ $< $(CFLAGS) $(_COMPILE_INCLUDE) $(CC_INCLUDES)

####################################################################################################
# e. other targets
####################################################################################################


# clean object files and [re]generate app task list[s] and app task linker scripts	
clean:
	$(HYTERMINAT) $(OUT_PATH)/$(OUTPUT_NAME).exe
	$(HYDEL) $(OUT_PATH)/src/ 
	$(HYDEL) $(OUT_PATH)
	$(HYREBUILD) $(REBUILD_PARM)

end:
	@echo ================================================
	@echo      Successfully build $(shell time /t) $(shell date /t) 
	@echo ================================================
