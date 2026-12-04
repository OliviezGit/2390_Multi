/**
 * \file TtStb.h
 *
 * \brief Common definitions for standby (STB).
 *
 *
 * \section tt_stb_wakeup_reason Wakeup reason evaluation
 *
 * This STB driver determines the state of all supported wakeup sources at *application start*. Any wakeup source
 * that can change its state during runtime, e.g., level based, digital wakeup sources like \e T15, may therefore
 * be reported as inactive even if the wakeup source did wake up the device:
 *
 * During the runtime of other software parts executed *before* the application, including at least the TTControl
 * bootloader and the startup code, the state of such a wakeup source may change to \b inactive even though it woke up
 * the ECU.
 *
 * In such a scenario, the I/O Driver reports the wakeup source as \b inactive even though it was active during startup.
 * Such a scenario is unavoidable regardless of the point in time when the wakeup sources are asserted by the I/O
 * Driver. It is therefore important that the application software is also able to process wakeup scenarios where
 * **no wakeup source** is reported as active.
 *
 * Consider, e.g., an application with only \e T15 as an active wakeup source:
 * - The ECU enters the bootloader, which verifies the application before starting it.
 * - During the verification, \e T15 may go back to low.
 * - After the application has been verified, the bootloader jumps to the application.
 * - Since \e T15 is no longer active, the I/O Driver reports no active wakeup source.
 *
 * Such scenarios must be handled carefully by the application software, especially for an application software that is
 * split into multiple parts or stages, or for custom bootloaders that are executed after the TTControl bootloader.
 *
 *
 * \section tt_stb_shutdown_race Shutdown procedure and wakeup events race condition
 *
 * The ECU shutdown procedure is not instantaneous, therefore a race condition between the shutdown and the state of
 * wakeup events is unavoidable. E.g.:
 *
 * - The application may initiate a shutdown due to a digital low level on \e T15.
 * - During the shutdown procedure, the wakeup source \e T15 may transition back to a digital high level.
 * - Since the ECU is expected to run while the digital level of \e T15 is high, the ECU must continue its execution
 *   immediately after the shutdown procedure has been completed.
 *
 * Therefore, after disabling its power supply, as its last execution step the shutdown procedure executes an ECU reset.
 * In case no wakeup source is active the ECU reset is never executed since the CPU's power supply is cut. In case such
 * a race condition occurs, however, the wakeup event leads to the execution of a reset.
 *
 *
 * \section tt_stb_shutdown_force Forced shutdowns using the wakeup override mechanism
 *
 * As explained in the \ref tt_stb_shutdown_race "previous section", the shutdown procedure is subject to race
 * conditions and can therefore lead to an ECU reset, e.g., if a level based, digital wakeup source like \e T15 becomes
 * active during shutdown. To prevent the execution of an ECU reset due to wakeup sources, the I/O Driver implements an
 * override mechanism for wakeup sources during shutdown.
 *
 * \note The wakeup sources affected by this override mechanism are documented in the
 *       \ref tt_stb_wakeup_sources "wakeup source list of the ECU".
 *
 * This mechanism physically overrides the *state* of the input source during shutdown, forcing the wakeup signal to
 * stay disabled until the shutdown is complete.
 *
 *
 * ## Wakeup overrides for the level-based, digital wakeup sources
 *
 * If supported, overrides for level-based, digital wakeup sources like \e T15 stay active until the digital level
 * of the wakeup source is \b toggled, i.e., after a digital high-low-high transition.
 *
 * E.g., consider an application that uses \e T15 as wakeup source. The application may want to make sure that the next
 * shutdown will not lead to an ECU reset, or may want to initiate a shutdown while the digital level of \e T15 is still
 * high, and therefore activates the override mechanism. The I/O Driver then forces the \e internal signal level of the
 * wakeup source \e T15 to low and the device will power down - the external signal level of \e T15 remains high.
 *
 * In such a scenario, the override for the wakeup source \e T15 remains active until a digital low level is applied to
 * the \e T15 pin. Only then the next digital high level is observed as a wakeup event by the ECU.
 *
 * The main purpose of the override functionality is to give the application the possibility to force a shutdown
 * in case a GND loss has been detected. Please refer to \ref doc_ref "[FAM-SM]".
 *
 *
 * ## Wakeup overrides for multiple wakeup sources
 *
 * Overrides become more complicated if the ECU uses multiple wakeup sources. Consider, e.g., the following scenario:
 *
 * - Assume that the ECU uses both, \e T15 and wake on CAN, to wake up the ECU.
 * - Initially, the ECU wakes up due to a digital high level at \e T15.
 * - At some point the application decides to initiate a shutdown.
 * - Assume that the digital level of \e T15 is still high at the point where the application initiates a shutdown.
 * - To avoid an ECU reset, the application decides to use the override mechanism.
 * - Due to the physical override of the \e T15 input signal, the ECU shuts down and ignores the \e T15 wakeup source.
 *
 * \note It is not important whether or not the application initiates a shutdown knowing that \e T15 is still high.
 *       The important observation is, that the application wants to ensure that no reset is performed. Even if the
 *       application would wait until \e T15 is low, the \ref tt_stb_shutdown_force "previously mentioned" race
 *       condition, where the digital level of \e T15 goes back to high during the shutdown, may still occur.
 *
 * Now, the \e T15 wakeup source is disabled until the digital level at the ECU pin is set to a digital low level.
 * However, since the ECU also supports wake on CAN, the ECU may wake up while \e T15 remains high:
 *
 * - Assume that the ECU is now woken up due to a CAN frame.
 * - Since \e T15 is still high, both CAN and \e T15 are reported as wakeup sources.
 * - Now, the application initiates a normal shutdown, without using any override.
 *
 * The override for \e T15 of the previous application cycle, however, is still active. The application must therefore
 * be aware that the ECU will \b not reboot in case \e T15 remains at a digital high level. Only after a digital
 * high-low-high transition is observed for \e T15, the override is deactivated.
 *
 * Thus, the wakeup override also persists throughout application shutdowns, which must be considered when using the
 * override signal. The override cannot be reverted programmatically.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_STB_H_FILE
#define TT_STB_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtPtypes.h"
#include "TtStbCfg.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

// TODO: TTC2000-11319 The type TtStbWakeupMapType will be transformed in a compatible, generalized type.
// typedef union {} TtStbWakeupMapType;

/**
 * \brief Wakeup source type definition.
 */
typedef uint8 TtStbWakeupSrcType;

/**
 * \brief Maximum payload size for wakeup frames in bytes.
 *
 * Partial networking is implemented based on \b standard CAN frames and thus limited to eight bytes of payload, refer
 * to ISO 11898-2:2016 and ISO 11898-6:2013 and #TtStbCanWakeupCfgType for details.
 */
#define TT_STB_WUF_BYTES_MAX 8U

/**
 * \brief Boot modes.
 *
 * The values from this enumeration can be passed to the ECU reset function to instruct the bootloader to start in a
 * supported boot mode (refer to the value documentation below), e.g., for an UDS re-programming sequence. Detailed
 * information about the UDS reprogramming sequence and supported parameters can be found in
 * \ref doc_ref "[TTC2300-UDSM]".
 *
 * \note For the following boot modes it is assumed that the application has handled all pre-programming steps according
 *       to ISO 14229-1:2013. The application should only call the reset function to change the boot mode if the machine
 *       conditions allow it, i.e., the application must ensure that the machine is in a state that allows
 *       re-programming.
 *
 * \attention For UDS reprogramming, the following modes are considered standard compliant since the bootloader ensures
 *            a correct authentication procedure, and therefore secures the ECU against unauthorized access:
 *            - #E_TT_STB_BOOT_MODE_UDS_RESP_APP_AUTH_BL
 *            - #E_TT_STB_BOOT_MODE_UDS_RESP_BL_AUTH_BL
 *            For the following modes the application performs the authentication. It is therefore the software
 *            integrator's responsibility to secure the ECU against unauthorized access:
 *            - #E_TT_STB_BOOT_MODE_UDS_RESP_APP_AUTH_APP
 *            - #E_TT_STB_BOOT_MODE_UDS_RESP_BL_AUTH_APP
 *
 * \note It is not recommended to use the boot modes where the application sends the response message, since the ECU
 *       cannot respond to any requests from the call to the reset function until the UDS server in the bootloader is
 *       ready (during the reboot). The following boot modes are affected by this behavior:
 *      - #E_TT_STB_BOOT_MODE_UDS_RESP_APP_AUTH_BL
 *      - #E_TT_STB_BOOT_MODE_UDS_RESP_APP_AUTH_APP
 *
 * \note For boot modes where the bootloader sends the response, it is recommended that the application sends a
 *       "Request Correctly Received Response Pending" (RCRRP, negative response code \e 0x78) message to the diagnostic
 *       tester before calling the reset function.
 */
typedef enum
{
    /**
     * \brief Stay in the bootloader after the reset.
     *
     * This boot mode can be used if the application does not implement any UDS services. The application may only
     * listen and react to custom reset messages sent by a download tool, or, e.g., UDS reset messages. Upon the
     * reception of a reset message, the application sends the reply and jumps to the bootloader by executing the
     * reset function with this value.
     *
     * Instead of jumping to the application, the ECU remains in the bootloader. This gives any download tool enough
     * time to communicate with the ECU, e.g., to perform a re-programming sequence.
     */
    E_TT_STB_BOOT_MODE_STAY_IN_BOOT,

    /**
     * \brief UDS programming reset with response sent by the \b application and authentication by the \b bootloader.
     *
     * This boot mode is used in case the request to change to the programming session was received \e and processed by
     * the application, i.e., the application has already sent the positive response for the change to the programming
     * session.
     *
     * The application therefore uses this value to indicate that the programming session is already active, but the
     * required security level 1 for re-programming has not been unlocked by the application and the necessary
     * authentication steps must be performed by the bootloader.
     */
    E_TT_STB_BOOT_MODE_UDS_RESP_APP_AUTH_BL,

    /**
     * \brief UDS programming reset with response and authentication by the \b application.
     *
     * This boot mode is used in case the request to change to the programming session was received \e and processed by
     * the application, i.e., the application has already sent the positive response for the change to the programming
     * session. Also, the authorization steps for security level 1 have been performed by the application.
     *
     * The application uses this value to indicate that the bootloader can assume that the programming session and
     * security level 1 are already active; the UDS client (download tool) is allowed to re-program the ECU. No
     * pending response messages are sent by the bootloader.
     *
     * \attention The bootloader assumes that all necessary authentication steps have already been performed by the
     *            application. It is the software integrator's responsibility to secure the ECU against unauthorized
     *            access, this protection is no longer provided by the bootloader.
     *
     * \note The application must provide the bootloader's \e P2 timing parameters when changing to the programming
     *       session, i.e., the parameters are written into the response of the programming session change.
     */
    E_TT_STB_BOOT_MODE_UDS_RESP_APP_AUTH_APP,

    /**
     * \brief UDS programming reset with response and authentication by the \b bootloader.
     *
     * This boot mode is used in case the request to change to the programming session was received by the application,
     * but the application has not yet sent a positive response. The application uses this value to instruct the
     * \e bootloader to send the positive response for the change to the programming session.
     *
     * At the same time this value indicates that the required security level 1 for re-programming has not been unlocked
     * by the application, and the necessary authentication steps must be performed by the bootloader.
     */
    E_TT_STB_BOOT_MODE_UDS_RESP_BL_AUTH_BL,

    /**
     * \brief UDS programming reset with response by the \b bootloader and authentication by the \b application.
     *
     * This boot mode is used in case the request to change to the programming session was received \e and processed by
     * the application, i.e., the application has already sent the positive response for the change to the programming
     * session. Also, the authorization steps for security level 1 have been performed by the application \b but the
     * positive response for the security level 1 has not been sent yet.
     *
     * The application uses this value to indicate that the bootloader can assume that the programming session is
     * already active and all authentication steps for security level 1 have been unlocked, but in contrast to
     * #E_TT_STB_BOOT_MODE_UDS_RESP_BL_AUTH_BL the \e bootloader still needs to send the final positive response
     * for the authentication.
     *
     * \attention The bootloader assumes that all necessary authentication steps have already been performed by the
     *            application. It is the software integrator's responsibility to secure the ECU against unauthorized
     *            access, this protection is no longer provided by the bootloader.
     *
     * \note The application must provide the bootloader's \e P2 timing parameters with the response to the switch
     *       to the programming session.
     */
    E_TT_STB_BOOT_MODE_UDS_RESP_BL_AUTH_APP,
} TtStbBootModeType;

/**
 * \brief CAN wakeup frame configuration for partial networking.
 *
 * This datatype reflects all configuration options for the wakeup frame evaluation for **classical** CAN frames as
 * specified in ISO 11898-2:2016 and ISO 11898-6:2013. The fields are used as described in the following.
 *
 * **Wakeup frame ID evaluation**
 *
 * - \e id together with \e idMask define the CAN ID range that is used for filtering received frames. The evaluation
 *   is successful if the received CAN ID matches the value of \e id for all bits in \e id that are also set to high in
 *   the configured CAN ID mask \e idMask.
 *
 * - \e idIsExtended must be set to #TT_TRUE if 32-bit CAN IDs are used. Notice that the \e IDE bit is not part of the
 *   ID mask. Thus, support for extended identifiers is configured using \e idIsExtended.
 *
 * **Wakeup frame DLC evaluation**
 *
 * - Setting \e useDataMask to #TT_TRUE enables the DLC matching condition for classical CAN frames. If disabled,
 *   any frame that has a valid CRC and passes the previously described _ID evaluation_ is a valid wakeup frame.
 *
 * - If \e useDataMask is #TT_TRUE, the DLC of the received frame must match the configured \e dlc. In case of a
 *   match, a classical CAN frame is a valid wakeup frame if at least one logic \e 1 bit within the data field of the
 *   received frame matches to a logic \e 1 bit of \e dataMask.
 *
 * \note If \e useDataMask is #TT_TRUE and the \e dlc is configured to _0_, then only the DLC of received CAN frames
 *       is checked; the DLC must be _0_. None of the bits of \e dataMask are checked.
 *
 * \note The byte order of \e dataMask is the same as the payload of the CAN frame, i.e., byte 0 of the payload is
 *       compared against _dataMask[0]_, byte 1 of the payload is compared against _dataMask[1]_, etc.
 *
 * \note Please refer to the documentation of your CAN transceiver for details about supported values and required
 *       fields. Also notice that some transceivers may support values _>8_ for the \e DLC configuration, though
 *       the behaviour is hardware specific.
 *
 * \note Configuring a \e dataMask with all bits set to _0_ and \e useDataMask set to #TT_TRUE is allowed, though
 *       the ECU then no longer produces any valid wakeup events - it may still wake up due to error frames on the
 *       CAN bus.
 *
 * **Baud rate**
 *
 * If the CAN baud rate used during normal operation does \b not match the given baud rate then the ECU may unexpectedly
 * wake up due to normal CAN frames or CAN FD frames. In such a case, i.e., if the ECU did unexpectedly wake up due to
 * events on the CAN bus, the state of the CAN wakeup source is still reported as active.
 *
 * To determine whether the wakeup via CAN was indeed unexpected, it is necessary to also check the \e status of the
 * wakeup source (using the _StbStatusGet_ function) for all CAN wakeup sources.
 *
 * \note A scenario where different baud rates are used during normal operation and while the ECU is in its sleep mode
 *       is highly unlikely but still possible.
 *
 *  See the \ref tt_stb_wakeup_sources for available features.
 */
typedef struct
{
    uint32 baudrate; /* Baud rate in kbps to use for partial networking. */
    struct
    {
        uint32 id;            /**< CAN ID. */
        uint32 idMask;        /**< Mask applied to _id_. */
        boolean idIsExtended; /**< Specifies whether _id_ is a standard or extended CAN ID. */
        uint8 dlc;            /**< Number of valid bytes in _dataMask_ (Data Length Code). */

        uint8 dataMask[TT_STB_WUF_BYTES_MAX]; /**< Data mask. */
        boolean useDataMask;                  /**< Match _dlc_ bytes out of _dataMask_ against received frames. */
    } message;
} TtStbCanWakeupCfgType;

/**
 * \brief RTC alarm type.
 */
typedef struct
{
    uint8 minute;  /**< Minute in range [0 to 59]. */
    uint8 hour;    /**< Hour in range [0 to 23]. */
    uint8 day;     /**< Day in range [1 to 31]. */
    uint8 weekday; /**< Weekday in range [0 to 6]. 0 equals Sunday. */
} TtStbRtcWakeupType;

/**
 * \brief RTC alarm enabled type.
 */
typedef struct
{
    boolean minute;  /**< Minute alarm. */
    boolean hour;    /**< Hour alarm. */
    boolean day;     /**< Day alarm. */
    boolean weekday; /**< Weekday alarm. */
} TtStbRtcWakeupEnableType;

/**
 * \brief Configuration type for resets to a specific boot mode.
 */
typedef struct
{
    TtStbBootModeType bootMode; /**< Boot mode, see #TtStbBootModeType. */
} TtStbBootModeCfgType;

#ifdef __cplusplus
}
#endif

#endif /* TT_STB_H_FILE */