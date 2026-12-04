/**
 * \file TtEcuSmu.h
 *
 * \brief Common definitions for alarms of the Safety Management Unit (SMU).
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_ECU_SMU_H_FILE
#define TT_ECU_SMU_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtPtypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \brief Total number of alarm groups.
 */
#define TT_ECU_SMU_AG_NUM 14U

/**
 * \brief SMU alarms for alarm group 0 (core 0) to 5 (core 5).
 */
typedef struct
{
    uint32 cpulockstepComparator          : 1; /**< [0] CPUx lockstep comparator error. */
    uint32 cpuBusMpu                      : 1; /**< [1] CPUx bus-level MPU violation / access protection violation. */
    uint32 cpuPflshReadPath               : 1; /**< [2] CPUx PFLASHx read path error. */
    uint32                                : 1; /**< [3] Reserved. */
    uint32 cpuPcacheTagUncorrectable      : 1; /**< [4] CPUx PCACHE TAG uncorrectable critical error detection. */
    uint32 cpuPcacheTagMisc               : 1; /**< [5] CPUx PCACHE TAG miscellaneous error detection. */
    uint32 cpuPsprPcacheSingleBit         : 1; /**< [6] CPUx PSPR/PCACHE single bit error correction. */
    uint32 cpuPsprPcacheUncorrectable     : 1; /**< [7] CPUx PSPR/PCACHE uncorrectable critical error detection. */
    uint32 cpuPsprPcacheMisc              : 1; /**< [8] CPUx PSPR/PCACHE miscellaneous critical error detection. */
    uint32 cpuDsprDcacheDlmuSingleBit     : 1; /**< [9] CPUx DSPR/DCACHE/DLMU single bit error correction. */
    uint32 cpuDsprDcacheDlmuUncorrectable : 1; /**< [10] CPUx DSPR/DCACHE/DLMU uncorrectable critical error. */
    uint32 cpuDsprDcacheDlmuMisc          : 1; /**< [11] CPUx DSPR/DCACHE/DLMU miscellaneous error detection. */
    uint32 cpuDcacheTagSingleBit          : 1; /**< [12] CPUx DCACHE TAG single bit error correction. */
    uint32 cpuDcacheTagUncorrectable      : 1; /**< [13] CPUx DCACHE TAG uncorrectable critical error detection. */
    uint32 cpuDcacheTagMisc               : 1; /**< [14] CPUx DCACHE TAG miscellaneous error detection. */
    uint32                                : 7; /**< [15, 21] Reserved. */
    uint32 cpuSriEndToEndFetch            : 1; /**< [22] CPUx instruction fetch SRI interface EDC error. */
    uint32 cpuSriEndToEndLoadStore        : 1; /**< [23] CPUx data SRI interface (load/store) EDC error. */
    uint32 cpuExceptionMonitor            : 1; /**< [24] CPUx exception (interrupt/trap). */
    uint32                                : 7; /**< [25, 31] Reserved. */
} TtEcuSmuAg0to5Type;

/**
 * \brief SMU alarms for alarm group 6.
 */
typedef struct
{
    uint32 mtuSffUncorrectable       : 1; /**< [0] Safety flip-flop uncorrectable error detected. */
    uint32 iomSffUncorrectable       : 1; /**< [1] Safety flip-flop uncorrectable error detected. */
    uint32 intSffUncorrectable       : 1; /**< [2] Safety flip-flop uncorrectable error detected. */
    uint32 ememSffUncorrectable      : 1; /**< [3] Safety flip-flop uncorrectable error detected. */
    uint32 scuSffUncorrectable       : 1; /**< [4] Safety flip-flop uncorrectable error detected. */
    uint32 pmsSffUncorrectable       : 1; /**< [5] Safety flip-flop uncorrectable error detected. */
    uint32 dmaSffUncorrectable       : 1; /**< [6] Safety flip-flop uncorrectable error detected. */
    uint32 smuCoreSffUncorrectable   : 1; /**< [7] Safety flip-flop uncorrectable error detected. */
    uint32 ccuPerPllSffUncorrectable : 1; /**< [8] SYS_PLL.PER_PLL - safety flip-flop uncorrectable error. */
    uint32                           : 1; /**< [9] Reserved. */
    uint32 gtmSramSingleBit          : 1; /**< [10] GTM single bit error correction. */
    uint32 gtmSramUncorrectable      : 1; /**< [11] GTM uncorrectable critical error detection. */
    uint32 gtmSramMisc               : 1; /**< [12] GTM miscellaneous error detection. */
    uint32 eraySramSingleBit         : 1; /**< [13] ERAY single bit error correction. */
    uint32 eraySramUncorrectable     : 1; /**< [14] ERAY uncorrectable critical error detection. */
    uint32 eraySramMisc              : 1; /**< [15] ERAY miscellaneous error detection. */
    uint32 canSramSingleBit          : 1; /**< [16] CAN single bit error correction. */
    uint32 canSramUncorrectable      : 1; /**< [17] CAN uncorrectable critical error detection. */
    uint32 canSramMisc               : 1; /**< [18] CAN miscellaneous error detection. */
    uint32 miscSramSingleBit         : 1; /**< [19] MISC single bit error correction. */
    uint32 miscSramUncorrectable     : 1; /**< [20] MISC uncorrectable critical error detection. */
    uint32 miscSramMisc              : 1; /**< [21] MISC miscellaneous error detection. */
    uint32                           : 1; /**< [22] Reserved. */
    uint32 cbsSffUncorrectable       : 1; /**< [23] Cerberus safety flip-flop uncorrectable error detected. */
    uint32 ccuSffCorrectable         : 1; /**< [24] CCU flip-flop correctable error detected. */
    uint32 ccuSffUncorrectable       : 1; /**< [25] CCU safety flip-flop uncorrectable error detected. */
    uint32                           : 6; /**< [26, 31] Reserved. */
} TtEcuSmuAg6Type;

/**
 * \brief SMU alarms for alarm group 7.
 */
typedef struct
{
    uint32 lmuFsiSingleBit                : 1; /**< [0] LMU/FSI_RAM single bit error correction. */
    uint32 lmuFsiUncorrectable            : 1; /**< [1] LMU/FSI_RAM uncorrectable critical error detection. */
    uint32 lmuFsiMisc                     : 1; /**< [2] LMU/FSI_RAM miscellaneous error detection. */
    uint32 ememFsiSingleBit               : 1; /**< [3] EMEM single bit error correction. */
    uint32 ememFsiUncorrectable           : 1; /**< [4] EMEM uncorrectable critical error detection. */
    uint32 ememFsiMisc                    : 1; /**< [5] EMEM miscellaneous error detection. */
    uint32 spuCifFsiSingleBit             : 1; /**< [6] SPU/CIF single bit error correction. */
    uint32 spuCifFsiUncorrectable         : 1; /**< [7] SPU/CIF uncorrectable critical error detection. */
    uint32 spuCifFsiMisc                  : 1; /**< [8] SPU/CIF miscellaneous error detection. */
    uint32                                : 3; /**< [9, 11] Reserved. */
    uint32 lmuLockstepComparator          : 1; /**< [12] LMU lockstep comparator error. */
    uint32 lmuLockstepControl             : 1; /**< [13] LMU lockstep control error. */
    uint32 lmuEcc                         : 1; /**< [14] LMU ECC error. */
    uint32 lmuBusMpu                      : 1; /**< [15] LMU bus-level MPU error. */
    uint32 lmuEdcRead                     : 1; /**< [16] LMU EDC read phase error. */
    uint32 sriXbar0                       : 1; /**< [17] SRI XBAR0 bus error event. */
    uint32 sriXbar1                       : 1; /**< [18] SRI XBAR1 bus error event. */
    uint32 sriXbar2                       : 1; /**< [19] SRI XBAR2 bus error event. */
    uint32 sbcuSpb                        : 1; /**< [20] SBCU SPB bus error event. */
    uint32 ebcuBbb                        : 1; /**< [21] EBCU BBB bus error event. */
    uint32 fsiPflsSingleBit               : 1; /**< [22] FSI PFlash single bit error. */
    uint32 fsiPflsDoubleBit               : 1; /**< [23] FSI PFlash double bit error. */
    uint32 fsiPflsSingleBitTrackingBuffer : 1; /**< [24] FSI PFlash single bit correction tracking buffer full. */
    uint32 fsiPflsDoubleBitTrackingBuffer : 1; /**< [25] FSI PFlash double bit correction tracking buffer full. */
    uint32 fsiPflsMultiBitTrackingBuffer : 1; /**< [26] FSI PFlash multiple bit error detection tracking buffer full. */
    uint32 fsiPflsZeroBitTrackingBuffer  : 1; /**< [27] FSI PFlash zero bit error tracking buffer full. */
    uint32 fsiPflsEcc                    : 1; /**< [28] FSI PFlash ECC error. */
    uint32 fsiPflsEdc                    : 1; /**< [29] FSI PFlash EDC error. */
    uint32 fsiPflsFlashconConfiguration  : 1; /**< [30] FSI CPU FLASHCON configuration error. */
    uint32 fsiPflsStoredConfiguration    : 1; /**< [31] FSI Flash Stored configuration error. */
} TtEcuSmuAg7Type;

/**
 * \brief SMU alarms for alarm group 8.
 */
typedef struct
{
    uint32 scuOscClockOutOfRange       : 1; /**< [0] SCU OSC clock frequency out of range. */
    uint32 ccuBackupClockOutOfRange    : 1; /**< [1] CCU back-up clock out-of-range alarm. */
    uint32 ccuBackupClockAlive         : 1; /**< [2] SCU Back-up clock alive alarm. */
    uint32 scuSystemPllLossOfLock      : 1; /**< [3] SCU system PLL DCO loss of lock event. */
    uint32 scuPeripheralPllLossOfLock  : 1; /**< [4] SCU peripheral PLL DCO loss of lock event. */
    uint32 scuLbist                    : 1; /**< [5] SCU LBIST Alarm. */
    uint32 scuEruAlarm0                : 1; /**< [6] SCU external request unit alarm 0. */
    uint32 scuEruAlarm1                : 1; /**< [7] SCU external request unit alarm 1. */
    uint32 scuEruAlarm2                : 1; /**< [8] SCU external request unit alarm 2. */
    uint32 scuEruAlarm3                : 1; /**< [9] SCU external request unit alarm 3. */
    uint32 scuCpu0WdtTimeout           : 1; /**< [10] SCU CPU0 watchdog timeout. */
    uint32 scuCpu1WdtTimeout           : 1; /**< [11] SCU CPU1 watchdog timeout. */
    uint32 scuCpu2WdtTimeout           : 1; /**< [12] SCU CPU2 watchdog timeout. */
    uint32 scuCpu3WdtTimeout           : 1; /**< [13] SCU CPU3 watchdog timeout. */
    uint32 scuCpu4WdtTimeout           : 1; /**< [14] SCU CPU4 watchdog timeout. */
    uint32 scuCpu5WdtTimeout           : 1; /**< [15] SCU CPU5 watchdog timeout. */
    uint32 scuSafetyWdtTimeout         : 1; /**< [16] SCU safety eatchdog timeout. */
    uint32 scuAnyWdtTimeout            : 1; /**< [17] SCU watchdog timeout. This alarm is a logical _OR_ over all. */
    uint32 scuLockstepDualRail         : 1; /**< [18] SCU lockstep dual rail error. */
    uint32 scuEmergencyStop            : 1; /**< [19] SCU external emergency stop signal event. */
    uint32 scuPadHeating               : 1; /**< [20] SCU pad heating alarm. */
    uint32 scuLbistTestMode            : 1; /**< [21] SCU LBIST test mode alarm. */
    uint32 intEdcConfigurationDataPath : 1; /**< [22] INT EDC configuration and data path error. */
    uint32 dmaSriEcc                   : 1; /**< [23] DMA SRI ECC error. */
    uint32                             : 1; /**< [24] Reserved. */
    uint32 iomPinMismatch              : 1; /**< [25] IOM pin mismatch indication. */
    uint32 scuEruAlarm4                : 1; /**< [26] SCU external request unit alarm 4. */
    uint32 scuEruAlarm5                : 1; /**< [27] SCU external request unit alarm 5. */
    uint32 scuEruAlarm6                : 1; /**< [28] SCU external request unit alarm 6. */
    uint32 scuEruAlarm7                : 1; /**< [29] SCU external request unit alarm 7. */
    uint32 scuDieUnderTemperature      : 1; /**< [30] SCU core domain die under temperature alarm. */
    uint32 scuDieOverTemperature       : 1; /**< [31] SCU core domain die over temperature alarm. */
} TtEcuSmuAg8Type;

/**
 * \brief SMU alarms for alarm group 9.
 */
typedef struct
{
    uint32 pmsDieTemperatureOverflow  : 1; /**< [0] PMS die temperature overflow. */
    uint32 pmsDieTemperatureUnderflow : 1; /**< [1] PMS die temperature underflow. */
    uint32                            : 1; /**< [2] Reserved. */
    uint32 pmsOverVoltage             : 1; /**< [3] PMS over-voltage alarm. */
    uint32                            : 1; /**< [4] Reserved. */
    uint32 pmsUnderVoltage            : 1; /**< [5] PMS under-voltage alarm. */
    uint32                            : 9; /**< [6, 14] Reserved. */
    uint32 pmsShortToHoighOrLow       : 1; /**< [15] PMS short to low/high alarm. */
    uint32 hsmOverVoltage             : 1; /**< [16] HSM over-voltage alarm. */
    uint32 hsmUnderVoltage            : 1; /**< [17] HSM under-voltage alarm. */
    uint32                            : 2; /**< [18, 19] Reserved. */
    uint32 ememUnexpectedWrite        : 1; /**< [20] EMEM unexpected write to EMEM alarm. */
    uint32 ememSepControlLogic        : 1; /**< [21] EMEM SEP control logic alarm. */
    uint32 spuLockStepConfiguration   : 1; /**< [22] SPU lockstep configuration error alarm. */
    uint32 spuLockstepComparator      : 1; /**< [23] SPU lockstep comparator alarm. */
    uint32                            : 4; /**< [24, 27] Reserved. */
    uint32 spu0Safety                 : 1; /**< [28] SPU0 safety alarm. */
    uint32 spu1Safety                 : 1; /**< [29] SPU1 safety alarm. */
    uint32 rif0Safety                 : 1; /**< [30] RIF0 safety alarm. */
    uint32 rif1Safety                 : 1; /**< [31] RIF1 safety alarm. */
} TtEcuSmuAg9Type;

/**
 * \brief SMU alarms for alarm group 10, software alarms.
 */
typedef struct
{
    uint32 sw0                     : 1; /**< [0] Software alarm 0. */
    uint32 sw1                     : 1; /**< [1] Software alarm 1. */
    uint32 sw2                     : 1; /**< [2] Software alarm 2. */
    uint32 sw3                     : 1; /**< [3] Software alarm 3. */
    uint32 sw4                     : 1; /**< [4] Software alarm 4. */
    uint32 sw5                     : 1; /**< [5] Software alarm 5. */
    uint32 sw6                     : 1; /**< [6] Software alarm 6. */
    uint32 sw7                     : 1; /**< [7] Software alarm 7. */
    uint32 sw8                     : 1; /**< [8] Software alarm 8. */
    uint32 sw9                     : 1; /**< [9] Software alarm 9. */
    uint32 sw10                    : 1; /**< [10] Software alarm 10. */
    uint32 sw11                    : 1; /**< [11] Software alarm 11. */
    uint32 sw12                    : 1; /**< [12] Software alarm 12. */
    uint32 sw13                    : 1; /**< [13] Software alarm 13. */
    uint32 sw14                    : 1; /**< [14] Software alarm 14. */
    uint32 sw15                    : 1; /**< [15] Software alarm 15. */
    uint32 smuCoreRt0Timeout       : 1; /**< [16] SMU recovery Timer 0 timeout. */
    uint32 smuCoreRt1Timeout       : 1; /**< [17] SMU recovery Timer 1 timeout. */
    uint32 fspFaultStateActivation : 1; /**< [18] FSP error pin fault state activation. */
    uint32                         : 1; /**< [19] Reserved. */
    uint32 ccuSffCorrectable       : 1; /**< [20] CCU safety flip-flop correctable error detected. */
    uint32 miscSffUncorrectable    : 1; /**< [21] MISC safety flip-flop correctable error detected. */
    uint32 irOrHsmAccessEnable     : 1; /**< [22] IR or HSM access enable error. */
    uint32                         : 9; /**< [23, 31] Reserved. */
} TtEcuSmuAg10Type;

/**
 * \brief SMU alarms for alarm group 11.
 */
typedef struct
{
    uint32 sriLmuEdcSlaveAddressPhase     : 1;  /**< [0] SRI LMU EDC address phase error. */
    uint32 sriLmuEdcSlaveWritePhase       : 1;  /**< [1] SRI LMU EDC write phase error. */
    uint32 sriXbarEdcAddressPhase         : 1;  /**< [2] SRI EDC address phase error. */
    uint32 sriXbarEdcWritePhase           : 1;  /**< [3] SRI EDC write phase error. */
    uint32 sriDmuEdcAddressPhase          : 1;  /**< [4] SRI DMU EDC address phase error. */
    uint32 sriDmuEdcWritePhase            : 1;  /**< [5] SRI DMU EDC write phase error. */
    uint32 sriSfibridge2EdcAddressPhase   : 1;  /**< [6] SRI SFI bridge EDC address phase error. */
    uint32 sriSfibridge2EdcWritePhase     : 1;  /**< [7] SRI SFI bridge EDC write phase error. */
    uint32 sriLmuDamEdcReadPhase          : 1;  /**< [8] SRI LMU DAM - EDC read phase error. */
    uint32 sriSfibridge1EdcReadPhase      : 1;  /**< [9] SRI SFI bridge EDC read phase error. */
    uint32 sriHssl0EdcReadPhase           : 1;  /**< [10] SRI HSSL0 EDC read phase error. */
    uint32 sriHssl1EdcReadPhase           : 1;  /**< [11] SRI HSSL1 EDC read phase error. */
    uint32 pmsConverter0PhaseSynchronizer : 1;  /**< [12] PMS phase synchronizer error. */
    uint32 sriXbarSotaSwap                : 1;  /**< [13] SRI SOTA swap error. */
    uint32                                : 18; /**< [14, 31] Reserved. */

} TtEcuSmuAg11Type;

/**
 * \brief SMU alarms for alarm group 20.
 */
typedef struct
{
    uint32                       : 4;  /**< [0, 3] Reserved. */
    uint32 pmsVddOverVoltage     : 1;  /**< [4] PMS VDD over-voltage alarm. */
    uint32 pmsVddpdOverVoltage   : 1;  /**< [5] PMS VDDPD over-voltage alarm. */
    uint32 pmsVddp3OverVoltage   : 1;  /**< [6] PMS VDDP3 over-voltage alarm. */
    uint32 pmsVddmOverVoltage    : 1;  /**< [7] PMS VDDM over-voltage alarm. */
    uint32 pmsVextOverVoltage    : 1;  /**< [8] PMS VEXT over-voltage alarm. */
    uint32 pmsVevrsbOverVoltage  : 1;  /**< [9] PMS VEVRSB over-voltage alarm. */
    uint32 pmsVddUnderVoltage    : 1;  /**< [10] PMS VDD under-voltage alarm. */
    uint32 pmsVddpdUnderVoltage  : 1;  /**< [11] PMS VDDPD under-voltage alarm. */
    uint32 pmsVddp3UnderVoltage  : 1;  /**< [12] PMS VDDP3 under-voltage alarm. */
    uint32 pmsVddmUnderVoltage   : 1;  /**< [13] PMS VDDM under-voltage alarm. */
    uint32 pmsVextUnderVoltage   : 1;  /**< [14] PMS VEXT under-voltage alarm. */
    uint32 pmsVevrsbUnderVoltage : 1;  /**< [15] PMS VEVRSB under-voltage alarm. */
    uint32                       : 14; /**< [16, 29] Reserved. */
    uint32 fspErr                : 1;  /**< [30] FSP error pin fault state status bit. */
    uint32                       : 1;  /**< [31] Reserved. */
} TtEcuSmuAg20Type;

/**
 * \brief SMU alarms for alarm group 21.
 *
 * \note The alarm \e ccuPllxFspbAlive for PMS PLLx/fSPB is provided on fBACK clock with x in [0, 2].
 */
typedef struct
{
    uint32 hsmVddUnderVoltage         : 1;  /**< [0] HSM VDD under-voltage alarm. */
    uint32 hsmVddp3UnderVoltage       : 1;  /**< [1] HSM VDDP3 under-voltage alarm. */
    uint32 hsmVextUnderVoltage        : 1;  /**< [2] HSM VEXT under-voltage alarm. */
    uint32 hsmVddOverVoltage          : 1;  /**< [3] HSM VDD over-voltage alarm. */
    uint32 hsmVddp3OverVoltage        : 1;  /**< [4] HSM VDDP3 over-voltage alarm. */
    uint32 hsmVextOverVoltage         : 1;  /**< [5] HSM VEXT over-voltage alarm. */
    uint32                            : 1;  /**< [6] Reserved. */
    uint32 pmsOrSmuSffUncorrectable   : 1;  /**< [7] PMS or SMU safety flip-flop uncorrectable error detected. */
    uint32 pmsDieTemperatureUnderflow : 1;  /**< [8] PMS die temperature underflow. */
    uint32 pmsDieTemperatureOverflow  : 1;  /**< [9] PMS die temperature overflow. */
    uint32 pmsAccessEnable            : 1;  /**< [10] PMS access protection violation. */
    uint32 pmsEvrcShortToLow          : 1;  /**< [11] PMS EVRC short to low alarm. */
    uint32 pmsEvrcShortToHigh         : 1;  /**< [12] PMS EVRC short to igh alarm. */
    uint32 pmsEv33ShortToLow          : 1;  /**< [13] PMS EV33 short to low alarm. */
    uint32 pmsEv33ShortToHigh         : 1;  /**< [14] PMS EV33 short to igh alarm. */
    uint32 ccuPllxFspbAlive           : 1;  /**< [15] PMS PLLx/fSPB alive alarm. */
    uint32 smuCoreAlive               : 1;  /**< [16] PMS SMU_core alive alarm. */
    uint32                            : 15; /**< [17, 31] Reserved. */
} TtEcuSmuAg21Type;

/**
 * \brief SMU alarms.
 *
 * The definition of alarms and alarm groups is a superset derived from the biggest Aurix 2G variant TC39x. Alarms
 * may be reported even though no reaction is configured for the corresponding alarm. E.g., the flag for an alarm may
 * be set but this does not necessarily mean that the ECU activated the safe state due to the alarm.
 *
 * The SMU alarm configuration and therefore the behavior for each alarm is CPU variant specific, see
 * \ref tt_ecu_smu_alarms "ECU SMU alarm table".
 */
typedef union
{
    /** Group-wise access. */
    struct
    {
        TtEcuSmuAg0to5Type ag0;    /**< Alarm group 0, core 0 related alarms. */
        TtEcuSmuAg0to5Type ag1;    /**< Alarm group 1, core 1 related alarms. */
        TtEcuSmuAg0to5Type ag2;    /**< Alarm group 2, core 2 related alarms. */
        TtEcuSmuAg0to5Type ag3;    /**< Alarm group 3, core 3 related alarms. */
        TtEcuSmuAg0to5Type ag4;    /**< Alarm group 4, core 4 related alarms. */
        TtEcuSmuAg0to5Type ag5;    /**< Alarm group 5, core 5 related alarms. */
        TtEcuSmuAg6Type ag6;       /**< Alarm group 6. */
        TtEcuSmuAg7Type ag7;       /**< Alarm group 7. */
        TtEcuSmuAg8Type ag8;       /**< Alarm group 8. */
        TtEcuSmuAg9Type ag9;       /**< Alarm group 9. */
        TtEcuSmuAg10Type ag10;     /**< Alarm group 10. */
        TtEcuSmuAg11Type ag11;     /**< Alarm group 11. */
        TtEcuSmuAg20Type ag20;     /**< Alarm group 20. */
        TtEcuSmuAg21Type ag21;     /**< Alarm group 21. */
    } byName;                      /**< Access to specific single named bits of alarm groups. */
    uint32 raw[TT_ECU_SMU_AG_NUM]; /**< Raw access to alarm groups. */
} TtEcuSmuAlarmsType;

#ifdef __cplusplus
}
#endif

#endif /* TT_ECU_SMU_H_FILE */