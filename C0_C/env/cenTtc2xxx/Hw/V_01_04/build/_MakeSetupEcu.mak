#
# ECU setup
#
# Input variables
#       variant_ECU ... Must be set to the ECU variant, e.g., Ttc2385
#
# Output variables
#       variant_FAMILY.... Family the ECU is part of
#       variant_CPU ...... CPU derivate used by the selected target
#       variant_HWTYPE ... HW type that must be used for the ECU
#       variant_OPTS ..... Options/libraries provided for the selected target variant
#       gcc_mcpu ......... Set to the correct MCPU value for GCC compilers
#

unit_REQ_VARS = \
    variant_ECU

$(foreach var, $(unit_REQ_VARS),\
    $(if $(filter undefined, $(origin $(var))),\
        $(error required variable $(var) is not defined)) )

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
# variant specific setup and CPU options


# Default options: Asynchronous SPI transmissions, shift register, and Mbedtls support
variant_OPTS := SpiAsync Shr Mbedtls

# --------------------------------------------------------------------------------------------------
ifeq ($(variant_ECU),Ttc2038)

variant_FAMILY :=Ttc2030
variant_CPU    :=Tc36x
variant_HWTYPE :=0x0020040D
# The 2030 family does not have shift registers and does not support asynchronous SPI transmissions.
variant_OPTS   :=Mbedtls
else

# --------------------------------------------------------------------------------------------------
ifeq ($(variant_ECU),Ttc2066)

variant_FAMILY :=Ttc2060
variant_CPU    :=Tc36x
variant_HWTYPE :=0x0040040D
# The 2060 family does not have shift registers and does not support asynchronous SPI transmissions.
variant_OPTS   :=Mbedtls
else

# --------------------------------------------------------------------------------------------------
ifeq ($(variant_ECU),Ttc2068)

variant_FAMILY :=Ttc2060
variant_CPU    :=Tc36x
variant_HWTYPE :=0x0060040D
# The 2060 family does not have shift registers and does not support asynchronous SPI transmissions.
variant_OPTS   :=Mbedtls
else

# --------------------------------------------------------------------------------------------------
ifeq ($(variant_ECU),Ttc2310)

variant_FAMILY :=Ttc2300
variant_CPU    :=Tc37x
variant_HWTYPE :=0x0020080D
variant_OPTS   +=
else

# --------------------------------------------------------------------------------------------------
ifeq ($(variant_ECU),Ttc2380)

variant_FAMILY :=Ttc2300
variant_CPU    :=Tc37x
variant_HWTYPE :=0x0040080D
variant_OPTS   +=TcpIp
else

# --------------------------------------------------------------------------------------------------
ifeq ($(variant_ECU),Ttc2385)

variant_FAMILY :=Ttc2300
variant_CPU    :=Tc37x
variant_HWTYPE :=0x0060080D
variant_OPTS   +=TcpIp
else

# --------------------------------------------------------------------------------------------------
ifeq ($(variant_ECU),Ttc2390)

variant_FAMILY :=Ttc2300
variant_CPU    :=Tc39x
variant_HWTYPE :=0x00200C0D
variant_OPTS   +=TcpIp Lfs 
else

# --------------------------------------------------------------------------------------------------
ifeq ($(variant_ECU),Ttc2740)

variant_FAMILY :=Ttc2700
variant_CPU    :=Tc39x
variant_HWTYPE :=0x00400C0D
variant_OPTS   +=TcpIp Lfs 
else

# --------------------------------------------------------------------------------------------------
ifeq ($(variant_ECU),Ttc2785)

variant_FAMILY :=Ttc2700
variant_CPU    :=Tc39x
variant_HWTYPE :=0x00600C0D
variant_OPTS   +=TcpIp Lfs
else

# --------------------------------------------------------------------------------------------------
ifeq ($(variant_ECU),Vol144)

variant_FAMILY :=Volution
variant_CPU    :=Tc37x
variant_HWTYPE :=0x0080080D
variant_OPTS   +=
else

# --------------------------------------------------------------------------------------------------
$(error unknown target variant '$(variant_ECU)'.)
endif # Ttc2038
endif # Ttc2066
endif # Ttc2068
endif # Ttc2310
endif # Ttc2380
endif # Ttc2385
endif # Ttc2390
endif # Ttc2740
endif # Ttc2785
endif # Vol144

ifeq ($(filter False false FALSE 0 No no NO Nope nope NOPE,$(strip $(HSM_ENABLED))),)
variant_OPTS += Hsm
endif

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
# GCC and core app regions setup
# coreX_app_region is the available memory per PFLASH bank for the application
ifneq ($(filter False false FALSE 0 No no NO Nope nope NOPE,$(HSM_ENABLED)),)
pflash0_app_start :=0x80060000
pflash0_app_len   :=0x2A0000
else
pflash0_app_start :=0x80090000
pflash0_app_len   :=0x270000
endif
pflash1_app_start :=0x80300000
pflash1_app_len   :=0x300000
pflash2_app_start :=0x80600000
pflash2_app_len   :=0x300000
pflash3_app_start :=0x80900000
pflash3_app_len   :=0x300000
pflash4_app_start :=0x80C00000
pflash4_app_len   :=0x300000
pflash5_app_start :=0x80F00000
pflash5_app_len   :=0x100000

ifeq ($(variant_CPU),Tc36x)
gcc_mcpu :=tc36xx
ifneq ($(filter False false FALSE 0 No no NO Nope nope NOPE,$(HSM_ENABLED)),)
pflash0_app_len :=0x1A0000
else
pflash0_app_len :=0x170000
endif
pflash1_app_len :=0x200000
variant_APP_MEM_REGIONS :=\
core0:$(pflash0_app_start)@$(pflash0_app_len),core1:$(pflash1_app_start)@$(pflash1_app_len)
else
ifeq ($(variant_CPU),Tc37x)
gcc_mcpu :=tc37xx
variant_APP_MEM_REGIONS :=\
core0:$(pflash0_app_start)@$(pflash0_app_len),core1:$(pflash1_app_start)@$(pflash1_app_len)
else
ifeq ($(variant_CPU),Tc39x)
gcc_mcpu :=tc39xx
variant_APP_MEM_REGIONS :=\
core0:$(pflash0_app_start)@$(pflash0_app_len),core1:$(pflash1_app_start)@$(pflash1_app_len),$\
core2:$(pflash2_app_start)@$(pflash2_app_len),core3:$(pflash3_app_start)@$(pflash3_app_len),$\
core4:$(pflash4_app_start)@$(pflash4_app_len),core5:$(pflash5_app_start)@$(pflash5_app_len)
else
$(error unknown cpu variant '$(variant_CPU)')
endif
endif
endif

# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #
# check required variables

unit_OUT_VARS =     \
    variant_FAMILY  \
    variant_CPU     \
    variant_HWTYPE  \
    variant_OPTS    \
    gcc_mcpu        \

$(foreach var, $(unit_OUT_VARS),\
    $(if $(filter undefined, $(origin $(var))),\
        $(error required variable $(var) missing for $(variant_ECU) definitions)) )
