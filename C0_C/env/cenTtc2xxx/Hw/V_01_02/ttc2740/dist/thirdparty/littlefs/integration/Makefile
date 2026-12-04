# Demo MAKE environment to build the LittleFs integration + library from source.

TARGET_VARIANT ?=Ttc2740
ROOT_PATH      :=$(CURDIR)/../../../..
RELEASE        ?=Yes

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #

# optionally include override file
-include $(ROOT_PATH)/MakeOverride.mak
# setup input variable for dependency (.mak) file
variant_ECU :=$(TARGET_VARIANT)

# load variant specific definitions
include $(ROOT_PATH)/build/_MakeSetupEcu.mak
# load MAKE tooling
include $(ROOT_PATH)/build/_MakeSettings.mak
# load MAKE flags
include $(ROOT_PATH)/build/MakeFlags.mak

PRJ_NAME :=$(TARGET_VARIANT)Lfs
BLD_ROOT ?=./_bld

BLD_PATH_OBJ ?=$(BLD_ROOT)/obj
BLD_PATH_OUT ?=$(BLD_ROOT)/out

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #

_INC_PATHS :=             \
    ../                   \
    ./api                 \
    ./inc                 \
    $(ROOT_PATH)/dist/api \
    $(ROOT_PATH)/dist/bsp \
    $(ROOT_PATH)/dist/types

_LIB_PATHS := ./ld

# PXROS related
_INC_PATHS += $(OS_PATH)/include
_LIB_PATHS += $(OS_PATH)/lib/ldscripts
_LIB_PATHS += $(OS_PATH)/lib/tc162

# PXROS related
_INC_PATHS += $(OS_PATH)/include

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #

INC_PATHS := $(foreach path, $(sort $(_INC_PATHS)), -I $(path))
LIB_PATHS := $(foreach lib, $(_LIB_PATHS),-L$(lib))

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #

# compile littlefs with the required options (they differ from standard software units)
C_FLAGS  := $(cflags_LFS)
CC_FILES := $(sort $(wildcard ../*.c))
$(foreach src, $(CC_FILES),\
    $(eval $(call check_file_exists,$(src),make configuration)) \
    $(eval $(call compile_source_c,\
        $(patsubst %$(suffix $(src)),$(BLD_PATH_OBJ)/%.o,$(notdir $(src))),$(src))) )

# compile the integration code with the options specified by TTControl
C_FLAGS  := $(cflags_TTC) $(cflags_LFS_defs)
CC_FILES := $(sort $(wildcard ./src/*.c))
$(foreach src, $(CC_FILES),\
    $(eval $(call check_file_exists,$(src),make configuration)) \
    $(eval $(call compile_source_c,\
        $(patsubst %$(suffix $(src)),$(BLD_PATH_OBJ)/%.o,$(notdir $(src))),$(src))) )

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #

_lib_file := $(BLD_PATH_OUT)/lib$(PRJ_NAME).a
_objects  := $(sort $(OBJECTS))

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

all : prebuild $(_lib_file) postbuild

prebuild :
	$(silent)$(ECHO) '. building $(PRJ_NAME) for $(variant_ECU)'

postbuild : prebuild
	$(silent)$(ECHO) '.                                          '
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

$(_lib_file): $(_objects)
	$(silent)$(ECHO) '.'
	$(silent)$(ECHO) '. archiving to ... $(_lib_file) '
	$(silent)$(ECHO) '.'
	$(silent)$(AR) rcs $@ $^

# compatibility targets for TTControl CI/CD. these can be removed if not used in your target environment.

clean-build : clean-obj
