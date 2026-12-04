TARGET_APP     ?=Template
TARGET_SETUP   ?=Default
TARGET_VARIANT ?=Ttc2390
RELEASE        ?=No
APP_VERSION    ?=1.2.3
HSM_ENABLED    ?=No

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #

# optionally include override file
-include $(CURDIR)/MakeOverride.mak
# setup input variable for dependency (.mak) file
variant_ECU :=$(TARGET_VARIANT)
# load variant specific definitions
include $(CURDIR)/_MakeSetupEcu.mak
# load MAKE tooling
include $(CURDIR)/_MakeSettings.mak
# load MAKE flags
include $(CURDIR)/MakeFlags.mak

# please notice: if the BLD_ROOT is changed you also need to adapt the lauterbach scripts
# (e.g., toolbar.men and tc37x.cmm) with the correct output paths

PRJ_NAME   :=$(TARGET_APP)
BLD_ROOT   ?=../_bld

BLD_PATH_OBJ ?=$(BLD_ROOT)/obj
BLD_PATH_OUT ?=$(BLD_ROOT)/out

# additional tooling
ADDAPDB_PATH :=$(call safe_dir,$(abspath ./tools/AddApdb))
ADDAPDB      :=$(ADDAPDB_PATH)/AddAPDB.exe
TARGET_XML   :=$(ADDAPDB_PATH)/targets.xml
PUB_KEY      :=$(ADDAPDB_PATH)/public.key

# include application version
BUILD_V_MAJOR :=$(strip $(word 1, $(subst ., ,$(APP_VERSION))))
BUILD_V_MINOR :=$(strip $(word 2, $(subst ., ,$(APP_VERSION))))
BUILD_V_PATCH :=$(strip $(word 3, $(subst ., ,$(APP_VERSION))))

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #

C_DEFS := \
    -D_MAKE_APP_VERSION_MAJOR_=$(BUILD_V_MAJOR)  \
    -D_MAKE_APP_VERSION_MINOR_=$(BUILD_V_MINOR)  \
    -D_MAKE_APP_VERSION_PATCH_=$(BUILD_V_PATCH)  \

C_FLAGS := \
    $(C_DEFS) \
    $(cflags_TTC) \
    $(cflags_LFS_defs)

CPP_FLAGS := \
    $(C_DEFS) \
    $(cflags_TTC_cpp) \
    $(cflags_LFS_defs)

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #

# The APDB is defined as .json file which can also be generated as part of this build process.
# This template makefile only specifies the application version, the build_epoch field is
# filled out by the AddAPDB tool.

_apdb_path    :=$(call safe_dir,$(CURDIR)/apdb.json)
_apdb_content := \
{ \
  "application_version": { \
    "major": $(BUILD_V_MAJOR), \
    "minor": $(BUILD_V_MINOR), \
    "patch": $(BUILD_V_PATCH)  \
  } \
}

$(file >$(_apdb_path),$(_apdb_content))

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #

# Linker-file selection
ifneq ($(filter False false FALSE 0 No no NO Nope nope NOPE,$(strip $(HSM_ENABLED))),)
L_FILE := Application.ld
else
L_FILE := ApplicationHsm.ld
endif

_SRC_PATHS := \
    ../apps/$(TARGET_APP)/src     \
    ../setups/$(TARGET_SETUP)/src \

_INC_PATHS := \
    ../apps/$(TARGET_APP)/inc     \
    ../setups/$(TARGET_SETUP)/inc \
    ../dist/api                   \
    ../dist/bsp                   \
    ../dist/types                 \

_LIB_PATHS_BLD := \
    ../dist/ld    \
    ../dist/lib   \
    ../dist/bsp

# option_LFS_begin
# Notice: The littlefs integration is optional, paths are kept for compatibility purposes.
_INC_PATHS += \
    ../dist/thirdparty/littlefs                 \
    ../dist/thirdparty/littlefs/integration/api \
    ../dist/thirdparty/littlefs/integration/inc

_LIB_PATHS_BLD += \
    ../dist/thirdparty/littlefs/integration/ld

# option_LFS_end
_LIB_PATHS := \
    $(_LIB_PATHS_BLD) \
    ../apps/$(TARGET_APP)/ld \
    ../apps/$(TARGET_APP)/ld$(variant_CPU) \
    ../setups/$(TARGET_SETUP)/ld \

# PXROS related
_INC_PATHS += $(OS_PATH)/include
_LIB_PATHS += $(OS_PATH)/lib/ldscripts
_LIB_PATHS += $(OS_PATH)/lib/tc162

# Libraries for PXROS must be included in the correct order
# The library -lpxros must not be used, refer to the safety manual.
_LIB_FILES := -lpx -lpxcon

# add C++ library by default. if unused, it will be discarded
_LIB_FILES += -lstdc++

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #

C_FILES   := $(sort $(foreach path, $(_SRC_PATHS),$(wildcard $(path)/*.c)))
CPP_FILES := $(sort $(foreach path, $(_SRC_PATHS),$(wildcard $(path)/*.cpp)))
INC_PATHS := $(foreach path, $(sort $(_INC_PATHS)), -I $(path))
LIB_PATHS := $(foreach lib, $(_LIB_PATHS),-L$(lib))

$(foreach cc_file, $(C_FILES) $(CPP_FILES), \
    $(eval $(call check_file_exists,$(cc_file),make configuration)) )

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #s

$(foreach src, $(C_FILES),\
    $(eval $(call compile_source_c,\
        $(patsubst %$(suffix $(src)),$(BLD_PATH_OBJ)/%.o,$(notdir $(src))),$(src))) )

$(foreach src, $(CPP_FILES),\
    $(eval $(call compile_source_cpp,\
        $(patsubst %$(suffix $(src)),$(BLD_PATH_OBJ)/%.o,$(notdir $(src))),$(src))) )

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #

# Demonstration of linking procedure required due to weak functions in the BSP and other libraries,
# the GCC linker handles libraries different than a plain list of objects, please refer to the
# manual for more details.

_lib_app  := $(BLD_PATH_OUT)/lib$(TARGET_VARIANT)$(TARGET_APP).a
LIB_PATHS += -L$(dir $(_lib_app))

# Linking and grouping:
# This demo makefile creates a library file for the application. This has the effect that symbols
# are dropped by the linker in case they are not used by any other library or object file. Since
# the application defines linker symbols, e.g., __PXSYSJOB_SIZE_CPU0_, it is necessary to use
# the --whole-archive option for this application library such that such symbols are not dropped.
# Please optimize your libraries accordingly, e.g., directly use object files when linking and/or
# split the application into multiple libraries to circumvent the --whole-archive option from being
# used for the entire application.

# Except for the board support package, no libraries provided by TTControl need the --whole-archive
# option, but the linking order is still important: The driver library defines implementations for
# more performant memset and memcpy functions, which are _not_ defined as weak functions in libs such
# as libgcc. Since linking happens on a first-come-first-serve basis, it is important to link the
# driver library before libgcc since otherwise the less performant implementation from libgcc will
# be used.

_libs_dist := $(filter-out -l$(TARGET_VARIANT) -l$(TARGET_VARIANT)Bsp,\
    $(foreach lib,\
        $(foreach path, $(_LIB_PATHS_BLD),\
            $(wildcard $(path)/*.a)),-l$(patsubst lib%,%,$(basename $(notdir $(lib))))))

_LIB_FILES_BLD :=$(strip \
    -Wl,--start-group \
    -Wl,--whole-archive\
    -l$(TARGET_VARIANT)Bsp \
    -Wl,--no-whole-archive \
    -l$(TARGET_VARIANT) \
    $(_libs_dist) \
    -Wl,--whole-archive\
    -l$(subst lib,,$(basename $(notdir $(_lib_app))))\
    -Wl,--no-whole-archive \
    $(_LIB_FILES) \
    -Wl,--end-group)

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #

_elf_file = $(BLD_PATH_OUT)/$(TARGET_VARIANT)$(TARGET_APP).elf
_map_file = $(patsubst %$(suffix $(_elf_file)),%.map,$(_elf_file))
_hex_file = $(patsubst %$(suffix $(_elf_file)),%.hex,$(_elf_file))

_hex_file_apdb = $(patsubst %$(suffix $(_hex_file)),%_apdb.hex,$(_hex_file))

SKIP_GOALS := clean clean-obj clean-out clean-build
.DEFAULT_GOAL := all
.PHONY: all prebuild postbuild clean clean-obj clean-out clean-build

# create required build directories for non-skipped goals
ifeq (,$(filter $(SKIP_GOALS), $(MAKECMDGOALS)))
$(info build paths: $(BLD_PATHS))
$(eval $(call create_directories, $(BLD_PATH_OBJ) $(BLD_PATH_OUT) ))
endif

$(info .                                                 )
$(info .  _____ _____ ____            _             _    )
$(info . |_   _|_   _/ ___|___  _ __ | |_ _ __ ___ | |   )
$(info .   | |   | || |   / _ \| '_ \| __| '__/ _ \| |   )
$(info .   | |   | || |__| (_) | | | | |_| | | (_) | |   )
$(info .   |_|   |_| \____\___/|_| |_|\__|_|  \___/|_|   )
$(info .                                                 )
$(info . -- H Y D A C  -  I N T E R N A T I O N A L --   )
$(info .                                                 )
${info .                            }
${info . OS:  $(OS)                 }
${info .                            }
${info . CC:  $(CC)                 }
${info . CXX: $(CXX)                }
${info . LD:  $(LD)                 }
${info .                            }

all : prebuild $(_elf_file) $(_hex_file) $(_hex_file_apdb) postbuild

prebuild :
	$(silent)$(ECHO) '. building $(PRJ_NAME) for $(variant_ECU)'

postbuild : prebuild
	$(silent)$(ECHO) '.'
	$(silent)$(ECHO) '. make done for $(PRJ_NAME) for $(variant_ECU)'
	$(silent)$(ECHO) ''

clean :
	$(silent)$(ECHO) '### cleaning $(BLD_ROOT)'
	$(silent)$(RM) -rf $(BLD_ROOT)

clean-obj :
	$(silent)$(ECHO) '### cleaning $(BLD_PATH_OBJ)'
	$(silent)$(RM) -rf $(BLD_PATH_OBJ)

clean-out :
	$(silent)$(ECHO) '### cleaning $(BLD_PATH_OUT)'
	$(silent)$(RM) -rf $(BLD_PATH_OUT)

$(_lib_app): $(OBJECTS)
	$(silent)$(ECHO) '.'
	$(silent)$(ECHO) '. archiving to ... $(_lib_app) '
	$(silent)$(ECHO) '.'
	$(silent)$(AR) rcs $@ $^

$(_elf_file): $(_lib_app)
	$(silent)$(ECHO) '.                                   '
	$(silent)$(ECHO) '. linking ... $(PRJ_NAME)           '
	$(silent)$(ECHO) '. against ... $(L_FILE)             '
	$(silent)$(ECHO) '.                                   '
	$(silent)$(LD) -o $@ $(LIB_PATHS) -Wl,-Map=$(_map_file),--cref $(_LIB_FILES_BLD) $(L_FLAGS) -T$(L_FILE)

# Please note: The addressing of the available flash area is not continuous for some MCU variants,
# e.g., the TriCore 36x variants has a gap between PFlash0 and PFlash1. It is therefore not possible
# to use the "--gap-fill 0xFF" flag when creating the .hex file.

$(_hex_file): $(_elf_file)
	$(silent)$(ECHO) '.                   '
	$(silent)$(ECHO) '. creating HEX file '
	$(silent)$(OBJ_COPY) -O ihex $< $@

$(_hex_file_apdb): $(_hex_file)
	$(silent)$(ECHO) '.'
	$(silent)$(ECHO) '. adding APDB '
	$(silent)cd $(BLD_PATH_OUT) && $(ADDAPDB) \
        -t $(variant_HWTYPE) \
        -w 32 \
        -f I \
        -i $(_apdb_path) \
        -a $(variant_APP_MEM_REGIONS) \
        $(call safe_dir,$(abspath $(_hex_file))) \
        $(call safe_dir,$(abspath $(_hex_file_apdb))) && cd $(CURDIR)
	$(silent)$(ECHO) '. created HEX file : $(_hex_file_apdb) '
	$(silent)$(RM) -f $(_hex_file)
	$(silent)$(ECHO) ''

# compatibility targets for TTControl CI/CD. these can be removed if not used in your target environment.

clean-build : clean-obj
	$(silent)$(RM) -f $(_hex_file)
	$(silent)$(RM) -f $(BLD_PATH_OUT)/*AddAPDB.html
