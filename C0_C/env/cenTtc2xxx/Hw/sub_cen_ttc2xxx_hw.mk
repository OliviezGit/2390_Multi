### Build with HyRebuilder Version: 06.11.03 ####

SUB_CC_INCLUDES_GLOBAL = \
-I"$(ROOT_PATH)/src" \
-I"$(ROOT_PATH)/src/apps"

SUB_CC_INCLUDES_ITF = \
-I$(ROOT_PATH)/include \
-I$(ROOT_PATH)/include/basic \
-I$(ROOT_PATH)/include/core \
-I$(ROOT_PATH)/include/core/board \
-I$(ROOT_PATH)/include/core/pin \
-I$(ROOT_PATH)/include/library \
-I$(ROOT_PATH)/include/library/standard \
-I$(ROOT_PATH)/include/library/testsuite \
-I$(ROOT_PATH)/include/library/testsuite/cvtest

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
$(ROOT_PATH)/include/_lib/TTC2038/hw/core/CEN_TTC2038_HW_CoreBasStd.lib \
$(ROOT_PATH)/include/_lib/TTC2038/hw/core/CEN_TTC2038_HW_MasterLib.lib

SUB_OBJECTS_GLOBAL = \
$(OUT_PATH)/src/main_cen.obj

SUB_LIB_GLOBAL =

SUB_OBJECTS_SYSTEM = \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2038/Sys_BloAcc.obj \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2038/Sys_CanAcc.obj \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2038/Sys_Ecu.obj \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2038/Sys_Pin.obj \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2038/Sys_PtcAcc.obj \
$(OUT_PATH)/src/system/AUTO_TASKS/AppTaskCfg.obj \
$(OUT_PATH)/src/system/SysBsp.obj \
$(OUT_PATH)/src/system/SysCode.obj

SUB_OBJECTS_APP_Alpha = \
$(OUT_PATH)/src/apps/Alpha/AppCode.obj \
$(OUT_PATH)/src/apps/Alpha/AppMain.obj \
$(OUT_PATH)/src/apps/Alpha/AppMem.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/App_CanAcc.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/App_CanSigRec.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/App_Cfg.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/App_Db.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/App_Db_Acc.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/App_LibTab.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/App_Pin.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/CfgAdc.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/CfgDac.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/CfgErr.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_CBuf.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_CBus.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_CRcv.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_CSnd.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_Exc.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_Fla.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_LibRegistry.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_Sil.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_Ver.obj \
$(OUT_PATH)/src/apps/Alpha/AUTO_CEN_TTC2038/Cfg_VerExt.obj

SUB_OBJECTS_APP_Beta0 = \
$(OUT_PATH)/src/apps/Beta0/AppCode.obj \
$(OUT_PATH)/src/apps/Beta0/AppMain.obj \
$(OUT_PATH)/src/apps/Beta0/AppMem.obj \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/App_CanAcc.obj \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/App_CanSigRec.obj \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/App_Cfg.obj \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/App_Db.obj \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/App_Db_Acc.obj \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/App_LibTab.obj \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/App_Pin.obj \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/CfgAdc.obj \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/Cfg_CBuf.obj \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/Cfg_CBus.obj \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/Cfg_CRcv.obj \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/Cfg_CSnd.obj \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/Cfg_LibRegistry.obj \
$(OUT_PATH)/src/apps/Beta0/AUTO_CEN_TTC2038/Cfg_Ver.obj

SUB_OBJECTS_APP_Beta1 = \
$(OUT_PATH)/src/apps/Beta1/AppCode.obj \
$(OUT_PATH)/src/apps/Beta1/AppMain.obj \
$(OUT_PATH)/src/apps/Beta1/AppMem.obj \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/App_CanAcc.obj \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/App_Cfg.obj \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/App_Db.obj \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/App_Db_Acc.obj \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/App_LibTab.obj \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/App_Pin.obj \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/CfgDac.obj \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/Cfg_CBus.obj \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/Cfg_LibRegistry.obj \
$(OUT_PATH)/src/apps/Beta1/AUTO_CEN_TTC2038/Cfg_Ver.obj

SUB_LINT_GLOBAL = \
-I$(LINT_PATH)\src \
-I$(LINT_PATH)\src\apps \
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
-I$(LINT_PATH)\include\library\testsuite\cvtest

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