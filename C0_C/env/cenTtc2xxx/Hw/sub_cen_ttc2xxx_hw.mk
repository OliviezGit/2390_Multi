### Build with HyRebuilder Version: 06.11.03 ####

SUB_CC_INCLUDES_GLOBAL = \
-I"$(ROOT_PATH)/src" \
-I"$(ROOT_PATH)/src/apps" \
-I"$(ROOT_PATH)/src/_UnitTests" \
-I"$(ROOT_PATH)/src/_UnitTests/App01" \
-I"$(ROOT_PATH)/src/_UnitTests/App01/Dataset"

SUB_CC_INCLUDES_ITF = \
-I$(ROOT_PATH)/include \
-I$(ROOT_PATH)/include/basic \
-I$(ROOT_PATH)/include/core \
-I$(ROOT_PATH)/include/core/board \
-I$(ROOT_PATH)/include/core/pin \
-I$(ROOT_PATH)/include/library \
-I$(ROOT_PATH)/include/library/signal \
-I$(ROOT_PATH)/include/library/signal/SigDbo \
-I$(ROOT_PATH)/include/library/signal/SigDeadTim \
-I$(ROOT_PATH)/include/library/signal/SigDelay \
-I$(ROOT_PATH)/include/library/signal/SigFloatMath \
-I$(ROOT_PATH)/include/library/signal/SigI \
-I$(ROOT_PATH)/include/library/signal/SigInAnaDbl \
-I$(ROOT_PATH)/include/library/signal/SigLut \
-I$(ROOT_PATH)/include/library/signal/SigLutd \
-I$(ROOT_PATH)/include/library/signal/SigPdt1 \
-I$(ROOT_PATH)/include/library/signal/SigPid \
-I$(ROOT_PATH)/include/library/signal/SigPt1 \
-I$(ROOT_PATH)/include/library/signal/SigRamp \
-I$(ROOT_PATH)/include/library/signal/SigSwd \
-I$(ROOT_PATH)/include/library/signal/SigSwiDbl \
-I$(ROOT_PATH)/include/library/signal/SigTrigger \
-I$(ROOT_PATH)/include/library/standard \
-I$(ROOT_PATH)/include/library/testsuite \
-I$(ROOT_PATH)/include/library/testsuite/cvtest \
-I$(ROOT_PATH)/include/protocol \
-I$(ROOT_PATH)/include/protocol/PtcDmx \
-I$(ROOT_PATH)/include/protocol/PtcUds

SUB_CC_INCLUDES_SYSTEM = \
-I$(ROOT_PATH)/src/system \
-I$(ROOT_PATH)/src/system/AUTO_CEN_TTC2390 \
-I$(ROOT_PATH)/src/system/AUTO_TASKS

SUB_CC_INCLUDES_APP_App01 = \
-I$(ROOT_PATH)/src/apps/App01 \
-I$(ROOT_PATH)/src/apps/App01/AUTO_CEN_TTC2390 \
-I$(ROOT_PATH)/src/apps/App01/Dataset \
-I$(ROOT_PATH)/src/apps/App01/UDS

SUB_CC_INCLUDES_APP_App02 = \
-I$(ROOT_PATH)/src/apps/App02 \
-I$(ROOT_PATH)/src/apps/App02/AUTO_CEN_TTC2390 \
-I$(ROOT_PATH)/src/apps/App02/Dataset

SUB_LIB_EXT = \
$(ROOT_PATH)/include/_lib/TTC2390/hw/core/CEN_TTC2390_HW_CoreBasStd.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/core/CEN_TTC2390_HW_CoreLfsClient.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/core/CEN_TTC2390_HW_CoreLfsServer.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/core/CEN_TTC2390_HW_MasterLib.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/protocol/CEN_TTC2390_HW_PtcDmx.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/protocol/CEN_TTC2390_HW_PtcUds.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/signal/CEN_TTC2390_HW_SigDbo.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/signal/CEN_TTC2390_HW_SigDeadTim.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/signal/CEN_TTC2390_HW_SigDelay.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/signal/CEN_TTC2390_HW_SigFloatMath.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/signal/CEN_TTC2390_HW_SigI.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/signal/CEN_TTC2390_HW_SigInAnaDbl.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/signal/CEN_TTC2390_HW_SigLut.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/signal/CEN_TTC2390_HW_SigLutd.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/signal/CEN_TTC2390_HW_SigPdt1.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/signal/CEN_TTC2390_HW_SigPid.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/signal/CEN_TTC2390_HW_SigPt1.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/signal/CEN_TTC2390_HW_SigRamp.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/signal/CEN_TTC2390_HW_SigSwd.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/signal/CEN_TTC2390_HW_SigSwiDbl.lib \
$(ROOT_PATH)/include/_lib/TTC2390/hw/signal/CEN_TTC2390_HW_SigTrigger.lib

SUB_OBJECTS_GLOBAL = \
$(OUT_PATH)/src/main_cen.obj \
$(OUT_PATH)/src/_UnitTests/App01/Dataset/TestMngt_DatasetRollback.obj \
$(OUT_PATH)/src/_UnitTests/App01/Dataset/TestMngt_DatasetRollbackMain.obj

SUB_LIB_GLOBAL =

SUB_OBJECTS_SYSTEM = \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2390/Sys_BloAcc.obj \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2390/Sys_CanAcc.obj \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2390/Sys_Ecu.obj \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2390/Sys_Pin.obj \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2390/Sys_PtcAcc.obj \
$(OUT_PATH)/src/system/AUTO_TASKS/AppTaskCfg.obj \
$(OUT_PATH)/src/system/SysBsp.obj \
$(OUT_PATH)/src/system/SysCode.obj

SUB_OBJECTS_APP_App01 = \
$(OUT_PATH)/src/apps/App01/AppCode.obj \
$(OUT_PATH)/src/apps/App01/AppMain.obj \
$(OUT_PATH)/src/apps/App01/AppMem.obj \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/App_CanAcc.obj \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/App_CanSigRec.obj \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/App_Cfg.obj \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/App_Db.obj \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/App_Db_Acc.obj \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/App_LibTab.obj \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/App_Pin.obj \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/Cfg_CBus.obj \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/Cfg_CSnd.obj \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/Cfg_Err.obj \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/Cfg_LibRegistry.obj \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/Cfg_PtcDmx.obj \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/Cfg_PtcUds.obj \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/Cfg_Sil.obj \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/Cfg_Ver.obj \
$(OUT_PATH)/src/apps/App01/Dataset/Dataset.obj \
$(OUT_PATH)/src/apps/App01/Dataset/DatasetApp.obj \
$(OUT_PATH)/src/apps/App01/Dataset/DatasetCalibration.obj \
$(OUT_PATH)/src/apps/App01/Dataset/ReadParametersIntFlash.obj \
$(OUT_PATH)/src/apps/App01/UDS/ManageSwitchToBootloader.obj \
$(OUT_PATH)/src/apps/App01/UDS/ReadHardwareInfo.obj \
$(OUT_PATH)/src/apps/App01/UDS/UdsDatasetWrite.obj \
$(OUT_PATH)/src/apps/App01/UDS/UdsMngt.obj

SUB_OBJECTS_APP_App02 = \
$(OUT_PATH)/src/apps/App02/AppCode.obj \
$(OUT_PATH)/src/apps/App02/AppMain.obj \
$(OUT_PATH)/src/apps/App02/AppMem.obj \
$(OUT_PATH)/src/apps/App02/AUTO_CEN_TTC2390/App_CanAcc.obj \
$(OUT_PATH)/src/apps/App02/AUTO_CEN_TTC2390/App_Cfg.obj \
$(OUT_PATH)/src/apps/App02/AUTO_CEN_TTC2390/App_Db.obj \
$(OUT_PATH)/src/apps/App02/AUTO_CEN_TTC2390/App_Db_Acc.obj \
$(OUT_PATH)/src/apps/App02/AUTO_CEN_TTC2390/App_LibTab.obj \
$(OUT_PATH)/src/apps/App02/AUTO_CEN_TTC2390/App_Pin.obj \
$(OUT_PATH)/src/apps/App02/AUTO_CEN_TTC2390/Cfg_CBus.obj \
$(OUT_PATH)/src/apps/App02/AUTO_CEN_TTC2390/Cfg_LibRegistry.obj \
$(OUT_PATH)/src/apps/App02/AUTO_CEN_TTC2390/Cfg_Ver.obj \
$(OUT_PATH)/src/apps/App02/Dataset/Dataset.obj \
$(OUT_PATH)/src/apps/App02/Dataset/DatasetApp.obj \
$(OUT_PATH)/src/apps/App02/Dataset/DatasetCalibration.obj \
$(OUT_PATH)/src/apps/App02/Dataset/DatasetWrite.obj \
$(OUT_PATH)/src/apps/App02/Dataset/ReadParametersIntFlash.obj

SUB_LINT_GLOBAL = \
-I$(LINT_PATH)\src \
-I$(LINT_PATH)\src\apps \
-I$(LINT_PATH)\src\_UnitTests \
-I$(LINT_PATH)\src\_UnitTests\App01 \
-I$(LINT_PATH)\src\_UnitTests\App01\Dataset \
	$(LINT_PATH)\src\main_cen.c \
	$(LINT_PATH)\src\_UnitTests\App01\Dataset\TestMngt_DatasetRollback.c \
	$(LINT_PATH)\src\_UnitTests\App01\Dataset\TestMngt_DatasetRollbackMain.c

SUB_LINT_ITF = \
-I$(ROOT_PATH)/include \
-I$(LINT_PATH)\include\basic \
-I$(LINT_PATH)\include\core \
-I$(LINT_PATH)\include\core\board \
-I$(LINT_PATH)\include\core\pin \
-I$(LINT_PATH)\include\library \
-I$(LINT_PATH)\include\library\signal \
-I$(LINT_PATH)\include\library\signal\SigDbo \
-I$(LINT_PATH)\include\library\signal\SigDeadTim \
-I$(LINT_PATH)\include\library\signal\SigDelay \
-I$(LINT_PATH)\include\library\signal\SigFloatMath \
-I$(LINT_PATH)\include\library\signal\SigI \
-I$(LINT_PATH)\include\library\signal\SigInAnaDbl \
-I$(LINT_PATH)\include\library\signal\SigLut \
-I$(LINT_PATH)\include\library\signal\SigLutd \
-I$(LINT_PATH)\include\library\signal\SigPdt1 \
-I$(LINT_PATH)\include\library\signal\SigPid \
-I$(LINT_PATH)\include\library\signal\SigPt1 \
-I$(LINT_PATH)\include\library\signal\SigRamp \
-I$(LINT_PATH)\include\library\signal\SigSwd \
-I$(LINT_PATH)\include\library\signal\SigSwiDbl \
-I$(LINT_PATH)\include\library\signal\SigTrigger \
-I$(LINT_PATH)\include\library\standard \
-I$(LINT_PATH)\include\library\testsuite \
-I$(LINT_PATH)\include\library\testsuite\cvtest \
-I$(LINT_PATH)\include\protocol \
-I$(LINT_PATH)\include\protocol\PtcDmx \
-I$(LINT_PATH)\include\protocol\PtcUds

SUB_LINT_SYSTEM = \
-I$(LINT_PATH)\src\system \
-I$(LINT_PATH)\src\system\AUTO_CEN_TTC2390 \
-I$(LINT_PATH)\src\system\AUTO_TASKS \
	$(LINT_PATH)\src\system\AUTO_CEN_TTC2390\Sys_BloAcc.c \
	$(LINT_PATH)\src\system\AUTO_CEN_TTC2390\Sys_CanAcc.c \
	$(LINT_PATH)\src\system\AUTO_CEN_TTC2390\Sys_Ecu.c \
	$(LINT_PATH)\src\system\AUTO_CEN_TTC2390\Sys_Pin.c \
	$(LINT_PATH)\src\system\AUTO_CEN_TTC2390\Sys_PtcAcc.c \
	$(LINT_PATH)\src\system\AUTO_TASKS\AppTaskCfg.c \
	$(LINT_PATH)\src\system\SysBsp.c \
	$(LINT_PATH)\src\system\SysCode.c

SUB_LINT_APP_App01 = \
-I$(LINT_PATH)\src\apps\App01 \
-I$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390 \
-I$(LINT_PATH)\src\apps\App01\Dataset \
-I$(LINT_PATH)\src\apps\App01\UDS \
	$(LINT_PATH)\src\apps\App01\AppCode.c \
	$(LINT_PATH)\src\apps\App01\AppMain.c \
	$(LINT_PATH)\src\apps\App01\AppMem.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\App_CanAcc.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\App_CanSigRec.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\App_Cfg.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\App_Db.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\App_Db_Acc.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\App_LibTab.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\App_Pin.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\Cfg_CBus.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\Cfg_CSnd.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\Cfg_Err.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\Cfg_LibRegistry.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\Cfg_PtcDmx.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\Cfg_PtcUds.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\Cfg_Sil.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\Cfg_Ver.c \
	$(LINT_PATH)\src\apps\App01\Dataset\Dataset.c \
	$(LINT_PATH)\src\apps\App01\Dataset\DatasetApp.c \
	$(LINT_PATH)\src\apps\App01\Dataset\DatasetCalibration.c \
	$(LINT_PATH)\src\apps\App01\Dataset\ReadParametersIntFlash.c \
	$(LINT_PATH)\src\apps\App01\UDS\ManageSwitchToBootloader.c \
	$(LINT_PATH)\src\apps\App01\UDS\ReadHardwareInfo.c \
	$(LINT_PATH)\src\apps\App01\UDS\UdsDatasetWrite.c \
	$(LINT_PATH)\src\apps\App01\UDS\UdsMngt.c

SUB_LINT_APP_App02 = \
-I$(LINT_PATH)\src\apps\App02 \
-I$(LINT_PATH)\src\apps\App02\AUTO_CEN_TTC2390 \
-I$(LINT_PATH)\src\apps\App02\Dataset \
	$(LINT_PATH)\src\apps\App02\AppCode.c \
	$(LINT_PATH)\src\apps\App02\AppMain.c \
	$(LINT_PATH)\src\apps\App02\AppMem.c \
	$(LINT_PATH)\src\apps\App02\AUTO_CEN_TTC2390\App_CanAcc.c \
	$(LINT_PATH)\src\apps\App02\AUTO_CEN_TTC2390\App_Cfg.c \
	$(LINT_PATH)\src\apps\App02\AUTO_CEN_TTC2390\App_Db.c \
	$(LINT_PATH)\src\apps\App02\AUTO_CEN_TTC2390\App_Db_Acc.c \
	$(LINT_PATH)\src\apps\App02\AUTO_CEN_TTC2390\App_LibTab.c \
	$(LINT_PATH)\src\apps\App02\AUTO_CEN_TTC2390\App_Pin.c \
	$(LINT_PATH)\src\apps\App02\AUTO_CEN_TTC2390\Cfg_CBus.c \
	$(LINT_PATH)\src\apps\App02\AUTO_CEN_TTC2390\Cfg_LibRegistry.c \
	$(LINT_PATH)\src\apps\App02\AUTO_CEN_TTC2390\Cfg_Ver.c \
	$(LINT_PATH)\src\apps\App02\Dataset\Dataset.c \
	$(LINT_PATH)\src\apps\App02\Dataset\DatasetApp.c \
	$(LINT_PATH)\src\apps\App02\Dataset\DatasetCalibration.c \
	$(LINT_PATH)\src\apps\App02\Dataset\DatasetWrite.c \
	$(LINT_PATH)\src\apps\App02\Dataset\ReadParametersIntFlash.c