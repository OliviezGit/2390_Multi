/**
 * \file TtBsp.h
 *
 * \brief Common definitions for the Board Support Package (BSP).
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_BSP_H_FILE
#define TT_BSP_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtBspCfg.h"
#include "TtPtypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \name Master core index and core ID.
 *
 * \note Only core 0 is supported as master core.
 *
 * \note These definitions use the signed type since the index is defined as linker symbol, which does not support
 *       the \e U suffix.
 * \{ */
#define TT_BSP_CPU_MASTER_CORE_ID  0
#define TT_BSP_CPU_MASTER_CORE_IDX 0
/** \} */

/**
 * \brief Evaluates whether the core with the given \b index is a lockstep core.
 *
 * \attention Do not pass a core \b ID to this macro, only core \b indices are evaluated correctly.
 */
#define TT_BSP_CPU_IDX_IS_LOCKSTEP_CORE(idx) ((idx) < (TT_BSP_NUMBER_OF_LOCKSTEP_CORES))

/**
 * \brief Floating Point Unit (FPU) exceptions.
 *
 * \note Traps generated due to FPU exceptions are asynchronous and therefore not IEEE-754 compliant traps. Since
 *       IEEE-754 traps are optional this does not cause any IEEE-754 non compliance.
 *
 * Invalid Operation
 * -----------------
 *
 * An invalid operation \b FI is asserted in three circumstances:
 * - When a \e NaN (Not A Number) is an operand for a FPU instruction.
 * - For invalid operations such as \e QSEED.F of a negative number.
 * - Conversions from floating-point to other formats where the rounded result is outside the range of the target.
 *
 * When an instruction that produces a floating-point result asserts \b FI as a result of a signaling
 * \e NaN or invalid operation, the result is a quiet \e NaN.
 *
 * Overflow
 * --------
 *
 * For operations that return a floating-point result, the \b FV is asserted as stated in \e IEEE-754;
 * "whenever the destination format's largest finite number is exceeded in magnitude by what would have been the rounded
 * floating-point result, were the exponent range unbounded".
 *
 * The result returned is determined by the rounding mode and the sign of the unrounded result.
 *
 * \note The default rounding mode is "Round to nearest". This mode is defined as returning the representable value that
 *       is nearest to the infinitely precise result.
 *
 * When an overflow is asserted, the returned result cannot be exactly equal to the unrounded result. Therefore,
 * whenever \b FV is asserted \b FX is also asserted.
 *
 * Divide by zero
 * --------------
 *
 * The FZ flag is set by \e DIV.F if the divisor operand is zero and the dividend operand is a finite non zero number.
 * The result is an infinity with sign determined by the usual rules.
 *
 * Underflow
 * ---------
 *
 * An underflow \b FU is asserted when the unrounded result is smaller in magnitude than the smallest representable
 * normal number \e 2^(-126). The \e Q31TOF instruction can cause an underflow as well as the arithmetic instructions
 * \e ADD.F, \e SUB.F, \e MUL.F, \e MADD.F, \e MSUB.F, and \e DIV.F.
 *
 * Please refer to the "Floating Point Unit (FPU)" chapter in \ref doc_ref "[TRIC-162P-CORE]" for additional details.
 *
 * Inexact
 * -------
 *
 * If the rounded result of an operation is not exactly equal to the unrounded result, then \b FX is asserted. The
 * result delivered is the rounded result, unless either an overflow or underflow has also occurred during this
 * instruction. In such a case, the rules for overflow or denormalization are followed.
 */
typedef union
{
    /** Bitwise access. */
    struct
    {
        uint32 fi : 1;  /**< Invalid operation. */
        uint32 fv : 1;  /**< Overflow. */
        uint32 fz : 1;  /**< Division by zero. */
        uint32 fu : 1;  /**< Underflow. */
        uint32 fx : 1;  /**< Inexact. */
        uint32    : 27; /**< Reserved. */
    } b;
    uint32 u; /**< Unsigned access. */
} TtBspFpuExcType;

#ifdef __cplusplus
}
#endif

#endif /* TT_BSP_H_FILE */