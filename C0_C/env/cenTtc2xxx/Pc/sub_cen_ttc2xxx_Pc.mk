### Build with HyRebuilder Version: 06.11.03 ####

SUB_CC_INCLUDES_GLOBAL = \
-I$(ROOT_PATH)/src \
-I$(ROOT_PATH)/src/apps

SUB_CC_INCLUDES_ITF = \
-I$(ROOT_PATH)/include \
-I$(ROOT_PATH)/include/basic \
-I$(ROOT_PATH)/include/core \
-I$(ROOT_PATH)/include/core/board \
-I$(ROOT_PATH)/include/core/pin \
-I$(ROOT_PATH)/include/library \
-I$(ROOT_PATH)/include/library/standard \
-I$(ROOT_PATH)/include/library/testsuite \
-I$(ROOT_PATH)/include/library/testsuite/cunit \
-I$(ROOT_PATH)/include/library/testsuite/cunit/inc \
-I$(ROOT_PATH)/include/library/testsuite/cvtest \
-I$(ROOT_PATH)/include/library/testsuite/script \
-I$(ROOT_PATH)/include/library/testsuite/script/inc

SUB_CC_INCLUDES_SYSTEM = \
-I$(ROOT_PATH)/src/system \
-I$(ROOT_PATH)/src/system/AUTO_CEN_TTC2038 \
-I$(ROOT_PATH)/src/system/AUTO_TASKS

SUB_CC_INCLUDES_APP_Alpha = \
-I$(ROOT_PATH)/src/apps/Alpha \
-I$(ROOT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038

SUB_CC_INCLUDES_APP_Beta0 = \
-I$(ROOT_PATH)/src/apps/Beta0 \
-I$(ROOT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038

SUB_CC_INCLUDES_APP_Beta1 = \
-I$(ROOT_PATH)/src/apps/Beta1 \
-I$(ROOT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038

SUB_LIB_EXT = \
$(ROOT_PATH)/include/_lib/TTC2038/pc/core/CEN_TTC2038_PC_CoreBasStd.a

SUB_OBJECTS_GLOBAL = \
$(OUT_PATH)/src/main_cen.o

SUB_LIB_GLOBAL =

SUB_OBJECTS_SYSTEM = \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2038/Sys_BloAcc.o \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2038/Sys_CanAcc.o \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2038/Sys_Ecu.o \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2038/Sys_Pin.o \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2038/Sys_PtcAcc.o \
$(OUT_PATH)/src/system/AUTO_TASKS/AppTaskCfg.o \
$(OUT_PATH)/src/system/SysBsp.o \
$(OUT_PATH)/src/system/SysCode.o

SUB_OBJECTS_APP_Alpha = \
$(OUT_PATH)/src/apps/Alpha/AppCode.o \
$(OUT_PATH)/src/apps/Alpha/AppMain.o \
$(OUT_PATH)/src/apps/Alpha/AppMem.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/App_CanAcc.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/App_CanSigRec.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/App_Cfg.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/App_Db.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/App_Db_Acc.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/App_LibTab.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/App_Pin.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/CfgAdc.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/CfgDac.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/CfgErr.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_CBuf.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_CBus.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_CRcv.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_CSnd.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_Exc.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_Fla.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_LibRegistry.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_Sil.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_Ver.o \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_VerExt.o

SUB_OBJECTS_APP_Beta0 = \
$(OUT_PATH)/src/apps/Beta0/AppCode.o \
$(OUT_PATH)/src/apps/Beta0/AppMain.o \
$(OUT_PATH)/src/apps/Beta0/AppMem.o \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/App_CanAcc.o \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/App_CanSigRec.o \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/App_Cfg.o \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/App_Db.o \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/App_Db_Acc.o \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/App_LibTab.o \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/App_Pin.o \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/CfgAdc.o \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/Cfg_CBuf.o \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/Cfg_CBus.o \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/Cfg_CRcv.o \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/Cfg_CSnd.o \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/Cfg_LibRegistry.o \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/Cfg_Ver.o

SUB_OBJECTS_APP_Beta1 = \
$(OUT_PATH)/src/apps/Beta1/AppCode.o \
$(OUT_PATH)/src/apps/Beta1/AppMain.o \
$(OUT_PATH)/src/apps/Beta1/AppMem.o \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/App_CanAcc.o \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/App_Cfg.o \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/App_Db.o \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/App_Db_Acc.o \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/App_LibTab.o \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/App_Pin.o \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/CfgDac.o \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/Cfg_CBus.o \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/Cfg_LibRegistry.o \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/Cfg_Ver.o

SUB_LINT_GLOBAL = \
	$(LINT_PATH)\src\main_cen.c

SUB_LINT_ITF = \
-I$(ROOT_PATH)/include \
-I$(LINT_PATH)\include\basic \
-I$(LINT_PATH)\include\core \
-I$(LINT_PATH)\include\core\board \
-I$(LINT_PATH)\include\core\pin \
-I$(LINT_PATH)\include\library \
-I$(LINT_PATH)\include\library\standard \
-I$(LINT_PATH)\include\library\testsuite \
-I$(LINT_PATH)\include\library\testsuite\cunit \
-I$(LINT_PATH)\include\library\testsuite\cunit\inc \
-I$(LINT_PATH)\include\library\testsuite\cvtest \
-I$(LINT_PATH)\include\library\testsuite\script \
-I$(LINT_PATH)\include\library\testsuite\script\inc

SUB_LINT_SYSTEM = \
-I$(LINT_PATH)\src\system \
-I$(LINT_PATH)\src\system\AUTO_CEN_TTC2038 \
-I$(LINT_PATH)\src\system\AUTO_TASKS \
	$(LINT_PATH)\src\system\AUTO_CEN_TTC2038\Sys_BloAcc.c \
	$(LINT_PATH)\src\system\AUTO_CEN_TTC2038\Sys_CanAcc.c \
	$(LINT_PATH)\src\system\AUTO_CEN_TTC2038\Sys_Ecu.c \
	$(LINT_PATH)\src\system\AUTO_CEN_TTC2038\Sys_Pin.c \
	$(LINT_PATH)\src\system\AUTO_CEN_TTC2038\Sys_PtcAcc.c \
	$(LINT_PATH)\src\system\AUTO_TASKS\AppTaskCfg.c \
	$(LINT_PATH)\src\system\SysBsp.c \
	$(LINT_PATH)\src\system\SysCode.c

SUB_LINT_APP_Alpha = \
-I$(LINT_PATH)\src\apps\Alpha \
-I$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038 \
	$(LINT_PATH)\src\apps\Alpha\AppCode.c \
	$(LINT_PATH)\src\apps\Alpha\AppMain.c \
	$(LINT_PATH)\src\apps\Alpha\AppMem.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\App_CanAcc.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\App_CanSigRec.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\App_Cfg.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\App_Db.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\App_Db_Acc.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\App_LibTab.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\App_Pin.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\CfgAdc.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\CfgDac.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\CfgErr.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\Cfg_CBuf.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\Cfg_CBus.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\Cfg_CRcv.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\Cfg_CSnd.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\Cfg_Exc.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\Cfg_Fla.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\Cfg_LibRegistry.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\Cfg_Sil.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\Cfg_Ver.c \
	$(LINT_PATH)\src\apps\Alpha\AUTO_CEN_TTC2038\Cfg_VerExt.c

SUB_LINT_APP_Beta0 = \
-I$(LINT_PATH)\src\apps\Beta0 \
-I$(LINT_PATH)\src\apps\Beta0\AUTO_CEN_TTC2038 \
	$(LINT_PATH)\src\apps\Beta0\AppCode.c \
	$(LINT_PATH)\src\apps\Beta0\AppMain.c \
	$(LINT_PATH)\src\apps\Beta0\AppMem.c \
	$(LINT_PATH)\src\apps\Beta0\AUTO_CEN_TTC2038\App_CanAcc.c \
	$(LINT_PATH)\src\apps\Beta0\AUTO_CEN_TTC2038\App_CanSigRec.c \
	$(LINT_PATH)\src\apps\Beta0\AUTO_CEN_TTC2038\App_Cfg.c \
	$(LINT_PATH)\src\apps\Beta0\AUTO_CEN_TTC2038\App_Db.c \
	$(LINT_PATH)\src\apps\Beta0\AUTO_CEN_TTC2038\App_Db_Acc.c \
	$(LINT_PATH)\src\apps\Beta0\AUTO_CEN_TTC2038\App_LibTab.c \
	$(LINT_PATH)\src\apps\Beta0\AUTO_CEN_TTC2038\App_Pin.c \
	$(LINT_PATH)\src\apps\Beta0\AUTO_CEN_TTC2038\CfgAdc.c \
	$(LINT_PATH)\src\apps\Beta0\AUTO_CEN_TTC2038\Cfg_CBuf.c \
	$(LINT_PATH)\src\apps\Beta0\AUTO_CEN_TTC2038\Cfg_CBus.c \
	$(LINT_PATH)\src\apps\Beta0\AUTO_CEN_TTC2038\Cfg_CRcv.c \
	$(LINT_PATH)\src\apps\Beta0\AUTO_CEN_TTC2038\Cfg_CSnd.c \
	$(LINT_PATH)\src\apps\Beta0\AUTO_CEN_TTC2038\Cfg_LibRegistry.c \
	$(LINT_PATH)\src\apps\Beta0\AUTO_CEN_TTC2038\Cfg_Ver.c

SUB_LINT_APP_Beta1 = \
-I$(LINT_PATH)\src\apps\Beta1 \
-I$(LINT_PATH)\src\apps\Beta1\AUTO_CEN_TTC2038 \
	$(LINT_PATH)\src\apps\Beta1\AppCode.c \
	$(LINT_PATH)\src\apps\Beta1\AppMain.c \
	$(LINT_PATH)\src\apps\Beta1\AppMem.c \
	$(LINT_PATH)\src\apps\Beta1\AUTO_CEN_TTC2038\App_CanAcc.c \
	$(LINT_PATH)\src\apps\Beta1\AUTO_CEN_TTC2038\App_Cfg.c \
	$(LINT_PATH)\src\apps\Beta1\AUTO_CEN_TTC2038\App_Db.c \
	$(LINT_PATH)\src\apps\Beta1\AUTO_CEN_TTC2038\App_Db_Acc.c \
	$(LINT_PATH)\src\apps\Beta1\AUTO_CEN_TTC2038\App_LibTab.c \
	$(LINT_PATH)\src\apps\Beta1\AUTO_CEN_TTC2038\App_Pin.c \
	$(LINT_PATH)\src\apps\Beta1\AUTO_CEN_TTC2038\CfgDac.c \
	$(LINT_PATH)\src\apps\Beta1\AUTO_CEN_TTC2038\Cfg_CBus.c \
	$(LINT_PATH)\src\apps\Beta1\AUTO_CEN_TTC2038\Cfg_LibRegistry.c \
	$(LINT_PATH)\src\apps\Beta1\AUTO_CEN_TTC2038\Cfg_Ver.c