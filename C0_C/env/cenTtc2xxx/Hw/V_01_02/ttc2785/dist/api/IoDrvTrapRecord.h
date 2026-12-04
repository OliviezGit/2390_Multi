/**
 * \file IoDrvTrapRecord.h
 *
 * \brief General I/O Driver subsystem, trap records.
 *
 * Purpose and usage
 * =================
 *
 * The I/O Driver library is provided as a compiled library and without debugging symbols. It is therefore not possible
 * to set a breakpoint at the #IoDrvTrapHandler and inspect its parameters to examine a trap during development with a
 * debugger attached.
 *
 * Instead, the functions provided in this header file can be used to examine the information gathered by the I/O
 * Driver upon a trap when using a debugger.
 *
 * - #IoDrvTrapRecordCollectionGet or #IoDrvTrapRecordGet and #IoDrvTrapRecordGet can be used to get a reference
 *   to the trap records of the I/O Driver and can be called, e.g., in the initialization task.
 * - As documented in the section on \ref io_drv_trap_dbg_dev "debugging trap handling during development", by default
 *   the I/O Driver causes a "Debug Event" in case it encounters a trap.
 * - If such a debug event is generated, the debugger typically halts the execution. The trap can be evaluated by
 *   inspecting the data in the previously obtained reference, e.g., from #IoDrvTrapRecordCollectionGet.
 *
 * \attention The I/O Driver trap records are provided for \b debugging purposes and for direct inspection only:
 *              - The #IoDrvTrapRecordType may be modified at any time and in any way that TTControl sees fit.
 *              - It may be removed or replaced by a different implementation at any time.
 *              - It is not considered to be part of the API, i.e., changes to this type do not affect the semantics
 *                of the I/O Driver version (e.g., removing the type is not a breaking change)
 *            The types and all related functions must only be used to inspect traps during development, the content
 *            must not be evaluated programmatically.
 *
 * Only the functions and types from \ref IoDrvTrap.h are used to obtain trap information that is processed by the
 * application software. Data of the type #IoDrvTrapRecordType or #IoDrvTrapRecordCollectionType must not be used
 * programmatically by the application software.
 *
 * \e IoDrv is developed as a \b safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_DRV_TRAP_RECORD_H_FILE
#define IO_DRV_TRAP_RECORD_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "IoDrvTrap.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{10847657, Comment}
 * \brief Trap record stored by the I/O Driver.
 *
 * \attention This is an internal type that may change at any time and without notice. This type is exposed to
 *            facilitate development with a debugger attached, but its data must not be used by the application.
 */
typedef struct
{
    /**
     * \tracehead{10984009, Comment}
     * \brief Marker indicating the validity of this structure using complements.
     *
     * This marker must be evaluated before accessing any elements of this structure. Only if the complement of
     * \e marker.items.valid matches the complement \e marker.items.validCpl the other fields may be read.
     */
    union
    {
        struct
        {
            uint16 valid;    /**< Valid marker. */
            uint16 validCpl; /**< Complement of \e valid. */
        } items;
        uint32 raw;
    } marker;

    uint32 taskId;  /**< ID of the executing task causing the trap. */
    uint32 coreIdx; /**< Core index of the executing core. */

    TtTrapInfoType trapInfo;                   /**< General trap information. */
    TtTrapCpuCoreDumpType coreDump;            /**< CPU core dump. */
    TtTrapExtCsaType csa[IO_DRV_TRAP_CSA_MAX]; /**< Context Save Areas. */
    TtTrapFpuInfoType fpuInfo;                 /**< Trap information for Floating Point Unit (FPU) exceptions. */

    uint8 csaCount;      /**< Number of CSAs stored in \e csa. */
    boolean hasTrapInfo; /**< Field \e trapInfo contains valid data. */
    boolean hasCoreDump; /**< Field \e coreDump contains valid data. */
    boolean hasFpuInfo;  /**< Field \e fpuInfo contains valid data. */
} IoDrvTrapRecordType;

/**
 * \tracehead{10847659, Comment}
 * \brief Trap record collection.
 *
 * This type is used to retrieve all available trap information that is collected internally by the driver.
 *
 * \attention This is an internal type that may change at any time and without notice. This type is exposed to
 *            facilitate development with a debugger attached, but its data must not be used by the application.
 */
typedef struct
{
    IoDrvTrapRecordType *safe;    /**< Trap record for lockstep (safe) cores. */
    IoDrvTrapRecordType *nonsafe; /**< Trap record for non-lockstep (nonsafe) cores. */
} IoDrvTrapRecordCollectionType;

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{10847661, Specification} \sis
 * \brief Provides a reference to the trap record stored by the I/O Driver.
 *
 * \par OS mechanism
 *      This function provides a direct reference to the I/O Driver trap record for safe cores. User tasks must not have
 *      the permission to write to the I/O Driver memory areas; any write access to the provided location will result
 *      in a trap.
 *
 * \return #IoDrvTrapRecordType*  Reference to the I/O Driver internal trap record.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \attention The reference returned by this function must not be evaluated programmatically; it must only be used
 *            for debugging purposes. The data may change at any time and the reference can be invalidated by the
 *            I/O Driver at any time. The data may only be used for inspection during development.
 */
IoDrvTrapRecordType *IoDrvTrapRecordGet(void);

/**
 * \tracehead{10847663, Specification} \sis
 * \brief Provides a reference to the \b nonsafe trap record stored by the I/O Driver.
 *
 * Please refer to the documentation of #IoDrvTrapRecordGet, this function only provides the trap record that is used
 * by non-lockstep cores.
 *
 * \return IoDrvTrapRecordType*  Reference to the I/O Driver internal trap record.
 */
IoDrvTrapRecordType *IoDrvTrapNonsafeRecordGet(void);

/**
 * \tracehead{10847665, Specification} \sis
 * \brief Provides a reference to all trap records stored by the I/O Driver.
 *
 * Please refer to the documentation of #IoDrvTrapRecordGet, this function provides all available trap records that are
 * stored by the I/O Driver.
 *
 * \param [out] collection  Collection of all stored trap records.
 */
void IoDrvTrapRecordCollectionGet(IoDrvTrapRecordCollectionType *const collection);

#ifdef __cplusplus
}
#endif

#endif /* IO_DRV_TRAP_RECORD_H_FILE */
