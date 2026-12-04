#
# MAKE target for Ttc2000 Lfs libraries.
#
# Input variables
#       INC_PATHS ... Include paths used by compilation rule (build speed improvement)
#       C_FLAGS ..... Compilation flags to used with compilation rule
#
# Output variables
#       [misc] ...... Tools and paths
#       [OBJECTS] ... Objects for which the compilation rule has been called
#

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
# Tools

# configure path to the installation directory of the compiler
CC_PATH  ?=C:/HIGHTEC/toolchains/tricore/v4.9.4.1/bin
# configure path to the installation directory of the operating system
OS_PATH  ?=C:/HighTec/pxros-hr/tricore/v8.2.0/kernel

CC       :=$(CC_PATH)/tricore-gcc
CXX      :=$(CC_PATH)/tricore-g++
LD       :=$(CC_PATH)/tricore-gcc
AR       :=$(CC_PATH)/tricore-ar
OBJ_COPY :=$(CC_PATH)/tricore-objcopy

_MAKE_CC_PREFIX  := tricore-
ifeq ($(wildcard C:/cygwin),C:/cygwin)
    MAKE_TOOLS_PATH :=C:/cygwin/bin
else
    MAKE_TOOLS_PATH :=C:/cygwin64/bin
endif

ECHO    ?=$(MAKE_TOOLS_PATH)/echo
RM      ?=$(MAKE_TOOLS_PATH)/rm
CP      ?=$(MAKE_TOOLS_PATH)/cp
MKDIR   ?=$(MAKE_TOOLS_PATH)/mkdir
MV      ?=$(MAKE_TOOLS_PATH)/mv
DATE    ?=$(MAKE_TOOLS_PATH)/date

silent := @
# build date or epoch. use either one since they might differ
BUILD_DATE  :=$(shell $(DATE) +'%-d %-m %-Y %-H %-M')
BUILD_EPOCH :=$(shell $(DATE) +%s)

BUILD_DAY   =$(word 1, $(BUILD_DATE))
BUILD_MONTH =$(word 2, $(BUILD_DATE))
BUILD_YEAR  =$(word 3, $(BUILD_DATE))
BUILD_HOUR  =$(word 4, $(BUILD_DATE))
BUILD_MIN   =$(word 5, $(BUILD_DATE))

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
# Functions

OBJECTS :=
define compile_source_c
# parameter-1 is the object file to create
# parameter-2 lists all dependencies
$1: $2
	$(silent)$(ECHO) CC $(notdir $2)
	$(silent)$(CC) $(C_FLAGS) $(INC_PATHS) -c -o $1 $2
OBJECTS += $1
endef

define compile_source_cpp
# parameter-1 is the object file to create
# parameter-2 lists all dependencies
$1: $2
	$(silent)$(ECHO) CC $(notdir $2)
	$(silent)$(CXX) $(CPP_FLAGS) $(INC_PATHS) -c -o $1 $2
OBJECTS += $1
endef

define create_directories
$(foreach dir, $1,\
    $(info create/update directory $(dir)) \
    $(eval $(shell $(MKDIR) -p $(dir) )) )
endef

# check if a file exists (also works with for-each statement)
define check_file_exists
# if directive has to be used (no ifeq as this expands upon make call)
# executes argument #2 if #1 is not empty
# executes argument #3 if #1 is empty
$(if $(wildcard $1),, $(error "$1" is not a file. please check $2.))
endef

# sanitize cygdrive paths: if cygwin is used for MAKE, then all absolute paths use the format
# /cygdrive/[a-z] where [a-z] is the local hard drive name. such paths cannot be passed to other
# applications since the path only exists within the cygwin environment. this function replaces
# cygwin paths with regular paths (if a cygwin path is detected).
define safe_dir
$(if $(filter /cygdrive/%,$1),$(strip \
  $(patsubst a/%,a:/%,\
  $(patsubst b/%,b:/%,\
  $(patsubst c/%,c:/%,\
  $(patsubst d/%,d:/%,\
  $(patsubst e/%,e:/%,\
  $(patsubst f/%,f:/%,\
  $(patsubst g/%,g:/%,\
  $(patsubst h/%,h:/%,\
  $(patsubst i/%,i:/%,\
  $(patsubst j/%,j:/%,\
  $(patsubst k/%,k:/%,\
  $(patsubst l/%,l:/%,\
  $(patsubst m/%,m:/%,\
  $(patsubst n/%,n:/%,\
  $(patsubst o/%,o:/%,\
  $(patsubst p/%,p:/%,\
  $(patsubst q/%,q:/%,\
  $(patsubst r/%,r:/%,\
  $(patsubst s/%,s:/%,\
  $(patsubst t/%,t:/%,\
  $(patsubst u/%,u:/%,\
  $(patsubst v/%,v:/%,\
  $(patsubst w/%,w:/%,\
  $(patsubst x/%,x:/%,\
  $(patsubst y/%,y:/%,\
  $(patsubst z/%,z:/%,$(patsubst /cygdrive/%,%,$1)))))))))))))))))))))))))))),$1)
endef
