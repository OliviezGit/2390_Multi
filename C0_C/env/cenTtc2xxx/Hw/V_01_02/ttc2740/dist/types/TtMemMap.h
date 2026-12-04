/**
 * \file TtMemMap.h
 *
 * \brief Memory mapping utilities.
 *
 * The memory mapping utility aims to assist in explicitly placing data or code areas in memory. Memory mapping may not
 * be required for certain subsystems since the compiler can usually also resolve the correct alignment and place
 * variables accordingly. However, the alignment applied by the compiler depends on the selected optimization level,
 * whereas explicit memory mapping does not.
 *
 * In the _C_ programming language and with conventional compilers, explicit memory mapping can be performed using
 * \e pragma directives. E.g., to declare that a variable must be placed in a section that is \e allocatable,
 * \e writable, \e uninitialized, and aligned to an 32-bit boundary, the following \e pragmas can
 * be used:
 *
 * \code{.c}
 * _Pragma("section \".bss.a4.app.task10\" awB 4")
 * uint32 some32bitValue = 0U;
 * _Pragma("section")
 * \endcode
 *
 * \note The variable and alignment as chosen in this example is \b not the required alignment for a 32-bit variable.
 *       Any alignment that is supported by the CPU architecture can be used for the memory mapping. On most
 *       architectures using an alignment that is smaller than the natural alignment leads to an address error or
 *       performance penalty.
 *
 * The required flags for a given input section, e.g., \e .bss or \e .data sections, are documented in the corresponding
 * compiler manual and must be used correctly for all mappings. Also notice that the alignment in linker scripts is
 * defined in \e bytes and not \e bits, thus requires specifying 4 byte alignment instead of allowing to specify the
 * more natural bit width of the variable types.
 *
 * This memory mapping mechanisms aims to simplify the procedure by providing macros for sections which already include
 * the correct use of flags and convert bit to byte alignment. E.g., the above variable can be mapped using the
 * following macros:
 *
 * \code{.c}
 * TT_MEM_MAP_SEC_START_BITS(BSS, 32)
 * uint32 some32bitValue = 0U;
 * TT_MEM_MAP_SEC_END()
 * \endcode
 *
 * The benefits of using the memory mapping utility macros are:
 * - The utilities checks that a 32-bit aligned BSS section has indeed been declared in the memory map of the subsystem.
 * - The macro uses the correct flags matching the type of the input section (BSS).
 *
 * \note In contrast to conventional memory mapping mechanisms, this utility does not require multiple inclusion and
 *       therefore can significantly improve compilation times. It also minimizes the definitions required in the
 *       corresponding memory mapping file.
 *
 * \section tt_mem_map_example Memory mapping example and usage
 *
 * The following is a complete example showing the intended usage of the memory mapping macros. For a detailed
 * explanation please refer to the documentation of the corresponding macros.
 *
 * ## Memory mapping header files ##
 *
 * Each subsystem has its own memory mapping header file which must match the linker script that is used for
 * selecting the corresponding sections for a subsystem. Only sections that are used by the software subsystem are
 * declared in the corresponding \e SubsystemMemMap.h file. E.g., in the below example no 8-bit aligned constants are
 * used, therefore the section \e TT_MEM_MAP_DECL_RODATA_8 has not been declared.
 *
 * \code{.h}
 * // Example content of SubsystemMemMap.h
 * #include "TtMemMap.h"
 *
 * // Common section names for the given bit-alignment
 * #define SUBSYSTEM_BSS(_bits)    TT_MEM_MAP_CONCAT_3(.bss.a,    TT_MEM_MAP_TO_BYTES(_bits), .layer.subsystem)
 * #define SUBSYSTEM_DATA(_bits)   TT_MEM_MAP_CONCAT_3(.data.a,   TT_MEM_MAP_TO_BYTES(_bits), .layer.subsystem)
 * #define SUBSYSTEM_RODATA(_bits) TT_MEM_MAP_CONCAT_3(.rodata.a, TT_MEM_MAP_TO_BYTES(_bits), .layer.subsystem)
 *
 * // Section declarations.
 * #define TT_MEM_MAP_DECL_BSS_8(_bits)     TT_MEM_MAP_DECL_SEC(SUBSYSTEM_BSS(_bits),    TT_MEM_MAP_FLAGS_BSS(_bits))
 * #define TT_MEM_MAP_DECL_BSS_16(_bits)    TT_MEM_MAP_DECL_SEC(SUBSYSTEM_BSS(_bits),    TT_MEM_MAP_FLAGS_BSS(_bits))
 * #define TT_MEM_MAP_DECL_DATA_32(_bits)   TT_MEM_MAP_DECL_SEC(SUBSYSTEM_DATA(_bits),   TT_MEM_MAP_FLAGS_DATA(_bits))
 * #define TT_MEM_MAP_DECL_RODATA_32(_bits) TT_MEM_MAP_DECL_SEC(SUBSYSTEM_RODATA(_bits), TT_MEM_MAP_FLAGS_RODATA(_bits))
 *
 * #define TT_MEM_MAP_DECL_TEXT TT_MEM_MAP_DECL_SEC(.text.layer.subsystem, TT_MEM_MAP_FLAGS_TEXT())
 * \endcode
 *
 * The above example also shows how the #TT_MEM_MAP_TO_BYTES macro can be used to create uniform section names: The
 * macros \e SUBSYSTEM_[Section] only differ in their alignment and are used within the actual \e MemMap macros
 * \e TT_MEM_MAP_DECL_[SectionForBits] to declare the corresponding sections.
 *
 * Alternatively, the section name can also be provided to the #TT_MEM_MAP_DECL_SEC macro directly, as shown for the
 * section \e TT_MEM_MAP_DECL_TEXT.
 *
 * \attention The naming for the declared sections is fixed, i.e., the prefix \e TT_MEM_MAP_DECL_ is required such that
 *            the \e _START and \e _END macros can be used for the given section names. Refer to the below section and
 *            \ref tt_mem_map_defs "the START macros" for details on how the sections are expanded.
 *
 * ## Declaring sections within the subsystem implementation ##
 *
 * Variables and text sections can be mapped in the code using the #TT_MEM_MAP_SEC_START_BITS, #TT_MEM_MAP_SEC_START
 * and #TT_MEM_MAP_SEC_END macros as described in \ref tt_mem_map_defs.
 *
 * Notice that some sections support byte alignment (specified in bits instead of bytes to match the standard types).
 * For such sections, the #TT_MEM_MAP_SEC_START_BITS macro is used. Other sections, like the \e TEXT section, do not
 * have this parameter and therefore use the #TT_MEM_MAP_SEC_START macro.
 *
 * \code{.c}
 * #include "SubsystemMemMap.h"
 *
 * TT_MEM_MAP_SEC_START_BITS(BSS, 8)
 * static uint8 someVariable;
 * TT_MEM_MAP_SEC_END()
 *
 * TT_MEM_MAP_SEC_START_BITS(RODATA, 32)
 * static const uint32 someConstant;
 * TT_MEM_MAP_SEC_END()
 *
 * TT_MEM_MAP_SEC_START(TEXT)
 * void someFunction(void)
 * {
 *     someVariable = (uint8) someConstant;
 * }
 * TT_MEM_MAP_SEC_END()
 * \endcode
 *
 * \note Separate macros are used for declaring the section \e START and \e END instead of a single macro to avoid
 *       cryptic compilation errors. Any other macro style can be implemented by the subsystem.
 *
 * \note If an implementation file contains sections from multiple subsystems or units, different macros as documented
 *       in the section \ref tt_mem_map_unit_defs must be used. Please refer to the provided example.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_MEM_MAP_H_FILE
#define TT_MEM_MAP_H_FILE

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \section tt_mem_map_quote Helper macros for expansion and quotation.
 * \name
 *
 * See also, https://gcc.gnu.org/onlinedocs/cpp/Stringizing.html. Two steps are required when adding quotes to a macro,
 * first the macro needs to be expanded, only then quotes can be added.
 *
 * \{ */
#define TT_MEM_MAP_QUOTE(_str)              #_str
#define TT_MEM_MAP_EXPAND_AND_QUOTE(_macro) TT_MEM_MAP_QUOTE(_macro)
/** \} */

/**
 * \section tt_mem_map_concat Macros for string concatenation.
 * \name
 *
 * These macros allow to concatenate strings where the tokens are resolved before the concatenation. They can be
 * used for section name definitions where macros like #TT_MEM_MAP_TO_BYTES are used, requiring to resolve the token
 * before concatenating it to a string.
 *
 * E.g., a subsystem may define different names for the sections \e BSS, \e RODATA and \e DATA with correct alignment,
 * with the below definitions the macro \e NAME_FOR_BSS(32) would result in the section name \e .bss.a4.layer.subsystem.
 *
 * \code{.c}
 * #define NAME_FOR_BSS(_bits)    TT_MEM_MAP_CONCAT_3(.bss.a,    TT_MEM_MAP_TO_BYTES(_bits), .layer.subsystem)
 * #define NAME_FOR_DATA(_bits)   TT_MEM_MAP_CONCAT_3(.data.a,   TT_MEM_MAP_TO_BYTES(_bits), .layer.subsystem)
 * #define NAME_FOR_RODATA(_bits) TT_MEM_MAP_CONCAT_3(.rodata.a, TT_MEM_MAP_TO_BYTES(_bits), .layer.subsystem)
 * \endcode
 *
 * \{ */
// clang-format off
#define TT_MEM_MAP_CONCAT_X(_a, _b)                         _a##_b
#define TT_MEM_MAP_CONCAT_2(_a, _b)                         TT_MEM_MAP_CONCAT_X(_a, _b)
#define TT_MEM_MAP_CONCAT_3(_a, _b, _c)                     TT_MEM_MAP_CONCAT_2(_a, _b)_c
#define TT_MEM_MAP_CONCAT_4(_a, _b, _c, _d)                 TT_MEM_MAP_CONCAT_3(_a, _b, _c)_d
#define TT_MEM_MAP_CONCAT_5(_a, _b, _c, _d, _e)             TT_MEM_MAP_CONCAT_4(_a, _b, _c, _d)_e
#define TT_MEM_MAP_CONCAT_6(_a, _b, _c, _d, _e, _f)         TT_MEM_MAP_CONCAT_5(_a, _b, _c, _d, _e)_f
#define TT_MEM_MAP_CONCAT_7(_a, _b, _c, _d, _e, _f, _g)     TT_MEM_MAP_CONCAT_6(_a, _b, _c, _d, _e, _f)_g
#define TT_MEM_MAP_CONCAT_8(_a, _b, _c, _d, _e, _f, _g, _h) TT_MEM_MAP_CONCAT_7(_a, _b, _c, _d, _e, _f, _g)_h
// clang-format on
/** \} */

/**
 * \section tt_mem_map_bytes Macros for compile time conversion of bit lengths to bytes.
 * \name
 *
 * These macros must be used when calculations are not available, e.g., when defining linker flags it is not possible
 * to use a calculated value, instead the number of bits must be replaced with the actual characters that define the
 * number of bytes.
 *
 * Only the macro #TT_MEM_MAP_TO_BYTES should be used directly.
 * \{ */
#define TT_MEM_MAP_TO_BYTES(_bits) TT_MEM_MAP_TO_BYTES_##_bits
#define TT_MEM_MAP_TO_BYTES_8      1
#define TT_MEM_MAP_TO_BYTES_16     2
#define TT_MEM_MAP_TO_BYTES_32     4
#define TT_MEM_MAP_TO_BYTES_64     8
#define TT_MEM_MAP_TO_BYTES_128    16
#define TT_MEM_MAP_TO_BYTES_256    32
/** \} */

/**
 * \section tt_mem_map_flags Linker flags for predefined sections.
 * \name
 *
 * The following macros should be used for the \e _flags parameter of the macro #TT_MEM_MAP_DECL_SEC when declaring the
 * corresponding section. All sections except #TT_MEM_MAP_FLAGS_TEXT support byte alignment; the parameter \e _bits
 * uses bits instead of bytes since standard types also typically specify the data size in bits.
 *
 *  - \e a allocatable (this is always set)
 *  - \e B uninitialized
 *  - \e w writable
 *  - \e x executable
 *  - \e s use small addressing
 *  - \e z using absolute addressing
 *
 * \{ */
#define TT_MEM_MAP_FLAGS_TEXT(_)       ax
#define TT_MEM_MAP_FLAGS_BSS(_bits)    aBw TT_MEM_MAP_TO_BYTES(_bits)
#define TT_MEM_MAP_FLAGS_NOINIT(_bits) aBw TT_MEM_MAP_TO_BYTES(_bits)
#define TT_MEM_MAP_FLAGS_DATA(_bits)   aw TT_MEM_MAP_TO_BYTES(_bits)
#define TT_MEM_MAP_FLAGS_RODATA(_bits) a TT_MEM_MAP_TO_BYTES(_bits)
/** \} */

/**
 * \brief Declares a section for memory mapping.
 *
 * This macro is used to declare each section that is used by the subsystem (refer to the \ref tt_mem_map_example).
 * It creates a \e pragma for the section name and the specified linker flags.
 *
 * \note Any section declared using this macro must use the format \e TT_MEM_MAP_DECL_[section]_[bits] for sections
 *       supporting byte alignments, or \e TT_MEM_MAP_DECL_[section] for sections without alignment. This is due to
 *       the macro resolution by the \e START macros, see \ref tt_mem_map_defs.
 *
 * \note This macro is only used to declare the section itself, i.e., it is used within the actual memory mapping
 *       header to define the macros for each supported section. Within the code the macros #TT_MEM_MAP_SEC_START_BITS
 *       and #TT_MEM_MAP_SEC_START are used to declare the start of a section, the section \e declarations created
 *       using this macro are therefore only used indirectly.
 *
 * \param [in] _sec    Name of the section without quotation marks.
 * \param [in] _flags  Linker flags that should be applied to the section.
 */
#define TT_MEM_MAP_DECL_SEC(_sec, _flags) \
    _Pragma(TT_MEM_MAP_EXPAND_AND_QUOTE(section TT_MEM_MAP_EXPAND_AND_QUOTE(_sec) _flags))

/**
 * \name The following macros exist to allow macro expansion of the \e TT_MEM_MAP_[x] parameters.
 *
 * \note Intermediate steps are needed in order to expand macros correctly.
 * \{ */
#define TT_MEM_MAP_SEC_START_BITS_X(_sec, _bits)             TT_MEM_MAP_DECL_##_sec##_##_bits(_bits);
#define TT_MEM_MAP_SEC_START_X(_sec)                         TT_MEM_MAP_DECL_##_sec;
#define TT_MEM_MAP_UNIT_SEC_START_BITS_X(_unit, _sec, _bits) _unit##_##_sec##_##_bits(_bits);
#define TT_MEM_MAP_UNIT_SEC_START_X(_unit, _sec)             _unit##_##_sec;
/** \} */

/***********************************************************************************************************************
 * Definitions for sections
 **********************************************************************************************************************/

/**
 * \section tt_mem_map_defs Macros for declaring the start and the end of a section.
 * \name
 *
 * Within the memory mapping file of the corresponding subsystem, each supported section is declared using
 * #TT_MEM_MAP_DECL_SEC according to the macro that is used for its expansion. Two flavours are available:
 *
 * - #TT_MEM_MAP_SEC_START_BITS is used for macros that support byte alignment,
 *   the macro resolves to \e TT_MEM_MAP_DECL_[section]_[bits].
 *   E.g., for \e TT_MEM_MAP_SEC_START_BITS(BSS,32) the application must define \e TT_MEM_MAP_DECL_BSS_32
 *
 * - #TT_MEM_MAP_SEC_START must be used for any sections without byte alignment,
 *   the macro resolves to \e TT_MEM_MAP_DECL_[section].
 *   E.g., for \e TT_MEM_MAP_SEC_START(TEXT) the application must define \e TT_MEM_MAP_DECL_TEXT;
 *
 * \note Invalid parameters \e _sec and \e _bits or missing #TT_MEM_MAP_SEC_END lead to compilation errors. Notice that
 *       a missing #TT_MEM_MAP_SEC_END is only detected when declaring a new section start using #TT_MEM_MAP_SEC_START
 *       or #TT_MEM_MAP_SEC_START_BITS, e.g., a missing #TT_MEM_MAP_SEC_END at the end of a file is not detected.
 *
 * \{ */
#define TT_MEM_MAP_SEC_START_BITS(_sec, _bits) TT_MEM_MAP_SEC_START_BITS_X(_sec, _bits)
#define TT_MEM_MAP_SEC_START(_sec)             TT_MEM_MAP_SEC_START_X(_sec)
#define TT_MEM_MAP_SEC_END(_)                  _Pragma(TT_MEM_MAP_QUOTE(section));
/** \} */

/***********************************************************************************************************************
 * Definitions for multiple sections within the same implementation file
 **********************************************************************************************************************/

/**
 * \section tt_mem_map_unit_defs Macros for declaring the start and the end of a section of a certain unit.
 * \name
 *
 * Similar to the \ref tt_mem_map_defs "standard definitions", the following definitions can be used if it is required
 * to map variables, constants, or text to different units within the same implementation file. The term "unit" is used
 * to refer to the different parts that a unit can be composed of, or to \e shared subsystems.
 *
 * Instead of declaring the sections in the format \e TT_MEM_MAP_DECL_[section]_[bits], each unit instead uses the
 * declarations \e [unit]_[section]_[bits] such that there is no overlap. E.g., the following \e MemMap file could
 * be provided for a shared memory subsystem:
 *
 * \code{.h}
 * // SharedSubsysMemMap.h
 * #include "TtMemMap.h"
 *
 * #define SUBSYS_SHARED_BSS(_bits)     TT_MEM_MAP_CONCAT_3(.bss.a,  TT_MEM_MAP_TO_BYTES(_bits), .shared.subsystem)
 * #define SUBSYS_SHARED_DATA(_bits)    TT_MEM_MAP_CONCAT_3(.data.a, TT_MEM_MAP_TO_BYTES(_bits), .shared.subsystem)
 *
 * #define SUBSYS_SHARED_BSS_8(_bits)   TT_MEM_MAP_DECL_SEC(SUBSYS_SHARED_BSS(_bits),  TT_MEM_MAP_FLAGS_BSS(_bits))
 * #define SUBSYS_SHARED_BSS_16(_bits)  TT_MEM_MAP_DECL_SEC(SUBSYS_SHARED_BSS(_bits),  TT_MEM_MAP_FLAGS_BSS(_bits))
 * #define SUBSYS_SHARED_DATA_32(_bits) TT_MEM_MAP_DECL_SEC(SUBSYS_SHARED_DATA(_bits), TT_MEM_MAP_FLAGS_DATA(_bits))
 * \endcode
 *
 * Any other subsystem could then include both, its own memory mapping header, and the header of the shared memory:
 *
 * \code{.c}
 * #include "SubsystemMemMap.h"
 * #include "SharedSubsysMemMap.h"
 *
 * TT_MEM_MAP_SEC_START_BITS(BSS, 8)
 * // This variable goes to the subsystem's own BSS section
 * static uint8 someVariable;
 * TT_MEM_MAP_SEC_END()
 *
 * TT_MEM_MAP_UNIT_SEC_START_BITS(SUBSYS_SHARED, BSS, 8)
 * // This variable goes to the shared memory
 * static uint8 someSharedVariable;
 * TT_MEM_MAP_UNIT_SEC_END()
 * \endcode
 *
 * \{ */
#define TT_MEM_MAP_UNIT_SEC_START_BITS(_unit, _sec, _bits) TT_MEM_MAP_UNIT_SEC_START_BITS_X(_unit, _sec, _bits)
#define TT_MEM_MAP_UNIT_SEC_START(_unit, _sec)             TT_MEM_MAP_UNIT_SEC_START_X(_unit, _sec)
#define TT_MEM_MAP_UNIT_SEC_END(_)                         _Pragma(TT_MEM_MAP_QUOTE(section));
/** \} */

#ifdef __cplusplus
}
#endif

#endif /* TT_MEM_MAP_H_FILE */
