/**
 * \file LfsBd.h
 *
 * \brief LFS OS integration - Block Device Drivers
 *
 * The following functions and definitions implement the block device for any SAM memory as required by LFS. These
 * functions are executed directly by the LFS functions and thus in the context of the user task.
 *
 * Application developers may chose to implement their own functions for all weak functions as specified by this
 * headerfile, e.g., for the lock- and unlock functions. Please refer to the corresponding prototypes for a more
 * detailed description, as well as to \e LfsCfg.h for more details about concurrency.
 *
 * \e LfsTc3xx is developed as a \b non-safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef LFS_BD_H_FILE
#define LFS_BD_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "lfs.h"

#include "TtPtypes.h"
#include "TtSam.h"

// parasoft-begin-suppress MISRA2004-6_3_b-3 MISRAC2012-DIR_4_6-b-4 "Basic type 'int' is used by LFS"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \brief Context data for LFS configuration.
 *
 * _littlefs_ (LFS) operates on configurations of the type \e lfs_config. This configuration specifies access functions,
 * caches and the addressable memory - and allows to store \e context information.
 *
 * For LFS configurations using the functions of this block device driver, i.e., #LfsBdRead, #LfsBdProg, #LfsBdErase,
 * #LfsBdErase #LfsBdSync, it is required that the \e context points to valid data of this type, since these
 * functions use the \e ifc and \e offset parameters to access the corresponding SAM device with the given offset
 * parameter.
 *
 * \note The \e offset parameter is added to every memory access to the SAM device and therefore allows to, e.g., create
 *       multiple partitions where an LFS configuration is stored with an offset in memory. The offset specifies the
 *       start address used within the memory, whereas the \e block_count of the LFS configuration (type \e lfs_config)
 *       indirectly determines the end address (calculated based on blocks).
 *
 * \attention The \e offset parameter must be aligned with the erase boundaries of the corresponding SAM device. This
 *            driver does not perform any checks on the address offset, the alignment must be checked using compile
 *            time assertions.
 */
typedef struct
{
    uint32 offset;    /**< Address offset in bytes used for accessing the SAM device. */
    TtSamIfcType ifc; /**< SAM device that is used for storage. */
} LfsContextType;

/** Timeout between successive calls to #IoSamStatusGet as used by the implementation for #LfsBdPollStatus */
#define LFS_BD_POLL_MS (5U)

/**
 * \brief Event ID used by #LfsBdPollStatus for the periodic wait event.
 *
 * Any application using LFS and accessing a LFS configuration with these block device drivers must reserve this event
 * exclusively for LFS, i.e,. no other task may set the bit for this event. This event is used for polling the status
 * of the SAM device using a periodc event. */
#define LFS_BD_POLL_EVENT (1UL << 2U)

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \brief Extract context from LFS configuration.
 *
 * This function is used by the block device functions to extract the context information, allowing to use the same
 * implementation of the block device functions for different SAM devices and/or memory configurations, e.g, external
 * flash and external FRAM, or even just two partitions within the same memory device.
 *
 * This same function can be used to extract the context in application specific implementations of the
 * #LfsBdLock and #LfsBdUnlock functions.
 *
 * \param [in] c  LFS configuration.
 *
 * \return Pointer to the LFS context of type #LfsContextType.
 */
LfsContextType *LfsBdGetContext(const struct lfs_config *c);

/** Refer to the LFS documentation for \e lfs_config->read */
int LfsBdRead(const struct lfs_config *c, lfs_block_t block, lfs_off_t off, void *buffer, lfs_size_t size);

/** Refer to the LFS documentation for \e lfs_config->prog */
int LfsBdProg(const struct lfs_config *c, lfs_block_t block, lfs_off_t off, const void *buffer, lfs_size_t size);

/** Refer to the LFS documentation for \e lfs_config->erase */
int LfsBdErase(const struct lfs_config *c, lfs_block_t block);

/** Refer to the LFS documentation for \e lfs_config->sync */
int LfsBdSync(const struct lfs_config *c);

/***********************************************************************************************************************
 * Weak Functions
 **********************************************************************************************************************/

/**
 * \brief Function for busy-waiting on the SAM status
 *
 * Before each access to the SAM that is used by the LFS integration the driver will invoke this function to check
 * whether the status of the SAM is busy.
 *
 * This implementation will create a periodic event with a timeout of \e LFS_BD_POLL_MS and using the event ID
 * \e LFS_BD_POLL_EVENT in case the memory is busy. Since all functions are executed in the context of the user task
 * calling the LFS functions, the user task must ensure that the event ID is not used for any other purposes.
 *
 * \param [inout] ifc SAM interface
 *
 * \return #TtRetType
 * \retval #TT_RET_OK      Everything OK.
 * \retval #TT_RET_NOT_OK  An error ocurred while waiting for the memory status.
 */
TtRetType LfsBdPollStatus(TtSamIfcType ifc);

// parasoft-begin-suppress MISRAC2012-RULE_8_6-a-2
// "This function has no definition because it must be implemented by the application"
/**
 * \brief Lock function for block device
 *
 * Refer to the LFS documentation for \e lfs_config->lock. This function must be implemented by the application.
 *
 * \param [inout] c lfs configuration structure.
 * \return int
 */
int LfsBdLock(const struct lfs_config *c);
// parasoft-end-suppress MISRAC2012-RULE_8_6-a-2

// parasoft-begin-suppress MISRAC2012-RULE_8_6-a-2
// "This function has no definition because it must be implemented by the application"
/**
 * \brief Unlock function for block device
 *
 * Refer to the LFS documentation for \e lfs_config->unlock. This function must be implemented by the application.
 *
 * \param [inout] c lfs configuration structure.
 * \return int
 */
int LfsBdUnlock(const struct lfs_config *c);
// parasoft-end-suppress MISRAC2012-RULE_8_6-a-2

#ifdef __cplusplus
}
#endif

// parasoft-end-suppress MISRA2004-6_3_b-3 MISRAC2012-DIR_4_6-b-4

#endif /* LFS_BD_H_FILE */
