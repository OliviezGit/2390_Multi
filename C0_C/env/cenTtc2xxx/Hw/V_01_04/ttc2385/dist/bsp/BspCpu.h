/**
 * \file BspCpu.h
 *
 * \brief Common CPU functions.
 *
 * \e Bsp is developed as a \b safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef BSP_CPU_H_FILE
#define BSP_CPU_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtBsp.h"
#include "TtPtypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{8019906, Comment}
 * \section bsp_cpu_core_id Core ID definitions.
 * \name
 *
 * \note The physical core IDs are **not** strictly consecutive (see [TC3XX-UM]). The physical ID \b 5 represents the
 *       HSM. The following applies:
 *       - Core 0 -> Core ID 0
 *       - Core 1 -> Core ID 1
 *       - Core 2 -> Core ID 2
 *       - Core 3 -> Core ID 3
 *       - Core 4 -> Core ID 4
 *       - HSM    -> Core ID 5
 *       - Core 5 -> Core ID 6
 * \{ */
#define BSP_CPU_CORE_ID_CORE_0 0U
#define BSP_CPU_CORE_ID_CORE_1 1U
#define BSP_CPU_CORE_ID_CORE_2 2U
#define BSP_CPU_CORE_ID_CORE_3 3U
#define BSP_CPU_CORE_ID_CORE_4 4U
#define BSP_CPU_CORE_ID_CORE_5 6U
/** \} */

/**
 * \tracehead{8019908, Comment}
 * \section bsp_cpu_core_index Core index definitions.
 * \name
 *
 * \note Unlike the physical core IDs (refer to the \ref bsp_cpu_core_id "core ID definitions"), the core index is
 *       strictly consecutive. The following applies:
 *       - Core 0 -> Core index 0
 *       - Core 1 -> Core index 1
 *       - Core 2 -> Core index 2
 *       - Core 3 -> Core index 3
 *       - Core 4 -> Core index 4
 *       - Core 5 -> Core index 5
 * \{ */
#define BSP_CPU_CORE_IDX_CORE_0 0U
#define BSP_CPU_CORE_IDX_CORE_1 1U
#define BSP_CPU_CORE_IDX_CORE_2 2U
#define BSP_CPU_CORE_IDX_CORE_3 3U
#define BSP_CPU_CORE_IDX_CORE_4 4U
#define BSP_CPU_CORE_IDX_CORE_5 5U
/** \} */

// Assertions to ensure equality of the unsigned core ID and index definitions with the definitions from TtBsp.h
TT_STATIC_ASSERT(TT_BSP_CPU_MASTER_CORE_ID == ((sint32) BSP_CPU_CORE_ID_CORE_0), "Invalid core configuration.");
TT_STATIC_ASSERT(TT_BSP_CPU_MASTER_CORE_IDX == ((sint32) BSP_CPU_CORE_IDX_CORE_0), "Invalid core configuration.");

/**
 * \tracehead{8019910, Specification} \sis
 * \brief Find the \e maximum value of two \e signed numbers.
 *
 * \param [out] _max  Maximum value.
 * \param [in] _val0  Value 0.
 * \param [in] _val1  Value 1.
 *
 * \{ */
// clang-format off
#define BSP_CPU_MAX_GET(_max, _val0, _val1) \
    __asm volatile(                         \
        "max %0, %1, %2"                    \
        : "=d"(_max)                        \
        : "d"(_val0), "d"(_val1)            \
        : )
// clang-format on
/** \} */

/**
 * \tracehead{8019912, Specification} \sis
 * \brief Find the \e maximum value of two \e unsigned numbers.
 *
 * \param [out] _max  Maximum value.
 * \param [in] _val0  Value 0.
 * \param [in] _val1  Value 1.
 *
 * \{ */
// clang-format off
#define BSP_CPU_MAXU_GET(_max, _val0, _val1) \
    __asm volatile(                          \
        "max.u %0, %1, %2"                   \
        : "=d"(_max)                         \
        : "d"(_val0), "d"(_val1)             \
        : )
// clang-format on
/** \} */

/**
 * \tracehead{8019914, Specification} \sis
 * \brief Find the \e minimum value of two \e signed numbers.
 *
 * \param [out] _min  Minimum value.
 * \param [in] _val0  Value 0.
 * \param [in] _val1  Value 1.
 *
 * \{ */
// clang-format off
#define BSP_CPU_MIN_GET(_min, _val0, _val1) \
    __asm volatile(                         \
        "min %0, %1, %2"                    \
        : "=d"(_min)                        \
        : "d"(_val0), "d"(_val1)            \
        : )
// clang-format on
/** \} */

/**
 * \tracehead{8019916, Specification} \sis
 * \brief Find the \e minimum value of two \e unsigned numbers.
 *
 * \param [out] _min  Minimum value.
 * \param [in] _val0  Value 0.
 * \param [in] _val1  Value 1.
 *
 * \{ */
// clang-format off
#define BSP_CPU_MINU_GET(_min, _val0, _val1) \
    __asm volatile(                          \
        "min.u %0, %1, %2"                   \
        : "=d"(_min)                         \
        : "d"(_val0), "d"(_val1)             \
        : )
// clang-format on
/** \} */

/**
 * \tracehead{8612922, Specification} \sis
 * \brief Counts the number of consecutive zeros in a 32-bit variable starting with bit 31.
 *
 * \param [out] _cnt  Number of consecutive zeros.
 * \param [in] _var   32-bit variable on which the count is performed.
 *
 * \{ */
// clang-format off
#define BSP_CPU_CLZ_GET(_cnt, _var) \
    __asm volatile(                           \
        "clz %0, %1\n"                        \
        : "=d"(_cnt)                          \
        : "d"(_var)                           \
        )
// clang-format on
/** \} */

/**
 * \tracehead{8612924, Specification} \sis
 * \brief Atomic load, modify and store operation with mask by using the LDMST instruction of the Tricore.
 *
 * \param [in] _addr  Destination address where to write.
 * \param [in] _val   Value that should be written.
 * \param [in] _mask  Mask for the bits in the destination that should be modified.
 * \{ */
// clang-format off
#define BSP_CPU_LDMST(_addr, _val, _mask) \
    __asm volatile("ldmst [%0]0,%A1" ::"a"(_addr), "d"(((uint64) (_mask) << 32U) | (uint64) (_val)) : "memory")
// clang-format on
/** \} */

/**
 * \tracehead{8612926, Specification} \sis
 * \brief Atomic load, modify and store operation with mask and offset by using the LDMST instruction of the Tricore.
 *
 * \param [in] _addr  Destination address where to write.
 * \param [in] _val   Value that should be written.
 * \param [in] _mask  Mask for the bits in the destination that should be modified.
 * \param [in] _offs  Shift value for mask and offset.
 * \{ */
// clang-format off
#define BSP_CPU_LDMST_OFFS(_addr, _val, _mask, _offs)                                                           \
    __asm volatile(                                                                                             \
        "ldmst [%0]0,%A1"                                                                                       \
        :                                                                                                       \
        :"a"(_addr), "d"(((uint64) ((uint32)(_mask) << (_offs)) << 32U) | (uint64) ((uint32)(_val) << (_offs))) \
        : "memory" )
// clang-format on
/** \} */

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

// parasoft-begin-suppress MISRAC2012-RULE_8_6-a-2
// "The following functions have no definition in the bootloader context (unused)."

/**
 * \tracehead{8019918, Specification} \sis
 * \brief Returns the the core \b index of the currently executing core.
 *
 * \return #uint32  Core index of executing core (See \ref bsp_cpu_core_index "core index definitions").
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
uint32 BspCpuCoreIdxGet(void);

/**
 * \tracehead{8019920, Specification} \sis
 * \brief Returns the the physical core \b ID of the currently executing core.
 *
 * \return #uint32  Physical core ID of executing core. (See \ref bsp_cpu_core_id "core ID definitions").
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
uint32 BspCpuCoreIdGet(void);

/**
 * \tracehead{8019922, Specification} \sis
 * \brief Calculates the CRC32 checksum by using the \e CRC32L.W instruction of the Tricore.
 *
 * This CRC32 function uses the IEEE 802.3 CRC-32 polynomial to calculate the checksum.
 * The checksum is calculated as following:
 *
 * - The parameter \e seed determines the initial value for the calculation.
 * - According to IEEE 802.3, this seed is inverted before calculating the CRC.
 * - Using the parameter \e finalXor an XOR operation can be performed on the result.
 *   Use the value _0_ for \e finalXor for an IEEE 802.3 conform CRC.
 *
 * \param [in] data        Start address of the input data for the checksum calculation.
 * \param [in] dataLength  Length of \e data in \b bytes.
 * \param [in] seed        Start value of CRC32 calculation.
 * \param [in] finalXor    XOR operation to perform on the checksum result.
 *
 * \return #uint32  CRC32 checksum.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note If \e data is #TT_NULL, the function returns the result of _seed ^ finalXor_.
 *
 * \attention For performance reasons, this function does \b not check the alignment of the start address \e data. This
 *            start address must be word-aligned, i.e., _data % _ #TT_CPU_WORD_ALIGN _ == 0_ must hold.
 */
uint32 BspCpuCrc32Calc(uint32 const *const data, uint32 dataLength, uint32 seed, uint32 finalXor);

/**
 * \tracehead{8019924, Specification} \sis
 * \brief Calculates the CRC32 checksum according to IEEE 802.3 by using the \e CRC32.B instruction of the Tricore.
 *
 * Please refer to #BspCpuCrc32Calc for details on the calculation.
 *
 * \param [in] data        Start address of the input data for the checksum calculation.
 * \param [in] dataLength  Length of \e data in \b bytes.
 * \param [in] seed        Start value of CRC32 calculation.
 * \param [in] finalXor    XOR operation to perform on the checksum result (value \e 0 for IEEE 802.3 conform result).
 *
 * \return #uint32  CRC32 checksum.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note If \e data is #TT_NULL or \e dataLength is 0U, the function returns the result of _seed ^ finalXor_.
 */
uint32 BspCpuCrc32ByteCalc(uint8 const *const data, uint32 dataLength, uint32 seed, uint32 finalXor);

/**
 * \tracehead{10912763, Specification} \sis
 * \brief Enables the trap generation for the given FPU exception configuration on the executing core.
 *
 * It is \b not possible to enable the trap generation for the "Inexact" exception since it is triggered by internal
 * calculations of the I/O Driver. The setting for this exception is intentionally ignored by this function.
 *
 * For any other exception type this function enables the trap generation for the exception on the executing core if
 * the corresponding bit is set to _1_ in the given \e cfg parameter.
 *
 * Writing a new configuration will clear any previously recorded trapped instructions. This function does not
 * check whether the provided configuration matches the currently active configuration and will always write the
 * provided configuration to the FPU configuration register.
 *
 * \param [in] cfg  FPU exceptions.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [supervisor-mode]
 *
 * \note The FPU trap information is typically retrieved directly in the trap handler and is not read during runtime.
 *       Therefore, no \e Get operation is implemented in this subsystem.
 *
 * \note If this function is not called, then the default FPU configuration remains active. By default, the trap
 *       generation is only enabled for the following FPU exceptions:
 *       - \b FI .. Invalid operation.
 *       - \b FZ .. Division by zero.
 *       It is highly recommended to keep the above FPU exceptions enabled since both, operating systems and the I/O
 *       Driver use floating point operations.
 *
 * \note As documented, the required privilege level is \b supervisor-mode. Thus, this function can only be called by
 *       tasks with the corresponding privilege or outside the OS context, e.g., in the context of the \e main function.
 *       It is recommended to use the \e main function or a hook within the \e main function of the corresponding core
 *       to configure the FPU trap generation.
 */
void BspCpuFpuTrapCfgSet(TtBspFpuExcType cfg);

/**
 * \tracehead{10912765, Specification} \sis
 * \brief Evaluates whether the CPU debug mode is enabled for the executing core.
 *
 * The CPU debug mode is enabled if \e DBGSR.DE is \b not _0_.
 *
 * \return #boolean
 * \retval #TT_TRUE      Debug mode is \e enabled.
 * \retval #TT_E_NOT_OK  Debug mode is \e disabled.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The \e DBGSR.DE is also set to _1_ if a hardware debugger is attached and can therefore be used to implement
 *       a different runtime behavior if the presence of a debugger is detected.
 */
boolean BspCpuDbgEnabled(void);

// parasoft-end-suppress MISRAC2012-RULE_8_6-a-2

#ifdef __cplusplus
}
#endif

#endif /* BSP_CPU_H_FILE */
