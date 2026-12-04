/**
 * \file TtError.h
 *
 * \brief General error definitions for return values.
 *
 * PXROS Integration
 * -----------------
 *
 * The two error codes #TT_E_RESOURCE_LIMIT and #TT_E_ILLEGAL_ACCESS are used for the PXROS integration as follows:
 *
 * - #TT_E_ILLEGAL_ACCESS
 *      This error code is typically returned when the calling task does not have access to the default object pool and
 *      default memory class due to the missing permission \e PXACCESS_SYSTEMDEFAULT.
 *      Another situation where this error may be returned is for functions that access large portions of the calling
 *      task, e.g., \e SAM or \e FEE read functions. These functions use message envelopes to unlock access to the
 *      provided buffers. If the calling task does not have access to the memory area, the function returns the
 *      provided error code (analog to the PXROS error code \e PXERR_PROT_PERMISSION).
 *
 * - #TT_E_RESOURCE_LIMIT
 *      Some functions use OS mechanisms such as events or messages to communicate with the I/O Driver. These objects
 *      are allocated from the default object pool by the user task calling the I/O Driver function. The size of the
 *      pool is chosen by the application software, therefore, depending on the load, it might happen that the task runs
 *      out of objects and communication with the driver tasks is not possible.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_ERROR_H_FILE
#define TT_ERROR_H_FILE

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
 * \section tt_error_codes General error codes.
 * \name
 *
 * These are common error codes that are used by all subsystems. Any of these error codes represent systematic errors
 * that must not occur during runtime.
 *
 * \{ */
#define TT_E_OK                  (0U)  /**< Everything ok. */
#define TT_E_NOT_OK              (1U)  /**< This error code represents the defensive init value for a return code. */
#define TT_E_NULL_POINTER        (2U)  /**< Null pointer passed. */
#define TT_E_INVALID_PARAMETER   (3U)  /**< Invalid parameter passed. */
#define TT_E_NOT_INITIALIZED     (4U)  /**< Functionality not yet initialized. */
#define TT_E_ALREADY_INITIALIZED (5U)  /**< Functionality already initialized. */
#define TT_E_NOT_THE_OWNER       (6U)  /**< Resource owned by a different task. */
#define TT_E_NOT_SUPPORTED       (7U)  /**< Functionality not supported. */
#define TT_E_SEQUENCE_ERROR      (8U)  /**< Represents sequence errors when calling API functions. */
#define TT_E_RESOURCE_LIMIT      (9U)  /**< Resource limit exceeded (e.g., pre-allocated memory). */
#define TT_E_ILLEGAL_ACCESS      (10U) /**< Access rights violated (e.g., caller does not have access to pool). */
/** \} */

/**
 * \brief Maps a given error code to #TT_E_OK or #TT_E_NOT_OK.
 *
 * In case the given error code \e _ttError is #TT_E_OK, the macro evaluates to #TT_E_OK and #TT_E_NOT_OK otherwise.
 *
 * \param [in] _ttError  Error code to map.
 */
#define TT_ERROR_MAP(_ttError) (((_ttError) == TT_E_OK) ? TT_E_OK : TT_E_NOT_OK)

/**
 * \brief General error type.
 */
typedef uint32 TtErrorType;

#ifdef __cplusplus
}
#endif

#endif /* TT_ERROR_H_FILE */
