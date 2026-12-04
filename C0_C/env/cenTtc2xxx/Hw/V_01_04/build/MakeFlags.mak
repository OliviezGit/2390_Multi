#
# MAKE flags
#
# Input variables
#       gcc_mcpu ......... Correct MCPU value for GCC compilers
#       RELEASE .......... Must be set to a value that is not "False" etc. for debug builds
#

# quick check that all required variables exist
unit_REQ_VARS = \
    gcc_mcpu    \
    RELEASE

$(foreach var, $(unit_REQ_VARS),\
    $(if $(filter undefined, $(origin $(var))),\
        $(error required variable $(var) is not defined)) )

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #

_iso_std_c   :=c99
_iso_std_cpp :=c++14

ifneq ($(filter False false FALSE 0 No no NO Nope nope NOPE,$(strip $(RELEASE))),)
$(info )
$(info !! building for debugging)
$(info )
_build_opt ?=-O0
_build_dbg ?=-g3
else
_build_opt ?=-O3
_build_dbg ?=-g0
endif

cflags_project ?=

cflags_common :=                \
    $(cflags_project)           \
    -mcpu=$(gcc_mcpu)           \
    -mtc162                     \
    -save-temps=obj             \
    -Werror

# The options -ffunction-sections and -fdata-sections have the effect that all variables and
# functions will get their own section names. These options ignore all functions and data that
# have their sections specified using "#pragma section" statements.

# The compiler options -mpragma-data-sections and -mpragma-function-sections enable composition of
# sections declared using #pragmas in the same manner as -ffunction-sections and -fdata-sections:
# The "#pragma section" statements only define the section _prefix_, the function- or data name is
# added as postfix. Refer to the compiler and linker manual.

# To work correctly, the linker options --mem-holes and --gc-sections must be used (see L_FLAGS).
cflags_common +=                \
    -ffunction-sections         \
    -fdata-sections             \
    -mpragma-data-sections      \
    -mpragma-function-sections

# Force strict typing for access to volatile bit fields.
#
# Without the flag fstrict-volatile-bitfields the compiler is allowed to use multiple instructions
# when accessing volatile bit fields, depending on their alignment. This behaviour is turned off
# since internally the I/O Driver needs to access registers using a single instruction. Any user
# application may decide not to use this flag since the I/O Driver is provided as pre-compiled
# library.
#
# For volatile bit fields or for volatile variables that use a bit field type this compiler flag
# instructs the compiler to always use instructions for the associated type of the bit field,
# independent of the alignment of any variable using this type. E.g., for the type and variable
# specified below:
#
# typedef struct
# {
#     uint16 a : 1;
#     uint16 b : 1;
#     uint16 c : 1;
# } BitFieldType;
# static volatile BitFieldType bitField;
#
# With fstrict-volatile-bitfields the compiler will always use 16-bit instructions to access the
# variable bitField e.g., for load and store, regardless of the fact that this bit field type is
# only 8-bits wide since it only contains three bits. With the flag enabled and without additional
# pragmas/alignment instructions, the compiler is allowed to place the bitField variable at an
# 8-bit boundary, which will lead to a misaligned trap for any of the generated 16-bit instructions.
#
# When using the fstrict-volatile-bitfields flag it is the responsibility of the developer to
# ensure that this variable is placed at a 16-bit boundary (!). The `fstrict-volatile-bitfields` can
# thus be seen as a promise of the application developer to the compiler to always place volatile
# bit field variables according to their alignment, independent of the bit field type.
#
# To avoid misaligned variables it is recommended to include the required padding to all bit field
# types that do not make use of the full range specified for their fields, or to wrap the type in
# a union as following:

# typedef struct
# {
#     uint16 a : 1;
#     uint16 b : 1;
#     uint16 c : 1;
#     uint16   : 13;
# } BitFieldType;
#
# or
#
# typedef union
# {
#     /** Bitwise access */
#     struct
#     {
#         uint16 a : 1;
#         uint16 b : 1;
#         uint16 c : 1;
#     } b;
#     uint16 u; /**< Unsigned access. */
# } BitFieldType;
#
# Using the above definitions any volatile variable of the type BitFieldType type will always have
# the correct alignment independent of the compiler settings and thus fstrict-volatile-bitfields,
# while still guaranteeing that any access does always use a single instruction according to the
# bit field type.
cflags_common += \
    -fstrict-volatile-bitfields

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
# compiler options : TTControl modules

cflags_TTC_base :=                          \
    $(cflags_common)                        \
    -fgcse                                  \
    -fgcse-sm                               \
    -fgcse-lm                               \
    -fgcse-after-reload                     \
    -ffast-math                             \
    -funswitch-loops                        \
    -fpredictive-commoning                  \
    -fipa-cp-clone                          \
    -fpeel-loops                            \
    -fmove-loop-invariants                  \
    -funroll-loops                          \
    -finline-is-always-inline               \
    -Wall                                   \
    -Wextra                                 \
    -Wundef                                 \
    -Wshadow                                \
    -Wdouble-promotion                      \
    -Werror-implicit-function-declaration   \
    -Wuninitialized                         \
    -Wno-missing-field-initializers         \
    -Wno-type-limits                        \
    -fno-strict-aliasing                    \
    -fno-builtin                            \
    -fno-common                             \
    $(_build_opt)                           \
    $(_build_dbg)                           \
    -iquote                                 \
    -maligned-data-sections

cflags_TTC :=                               \
    $(cflags_TTC_base)                      \
    -Wmissing-prototypes                    \
    -std=$(_iso_std_c)

# The (default) C++ flags include the option `-fno-exceptions` since the default linker scripts
# provided with each release do not map the current frame context required for exception handling
# (fc_static). This is excluded since exception handling relies on an external dependency, e.g.,
# GCC, for its long jump / short jump implementation, and must be chosen by the application
# developer (and must be mapped correctly).
cflags_TTC_cpp :=                           \
    $(cflags_TTC_base)                      \
    -std=$(_iso_std_cpp)                    \
    -fno-exceptions

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
# compiler options : Hsm

cflags_HSM :=                               \
    $(cflags_TTC)                           \
    -DBUILDING=HOST_BUILD                   \
    -DCOMPILER=COMPILER_HT                  \
    -D_HIGHTEC_C_IFXHSMHIGH_                \
    -include CycurHsmCfg.h

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
# compiler options : LittleFs

cflags_LFS_defs :=                          \
    -DLFS_NO_MALLOC=1                       \
    -DLFS_NO_DEBUG=1                        \
    -DLFS_NO_WARN=1                         \
    -DLFS_NO_ERROR=1                        \
    -DLFS_CONFIG=LfsUtil.h                  \
    -DLFS_THREADSAFE=1                      \
    -D'LFS_ASSERT(test)'='do { if(!(test)) {return -1;} } while(0)' \

cflags_LFS :=                               \
    $(cflags_common)                        \
    $(cflags_LFS_defs)                      \
    -std=c99                                \
    -fgcse                                  \
    -fgcse-sm                               \
    -fgcse-lm                               \
    -fgcse-after-reload                     \
    -ffast-math                             \
    -funswitch-loops                        \
    -fpredictive-commoning                  \
    -fipa-cp-clone                          \
    -fpeel-loops                            \
    -fmove-loop-invariants                  \
    -funroll-loops                          \
    -Wall                                   \
    -Wextra                                 \
    -Wundef                                 \
    -Wshadow                                \
    -Wdouble-promotion                      \
    -Wmissing-prototypes                    \
    -Werror-implicit-function-declaration   \
    -Wuninitialized                         \
    -Wno-missing-field-initializers         \
    -Wno-type-limits                        \
    -Wno-unused-parameter                   \
    $(_build_opt)                           \
    $(_build_dbg)                           \
    -iquote                                 \
    -maligned-data-sections

# in contrast to TTC flags the following option is currently unused for LFS:
# -finline-is-always-inline

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
# compiler options : assembly files

A_FLAGS :=                      \
    $(cflags_common)            \
    -std=$(_iso_std_c)          \
    -Wa,--gdwarf2

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
# compiler options : linker flags

L_FLAGS :=               \
    -mcpu=$(gcc_mcpu)    \
    -mtc162              \
    -nocrt0              \
    -lgcc                \
    -Wl,--fatal-warnings \
    -Wl,--mem-holes      \
    -Wl,--gc-sections    \
    -Wl,--warn-orphan    \
    -Wl,--extmap='a'

# since -lgcc is part of the L_FLAGS these linker flags must be added _AFTER_ the actual
# libraries (otherwise, e.g., libgcc will override the memset and memcpy functions of the driver)

