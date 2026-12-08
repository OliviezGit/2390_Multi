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
-I$(ROOT_PATH)/include/library/testsuite/cunit \
-I$(ROOT_PATH)/include/library/testsuite/cunit/inc \
-I$(ROOT_PATH)/include/library/testsuite/cvtest \
-I$(ROOT_PATH)/include/library/testsuite/script \
-I$(ROOT_PATH)/include/library/testsuite/script/inc \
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
$(ROOT_PATH)/include/_lib/TTC2390/pc/core/CEN_TTC2390_PC_CoreBasStd.a \
$(ROOT_PATH)/include/_lib/TTC2390/pc/protocol/CEN_TTC2390_PC_PtcDmx.a \
$(ROOT_PATH)/include/_lib/TTC2390/pc/protocol/CEN_TTC2390_PC_PtcUds.a \
$(ROOT_PATH)/include/_lib/TTC2390/pc/signal/CEN_TTC2390_PC_SigDbo.a \
$(ROOT_PATH)/include/_lib/TTC2390/pc/signal/CEN_TTC2390_PC_SigDeadTim.a \
$(ROOT_PATH)/include/_lib/TTC2390/pc/signal/CEN_TTC2390_PC_SigDelay.a \
$(ROOT_PATH)/include/_lib/TTC2390/pc/signal/CEN_TTC2390_PC_SigFloatMath.a \
$(ROOT_PATH)/include/_lib/TTC2390/pc/signal/CEN_TTC2390_PC_SigI.a \
$(ROOT_PATH)/include/_lib/TTC2390/pc/signal/CEN_TTC2390_PC_SigInAnaDbl.a \
$(ROOT_PATH)/include/_lib/TTC2390/pc/signal/CEN_TTC2390_PC_SigLut.a \
$(ROOT_PATH)/include/_lib/TTC2390/pc/signal/CEN_TTC2390_PC_SigLutd.a \
$(ROOT_PATH)/include/_lib/TTC2390/pc/signal/CEN_TTC2390_PC_SigPdt1.a \
$(ROOT_PATH)/include/_lib/TTC2390/pc/signal/CEN_TTC2390_PC_SigPid.a \
$(ROOT_PATH)/include/_lib/TTC2390/pc/signal/CEN_TTC2390_PC_SigPt1.a \
$(ROOT_PATH)/include/_lib/TTC2390/pc/signal/CEN_TTC2390_PC_SigRamp.a \
$(ROOT_PATH)/include/_lib/TTC2390/pc/signal/CEN_TTC2390_PC_SigSwd.a \
$(ROOT_PATH)/include/_lib/TTC2390/pc/signal/CEN_TTC2390_PC_SigSwiDbl.a \
$(ROOT_PATH)/include/_lib/TTC2390/pc/signal/CEN_TTC2390_PC_SigTrigger.a

SUB_OBJECTS_GLOBAL = \
$(OUT_PATH)/src/main_cen.o

SUB_LIB_GLOBAL =

SUB_OBJECTS_SYSTEM = \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2390/Sys_BloAcc.o \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2390/Sys_CanAcc.o \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2390/Sys_Ecu.o \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2390/Sys_Pin.o \
$(OUT_PATH)/src/system/AUTO_CEN_TTC2390/Sys_PtcAcc.o \
$(OUT_PATH)/src/system/AUTO_TASKS/AppTaskCfg.o \
$(OUT_PATH)/src/system/SysBsp.o \
$(OUT_PATH)/src/system/SysCode.o

SUB_OBJECTS_APP_App01 = \
$(OUT_PATH)/src/apps/App01/AppCode.o \
$(OUT_PATH)/src/apps/App01/AppMain.o \
$(OUT_PATH)/src/apps/App01/AppMem.o \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/App_CanAcc.o \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/App_Cfg.o \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/App_Db.o \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/App_Db_Acc.o \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/App_LibTab.o \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/App_Pin.o \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/Cfg_CBus.o \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/Cfg_Err.o \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/Cfg_LibRegistry.o \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/Cfg_PtcDmx.o \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/Cfg_PtcUds.o \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/Cfg_Sil.o \
$(OUT_PATH)/src/apps/App01/AUTO_CEN_TTC2390/Cfg_Ver.o \
$(OUT_PATH)/src/apps/App01/Dataset/Dataset.o \
$(OUT_PATH)/src/apps/App01/Dataset/DatasetApp.o \
$(OUT_PATH)/src/apps/App01/Dataset/DatasetCalibration.o \
$(OUT_PATH)/src/apps/App01/Dataset/ReadParametersIntFlash.o \
$(OUT_PATH)/src/apps/App01/UDS/ManageSwitchToBootloader.o \
$(OUT_PATH)/src/apps/App01/UDS/ReadHardwareInfo.o \
$(OUT_PATH)/src/apps/App01/UDS/UdsDatasetWrite.o \
$(OUT_PATH)/src/apps/App01/UDS/UdsMngt.o

SUB_OBJECTS_APP_App02 = \
$(OUT_PATH)/src/apps/App02/AppCode.o \
$(OUT_PATH)/src/apps/App02/AppMain.o \
$(OUT_PATH)/src/apps/App02/AppMem.o \
$(OUT_PATH)/src/apps/App02/AUTO_CEN_TTC2390/App_CanAcc.o \
$(OUT_PATH)/src/apps/App02/AUTO_CEN_TTC2390/App_Cfg.o \
$(OUT_PATH)/src/apps/App02/AUTO_CEN_TTC2390/App_Db.o \
$(OUT_PATH)/src/apps/App02/AUTO_CEN_TTC2390/App_Db_Acc.o \
$(OUT_PATH)/src/apps/App02/AUTO_CEN_TTC2390/App_LibTab.o \
$(OUT_PATH)/src/apps/App02/AUTO_CEN_TTC2390/App_Pin.o \
$(OUT_PATH)/src/apps/App02/AUTO_CEN_TTC2390/Cfg_CBus.o \
$(OUT_PATH)/src/apps/App02/AUTO_CEN_TTC2390/Cfg_LibRegistry.o \
$(OUT_PATH)/src/apps/App02/AUTO_CEN_TTC2390/Cfg_Ver.o \
$(OUT_PATH)/src/apps/App02/Dataset/Dataset.o \
$(OUT_PATH)/src/apps/App02/Dataset/DatasetApp.o \
$(OUT_PATH)/src/apps/App02/Dataset/DatasetCalibration.o \
$(OUT_PATH)/src/apps/App02/Dataset/DatasetWrite.o \
$(OUT_PATH)/src/apps/App02/Dataset/ReadParametersIntFlash.o

SUB_LINT_GLOBAL = \
	$(LINT_PATH)\src\main_cen.c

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
-I$(LINT_PATH)\include\library\testsuite\cunit \
-I$(LINT_PATH)\include\library\testsuite\cunit\inc \
-I$(LINT_PATH)\include\library\testsuite\cvtest \
-I$(LINT_PATH)\include\library\testsuite\script \
-I$(LINT_PATH)\include\library\testsuite\script\inc \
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
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\App_Cfg.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\App_Db.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\App_Db_Acc.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\App_LibTab.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\App_Pin.c \
	$(LINT_PATH)\src\apps\App01\AUTO_CEN_TTC2390\Cfg_CBus.c \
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