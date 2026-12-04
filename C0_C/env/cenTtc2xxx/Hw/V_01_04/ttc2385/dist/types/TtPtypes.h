/**
 * \file TtPtypes.h
 *
 * \brief Primitive types.
 *
 * This file is used for primitive type definitions, common values (return codes, MPU/CPU alignment boundaries) and
 * global utility macros.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_PTYPES_H_FILE
#define TT_PTYPES_H_FILE

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \name Definitions for MPU alignment boundaries.
 *
 * \{ */
#define TT_MPU_DATA_ALIGN 8U  /**< MPU byte alignment boundary for data */
#define TT_MPU_CODE_ALIGN 32U /**< MPU byte alignment boundary for code */
/** \} */

/**
 * \name Definitions for CPU alignment boundaries.
 *
 * \{ */
#define TT_CPU_WORD_ALIGN  4U /**< CPU byte alignment boundary for words */
#define TT_CPU_DWORD_ALIGN 8U /**< CPU byte alignment boundary for double-words */
/** \} */

/**
 * \name Definition for NULL pointer.
 *
 * \{ */
#define TT_NULL ((void *) 0)
/** \} */

/**
 * \name Boolean definitions.
 *
 * \{ */
#ifndef TT_FALSE
#define TT_FALSE 0U
#endif
#ifndef TT_TRUE
#define TT_TRUE 1U
#endif
/** \} */

/**
 * \brief Macro to normalize boolean expressions.
 *
 * This macro converts the result of an expression to the corresponding values #TT_TRUE or #TT_FALSE.
 *
 * \param [in] _expr  The boolean expression to convert.
 */
#define TT_BOOLEAN(_expr) ((_expr) ? TT_TRUE : TT_FALSE)

/**
 * \name Limits for integer data types.
 * \{ */
#define TT_UINT8_MAX  0xFFU                 /**< Maximum representable number of type #uint8. */
#define TT_UINT16_MAX 0xFFFFU               /**< Maximum representable number of type #uint16. */
#define TT_UINT32_MAX 0xFFFFFFFFUL          /**< Maximum representable number of type #uint32. */
#define TT_UINT64_MAX 0xFFFFFFFFFFFFFFFFULL /**< Maximum representable number of type #uint64. */

#define TT_SINT8_MAX  0x7F                  /**< Maximum representable number of type #sint8. */
#define TT_SINT8_MIN  -0x80                 /**< Minimum representable number of type #sint8. */
#define TT_SINT16_MAX 0x7FFF                /**< Maximum representable number of type #sint16. */
#define TT_SINT16_MIN -0x8000               /**< Minimum representable number of type #sint16. */
#define TT_SINT32_MAX 0x7FFFFFFFL           /**< Maximum representable number of type #sint32. */
#define TT_SINT32_MIN -0x80000000L          /**< Minimum representable number of type #sint32. */
#define TT_SINT64_MAX 0x7FFFFFFFFFFFFFFFLL  /**< Maximum representable number of type #sint64. */
#define TT_SINT64_MIN -0x8000000000000000LL /**< Minimum representable number of type #sint64. */
/** \} */

/**
 * \name Limits for floating point data types.
 *
 * Binary representation of largest and smallest floating point number:
 *
 * | Number   |  Sign  | Exponent | Fraction                |
 * | :------- | :----- | :------- | :---------------------- |
 * | Largest  |   0    | 11111110 | 11111111111111111111111 |
 * | Smallest |   0    | 00000001 | 00000000000000000000000 |
 * \{ */
#define TT_FLOAT32_POS_MAX 0x1.FFFFFEP+127F      /**< Maximum representable positive number of type #float32. */
#define TT_FLOAT32_POS_MIN 0x1P-126F             /**< Minimum representable positive number of type #float32. */
#define TT_FLOAT32_NEG_MAX -(TT_FLOAT32_POS_MAX) /**< Maximum representable negative number of type #float32. */
#define TT_FLOAT32_NEG_MIN -(TT_FLOAT32_POS_MIN) /**< Minimum representable negative number of type #float32. */
/** \} */

// parasoft-begin-suppress TTC-STYLE-NAMING_102-3 "CamelCase convention does not apply to primitive datatypes"

/** boolean type, for use with definitions #TT_TRUE and #TT_FALSE */
typedef unsigned char boolean;
/** unsigned 8bit   - 0 .. 255 */
typedef unsigned char uint8;
/** unsigned 16bit  - 0 .. 65535 */
typedef unsigned short uint16;
/** unsigned 32bit  - 0 .. 4294967295 */
typedef unsigned int uint32;
/** unsigned 64bit  - 0 .. 18446744073709551615 */
typedef unsigned long long uint64;
/** signed 8bit      - -128 .. +127 */
typedef signed char sint8;
/** signed 16bit     - -32768 .. +32767 */
typedef signed short sint16;
/** signed 32 bit    - -2147483648 .. +2147483647 */
typedef signed int sint32;
/** signed 64 bit    - -9223372036854775808 .. 9223372036854775807 */
typedef signed long long sint64;
/**
 * \brief floating point 32bit - +/- 2^-126 .. +/- (2-2^-23)*2^127
 *
 * \attention
 *  The Aurix-2G has a single-precision FPU. That means natively only the data type \e float is supported. If the type
 *  \e double is being used the compiler generates code for so called soft-float calculations that are tens of times
 *  slower than hard-float calculations performed by the FPU in hardware. What needs to be taken care of as well is the
 *  explicit definition of the type of floating point numbers by using the \e F or \e f suffix on them. If no type is
 *  specified i.e. no suffix is given then the compiler assumes the type \e double and may partially use soft-float
 *  calculations. Using the \e F or \e f suffix on numbers is vital (e.g. use \e 0.5F or \e 0.5f instead of \e 0.5).
 */
typedef float float32;

// parasoft-end-suppress TTC-STYLE-NAMING_102-3

/**
 * \brief Return type used for internal/generic subsystems.
 */
typedef uint8 TtRetType;

/**
 * \name Internal return codes.
 *
 * \note Those values are only used internally and may not be part of a user API
 *
 * \{ */
#ifndef TT_RET_OK
#define TT_RET_OK 0U
#endif

#ifndef TT_RET_NOT_OK
#define TT_RET_NOT_OK 1U
#endif

#ifndef TT_RET_BUSY
#define TT_RET_BUSY 2U
#endif
/** \} */

/***********************************************************************************************************************
 * Compile Time Assertions
 **********************************************************************************************************************/

/**
 * \name Helper macros for compile-time assertions.
 *
 * \{ */
#ifndef TT_ASSERT_CONCAT_
#define TT_ASSERT_CONCAT_(_a, _b) _a##_b
#endif

#ifndef TT_ASSERT_CONCAT
#define TT_ASSERT_CONCAT(_a, _b) TT_ASSERT_CONCAT_(_a, _b)
#endif

/* These can't be used after statements in c89. */
#ifndef TT_STATIC_ASSERT
#ifdef __COUNTER__
#define TT_STATIC_ASSERT(_e, _m)                                         \
    ;                                                                    \
    enum                                                                 \
    {                                                                    \
        TT_ASSERT_CONCAT(E_TT_ASSERT_, __COUNTER__) = 1 / (int) (!!(_e)) \
    }
#else
/* This can't be used twice on the same line so ensure if using in headers that the headers are not included twice
 * (by wrapping in #ifndef...#endif). Note it doesn't cause an issue when used on same line of separate subsystems
 * compiled with gcc -combine -fwhole-program. */
#define TT_STATIC_ASSERT(_e, _m)                                      \
    ;                                                                 \
    enum                                                              \
    {                                                                 \
        TT_ASSERT_CONCAT(assert_line_, __LINE__) = 1 / (int) (!!(_e)) \
    }
#endif
#endif
/** \} */

/***********************************************************************************************************************
 * Alignment and Utility macros
 **********************************************************************************************************************/

/**
 * \brief Finds the \e minimum value of two numbers.
 *
 * \param [in] _a  Number 1.
 * \param [in] _b  Number 2.
 */
#define TT_MIN(_a, _b) (((_a) < (_b)) ? (_a) : (_b))

/**
 * \brief Finds the \e maximum value of two numbers.
 *
 * \param [in] _a  Number 1.
 * \param [in] _b  Number 2.
 */
#define TT_MAX(_a, _b) (((_a) > (_b)) ? (_a) : (_b))

/**
 * \brief Macro to round the provided value to the alignment boundary.
 *
 * \param [in] _val    Value.
 * \param [in] _align  Alignment boundary (must be bytes-1, e.g., 7 for 8-byte alignment).
 *
 * \attention This macro must only be used for alignments that are a power of 2.
 */
#define TT_ALIGN(_val, _align) (((_val) + (_align)) & (~(_align)))

/**
 * \brief Macro to calculate the rounded size of the provided element to the alignment boundary.
 *
 * \param [in] _elem   Element (data type, variable).
 * \param [in] _align  Alignment boundary (must be bytes-1, e.g., 7 for 8-byte alignment).
 *
 * \attention This macro must only be used for alignments that are a power of 2.
 */
#define TT_SIZEOF_ALIGN(_elem, _align) (TT_ALIGN(sizeof(_elem), (_align)))

/**
 * \brief Macro to calculate the rounded target size in number of elements of an array to the alignment boundary.
 *
 * This macro tries to increase the number of array elements \e _num with the required padding elements to align to
 * the required alignment boundary. Please use this macro carefully (refer to the note below).
 *
 * \param [in] _elemType  Data type of array element (e.g. #uint32, #uint64, #sint32, #sint64, ...).
 * \param [in] _align     Alignment boundary (must be bytes-1, e.g., 7 for 8-byte alignment).
 * \param [in] _num       Number of array elements.
 *
 * \note This macro does not allow to set the alignment boundary \e _align below the size of the data type \e elemType.
 *       If the given alignment boundary \e _align is smaller than the size of the data type \e elemType this macro uses
 *       the size of the data type \e elemType as element boundary.
 *
 * \attention This macro must only be used for alignment boundaries that are a power of 2.
 */
#define TT_ARRAY_NUM_ALIGN(_elemType, _align, _num) \
    ((TT_ALIGN(sizeof(_elemType) * (_num), (TT_MAX(sizeof(_elemType), (_align))))) / sizeof(_elemType))

/**
 * \brief Provides the size of a structure member.
 *
 * \param [in] _type    Structure type.
 * \param [in] _member  Member name.
 */
#define TT_SIZEOF_MEMBER(_type, _member) sizeof(((_type *) 0)->_member)

#ifdef __cplusplus
}
#endif

#endif /* TT_PTYPES_H_FILE */
