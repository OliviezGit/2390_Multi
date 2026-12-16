	.file	"Cfg_LibRegistry.c"
.section .text,"ax",@progbits
.Ltext0:
.section .rodata.a1,"a",@progbits
.LC0:
	.string	"SIG_DBO"
.LC1:
	.string	"SIG_DEADTIM"
.LC2:
	.string	"SIG_DELAY"
.LC3:
	.string	"SIG_FLOATMATH"
.LC4:
	.string	"SIG_I"
.LC5:
	.string	"SIG_INANADBL"
.LC6:
	.string	"SIG_LUT"
.LC7:
	.string	"SIG_LUTD"
.LC8:
	.string	"SIG_PDT1"
.LC9:
	.string	"SIG_PID"
.LC10:
	.string	"SIG_PT1"
.LC11:
	.string	"SIG_RAMP"
.LC12:
	.string	"SIG_SWD"
.LC13:
	.string	"SIG_SWIDBL"
.LC14:
	.string	"SIG_TRIGGER"
.LC15:
	.string	"PTC_DMX"
.LC16:
	.string	"PTC_UDS"
.section .text.vLibRegistry,"ax",@progbits
	.align 1
	.global	vLibRegistry
	.type	vLibRegistry, @function
vLibRegistry:
.LFB0:
	.file 1 "src/apps/App01/AUTO_CEN_TTC2390/Cfg_LibRegistry.c"
	.loc 1 31 0
	mov.aa	%a14, %SP
.LCFI0:
	sub.a	%SP, 16
	.loc 1 37 0
	movh.a	%a4, hi:.LC0
	lea	%a4, [%a4] lo:.LC0
	mov	%d4, 0
	movh.a	%a5, hi:cptSigDboVersionsInfo
	lea	%a5, [%a5] lo:cptSigDboVersionsInfo
	movh.a	%a6, hi:boSigDboVersionCheck
	lea	%a6, [%a6] lo:boSigDboVersionCheck
	call	eCoreSigRegistry
.LVL0:
	.loc 1 38 0
	movh.a	%a4, hi:.LC1
	lea	%a4, [%a4] lo:.LC1
	mov	%d4, 1
	movh.a	%a5, hi:cptSigDeadTimVersionsInfo
	lea	%a5, [%a5] lo:cptSigDeadTimVersionsInfo
	movh.a	%a6, hi:boSigDeadTimVersionCheck
	lea	%a6, [%a6] lo:boSigDeadTimVersionCheck
	call	eCoreSigRegistry
.LVL1:
	.loc 1 39 0
	movh.a	%a4, hi:.LC2
	lea	%a4, [%a4] lo:.LC2
	mov	%d4, 2
	movh.a	%a5, hi:cptSigDelayVersionsInfo
	lea	%a5, [%a5] lo:cptSigDelayVersionsInfo
	movh.a	%a6, hi:boSigDelayVersionCheck
	lea	%a6, [%a6] lo:boSigDelayVersionCheck
	call	eCoreSigRegistry
.LVL2:
	.loc 1 40 0
	movh.a	%a4, hi:.LC3
	lea	%a4, [%a4] lo:.LC3
	mov	%d4, 3
	movh.a	%a5, hi:cptSigFloatMathVersionsInfo
	lea	%a5, [%a5] lo:cptSigFloatMathVersionsInfo
	movh.a	%a6, hi:boSigFloatMathVersionCheck
	lea	%a6, [%a6] lo:boSigFloatMathVersionCheck
	call	eCoreSigRegistry
.LVL3:
	.loc 1 41 0
	movh.a	%a4, hi:.LC4
	lea	%a4, [%a4] lo:.LC4
	mov	%d4, 4
	movh.a	%a5, hi:cptSigIVersionsInfo
	lea	%a5, [%a5] lo:cptSigIVersionsInfo
	movh.a	%a6, hi:boSigIVersionCheck
	lea	%a6, [%a6] lo:boSigIVersionCheck
	call	eCoreSigRegistry
.LVL4:
	.loc 1 42 0
	movh.a	%a4, hi:.LC5
	lea	%a4, [%a4] lo:.LC5
	mov	%d4, 5
	movh.a	%a5, hi:cptSigInAnaDblVersionsInfo
	lea	%a5, [%a5] lo:cptSigInAnaDblVersionsInfo
	movh.a	%a6, hi:boSigInAnaDblVersionCheck
	lea	%a6, [%a6] lo:boSigInAnaDblVersionCheck
	call	eCoreSigRegistry
.LVL5:
	.loc 1 43 0
	movh.a	%a4, hi:.LC6
	lea	%a4, [%a4] lo:.LC6
	mov	%d4, 6
	movh.a	%a5, hi:cptSigLutVersionsInfo
	lea	%a5, [%a5] lo:cptSigLutVersionsInfo
	movh.a	%a6, hi:boSigLutVersionCheck
	lea	%a6, [%a6] lo:boSigLutVersionCheck
	call	eCoreSigRegistry
.LVL6:
	.loc 1 44 0
	movh.a	%a4, hi:.LC7
	lea	%a4, [%a4] lo:.LC7
	mov	%d4, 7
	movh.a	%a5, hi:cptSigLutdVersionsInfo
	lea	%a5, [%a5] lo:cptSigLutdVersionsInfo
	movh.a	%a6, hi:boSigLutdVersionCheck
	lea	%a6, [%a6] lo:boSigLutdVersionCheck
	call	eCoreSigRegistry
.LVL7:
	.loc 1 45 0
	movh.a	%a4, hi:.LC8
	lea	%a4, [%a4] lo:.LC8
	mov	%d4, 8
	movh.a	%a5, hi:cptSigPdt1VersionsInfo
	lea	%a5, [%a5] lo:cptSigPdt1VersionsInfo
	movh.a	%a6, hi:boSigPdt1VersionCheck
	lea	%a6, [%a6] lo:boSigPdt1VersionCheck
	call	eCoreSigRegistry
.LVL8:
	.loc 1 46 0
	movh.a	%a4, hi:.LC9
	lea	%a4, [%a4] lo:.LC9
	mov	%d4, 9
	movh.a	%a5, hi:cptSigPidVersionsInfo
	lea	%a5, [%a5] lo:cptSigPidVersionsInfo
	movh.a	%a6, hi:boSigPidVersionCheck
	lea	%a6, [%a6] lo:boSigPidVersionCheck
	call	eCoreSigRegistry
.LVL9:
	.loc 1 47 0
	movh.a	%a4, hi:.LC10
	lea	%a4, [%a4] lo:.LC10
	mov	%d4, 10
	movh.a	%a5, hi:cptSigPt1VersionsInfo
	lea	%a5, [%a5] lo:cptSigPt1VersionsInfo
	movh.a	%a6, hi:boSigPt1VersionCheck
	lea	%a6, [%a6] lo:boSigPt1VersionCheck
	call	eCoreSigRegistry
.LVL10:
	.loc 1 48 0
	movh.a	%a4, hi:.LC11
	lea	%a4, [%a4] lo:.LC11
	mov	%d4, 11
	movh.a	%a5, hi:cptSigRampVersionsInfo
	lea	%a5, [%a5] lo:cptSigRampVersionsInfo
	movh.a	%a6, hi:boSigRampVersionCheck
	lea	%a6, [%a6] lo:boSigRampVersionCheck
	call	eCoreSigRegistry
.LVL11:
	.loc 1 49 0
	movh.a	%a4, hi:.LC12
	lea	%a4, [%a4] lo:.LC12
	mov	%d4, 12
	movh.a	%a5, hi:cptSigSwdVersionsInfo
	lea	%a5, [%a5] lo:cptSigSwdVersionsInfo
	movh.a	%a6, hi:boSigSwdVersionCheck
	lea	%a6, [%a6] lo:boSigSwdVersionCheck
	call	eCoreSigRegistry
.LVL12:
	.loc 1 50 0
	movh.a	%a4, hi:.LC13
	lea	%a4, [%a4] lo:.LC13
	mov	%d4, 13
	movh.a	%a5, hi:cptSigSwiDblVersionsInfo
	lea	%a5, [%a5] lo:cptSigSwiDblVersionsInfo
	movh.a	%a6, hi:boSigSwiDblVersionCheck
	lea	%a6, [%a6] lo:boSigSwiDblVersionCheck
	call	eCoreSigRegistry
.LVL13:
	.loc 1 51 0
	movh.a	%a4, hi:.LC14
	lea	%a4, [%a4] lo:.LC14
	mov	%d4, 14
	movh.a	%a5, hi:cptSigTriggerVersionsInfo
	lea	%a5, [%a5] lo:cptSigTriggerVersionsInfo
	movh.a	%a6, hi:boSigTriggerVersionCheck
	lea	%a6, [%a6] lo:boSigTriggerVersionCheck
	call	eCoreSigRegistry
.LVL14:
	.loc 1 54 0
	movh	%d15, hi:vPtcDmxAppCall
	addi	%d15, %d15, lo:vPtcDmxAppCall
	st.w	[%SP]0, %d15
	movh	%d15, hi:boPtcDmxRcvHwBuf
	addi	%d15, %d15, lo:boPtcDmxRcvHwBuf
	st.w	[%SP] 4, %d15
	movh	%d15, hi:boPtcDmxSndHwBuf
	addi	%d15, %d15, lo:boPtcDmxSndHwBuf
	st.w	[%SP] 8, %d15
	movh.a	%a4, hi:.LC15
	lea	%a4, [%a4] lo:.LC15
	movh.a	%a5, hi:cptPtcDmxVersionsInfo
	lea	%a5, [%a5] lo:cptPtcDmxVersionsInfo
	movh.a	%a6, hi:boPtcDmxVersionCheck
	lea	%a6, [%a6] lo:boPtcDmxVersionCheck
	movh.a	%a7, hi:gPtc_tDmxPtcDmxCfg
	lea	%a7, [%a7] lo:gPtc_tDmxPtcDmxCfg
	call	eCorePtcRegistry
.LVL15:
	.loc 1 55 0
	movh	%d15, hi:vPtcUdsAppCall
	addi	%d15, %d15, lo:vPtcUdsAppCall
	st.w	[%SP]0, %d15
	movh	%d15, hi:boPtcUdsRcvHwBuf
	addi	%d15, %d15, lo:boPtcUdsRcvHwBuf
	st.w	[%SP] 4, %d15
	movh	%d15, hi:boPtcUdsSndHwBuf
	addi	%d15, %d15, lo:boPtcUdsSndHwBuf
	st.w	[%SP] 8, %d15
	movh.a	%a4, hi:.LC16
	lea	%a4, [%a4] lo:.LC16
	movh.a	%a5, hi:cptPtcUdsVersionsInfo
	lea	%a5, [%a5] lo:cptPtcUdsVersionsInfo
	movh.a	%a6, hi:boPtcUdsVersionCheck
	lea	%a6, [%a6] lo:boPtcUdsVersionCheck
	movh.a	%a7, hi:gPtc_tUdsPtcUdsCfg
	lea	%a7, [%a7] lo:gPtc_tUdsPtcUdsCfg
	call	eCorePtcRegistry
.LVL16:
	ret
.LFE0:
	.size	vLibRegistry, .-vLibRegistry
	.global	g_u16EnuSigTypMax
.section .data.a2,"aw",@progbits
	.align 1
	.type	g_u16EnuSigTypMax, @object
	.size	g_u16EnuSigTypMax, 2
g_u16EnuSigTypMax:
	.short	15
	.global	g_u16EnuBloTypMax
.section .bss.a2,"aw",@nobits
	.align 1
	.type	g_u16EnuBloTypMax, @object
	.size	g_u16EnuBloTypMax, 2
g_u16EnuBloTypMax:
	.zero	2
	.global	g_u16EnuStdTypMax
.section .data.a2,"aw",@progbits
	.align 1
	.type	g_u16EnuStdTypMax, @object
	.size	g_u16EnuStdTypMax, 2
g_u16EnuStdTypMax:
	.short	223
.section .debug_frame,"",@progbits
.Lframe0:
	.uaword	.LECIE0-.LSCIE0
.LSCIE0:
	.uaword	0xffffffff
	.byte	0x3
	.string	""
	.uleb128 0x1
	.sleb128 1
	.uleb128 0x1b
	.byte	0xc
	.uleb128 0x1a
	.uleb128 0
	.align 2
.LECIE0:
.LSFDE0:
	.uaword	.LEFDE0-.LASFDE0
.LASFDE0:
	.uaword	.Lframe0
	.uaword	.LFB0
	.uaword	.LFE0-.LFB0
	.byte	0x4
	.uaword	.LCFI0-.LFB0
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE0:
.section .text,"ax",@progbits
.Letext0:
	.file 2 "./include/ItfGlobal.h"
	.file 3 "./include/ItfTypes.h"
	.file 4 "./include/core/ItfCoreLibTab.h"
	.file 5 "./src/apps/App01/AUTO_CEN_TTC2390/Cfg_LibRegistry.h"
	.file 6 "./include/core/board/ItfCoreBoardBasic.h"
	.file 7 "./include/core/board/ItfBoardCenTtc23xx.h"
	.file 8 "./include/core/board/ItfBoardCenTtc2xxxAll.h"
	.file 9 "./include/core/ItfCoreCan.h"
	.file 10 "./include/core/ItfCoreVer.h"
	.file 11 "./include/basic/ItfBasEleErrCfg.h"
	.file 12 "./include/core/ItfCoreTypes.h"
	.file 13 "./include/library/standard/ItfBloCBus.h"
	.file 14 "./include/library/standard/ItfBloCBuf.h"
	.file 15 "./include/library/standard/ItfBloCSnd.h"
	.file 16 "./include/library/standard/ItfBloCRcv.h"
	.file 17 "./include/protocol/PtcDmx/ItfPtcDmx.h"
	.file 18 "./include/protocol/PtcUds/ItfPtcUds.h"
	.file 19 "./include/core/ItfCoreLib.h"
.section .debug_info,"",@progbits
.Ldebug_info0:
	.uaword	0x30e2
	.uahalf	0x3
	.uaword	.Ldebug_abbrev0
	.byte	0x4
	.uleb128 0x1
	.ascii	"GNU C 4.9.4 build on 2020-09-01 -mlicense-dir=c:\\hightec\\t"
	.ascii	"oolchains\\tricore\\v4.9.4.1\\bin\\../lib/gcc/tricore/4.9.4/"
	.ascii	"../../../../licenses -mcpu=tc39xx -mpragma-data-sections -mp"
	.ascii	"ragma-function-sections -maligned-data-sections -mtc162 -g3 "
	.ascii	"-Og -std=c99 -fgcse -fgcse-sm -fgcse-lm -"
	.string	"fgcse-after-reload -ffast-math -funswitch-loops -fpredictive-commoning -fipa-cp-clone -fpeel-loops -fmove-loop-invariants -funroll-loops -finline-is-always-inline -fno-strict-aliasing -fno-builtin -fno-common -ffunction-sections -fstrict-volatile-bitfields"
	.byte	0x1
	.string	"src/apps/App01/AUTO_CEN_TTC2390/Cfg_LibRegistry.c"
	.string	"C:\\\\Match\\\\Projects\\\\2390_Multi\\\\C0_C"
	.uaword	.Ldebug_ranges0+0
	.uaword	0
	.uaword	0
	.uaword	.Ldebug_line0
	.uaword	.Ldebug_macro0
	.uleb128 0x2
	.byte	0x2
	.byte	0x2
	.byte	0x38
	.uaword	0x5a8
	.uleb128 0x3
	.string	"R_OKAY"
	.sleb128 0
	.uleb128 0x3
	.string	"R_BUSY"
	.sleb128 -1
	.uleb128 0x3
	.string	"R_UNKNOWN"
	.sleb128 -2
	.uleb128 0x3
	.string	"R_WARN"
	.sleb128 -3
	.uleb128 0x3
	.string	"R_DEFAULT"
	.sleb128 -4
	.uleb128 0x3
	.string	"R_RANGE"
	.sleb128 -5
	.uleb128 0x3
	.string	"R_OVERFLOW"
	.sleb128 -6
	.uleb128 0x3
	.string	"R_NOACT"
	.sleb128 -7
	.uleb128 0x3
	.string	"R_CONFIG"
	.sleb128 -8
	.uleb128 0x3
	.string	"R_CHECKSUM"
	.sleb128 -9
	.uleb128 0x3
	.string	"R_SUPPORT"
	.sleb128 -10
	.uleb128 0x3
	.string	"R_EMPTY"
	.sleb128 -11
	.uleb128 0x3
	.string	"R_PARAMETER"
	.sleb128 -12
	.uleb128 0x3
	.string	"R_INCONSISTENT"
	.sleb128 -13
	.uleb128 0x3
	.string	"R_TIMEOUT"
	.sleb128 -14
	.uleb128 0x3
	.string	"R_COMMUNICA"
	.sleb128 -15
	.uleb128 0x3
	.string	"R_PTC_SUPPORT"
	.sleb128 -16
	.uleb128 0x3
	.string	"R_RD_WR"
	.sleb128 -17
	.uleb128 0x3
	.string	"R_ACCESSLEVEL"
	.sleb128 -18
	.uleb128 0x3
	.string	"R_MEMORY"
	.sleb128 -19
	.uleb128 0x3
	.string	"R_ADDRESS"
	.sleb128 -20
	.uleb128 0x3
	.string	"R_USERADDRESS"
	.sleb128 -21
	.uleb128 0x3
	.string	"R_NV_LOAD"
	.sleb128 -22
	.uleb128 0x3
	.string	"R_NV_STORE"
	.sleb128 -23
	.uleb128 0x3
	.string	"R_DB_LIST"
	.sleb128 -24
	.uleb128 0x3
	.string	"R_DB_TYPE"
	.sleb128 -25
	.uleb128 0x3
	.string	"R_DB_VAR"
	.sleb128 -26
	.uleb128 0x3
	.string	"R_DB_DIM"
	.sleb128 -27
	.uleb128 0x3
	.string	"R_DB_LOAD"
	.sleb128 -28
	.uleb128 0x3
	.string	"R_DB_STORE"
	.sleb128 -29
	.uleb128 0x3
	.string	"R_DB_CRC"
	.sleb128 -30
	.uleb128 0x3
	.string	"R_DB_PARM"
	.sleb128 -31
	.uleb128 0x3
	.string	"R_DB_COM"
	.sleb128 -32
	.uleb128 0x3
	.string	"R_DB_DEFSET"
	.sleb128 -33
	.uleb128 0x3
	.string	"R_MONOTONY"
	.sleb128 -34
	.uleb128 0x3
	.string	"R_ZERO"
	.sleb128 -35
	.uleb128 0x3
	.string	"R_MINMAX"
	.sleb128 -36
	.uleb128 0x3
	.string	"R_MINIMUM"
	.sleb128 -37
	.uleb128 0x3
	.string	"R_MAXIMUM"
	.sleb128 -38
	.uleb128 0x3
	.string	"R_SIL_CRITICAL"
	.sleb128 -39
	.uleb128 0x3
	.string	"R_NULL_POINTER"
	.sleb128 -40
	.uleb128 0x3
	.string	"R_NOT_INITIALIZED"
	.sleb128 -41
	.uleb128 0x3
	.string	"R_NOT_REGISTRY"
	.sleb128 -42
	.uleb128 0x3
	.string	"R_NOT_NAME"
	.sleb128 -43
	.uleb128 0x3
	.string	"R_DOUBLE"
	.sleb128 -44
	.uleb128 0x3
	.string	"R_DEBUGMODE"
	.sleb128 -45
	.uleb128 0x3
	.string	"R_PHASE"
	.sleb128 -46
	.uleb128 0x3
	.string	"R_PIN"
	.sleb128 -47
	.uleb128 0x3
	.string	"R_PIN_FIX"
	.sleb128 -48
	.uleb128 0x3
	.string	"R_BSP"
	.sleb128 -49
	.uleb128 0x3
	.string	"R_LOGIN"
	.sleb128 -50
	.uleb128 0x3
	.string	"R_LOCKED"
	.sleb128 -51
	.uleb128 0x3
	.string	"R_DOUBLE_CALL"
	.sleb128 -52
	.uleb128 0x3
	.string	"R_FRAME_LENGTH"
	.sleb128 -53
	.uleb128 0x3
	.string	"R_FRAME_SYN"
	.sleb128 -54
	.uleb128 0x3
	.string	"R_PTC_ERR"
	.sleb128 -55
	.uleb128 0x3
	.string	"R_BUFFER_FULL"
	.sleb128 -56
	.uleb128 0x3
	.string	"R_APP_ACCESS"
	.sleb128 -57
	.uleb128 0x3
	.string	"R_CORE_CHAN_REMIT"
	.sleb128 -1001
	.uleb128 0x3
	.string	"R_CORE_CHAN_TRANS"
	.sleb128 -1002
	.uleb128 0x3
	.string	"R_CVT_TEST_NA"
	.sleb128 -1003
	.byte	0
	.uleb128 0x4
	.string	"ERetVal"
	.byte	0x2
	.byte	0x79
	.uaword	0x28d
	.uleb128 0x4
	.string	"TChar"
	.byte	0x3
	.byte	0x9e
	.uaword	0x5c4
	.uleb128 0x5
	.byte	0x1
	.byte	0x6
	.string	"char"
	.uleb128 0x5
	.byte	0x1
	.byte	0x8
	.string	"unsigned char"
	.uleb128 0x4
	.string	"TBoolean"
	.byte	0x3
	.byte	0xa0
	.uaword	0x5cc
	.uleb128 0x4
	.string	"TUint8"
	.byte	0x3
	.byte	0xa7
	.uaword	0x5cc
	.uleb128 0x5
	.byte	0x1
	.byte	0x6
	.string	"signed char"
	.uleb128 0x4
	.string	"TUint16"
	.byte	0x3
	.byte	0xa9
	.uaword	0x619
	.uleb128 0x5
	.byte	0x2
	.byte	0x7
	.string	"short unsigned int"
	.uleb128 0x4
	.string	"TInt16"
	.byte	0x3
	.byte	0xaa
	.uaword	0x63d
	.uleb128 0x5
	.byte	0x2
	.byte	0x5
	.string	"short int"
	.uleb128 0x4
	.string	"TUint32"
	.byte	0x3
	.byte	0xab
	.uaword	0x659
	.uleb128 0x5
	.byte	0x4
	.byte	0x7
	.string	"unsigned int"
	.uleb128 0x5
	.byte	0x4
	.byte	0x5
	.string	"int"
	.uleb128 0x5
	.byte	0x8
	.byte	0x7
	.string	"long long unsigned int"
	.uleb128 0x5
	.byte	0x8
	.byte	0x5
	.string	"long long int"
	.uleb128 0x5
	.byte	0x4
	.byte	0x4
	.string	"float"
	.uleb128 0x5
	.byte	0x8
	.byte	0x4
	.string	"double"
	.uleb128 0x5
	.byte	0x4
	.byte	0x7
	.string	"long unsigned int"
	.uleb128 0x5
	.byte	0x4
	.byte	0x5
	.string	"long int"
	.uleb128 0x5
	.byte	0x4
	.byte	0x7
	.string	"sizetype"
	.uleb128 0x6
	.uaword	0x5ed
	.uaword	0x6eb
	.uleb128 0x7
	.uaword	0x6cf
	.byte	0x7
	.byte	0
	.uleb128 0x2
	.byte	0x1
	.byte	0x4
	.byte	0x17
	.uaword	0x872
	.uleb128 0x3
	.string	"STD_STU_HCP_INP"
	.sleb128 200
	.uleb128 0x3
	.string	"STD_STU_HCP_OUT"
	.sleb128 201
	.uleb128 0x3
	.string	"STD_STU_APP"
	.sleb128 202
	.uleb128 0x3
	.string	"STD_BLO_FLA"
	.sleb128 203
	.uleb128 0x3
	.string	"STD_STU_PIN"
	.sleb128 204
	.uleb128 0x3
	.string	"STD_STU_VER"
	.sleb128 205
	.uleb128 0x3
	.string	"STD_STU_DB"
	.sleb128 206
	.uleb128 0x3
	.string	"STD_STU_CSR"
	.sleb128 207
	.uleb128 0x3
	.string	"STD_STU_VER_EXT"
	.sleb128 208
	.uleb128 0x3
	.string	"STD_STU_EXC"
	.sleb128 209
	.uleb128 0x3
	.string	"STD_STU_CREC"
	.sleb128 210
	.uleb128 0x3
	.string	"STD_ELE_ERR"
	.sleb128 211
	.uleb128 0x3
	.string	"STD_ELE_TIME"
	.sleb128 212
	.uleb128 0x3
	.string	"STD_BLO_SIL"
	.sleb128 213
	.uleb128 0x3
	.string	"STD_BLO_ERR"
	.sleb128 214
	.uleb128 0x3
	.string	"STD_BLO_ADC"
	.sleb128 215
	.uleb128 0x3
	.string	"STD_BLO_DAC"
	.sleb128 216
	.uleb128 0x3
	.string	"STD_BLO_CBUS"
	.sleb128 217
	.uleb128 0x3
	.string	"STD_BLO_CBUF"
	.sleb128 218
	.uleb128 0x3
	.string	"STD_BLO_CSND"
	.sleb128 219
	.uleb128 0x3
	.string	"STD_BLO_CRCV"
	.sleb128 220
	.uleb128 0x3
	.string	"STD_BLO_LBUS"
	.sleb128 221
	.uleb128 0x3
	.string	"STD_STU_DB_SYNC"
	.sleb128 222
	.uleb128 0x3
	.string	"STD_LIB_MAX"
	.sleb128 223
	.byte	0
	.uleb128 0x8
	.byte	0x4
	.uleb128 0x2
	.byte	0x1
	.byte	0x5
	.byte	0x17
	.uaword	0x898
	.uleb128 0x3
	.string	"BLO_LIB_MAX"
	.sleb128 0
	.uleb128 0x3
	.string	"BLO_LIB_NA"
	.sleb128 -1
	.byte	0
	.uleb128 0x2
	.byte	0x1
	.byte	0x5
	.byte	0x24
	.uaword	0x96b
	.uleb128 0x3
	.string	"SIG_DBO"
	.sleb128 0
	.uleb128 0x3
	.string	"SIG_DEADTIM"
	.sleb128 1
	.uleb128 0x3
	.string	"SIG_DELAY"
	.sleb128 2
	.uleb128 0x3
	.string	"SIG_FLOATMATH"
	.sleb128 3
	.uleb128 0x3
	.string	"SIG_I"
	.sleb128 4
	.uleb128 0x3
	.string	"SIG_INANADBL"
	.sleb128 5
	.uleb128 0x3
	.string	"SIG_LUT"
	.sleb128 6
	.uleb128 0x3
	.string	"SIG_LUTD"
	.sleb128 7
	.uleb128 0x3
	.string	"SIG_PDT1"
	.sleb128 8
	.uleb128 0x3
	.string	"SIG_PID"
	.sleb128 9
	.uleb128 0x3
	.string	"SIG_PT1"
	.sleb128 10
	.uleb128 0x3
	.string	"SIG_RAMP"
	.sleb128 11
	.uleb128 0x3
	.string	"SIG_SWD"
	.sleb128 12
	.uleb128 0x3
	.string	"SIG_SWIDBL"
	.sleb128 13
	.uleb128 0x3
	.string	"SIG_TRIGGER"
	.sleb128 14
	.uleb128 0x3
	.string	"SIG_LIB_MAX"
	.sleb128 15
	.uleb128 0x3
	.string	"SIG_LIB_NA"
	.sleb128 -1
	.byte	0
	.uleb128 0x4
	.string	"ESigTyp"
	.byte	0x5
	.byte	0x39
	.uaword	0x898
	.uleb128 0x2
	.byte	0x1
	.byte	0x6
	.byte	0x12
	.uaword	0xb07
	.uleb128 0x3
	.string	"_PINTYP_NA"
	.sleb128 0
	.uleb128 0x3
	.string	"_PINTYP_DIN"
	.sleb128 1
	.uleb128 0x3
	.string	"_PINTYP_VIN"
	.sleb128 2
	.uleb128 0x3
	.string	"_PINTYP_RES"
	.sleb128 3
	.uleb128 0x3
	.string	"_PINTYP_CIN"
	.sleb128 4
	.uleb128 0x3
	.string	"_PINTYP_FIN"
	.sleb128 5
	.uleb128 0x3
	.string	"_PINTYP_PUL"
	.sleb128 6
	.uleb128 0x3
	.string	"_PINTYP_CNT"
	.sleb128 7
	.uleb128 0x3
	.string	"_PINTYP_CPX"
	.sleb128 8
	.uleb128 0x3
	.string	"_PINTYP_INC"
	.sleb128 9
	.uleb128 0x3
	.string	"_PINTYP_DOU"
	.sleb128 10
	.uleb128 0x3
	.string	"_PINTYP_PWM"
	.sleb128 11
	.uleb128 0x3
	.string	"_PINTYP_LED"
	.sleb128 12
	.uleb128 0x3
	.string	"_PINTYP_PVG"
	.sleb128 13
	.uleb128 0x3
	.string	"_PINTYP_VOU"
	.sleb128 14
	.uleb128 0x3
	.string	"_PINTYP_PWM_DUAL"
	.sleb128 15
	.uleb128 0x3
	.string	"_PINTYP_RAW"
	.sleb128 16
	.uleb128 0x3
	.string	"_PINTYP_PER"
	.sleb128 17
	.uleb128 0x3
	.string	"_PINTYP_COU"
	.sleb128 18
	.uleb128 0x3
	.string	"_PINTYP_RAT"
	.sleb128 19
	.uleb128 0x3
	.string	"_PINTYP_SIN"
	.sleb128 20
	.uleb128 0x3
	.string	"_PINTYP_PIN"
	.sleb128 21
	.uleb128 0x3
	.string	"_PINTYP_POU"
	.sleb128 22
	.uleb128 0x3
	.string	"_PINTYP_EIN"
	.sleb128 23
	.uleb128 0x3
	.string	"_PINTYP_EOU"
	.sleb128 24
	.uleb128 0x3
	.string	"_PINTYP_PWM_LS"
	.sleb128 25
	.uleb128 0x3
	.string	"_PINTYP_DOU_LS"
	.sleb128 26
	.byte	0
	.uleb128 0x2
	.byte	0x1
	.byte	0x6
	.byte	0x34
	.uaword	0x12f2
	.uleb128 0x3
	.string	"_ADC_DIN_D"
	.sleb128 1
	.uleb128 0x3
	.string	"_ADC_DIN_S"
	.sleb128 2
	.uleb128 0x3
	.string	"_ADC_VIN_V"
	.sleb128 3
	.uleb128 0x3
	.string	"_ADC_VIN_S"
	.sleb128 4
	.uleb128 0x3
	.string	"_ADC_VIN_D"
	.sleb128 5
	.uleb128 0x3
	.string	"_ADC_RES_R"
	.sleb128 6
	.uleb128 0x3
	.string	"_ADC_RES_S"
	.sleb128 7
	.uleb128 0x3
	.string	"_ADC_CIN_C"
	.sleb128 8
	.uleb128 0x3
	.string	"_ADC_CIN_S"
	.sleb128 9
	.uleb128 0x3
	.string	"_ADC_CIN_D"
	.sleb128 10
	.uleb128 0x3
	.string	"_ADC_FIN_F"
	.sleb128 11
	.uleb128 0x3
	.string	"_ADC_FIN_S"
	.sleb128 12
	.uleb128 0x3
	.string	"_ADC_FIN_V"
	.sleb128 13
	.uleb128 0x3
	.string	"_ADC_FIN_VS"
	.sleb128 14
	.uleb128 0x3
	.string	"_ADC_PUL_HT"
	.sleb128 15
	.uleb128 0x3
	.string	"_ADC_PUL_S"
	.sleb128 16
	.uleb128 0x3
	.string	"_ADC_COUNTER"
	.sleb128 17
	.uleb128 0x3
	.string	"_ADC_COUNTER_S"
	.sleb128 18
	.uleb128 0x3
	.string	"_ADC_COUNTER_V"
	.sleb128 19
	.uleb128 0x3
	.string	"_ADC_COUNTER_D"
	.sleb128 20
	.uleb128 0x3
	.string	"_ADC_CPX_F"
	.sleb128 21
	.uleb128 0x3
	.string	"_ADC_CPX_S"
	.sleb128 22
	.uleb128 0x3
	.string	"_ADC_CPX_V"
	.sleb128 23
	.uleb128 0x3
	.string	"_ADC_CPX_HT"
	.sleb128 24
	.uleb128 0x3
	.string	"_ADC_CPX_CNT"
	.sleb128 25
	.uleb128 0x3
	.string	"_ADC_CPX_C"
	.sleb128 26
	.uleb128 0x3
	.string	"_ADC_CPX_CS"
	.sleb128 27
	.uleb128 0x3
	.string	"_ADC_INC_CNT"
	.sleb128 28
	.uleb128 0x3
	.string	"_ADC_INC_S"
	.sleb128 29
	.uleb128 0x3
	.string	"_ADC_INC_MAS_V"
	.sleb128 30
	.uleb128 0x3
	.string	"_ADC_INC_SLA_V"
	.sleb128 31
	.uleb128 0x3
	.string	"_ADC_INC_MAS_D"
	.sleb128 32
	.uleb128 0x3
	.string	"_ADC_INC_SLA_D"
	.sleb128 33
	.uleb128 0x3
	.string	"_ADC_PWM_I_MAX"
	.sleb128 34
	.uleb128 0x3
	.string	"_ADC_PWM_OUT_DC"
	.sleb128 35
	.uleb128 0x3
	.string	"_ADC_PWM_S"
	.sleb128 36
	.uleb128 0x3
	.string	"_ADC_PWM_C"
	.sleb128 37
	.uleb128 0x3
	.string	"_ADC_PWM_CS"
	.sleb128 38
	.uleb128 0x3
	.string	"_ADC_PWM_C_FRESH"
	.sleb128 39
	.uleb128 0x3
	.string	"_ADC_PWM_HT"
	.sleb128 40
	.uleb128 0x3
	.string	"_ADC_PWM_PERIODE"
	.sleb128 41
	.uleb128 0x3
	.string	"_ADC_PWM_V"
	.sleb128 42
	.uleb128 0x3
	.string	"_ADC_DOU_OUT_D"
	.sleb128 43
	.uleb128 0x3
	.string	"_ADC_DOU_S"
	.sleb128 44
	.uleb128 0x3
	.string	"_ADC_DOU_V"
	.sleb128 45
	.uleb128 0x3
	.string	"_ADC_DOU_C_FRESH"
	.sleb128 46
	.uleb128 0x3
	.string	"_ADC_DOU_C"
	.sleb128 47
	.uleb128 0x3
	.string	"_ADC_DOU_CS"
	.sleb128 48
	.uleb128 0x3
	.string	"_ADC_LED_OUT_D"
	.sleb128 49
	.uleb128 0x3
	.string	"_ADC_LED_S"
	.sleb128 50
	.uleb128 0x3
	.string	"_ADC_LED_VAL"
	.sleb128 51
	.uleb128 0x3
	.string	"_ADC_PVG_OUT_P"
	.sleb128 52
	.uleb128 0x3
	.string	"_ADC_PVG_S"
	.sleb128 53
	.uleb128 0x3
	.string	"_ADC_PVG_OUT_V"
	.sleb128 54
	.uleb128 0x3
	.string	"_ADC_VOU_OUT_V"
	.sleb128 55
	.uleb128 0x3
	.string	"_ADC_VOU_S"
	.sleb128 56
	.uleb128 0x3
	.string	"_ADC_VOU_V"
	.sleb128 57
	.uleb128 0x3
	.string	"_ADC_SYS_UB_ECU_MAX"
	.sleb128 58
	.uleb128 0x3
	.string	"_ADC_SYS_BAT_OPERATE"
	.sleb128 59
	.uleb128 0x3
	.string	"_ADC_SYS_BAT_CURRENT"
	.sleb128 60
	.uleb128 0x3
	.string	"_ADC_SYS_K15_D"
	.sleb128 61
	.uleb128 0x3
	.string	"_ADC_SYS_K15_V"
	.sleb128 62
	.uleb128 0x3
	.string	"_ADC_SYS_SAFE_STATE"
	.sleb128 63
	.uleb128 0x3
	.string	"_ADC_SYS_POWERSTAGE_ENABLE"
	.sleb128 64
	.uleb128 0x3
	.string	"_ADC_SYS_TEMP"
	.sleb128 65
	.uleb128 0x3
	.string	"_ADC_SYS_DC_MAX"
	.sleb128 66
	.uleb128 0x3
	.string	"_ADC_SYS_REF_VOLTAGE"
	.sleb128 67
	.uleb128 0x3
	.string	"_ADC_SYS_SENSOR_0_V"
	.sleb128 68
	.uleb128 0x3
	.string	"_ADC_SYS_SENSOR_1_V"
	.sleb128 69
	.uleb128 0x3
	.string	"_ADC_SYS_SENSOR_2_V"
	.sleb128 200
	.uleb128 0x3
	.string	"_ADC_SYS_SENSOR_3_V"
	.sleb128 201
	.uleb128 0x3
	.string	"_ADC_SYS_SENSOR_VAR_V"
	.sleb128 70
	.uleb128 0x3
	.string	"_ADC_SYS_SAFTEY_SW_00"
	.sleb128 71
	.uleb128 0x3
	.string	"_ADC_SYS_SAFTEY_SW_01"
	.sleb128 72
	.uleb128 0x3
	.string	"_ADC_SYS_SAFTEY_SW_02"
	.sleb128 73
	.uleb128 0x3
	.string	"_ADC_SYS_PVG_VOU_00"
	.sleb128 74
	.uleb128 0x3
	.string	"_ADC_SYS_PVG_VOU_01"
	.sleb128 75
	.uleb128 0x3
	.string	"_ADC_SYS_NODE_ID0"
	.sleb128 76
	.uleb128 0x3
	.string	"_ADC_SYS_NODE_ID1"
	.sleb128 77
	.uleb128 0x3
	.string	"_ADC_SYS_PWM_ENABLE"
	.sleb128 78
	.uleb128 0x3
	.string	"_ADC_SYS_WAKEUP"
	.sleb128 79
	.uleb128 0x3
	.string	"_ADC_SYS_BAT_CPU_V"
	.sleb128 80
	.uleb128 0x3
	.string	"_ADC_ESO_IN_A"
	.sleb128 81
	.uleb128 0x3
	.string	"_ADC_ESO_IN_B"
	.sleb128 82
	.uleb128 0x3
	.string	"_ADC_EOU_OUT_DC"
	.sleb128 83
	.uleb128 0x3
	.string	"_ADC_SYS_WAKEUP_V"
	.sleb128 84
	.uleb128 0x3
	.string	"_ADC_SYS_CAN_WAKEUP"
	.sleb128 85
	.uleb128 0x3
	.string	"_ADC_EOU_S"
	.sleb128 86
	.uleb128 0x3
	.string	"_ADC_EOU_V"
	.sleb128 87
	.uleb128 0x3
	.string	"_ADC_SYS_BC_CPU_TEMP"
	.sleb128 88
	.uleb128 0x3
	.string	"_ADC_SYS_BD_CPU_TEMP"
	.sleb128 89
	.uleb128 0x3
	.string	"_ADC_SYS_IGBT_CASE_TEMP"
	.sleb128 90
	.uleb128 0x3
	.string	"_ADC_SYS_STATOR_TEMP"
	.sleb128 91
	.uleb128 0x3
	.string	"_ADC_SYS_TRM_30"
	.sleb128 92
	.uleb128 0x3
	.string	"_ADC_SYS_VBSSNS"
	.sleb128 93
	.uleb128 0x3
	.string	"_ADC_SYS_24V"
	.sleb128 94
	.uleb128 0x3
	.string	"_ADC_SYS_3V3"
	.sleb128 95
	.uleb128 0x3
	.string	"_ADC_SYS_DC_LINK_VOLT"
	.sleb128 96
	.uleb128 0x3
	.string	"_ADC_SYS_INSTANTANEOUS_PHASE_CURR_U"
	.sleb128 97
	.uleb128 0x3
	.string	"_ADC_SYS_INSTANTANEOUS_PHASE_CURR_V"
	.sleb128 98
	.uleb128 0x3
	.string	"_ADC_SYS_INSTANTANEOUS_PHASE_CURR_W"
	.sleb128 99
	.uleb128 0x3
	.string	"_ADC_SYS_DIN_STO_1"
	.sleb128 100
	.uleb128 0x3
	.string	"_ADC_SYS_DIN_STO_2"
	.sleb128 101
	.uleb128 0x3
	.string	"_ADC_SYS_DIN_OTE"
	.sleb128 102
	.uleb128 0x3
	.string	"_ADC_SYS_HVIL_IN"
	.sleb128 103
	.uleb128 0x3
	.string	"_ADC_SYS_HVIL_OUT"
	.sleb128 104
	.uleb128 0x3
	.string	"_ADC_SYS_HVIL_CUR"
	.sleb128 105
	.uleb128 0x3
	.string	"_ADC_SYS_SPWR5V0"
	.sleb128 106
	.uleb128 0x3
	.string	"_ADC_SYS_SPWRADJ"
	.sleb128 107
	.uleb128 0x3
	.string	"_ADC_SYS_STATUS_LED_OUT"
	.sleb128 108
	.byte	0
	.uleb128 0x2
	.byte	0x1
	.byte	0x6
	.byte	0xc3
	.uaword	0x1508
	.uleb128 0x3
	.string	"_DAC_DOU_D"
	.sleb128 0
	.uleb128 0x3
	.string	"_DAC_PWM_D"
	.sleb128 1
	.uleb128 0x3
	.string	"_DAC_PWM_DC"
	.sleb128 2
	.uleb128 0x3
	.string	"_DAC_LED_D"
	.sleb128 3
	.uleb128 0x3
	.string	"_DAC_PVG_P"
	.sleb128 4
	.uleb128 0x3
	.string	"_DAC_VOU_V"
	.sleb128 5
	.uleb128 0x3
	.string	"_DAC_SYS_K15"
	.sleb128 6
	.uleb128 0x3
	.string	"_DAC_SAFE_STATE"
	.sleb128 7
	.uleb128 0x3
	.string	"_DAC_SYS_POWERSTAGE_ENABLE"
	.sleb128 8
	.uleb128 0x3
	.string	"_DAC_SYS_SENSOR_0_D"
	.sleb128 9
	.uleb128 0x3
	.string	"_DAC_SYS_SENSOR_1_D"
	.sleb128 10
	.uleb128 0x3
	.string	"_DAC_SYS_SENSOR_2_D"
	.sleb128 200
	.uleb128 0x3
	.string	"_DAC_SYS_SENSOR_3_D"
	.sleb128 201
	.uleb128 0x3
	.string	"_DAC_SYS_SENSOR_VAR_V"
	.sleb128 11
	.uleb128 0x3
	.string	"_DAC_SYS_SAFTEY_SW_00"
	.sleb128 12
	.uleb128 0x3
	.string	"_DAC_SYS_SAFTEY_SW_01"
	.sleb128 13
	.uleb128 0x3
	.string	"_DAC_SYS_SAFTEY_SW_02"
	.sleb128 14
	.uleb128 0x3
	.string	"_DAC_SYS_PVG_VOU_00"
	.sleb128 15
	.uleb128 0x3
	.string	"_DAC_SYS_PVG_VOU_01"
	.sleb128 16
	.uleb128 0x3
	.string	"_DAC_SYS_PWM_ENABLE"
	.sleb128 17
	.uleb128 0x3
	.string	"_DAC_SYS_WAKEUP"
	.sleb128 18
	.uleb128 0x3
	.string	"_DAC_PWM_DC_RESOLVE_OPEN_SCPOW"
	.sleb128 19
	.uleb128 0x3
	.string	"_DAC_SYS_EMG_OUT_A"
	.sleb128 20
	.uleb128 0x3
	.string	"_DAC_SYS_SPWR5V0"
	.sleb128 21
	.uleb128 0x3
	.string	"_DAC_SYS_SPWRADJ"
	.sleb128 22
	.uleb128 0x3
	.string	"_DAC_SYS_STATUS_LED"
	.sleb128 23
	.byte	0
	.uleb128 0x2
	.byte	0x1
	.byte	0x6
	.byte	0xf9
	.uaword	0x17c5
	.uleb128 0x3
	.string	"_PINSTA_OK"
	.sleb128 0
	.uleb128 0x3
	.string	"_PINSTA_OPEN"
	.sleb128 1
	.uleb128 0x3
	.string	"_PINSTA_SCGND"
	.sleb128 2
	.uleb128 0x3
	.string	"_PINSTA_SCPOW"
	.sleb128 3
	.uleb128 0x3
	.string	"_PINSTA_UNDEF"
	.sleb128 4
	.uleb128 0x3
	.string	"_PINSTA_ERRINIT"
	.sleb128 5
	.uleb128 0x3
	.string	"_PINSTA_ERRUNDEF"
	.sleb128 6
	.uleb128 0x3
	.string	"_PINSTA_ERRINUSED"
	.sleb128 7
	.uleb128 0x3
	.string	"_PINSTA_OPEN_SCPOW"
	.sleb128 8
	.uleb128 0x3
	.string	"_PINSTA_WAR_OVER_CUR"
	.sleb128 9
	.uleb128 0x3
	.string	"_PINSTA_PROTECTION"
	.sleb128 10
	.uleb128 0x3
	.string	"_PINSTA_PROTECTION_REE"
	.sleb128 11
	.uleb128 0x3
	.string	"_PINSTA_PROTECTION_FIX"
	.sleb128 12
	.uleb128 0x3
	.string	"_PINSTA_SAFESTATE"
	.sleb128 13
	.uleb128 0x3
	.string	"_PINSTA_SWOFF_OPEN"
	.sleb128 14
	.uleb128 0x3
	.string	"_PINSTA_DISABLE_FAILED"
	.sleb128 15
	.uleb128 0x3
	.string	"_PINSTA_PWD_NOT_FINISHED"
	.sleb128 16
	.uleb128 0x3
	.string	"_PINSTA_PWD_OVERFLOW"
	.sleb128 17
	.uleb128 0x3
	.string	"_PINSTA_PWD_CAPTURE_ERROR"
	.sleb128 18
	.uleb128 0x3
	.string	"_PINSTA_PWD_CURRENT_THRESHOLD_HIGH"
	.sleb128 19
	.uleb128 0x3
	.string	"_PINSTA_PWD_CURRENT_THRESHOLD_LOW"
	.sleb128 20
	.uleb128 0x3
	.string	"_PINSTA_PWD_HIGH_LEVEL"
	.sleb128 21
	.uleb128 0x3
	.string	"_PINSTA_PWD_LOW_LEVEL"
	.sleb128 22
	.uleb128 0x3
	.string	"_PINSTA_PWD_INVALID_VOLTAGE"
	.sleb128 23
	.uleb128 0x3
	.string	"_PINSTA_ERRMM"
	.sleb128 24
	.uleb128 0x3
	.string	"_PINSTA_INPUT_RANGE"
	.sleb128 25
	.uleb128 0x3
	.string	"_PINSTA_INPUT_SENSOR"
	.sleb128 26
	.uleb128 0x3
	.string	"_PINSTA_SEQUENCE"
	.sleb128 27
	.uleb128 0x3
	.string	"_PINSTA_PWM_PERIOD"
	.sleb128 28
	.uleb128 0x3
	.string	"_PINSTA_BUSY"
	.sleb128 29
	.uleb128 0x3
	.string	"_PINSTA_EXTENDED"
	.sleb128 30
	.uleb128 0x3
	.string	"_PINSTA_NA"
	.sleb128 31
	.byte	0
	.uleb128 0x9
	.byte	0x2
	.byte	0x6
	.uahalf	0x11e
	.uaword	0x18f2
	.uleb128 0x3
	.string	"_CAN_RATE_5K"
	.sleb128 5
	.uleb128 0x3
	.string	"_CAN_RATE_10K"
	.sleb128 10
	.uleb128 0x3
	.string	"_CAN_RATE_20K"
	.sleb128 20
	.uleb128 0x3
	.string	"_CAN_RATE_25K"
	.sleb128 25
	.uleb128 0x3
	.string	"_CAN_RATE_33K"
	.sleb128 33
	.uleb128 0x3
	.string	"_CAN_RATE_47K"
	.sleb128 47
	.uleb128 0x3
	.string	"_CAN_RATE_50K"
	.sleb128 50
	.uleb128 0x3
	.string	"_CAN_RATE_83K"
	.sleb128 83
	.uleb128 0x3
	.string	"_CAN_RATE_95K"
	.sleb128 95
	.uleb128 0x3
	.string	"_CAN_RATE_100K"
	.sleb128 100
	.uleb128 0x3
	.string	"_CAN_RATE_125K"
	.sleb128 125
	.uleb128 0x3
	.string	"_CAN_RATE_250K"
	.sleb128 250
	.uleb128 0x3
	.string	"_CAN_RATE_500K"
	.sleb128 500
	.uleb128 0x3
	.string	"_CAN_RATE_667K"
	.sleb128 667
	.uleb128 0x3
	.string	"_CAN_RATE_800K"
	.sleb128 800
	.uleb128 0x3
	.string	"_CAN_RATE_1000K"
	.sleb128 1000
	.uleb128 0x3
	.string	"_CAN_RATE_2000K"
	.sleb128 2000
	.byte	0
	.uleb128 0x2
	.byte	0x1
	.byte	0x7
	.byte	0x35
	.uaword	0x1935
	.uleb128 0x3
	.string	"CAN_BUS0"
	.sleb128 0
	.uleb128 0x3
	.string	"CAN_BUS1"
	.sleb128 1
	.uleb128 0x3
	.string	"CAN_BUS2"
	.sleb128 2
	.uleb128 0x3
	.string	"CAN_BUS3"
	.sleb128 3
	.uleb128 0x3
	.string	"CAN_BUS_MAX"
	.sleb128 4
	.byte	0
	.uleb128 0x2
	.byte	0x1
	.byte	0x7
	.byte	0x4d
	.uaword	0x1b5e
	.uleb128 0x3
	.string	"CBUS0_HWBUF_RCV0"
	.sleb128 0
	.uleb128 0x3
	.string	"CBUS0_HWBUF_RCV1"
	.sleb128 1
	.uleb128 0x3
	.string	"CBUS0_HWBUF_SND0"
	.sleb128 2
	.uleb128 0x3
	.string	"CBUS0_HWBUF_SND1"
	.sleb128 3
	.uleb128 0x3
	.string	"CBUS0_HWBUF_SND2"
	.sleb128 4
	.uleb128 0x3
	.string	"CBUS0_HWBUF_SND3"
	.sleb128 5
	.uleb128 0x3
	.string	"CBUS0_HWBUF_SND4"
	.sleb128 6
	.uleb128 0x3
	.string	"CBUS1_HWBUF_RCV0"
	.sleb128 7
	.uleb128 0x3
	.string	"CBUS1_HWBUF_RCV1"
	.sleb128 8
	.uleb128 0x3
	.string	"CBUS1_HWBUF_SND0"
	.sleb128 9
	.uleb128 0x3
	.string	"CBUS1_HWBUF_SND1"
	.sleb128 10
	.uleb128 0x3
	.string	"CBUS1_HWBUF_SND2"
	.sleb128 11
	.uleb128 0x3
	.string	"CBUS1_HWBUF_SND3"
	.sleb128 12
	.uleb128 0x3
	.string	"CBUS1_HWBUF_SND4"
	.sleb128 13
	.uleb128 0x3
	.string	"CBUS2_HWBUF_RCV0"
	.sleb128 14
	.uleb128 0x3
	.string	"CBUS2_HWBUF_RCV1"
	.sleb128 15
	.uleb128 0x3
	.string	"CBUS2_HWBUF_SND0"
	.sleb128 16
	.uleb128 0x3
	.string	"CBUS2_HWBUF_SND1"
	.sleb128 17
	.uleb128 0x3
	.string	"CBUS2_HWBUF_SND2"
	.sleb128 18
	.uleb128 0x3
	.string	"CBUS2_HWBUF_SND3"
	.sleb128 19
	.uleb128 0x3
	.string	"CBUS2_HWBUF_SND4"
	.sleb128 20
	.uleb128 0x3
	.string	"CBUS3_HWBUF_RCV0"
	.sleb128 21
	.uleb128 0x3
	.string	"CBUS3_HWBUF_RCV1"
	.sleb128 22
	.uleb128 0x3
	.string	"CBUS3_HWBUF_SND0"
	.sleb128 23
	.uleb128 0x3
	.string	"CBUS3_HWBUF_SND1"
	.sleb128 24
	.uleb128 0x3
	.string	"CBUS3_HWBUF_SND2"
	.sleb128 25
	.uleb128 0x3
	.string	"CBUS3_HWBUF_SND3"
	.sleb128 26
	.uleb128 0x3
	.string	"CBUS3_HWBUF_SND4"
	.sleb128 27
	.uleb128 0x3
	.string	"HWBUF_NA"
	.sleb128 255
	.byte	0
	.uleb128 0x4
	.string	"ECBusHwBuf"
	.byte	0x7
	.byte	0x70
	.uaword	0x1935
	.uleb128 0x2
	.byte	0x1
	.byte	0x7
	.byte	0x73
	.uaword	0x1dc4
	.uleb128 0x3
	.string	"IDX_00"
	.sleb128 0
	.uleb128 0x3
	.string	"IDX_01"
	.sleb128 1
	.uleb128 0x3
	.string	"IDX_02"
	.sleb128 2
	.uleb128 0x3
	.string	"IDX_03"
	.sleb128 3
	.uleb128 0x3
	.string	"IDX_04"
	.sleb128 4
	.uleb128 0x3
	.string	"IDX_05"
	.sleb128 5
	.uleb128 0x3
	.string	"IDX_06"
	.sleb128 6
	.uleb128 0x3
	.string	"IDX_07"
	.sleb128 7
	.uleb128 0x3
	.string	"IDX_08"
	.sleb128 8
	.uleb128 0x3
	.string	"IDX_09"
	.sleb128 9
	.uleb128 0x3
	.string	"IDX_10"
	.sleb128 10
	.uleb128 0x3
	.string	"IDX_11"
	.sleb128 11
	.uleb128 0x3
	.string	"IDX_12"
	.sleb128 12
	.uleb128 0x3
	.string	"IDX_13"
	.sleb128 13
	.uleb128 0x3
	.string	"IDX_14"
	.sleb128 14
	.uleb128 0x3
	.string	"IDX_15"
	.sleb128 15
	.uleb128 0x3
	.string	"IDX_16"
	.sleb128 16
	.uleb128 0x3
	.string	"IDX_17"
	.sleb128 17
	.uleb128 0x3
	.string	"IDX_18"
	.sleb128 18
	.uleb128 0x3
	.string	"IDX_19"
	.sleb128 19
	.uleb128 0x3
	.string	"IDX_20"
	.sleb128 20
	.uleb128 0x3
	.string	"IDX_21"
	.sleb128 21
	.uleb128 0x3
	.string	"IDX_22"
	.sleb128 22
	.uleb128 0x3
	.string	"IDX_23"
	.sleb128 23
	.uleb128 0x3
	.string	"IDX_24"
	.sleb128 24
	.uleb128 0x3
	.string	"IDX_25"
	.sleb128 25
	.uleb128 0x3
	.string	"IDX_26"
	.sleb128 26
	.uleb128 0x3
	.string	"IDX_27"
	.sleb128 27
	.uleb128 0x3
	.string	"IDX_28"
	.sleb128 28
	.uleb128 0x3
	.string	"IDX_29"
	.sleb128 29
	.uleb128 0x3
	.string	"IDX_30"
	.sleb128 30
	.uleb128 0x3
	.string	"IDX_31"
	.sleb128 31
	.uleb128 0x3
	.string	"IDX_32"
	.sleb128 32
	.uleb128 0x3
	.string	"IDX_33"
	.sleb128 33
	.uleb128 0x3
	.string	"IDX_34"
	.sleb128 34
	.uleb128 0x3
	.string	"IDX_35"
	.sleb128 35
	.uleb128 0x3
	.string	"IDX_36"
	.sleb128 36
	.uleb128 0x3
	.string	"IDX_37"
	.sleb128 37
	.uleb128 0x3
	.string	"IDX_38"
	.sleb128 38
	.uleb128 0x3
	.string	"IDX_39"
	.sleb128 39
	.uleb128 0x3
	.string	"IDX_40"
	.sleb128 40
	.uleb128 0x3
	.string	"IDX_41"
	.sleb128 41
	.uleb128 0x3
	.string	"IDX_42"
	.sleb128 42
	.uleb128 0x3
	.string	"IDX_43"
	.sleb128 43
	.uleb128 0x3
	.string	"IDX_44"
	.sleb128 44
	.uleb128 0x3
	.string	"IDX_45"
	.sleb128 45
	.uleb128 0x3
	.string	"IDX_46"
	.sleb128 46
	.uleb128 0x3
	.string	"IDX_47"
	.sleb128 47
	.uleb128 0x3
	.string	"IDX_48"
	.sleb128 48
	.uleb128 0x3
	.string	"IDX_49"
	.sleb128 49
	.uleb128 0x3
	.string	"IDX_50"
	.sleb128 50
	.uleb128 0x3
	.string	"IDX_51"
	.sleb128 51
	.uleb128 0x3
	.string	"IDX_52"
	.sleb128 52
	.uleb128 0x3
	.string	"IDX_53"
	.sleb128 53
	.uleb128 0x3
	.string	"IDX_54"
	.sleb128 54
	.uleb128 0x3
	.string	"IDX_55"
	.sleb128 55
	.uleb128 0x3
	.string	"IDX_56"
	.sleb128 56
	.uleb128 0x3
	.string	"IDX_57"
	.sleb128 57
	.uleb128 0x3
	.string	"IDX_58"
	.sleb128 58
	.uleb128 0x3
	.string	"IDX_59"
	.sleb128 59
	.uleb128 0x3
	.string	"IDX_60"
	.sleb128 60
	.uleb128 0x3
	.string	"IDX_61"
	.sleb128 61
	.uleb128 0x3
	.string	"IDX_62"
	.sleb128 62
	.uleb128 0x3
	.string	"IDX_63"
	.sleb128 63
	.uleb128 0x3
	.string	"IDX_MAX"
	.sleb128 64
	.byte	0
	.uleb128 0x9
	.byte	0x1
	.byte	0x7
	.uahalf	0x11a
	.uaword	0x1e0a
	.uleb128 0x3
	.string	"PINSUPPLY_NA"
	.sleb128 0
	.uleb128 0x3
	.string	"PINSUPPLY_S0"
	.sleb128 1
	.uleb128 0x3
	.string	"PINSUPPLY_S1"
	.sleb128 2
	.uleb128 0x3
	.string	"PINSUPPLY_S2"
	.sleb128 3
	.byte	0
	.uleb128 0x2
	.byte	0x1
	.byte	0x8
	.byte	0x24
	.uaword	0x1eae
	.uleb128 0x3
	.string	"PINRES_NA"
	.sleb128 0
	.uleb128 0x3
	.string	"PINRES_PULLUP_WEAK"
	.sleb128 1
	.uleb128 0x3
	.string	"PINRES_PULLUP_STRONG"
	.sleb128 2
	.uleb128 0x3
	.string	"PINRES_PULLDO_WEAK"
	.sleb128 3
	.uleb128 0x3
	.string	"PINRES_PULLDO_STRONG"
	.sleb128 4
	.uleb128 0x3
	.string	"PINRES_PULLCUR_LOOP"
	.sleb128 5
	.uleb128 0x3
	.string	"PINRES_CFG_NA"
	.sleb128 6
	.uleb128 0x3
	.string	"PINRES_NO_PULL"
	.sleb128 7
	.byte	0
	.uleb128 0xa
	.byte	0x10
	.byte	0x9
	.byte	0x14
	.uaword	0x1ef1
	.uleb128 0xb
	.string	"au8Data"
	.byte	0x9
	.byte	0x16
	.uaword	0x6db
	.byte	0
	.uleb128 0xb
	.string	"u8Dlc"
	.byte	0x9
	.byte	0x17
	.uaword	0x5ed
	.byte	0x8
	.uleb128 0xb
	.string	"u8Xtd"
	.byte	0x9
	.byte	0x18
	.uaword	0x5ed
	.byte	0x9
	.uleb128 0xb
	.string	"u32Id"
	.byte	0x9
	.byte	0x19
	.uaword	0x64a
	.byte	0xc
	.byte	0
	.uleb128 0x4
	.string	"TRcvMsg"
	.byte	0x9
	.byte	0x1a
	.uaword	0x1eae
	.uleb128 0xa
	.byte	0x10
	.byte	0x9
	.byte	0x1d
	.uaword	0x1f43
	.uleb128 0xb
	.string	"au8Data"
	.byte	0x9
	.byte	0x1f
	.uaword	0x6db
	.byte	0
	.uleb128 0xb
	.string	"u8Dlc"
	.byte	0x9
	.byte	0x20
	.uaword	0x5ed
	.byte	0x8
	.uleb128 0xb
	.string	"u8Xtd"
	.byte	0x9
	.byte	0x21
	.uaword	0x5ed
	.byte	0x9
	.uleb128 0xb
	.string	"u32Id"
	.byte	0x9
	.byte	0x22
	.uaword	0x64a
	.byte	0xc
	.byte	0
	.uleb128 0x4
	.string	"TSndMsg"
	.byte	0x9
	.byte	0x23
	.uaword	0x1f00
	.uleb128 0x2
	.byte	0x1
	.byte	0x9
	.byte	0x30
	.uaword	0x1f83
	.uleb128 0x3
	.string	"DATA_INTEL"
	.sleb128 0
	.uleb128 0x3
	.string	"DATA_MOTOROLA"
	.sleb128 1
	.uleb128 0x3
	.string	"DATA_ECU"
	.sleb128 2
	.byte	0
	.uleb128 0x4
	.string	"ECanFormat"
	.byte	0x9
	.byte	0x34
	.uaword	0x1f52
	.uleb128 0xa
	.byte	0x28
	.byte	0xa
	.byte	0x21
	.uaword	0x2000
	.uleb128 0xb
	.string	"u8Major"
	.byte	0xa
	.byte	0x23
	.uaword	0x5ed
	.byte	0
	.uleb128 0xb
	.string	"u8Minor"
	.byte	0xa
	.byte	0x24
	.uaword	0x5ed
	.byte	0x1
	.uleb128 0xb
	.string	"u8Index"
	.byte	0xa
	.byte	0x25
	.uaword	0x5ed
	.byte	0x2
	.uleb128 0xb
	.string	"u16DevStp"
	.byte	0xa
	.byte	0x26
	.uaword	0x60a
	.byte	0x4
	.uleb128 0xb
	.string	"achDate"
	.byte	0xa
	.byte	0x27
	.uaword	0x2000
	.byte	0x6
	.uleb128 0xb
	.string	"achTime"
	.byte	0xa
	.byte	0x28
	.uaword	0x2000
	.byte	0x17
	.byte	0
	.uleb128 0x6
	.uaword	0x5b7
	.uaword	0x2010
	.uleb128 0x7
	.uaword	0x6cf
	.byte	0x10
	.byte	0
	.uleb128 0x4
	.string	"TVerChapCom"
	.byte	0xa
	.byte	0x29
	.uaword	0x1f95
	.uleb128 0x6
	.uaword	0x5b7
	.uaword	0x2033
	.uleb128 0x7
	.uaword	0x6cf
	.byte	0x20
	.byte	0
	.uleb128 0x2
	.byte	0x1
	.byte	0xb
	.byte	0x15
	.uaword	0x207b
	.uleb128 0x3
	.string	"ERR_TYPE_NA"
	.sleb128 0
	.uleb128 0x3
	.string	"ERR_TYPE_INFO"
	.sleb128 1
	.uleb128 0x3
	.string	"ERR_TYPE_WARN"
	.sleb128 2
	.uleb128 0x3
	.string	"ERR_TYPE_ERROR"
	.sleb128 3
	.byte	0
	.uleb128 0x4
	.string	"EErrTyp"
	.byte	0xb
	.byte	0x1a
	.uaword	0x2033
	.uleb128 0x2
	.byte	0x1
	.byte	0xb
	.byte	0x33
	.uaword	0x20fb
	.uleb128 0x3
	.string	"ERR_CAT0_NOT"
	.sleb128 0
	.uleb128 0x3
	.string	"ERR_CAT1_WHI"
	.sleb128 1
	.uleb128 0x3
	.string	"ERR_CAT2_YEL"
	.sleb128 2
	.uleb128 0x3
	.string	"ERR_CAT3_AMB"
	.sleb128 3
	.uleb128 0x3
	.string	"ERR_CAT4_RED"
	.sleb128 4
	.uleb128 0x3
	.string	"ERR_CAT5_MAL"
	.sleb128 5
	.uleb128 0x3
	.string	"ERR_CAT_MAX"
	.sleb128 6
	.byte	0
	.uleb128 0x4
	.string	"EErrCat"
	.byte	0xb
	.byte	0x3b
	.uaword	0x208a
	.uleb128 0x2
	.byte	0x1
	.byte	0xb
	.byte	0x3f
	.uaword	0x2153
	.uleb128 0x3
	.string	"ERR_STORE_NOT"
	.sleb128 0
	.uleb128 0x3
	.string	"ERR_STORE_ACT"
	.sleb128 1
	.uleb128 0x3
	.string	"ERR_STORE_HIS"
	.sleb128 2
	.uleb128 0x3
	.string	"ERR_STORE_ALL"
	.sleb128 3
	.byte	0
	.uleb128 0x4
	.string	"EErrStore"
	.byte	0xb
	.byte	0x44
	.uaword	0x210a
	.uleb128 0xa
	.byte	0x24
	.byte	0xb
	.byte	0x5a
	.uaword	0x22e3
	.uleb128 0xb
	.string	"u32ErrNum"
	.byte	0xb
	.byte	0x5d
	.uaword	0x64a
	.byte	0
	.uleb128 0xb
	.string	"u8ErrMode"
	.byte	0xb
	.byte	0x5e
	.uaword	0x5ed
	.byte	0x4
	.uleb128 0xb
	.string	"u8ErrModeExt"
	.byte	0xb
	.byte	0x5f
	.uaword	0x5ed
	.byte	0x5
	.uleb128 0xb
	.string	"u16ErrAccLevel"
	.byte	0xb
	.byte	0x60
	.uaword	0x60a
	.byte	0x6
	.uleb128 0xb
	.string	"eErrTyp"
	.byte	0xb
	.byte	0x61
	.uaword	0x207b
	.byte	0x8
	.uleb128 0xb
	.string	"eErrCat"
	.byte	0xb
	.byte	0x62
	.uaword	0x20fb
	.byte	0x9
	.uleb128 0xb
	.string	"eErrStore"
	.byte	0xb
	.byte	0x63
	.uaword	0x2153
	.byte	0xa
	.uleb128 0xb
	.string	"u8ExcludeGroup"
	.byte	0xb
	.byte	0x64
	.uaword	0x5ed
	.byte	0xb
	.uleb128 0xb
	.string	"u8SetCond"
	.byte	0xb
	.byte	0x66
	.uaword	0x5ed
	.byte	0xc
	.uleb128 0xb
	.string	"u32TimeDetect"
	.byte	0xb
	.byte	0x67
	.uaword	0x64a
	.byte	0x10
	.uleb128 0xb
	.string	"boDetectDboAfterSc"
	.byte	0xb
	.byte	0x68
	.uaword	0x5dd
	.byte	0x14
	.uleb128 0xb
	.string	"u8ReleaCond"
	.byte	0xb
	.byte	0x6a
	.uaword	0x5ed
	.byte	0x15
	.uleb128 0xb
	.string	"u32TimeReset"
	.byte	0xb
	.byte	0x6b
	.uaword	0x64a
	.byte	0x18
	.uleb128 0xb
	.string	"boResetDboAfterRc"
	.byte	0xb
	.byte	0x6c
	.uaword	0x5dd
	.byte	0x1c
	.uleb128 0xb
	.string	"u8RestrictMode"
	.byte	0xb
	.byte	0x6e
	.uaword	0x5ed
	.byte	0x1d
	.uleb128 0xb
	.string	"u8InfoVarIdx"
	.byte	0xb
	.byte	0x6f
	.uaword	0x5ed
	.byte	0x1e
	.uleb128 0xb
	.string	"boCustList"
	.byte	0xb
	.byte	0x70
	.uaword	0x5dd
	.byte	0x1f
	.uleb128 0xb
	.string	"u8DisplayOutput"
	.byte	0xb
	.byte	0x71
	.uaword	0x5ed
	.byte	0x20
	.byte	0
	.uleb128 0x4
	.string	"TErrCfgFea"
	.byte	0xb
	.byte	0x72
	.uaword	0x2164
	.uleb128 0x2
	.byte	0x1
	.byte	0xc
	.byte	0x16
	.uaword	0x2400
	.uleb128 0x3
	.string	"MAIN_SAFETY_PRE_START"
	.sleb128 0
	.uleb128 0x3
	.string	"MAIN_APP_PRE_START"
	.sleb128 1
	.uleb128 0x3
	.string	"MAIN_CORE_CAN_PREPARE"
	.sleb128 2
	.uleb128 0x3
	.string	"MAIN_CORE_COM_READY"
	.sleb128 3
	.uleb128 0x3
	.string	"MAIN_CORE_START_UP"
	.sleb128 4
	.uleb128 0x3
	.string	"MAIN_APP_START_UP"
	.sleb128 5
	.uleb128 0x3
	.string	"MAIN_CORE_INIT"
	.sleb128 6
	.uleb128 0x3
	.string	"MAIN_APP_INIT"
	.sleb128 7
	.uleb128 0x3
	.string	"MAIN_APP_RUN"
	.sleb128 8
	.uleb128 0x3
	.string	"MAIN_APP_SHUT_DOWN"
	.sleb128 9
	.uleb128 0x3
	.string	"MAIN_CORE_SHUT_DOWN"
	.sleb128 10
	.uleb128 0x3
	.string	"MAIN_CORE_EXIT"
	.sleb128 11
	.uleb128 0x3
	.string	"MAIN_CORE_DEBUG"
	.sleb128 12
	.byte	0
	.uleb128 0x4
	.string	"EMainPhase"
	.byte	0xc
	.byte	0x27
	.uaword	0x22f5
	.uleb128 0x2
	.byte	0x1
	.byte	0xc
	.byte	0x2b
	.uaword	0x24cb
	.uleb128 0x3
	.string	"ACC_UNDEF"
	.sleb128 0
	.uleb128 0x3
	.string	"ACC_DEVELOPMENT"
	.sleb128 1
	.uleb128 0x3
	.string	"ACC_ENGINEERING"
	.sleb128 2
	.uleb128 0x3
	.string	"ACC_INTEGRATOR"
	.sleb128 3
	.uleb128 0x3
	.string	"ACC_OEM"
	.sleb128 4
	.uleb128 0x3
	.string	"ACC_SERVICE"
	.sleb128 5
	.uleb128 0x3
	.string	"ACC_PRODUCTION"
	.sleb128 6
	.uleb128 0x3
	.string	"ACC_DEALER"
	.sleb128 7
	.uleb128 0x3
	.string	"ACC_CUSTOMER"
	.sleb128 8
	.uleb128 0x3
	.string	"ACC_ECU_DEV"
	.sleb128 9
	.uleb128 0x3
	.string	"ACC_ECU_ENG"
	.sleb128 10
	.uleb128 0x3
	.string	"ACC_ECU_CUS"
	.sleb128 11
	.byte	0
	.uleb128 0x4
	.string	"EAccLevel"
	.byte	0xc
	.byte	0x3f
	.uaword	0x2412
	.uleb128 0xc
	.byte	0x1
	.uaword	0x24e2
	.uleb128 0xd
	.byte	0x4
	.uaword	0x24e8
	.uleb128 0xe
	.uaword	0x2010
	.uleb128 0xd
	.byte	0x4
	.uaword	0x24dc
	.uleb128 0xc
	.byte	0x1
	.uaword	0x5dd
	.uleb128 0xd
	.byte	0x4
	.uaword	0x24f3
	.uleb128 0xd
	.byte	0x4
	.uaword	0x2505
	.uleb128 0xe
	.uaword	0x5b7
	.uleb128 0xf
	.byte	0x1
	.uaword	0x2516
	.uleb128 0x10
	.uaword	0x2400
	.byte	0
	.uleb128 0xd
	.byte	0x4
	.uaword	0x250a
	.uleb128 0x11
	.byte	0x1
	.uaword	0x5dd
	.uaword	0x2531
	.uleb128 0x10
	.uaword	0x1b5e
	.uleb128 0x10
	.uaword	0x2531
	.byte	0
	.uleb128 0xd
	.byte	0x4
	.uaword	0x1ef1
	.uleb128 0xd
	.byte	0x4
	.uaword	0x251c
	.uleb128 0x11
	.byte	0x1
	.uaword	0x5dd
	.uaword	0x2552
	.uleb128 0x10
	.uaword	0x1b5e
	.uleb128 0x10
	.uaword	0x2552
	.byte	0
	.uleb128 0xd
	.byte	0x4
	.uaword	0x1f43
	.uleb128 0xd
	.byte	0x4
	.uaword	0x253d
	.uleb128 0x2
	.byte	0x1
	.byte	0xd
	.byte	0x2b
	.uaword	0x26ca
	.uleb128 0x3
	.string	"DM_CBUS_OFF"
	.sleb128 0
	.uleb128 0x3
	.string	"DM_CBUS_WARN"
	.sleb128 1
	.uleb128 0x3
	.string	"DM_CBUS_HOVERF_RCV0"
	.sleb128 2
	.uleb128 0x3
	.string	"DM_CBUS_HOVERF_RCV1"
	.sleb128 3
	.uleb128 0x3
	.string	"DM_CBUS_HOVERF_RCV2"
	.sleb128 4
	.uleb128 0x3
	.string	"DM_CBUS_HOVERF_RCV3"
	.sleb128 5
	.uleb128 0x3
	.string	"DM_CBUS_HOVERF_RCV4"
	.sleb128 6
	.uleb128 0x3
	.string	"DM_CBUS_HOVERF_RCV5"
	.sleb128 7
	.uleb128 0x3
	.string	"DM_CBUS_HOVERF_RCV6"
	.sleb128 8
	.uleb128 0x3
	.string	"DM_CBUS_HOVERF_RCV7"
	.sleb128 9
	.uleb128 0x3
	.string	"DM_CBUS_HOVERF_SND0"
	.sleb128 10
	.uleb128 0x3
	.string	"DM_CBUS_HOVERF_SND1"
	.sleb128 11
	.uleb128 0x3
	.string	"DM_CBUS_HOVERF_SND2"
	.sleb128 12
	.uleb128 0x3
	.string	"DM_CBUS_HOVERF_SND3"
	.sleb128 13
	.uleb128 0x3
	.string	"DM_CBUS_HOVERF_SND4"
	.sleb128 14
	.uleb128 0x3
	.string	"DM_CBUS_HOVERF_SND5"
	.sleb128 15
	.uleb128 0x3
	.string	"DM_CBUS_CNT_MAX"
	.sleb128 16
	.byte	0
	.uleb128 0x2
	.byte	0x1
	.byte	0xe
	.byte	0x29
	.uaword	0x2749
	.uleb128 0x3
	.string	"DM_CBUF_SOVERF"
	.sleb128 0
	.uleb128 0x3
	.string	"DM_CBUF_CNT_MAX"
	.sleb128 1
	.uleb128 0x3
	.string	"DM_CBUF_CBUS_OFF"
	.sleb128 2
	.uleb128 0x3
	.string	"DM_CBUF_CBUS_WARN"
	.sleb128 3
	.uleb128 0x3
	.string	"DM_CBUF_CBUS_HOVERF"
	.sleb128 4
	.uleb128 0x3
	.string	"DM_CBUF_ALL_CNT_MAX"
	.sleb128 5
	.byte	0
	.uleb128 0x6
	.uaword	0x22e3
	.uaword	0x2759
	.uleb128 0x7
	.uaword	0x6cf
	.byte	0
	.byte	0
	.uleb128 0x2
	.byte	0x1
	.byte	0xf
	.byte	0x18
	.uaword	0x27df
	.uleb128 0x3
	.string	"DM_CSND_BOVERF"
	.sleb128 0
	.uleb128 0x3
	.string	"DM_CSND_CNT_MAX"
	.sleb128 1
	.uleb128 0x3
	.string	"DM_CSND_BUS_OFF"
	.sleb128 2
	.uleb128 0x3
	.string	"DM_CSND_CBUS_WARN"
	.sleb128 3
	.uleb128 0x3
	.string	"DM_CSND_HOVERF"
	.sleb128 4
	.uleb128 0x3
	.string	"DM_CSND_SOVERF"
	.sleb128 5
	.uleb128 0x3
	.string	"DM_CSND_ALL_MAX"
	.sleb128 6
	.byte	0
	.uleb128 0x2
	.byte	0x1
	.byte	0x10
	.byte	0x18
	.uaword	0x28b8
	.uleb128 0x3
	.string	"DM_CRCV_TIMEOUT"
	.sleb128 0
	.uleb128 0x3
	.string	"DM_CRCV_BOVERF"
	.sleb128 1
	.uleb128 0x3
	.string	"DM_CRCV_INVMSG"
	.sleb128 2
	.uleb128 0x3
	.string	"DM_CRCV_CNTFAULT"
	.sleb128 3
	.uleb128 0x3
	.string	"DM_CRCV_TIMESLOT"
	.sleb128 4
	.uleb128 0x3
	.string	"DM_CRCV_CNT_MAX"
	.sleb128 5
	.uleb128 0x3
	.string	"DM_CRCV_BUS_OFF"
	.sleb128 6
	.uleb128 0x3
	.string	"DM_CRCV_CBUS_WARN"
	.sleb128 7
	.uleb128 0x3
	.string	"DM_CRCV_CBUS_HOVERF"
	.sleb128 8
	.uleb128 0x3
	.string	"DM_CRCV_CBUF_SOVERF"
	.sleb128 9
	.uleb128 0x3
	.string	"DM_CRCV_ALL_MAX"
	.sleb128 10
	.byte	0
	.uleb128 0x2
	.byte	0x1
	.byte	0x11
	.byte	0x35
	.uaword	0x28f9
	.uleb128 0x3
	.string	"DM_DTC_VER1"
	.sleb128 0
	.uleb128 0x3
	.string	"DM_DTC_VER2"
	.sleb128 1
	.uleb128 0x3
	.string	"DM_DTC_VER3"
	.sleb128 2
	.uleb128 0x3
	.string	"DM_DTC_VER4"
	.sleb128 3
	.byte	0
	.uleb128 0x4
	.string	"EDmDtcVer"
	.byte	0x11
	.byte	0x3a
	.uaword	0x28b8
	.uleb128 0xa
	.byte	0x8
	.byte	0x11
	.byte	0x4f
	.uaword	0x295a
	.uleb128 0xb
	.string	"u32Span"
	.byte	0x11
	.byte	0x51
	.uaword	0x64a
	.byte	0
	.uleb128 0xb
	.string	"u8ListIdx"
	.byte	0x11
	.byte	0x52
	.uaword	0x5ed
	.byte	0x4
	.uleb128 0xb
	.string	"u8VarIdx"
	.byte	0x11
	.byte	0x53
	.uaword	0x5ed
	.byte	0x5
	.uleb128 0xb
	.string	"u8VarArrIdx"
	.byte	0x11
	.byte	0x54
	.uaword	0x5ed
	.byte	0x6
	.byte	0
	.uleb128 0x4
	.string	"TPtcDmxSpnMember"
	.byte	0x11
	.byte	0x55
	.uaword	0x290a
	.uleb128 0xa
	.byte	0xa4
	.byte	0x11
	.byte	0x58
	.uaword	0x2a8d
	.uleb128 0xb
	.string	"achName"
	.byte	0x11
	.byte	0x5a
	.uaword	0x2023
	.byte	0
	.uleb128 0xb
	.string	"boDmxActiv"
	.byte	0x11
	.byte	0x5b
	.uaword	0x5dd
	.byte	0x21
	.uleb128 0xb
	.string	"eDmxSndHwBufNo"
	.byte	0x11
	.byte	0x5c
	.uaword	0x1b5e
	.byte	0x22
	.uleb128 0xb
	.string	"eDmxRcvHwBufNo"
	.byte	0x11
	.byte	0x5d
	.uaword	0x1b5e
	.byte	0x23
	.uleb128 0xb
	.string	"u8DmxPrioRevPage"
	.byte	0x11
	.byte	0x5e
	.uaword	0x5ed
	.byte	0x24
	.uleb128 0xb
	.string	"u8DmxPrioRevPageTp"
	.byte	0x11
	.byte	0x5f
	.uaword	0x5ed
	.byte	0x25
	.uleb128 0xb
	.string	"u8DmxPf"
	.byte	0x11
	.byte	0x60
	.uaword	0x5ed
	.byte	0x26
	.uleb128 0xb
	.string	"u8DmxSa"
	.byte	0x11
	.byte	0x61
	.uaword	0x5ed
	.byte	0x27
	.uleb128 0xb
	.string	"u8DmxDa"
	.byte	0x11
	.byte	0x62
	.uaword	0x5ed
	.byte	0x28
	.uleb128 0xb
	.string	"eDmxDtcVersion"
	.byte	0x11
	.byte	0x63
	.uaword	0x28f9
	.byte	0x29
	.uleb128 0xb
	.string	"u16DmxTimeout"
	.byte	0x11
	.byte	0x64
	.uaword	0x60a
	.byte	0x2a
	.uleb128 0xb
	.string	"eDmxEndian"
	.byte	0x11
	.byte	0x65
	.uaword	0x1f83
	.byte	0x2c
	.uleb128 0xb
	.string	"atSpnMap"
	.byte	0x11
	.byte	0x66
	.uaword	0x2a8d
	.byte	0x30
	.uleb128 0x12
	.uaword	.LASF0
	.byte	0x11
	.byte	0x68
	.uaword	0x2749
	.byte	0x80
	.byte	0
	.uleb128 0x6
	.uaword	0x295a
	.uaword	0x2a9d
	.uleb128 0x7
	.uaword	0x6cf
	.byte	0x9
	.byte	0
	.uleb128 0x4
	.string	"TPtcDmx"
	.byte	0x11
	.byte	0x69
	.uaword	0x2972
	.uleb128 0x2
	.byte	0x1
	.byte	0x12
	.byte	0x63
	.uaword	0x2b19
	.uleb128 0x3
	.string	"UDS_FIX_REQ"
	.sleb128 0
	.uleb128 0x3
	.string	"UDS_FIRST_1_REQ"
	.sleb128 1
	.uleb128 0x3
	.string	"UDS_FIRST_2_REQ"
	.sleb128 2
	.uleb128 0x3
	.string	"UDS_FIRST_3_REQ"
	.sleb128 3
	.uleb128 0x3
	.string	"UDS_FIRST_4_REQ"
	.sleb128 4
	.uleb128 0x3
	.string	"UDS_ALL_REQ"
	.sleb128 5
	.byte	0
	.uleb128 0x4
	.string	"EUdsRequestMode"
	.byte	0x12
	.byte	0x6a
	.uaword	0x2aac
	.uleb128 0x13
	.byte	0x2
	.byte	0x12
	.uahalf	0x111
	.uaword	0x2b71
	.uleb128 0x14
	.string	"u8UdsSecurityLevel"
	.byte	0x12
	.uahalf	0x113
	.uaword	0x5ed
	.byte	0
	.uleb128 0x14
	.string	"eMatchAccessLevel"
	.byte	0x12
	.uahalf	0x114
	.uaword	0x24cb
	.byte	0x1
	.byte	0
	.uleb128 0x15
	.string	"TUdsAccessLevelMapping"
	.byte	0x12
	.uahalf	0x115
	.uaword	0x2b30
	.uleb128 0x13
	.byte	0x70
	.byte	0x12
	.uahalf	0x119
	.uaword	0x2dbb
	.uleb128 0x14
	.string	"achName"
	.byte	0x12
	.uahalf	0x11c
	.uaword	0x2023
	.byte	0
	.uleb128 0x14
	.string	"boUdsActiv"
	.byte	0x12
	.uahalf	0x11e
	.uaword	0x5dd
	.byte	0x21
	.uleb128 0x14
	.string	"eUdsReqMode"
	.byte	0x12
	.uahalf	0x11f
	.uaword	0x2b19
	.byte	0x22
	.uleb128 0x14
	.string	"eUdsSndHwBufNo"
	.byte	0x12
	.uahalf	0x120
	.uaword	0x1b5e
	.byte	0x23
	.uleb128 0x14
	.string	"eUdsRcvHwBufNo"
	.byte	0x12
	.uahalf	0x121
	.uaword	0x1b5e
	.byte	0x24
	.uleb128 0x14
	.string	"boUdsCanExt"
	.byte	0x12
	.uahalf	0x122
	.uaword	0x5dd
	.byte	0x25
	.uleb128 0x14
	.string	"u16UdsPhyStartAdr"
	.byte	0x12
	.uahalf	0x123
	.uaword	0x60a
	.byte	0x26
	.uleb128 0x14
	.string	"u8UdsPhyTaAdr"
	.byte	0x12
	.uahalf	0x124
	.uaword	0x5ed
	.byte	0x28
	.uleb128 0x14
	.string	"u8UdsPhySaAdr"
	.byte	0x12
	.uahalf	0x125
	.uaword	0x5ed
	.byte	0x29
	.uleb128 0x14
	.string	"u8UdsPhyRaAdr"
	.byte	0x12
	.uahalf	0x126
	.uaword	0x5ed
	.byte	0x2a
	.uleb128 0x14
	.string	"u16UdsFuncStartAdr"
	.byte	0x12
	.uahalf	0x127
	.uaword	0x60a
	.byte	0x2c
	.uleb128 0x14
	.string	"u8UdsFuncTaAdr"
	.byte	0x12
	.uahalf	0x128
	.uaword	0x5ed
	.byte	0x2e
	.uleb128 0x14
	.string	"u8UdsFuncSaAdr"
	.byte	0x12
	.uahalf	0x129
	.uaword	0x5ed
	.byte	0x2f
	.uleb128 0x14
	.string	"u8UdsFuncRaAdr"
	.byte	0x12
	.uahalf	0x12a
	.uaword	0x5ed
	.byte	0x30
	.uleb128 0x14
	.string	"eUdsDatIdForm"
	.byte	0x12
	.uahalf	0x12c
	.uaword	0x1f83
	.byte	0x31
	.uleb128 0x14
	.string	"eUdsDatValForm"
	.byte	0x12
	.uahalf	0x12d
	.uaword	0x1f83
	.byte	0x32
	.uleb128 0x14
	.string	"eUdsSevValForm"
	.byte	0x12
	.uahalf	0x12e
	.uaword	0x1f83
	.byte	0x33
	.uleb128 0x14
	.string	"u8UdsVersion"
	.byte	0x12
	.uahalf	0x12f
	.uaword	0x5ed
	.byte	0x34
	.uleb128 0x14
	.string	"eDtcFormat"
	.byte	0x12
	.uahalf	0x131
	.uaword	0x1f83
	.byte	0x35
	.uleb128 0x14
	.string	"u16BufInLen"
	.byte	0x12
	.uahalf	0x132
	.uaword	0x60a
	.byte	0x36
	.uleb128 0x14
	.string	"u16BufOutLen"
	.byte	0x12
	.uahalf	0x133
	.uaword	0x60a
	.byte	0x38
	.uleb128 0x14
	.string	"u8UdsFillByte"
	.byte	0x12
	.uahalf	0x135
	.uaword	0x5ed
	.byte	0x3a
	.uleb128 0x14
	.string	"atAccessLevelMapping"
	.byte	0x12
	.uahalf	0x137
	.uaword	0x2dbb
	.byte	0x3c
	.uleb128 0x16
	.uaword	.LASF0
	.byte	0x12
	.uahalf	0x139
	.uaword	0x2749
	.byte	0x4c
	.byte	0
	.uleb128 0x6
	.uaword	0x2b71
	.uaword	0x2dcb
	.uleb128 0x7
	.uaword	0x6cf
	.byte	0x7
	.byte	0
	.uleb128 0x15
	.string	"TPtcUds"
	.byte	0x12
	.uahalf	0x13a
	.uaword	0x2b90
	.uleb128 0x17
	.byte	0x1
	.string	"vLibRegistry"
	.byte	0x1
	.byte	0x1e
	.byte	0x1
	.uaword	.LFB0
	.uaword	.LFE0
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2fd9
	.uleb128 0x18
	.uaword	.LVL0
	.uaword	0x3071
	.uaword	0x2e18
	.uleb128 0x19
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.uleb128 0x19
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC0
	.byte	0
	.uleb128 0x18
	.uaword	.LVL1
	.uaword	0x3071
	.uaword	0x2e34
	.uleb128 0x19
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x31
	.uleb128 0x19
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC1
	.byte	0
	.uleb128 0x18
	.uaword	.LVL2
	.uaword	0x3071
	.uaword	0x2e50
	.uleb128 0x19
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x32
	.uleb128 0x19
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC2
	.byte	0
	.uleb128 0x18
	.uaword	.LVL3
	.uaword	0x3071
	.uaword	0x2e6c
	.uleb128 0x19
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x33
	.uleb128 0x19
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC3
	.byte	0
	.uleb128 0x18
	.uaword	.LVL4
	.uaword	0x3071
	.uaword	0x2e88
	.uleb128 0x19
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x34
	.uleb128 0x19
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC4
	.byte	0
	.uleb128 0x18
	.uaword	.LVL5
	.uaword	0x3071
	.uaword	0x2ea4
	.uleb128 0x19
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x35
	.uleb128 0x19
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC5
	.byte	0
	.uleb128 0x18
	.uaword	.LVL6
	.uaword	0x3071
	.uaword	0x2ec0
	.uleb128 0x19
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x36
	.uleb128 0x19
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC6
	.byte	0
	.uleb128 0x18
	.uaword	.LVL7
	.uaword	0x3071
	.uaword	0x2edc
	.uleb128 0x19
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x37
	.uleb128 0x19
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC7
	.byte	0
	.uleb128 0x18
	.uaword	.LVL8
	.uaword	0x3071
	.uaword	0x2ef8
	.uleb128 0x19
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x38
	.uleb128 0x19
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC8
	.byte	0
	.uleb128 0x18
	.uaword	.LVL9
	.uaword	0x3071
	.uaword	0x2f14
	.uleb128 0x19
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x39
	.uleb128 0x19
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC9
	.byte	0
	.uleb128 0x18
	.uaword	.LVL10
	.uaword	0x3071
	.uaword	0x2f30
	.uleb128 0x19
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x3a
	.uleb128 0x19
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC10
	.byte	0
	.uleb128 0x18
	.uaword	.LVL11
	.uaword	0x3071
	.uaword	0x2f4c
	.uleb128 0x19
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x3b
	.uleb128 0x19
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC11
	.byte	0
	.uleb128 0x18
	.uaword	.LVL12
	.uaword	0x3071
	.uaword	0x2f68
	.uleb128 0x19
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x3c
	.uleb128 0x19
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC12
	.byte	0
	.uleb128 0x18
	.uaword	.LVL13
	.uaword	0x3071
	.uaword	0x2f84
	.uleb128 0x19
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x3d
	.uleb128 0x19
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC13
	.byte	0
	.uleb128 0x18
	.uaword	.LVL14
	.uaword	0x3071
	.uaword	0x2fa0
	.uleb128 0x19
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x3e
	.uleb128 0x19
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC14
	.byte	0
	.uleb128 0x18
	.uaword	.LVL15
	.uaword	0x30a5
	.uaword	0x2fbe
	.uleb128 0x19
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC15
	.uleb128 0x19
	.byte	0x2
	.byte	0x8a
	.sleb128 8
	.byte	0x2
	.byte	0x7f
	.sleb128 0
	.byte	0
	.uleb128 0x1a
	.uaword	.LVL16
	.uaword	0x30a5
	.uleb128 0x19
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC16
	.uleb128 0x19
	.byte	0x2
	.byte	0x8a
	.sleb128 8
	.byte	0x2
	.byte	0x7f
	.sleb128 0
	.byte	0
	.byte	0
	.uleb128 0x1b
	.string	"g_u16EnuStdTypMax"
	.byte	0x1
	.byte	0x14
	.uaword	0x60a
	.byte	0x1
	.byte	0x5
	.byte	0x3
	.uaword	g_u16EnuStdTypMax
	.uleb128 0x1b
	.string	"g_u16EnuBloTypMax"
	.byte	0x1
	.byte	0x15
	.uaword	0x60a
	.byte	0x1
	.byte	0x5
	.byte	0x3
	.uaword	g_u16EnuBloTypMax
	.uleb128 0x1b
	.string	"g_u16EnuSigTypMax"
	.byte	0x1
	.byte	0x16
	.uaword	0x60a
	.byte	0x1
	.byte	0x5
	.byte	0x3
	.uaword	g_u16EnuSigTypMax
	.uleb128 0x1c
	.string	"gPtc_tDmxPtcDmxCfg"
	.byte	0x1
	.byte	0x18
	.uaword	0x2a9d
	.byte	0x1
	.byte	0x1
	.uleb128 0x1c
	.string	"gPtc_tUdsPtcUdsCfg"
	.byte	0x1
	.byte	0x19
	.uaword	0x2dcb
	.byte	0x1
	.byte	0x1
	.uleb128 0x1d
	.byte	0x1
	.string	"eCoreSigRegistry"
	.byte	0x13
	.byte	0xfe
	.byte	0x1
	.uaword	0x5a8
	.byte	0x1
	.uaword	0x30a5
	.uleb128 0x10
	.uaword	0x24ff
	.uleb128 0x10
	.uaword	0x96b
	.uleb128 0x10
	.uaword	0x24ed
	.uleb128 0x10
	.uaword	0x24f9
	.byte	0
	.uleb128 0x1e
	.byte	0x1
	.string	"eCorePtcRegistry"
	.byte	0x13
	.uahalf	0x182
	.byte	0x1
	.uaword	0x5a8
	.byte	0x1
	.uleb128 0x10
	.uaword	0x24ff
	.uleb128 0x10
	.uaword	0x24ed
	.uleb128 0x10
	.uaword	0x24f9
	.uleb128 0x10
	.uaword	0x872
	.uleb128 0x10
	.uaword	0x2516
	.uleb128 0x10
	.uaword	0x2537
	.uleb128 0x10
	.uaword	0x2558
	.byte	0
	.byte	0
.section .debug_abbrev,"",@progbits
.Ldebug_abbrev0:
	.uleb128 0x1
	.uleb128 0x11
	.byte	0x1
	.uleb128 0x25
	.uleb128 0x8
	.uleb128 0x13
	.uleb128 0xb
	.uleb128 0x3
	.uleb128 0x8
	.uleb128 0x1b
	.uleb128 0x8
	.uleb128 0x55
	.uleb128 0x6
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x52
	.uleb128 0x1
	.uleb128 0x10
	.uleb128 0x6
	.uleb128 0x2119
	.uleb128 0x6
	.byte	0
	.byte	0
	.uleb128 0x2
	.uleb128 0x4
	.byte	0x1
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x3
	.uleb128 0x28
	.byte	0
	.uleb128 0x3
	.uleb128 0x8
	.uleb128 0x1c
	.uleb128 0xd
	.byte	0
	.byte	0
	.uleb128 0x4
	.uleb128 0x16
	.byte	0
	.uleb128 0x3
	.uleb128 0x8
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x5
	.uleb128 0x24
	.byte	0
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0x3e
	.uleb128 0xb
	.uleb128 0x3
	.uleb128 0x8
	.byte	0
	.byte	0
	.uleb128 0x6
	.uleb128 0x1
	.byte	0x1
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x7
	.uleb128 0x21
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x2f
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0x8
	.uleb128 0xf
	.byte	0
	.uleb128 0xb
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0x9
	.uleb128 0x4
	.byte	0x1
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0x5
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0xa
	.uleb128 0x13
	.byte	0x1
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0xb
	.uleb128 0xd
	.byte	0
	.uleb128 0x3
	.uleb128 0x8
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x38
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0xc
	.uleb128 0x15
	.byte	0
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0xd
	.uleb128 0xf
	.byte	0
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0xe
	.uleb128 0x26
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0xf
	.uleb128 0x15
	.byte	0x1
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x10
	.uleb128 0x5
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x11
	.uleb128 0x15
	.byte	0x1
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x12
	.uleb128 0xd
	.byte	0
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x38
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0x13
	.uleb128 0x13
	.byte	0x1
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0x5
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x14
	.uleb128 0xd
	.byte	0
	.uleb128 0x3
	.uleb128 0x8
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0x5
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x38
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0x15
	.uleb128 0x16
	.byte	0
	.uleb128 0x3
	.uleb128 0x8
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0x5
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x16
	.uleb128 0xd
	.byte	0
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0x5
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x38
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0x17
	.uleb128 0x2e
	.byte	0x1
	.uleb128 0x3f
	.uleb128 0xc
	.uleb128 0x3
	.uleb128 0x8
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x12
	.uleb128 0x1
	.uleb128 0x40
	.uleb128 0xa
	.uleb128 0x2117
	.uleb128 0xc
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x18
	.uleb128 0x4109
	.byte	0x1
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x31
	.uleb128 0x13
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x19
	.uleb128 0x410a
	.byte	0
	.uleb128 0x2
	.uleb128 0xa
	.uleb128 0x2111
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x1a
	.uleb128 0x4109
	.byte	0x1
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x31
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x1b
	.uleb128 0x34
	.byte	0
	.uleb128 0x3
	.uleb128 0x8
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x3f
	.uleb128 0xc
	.uleb128 0x2
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x1c
	.uleb128 0x34
	.byte	0
	.uleb128 0x3
	.uleb128 0x8
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x3f
	.uleb128 0xc
	.uleb128 0x3c
	.uleb128 0xc
	.byte	0
	.byte	0
	.uleb128 0x1d
	.uleb128 0x2e
	.byte	0x1
	.uleb128 0x3f
	.uleb128 0xc
	.uleb128 0x3
	.uleb128 0x8
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x3c
	.uleb128 0xc
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x1e
	.uleb128 0x2e
	.byte	0x1
	.uleb128 0x3f
	.uleb128 0xc
	.uleb128 0x3
	.uleb128 0x8
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0x5
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x3c
	.uleb128 0xc
	.byte	0
	.byte	0
	.byte	0
.section .debug_aranges,"",@progbits
	.uaword	0x1c
	.uahalf	0x2
	.uaword	.Ldebug_info0
	.byte	0x4
	.byte	0
	.uahalf	0
	.uahalf	0
	.uaword	.LFB0
	.uaword	.LFE0-.LFB0
	.uaword	0
	.uaword	0
.section .debug_ranges,"",@progbits
.Ldebug_ranges0:
	.uaword	.LFB0
	.uaword	.LFE0
	.uaword	0
	.uaword	0
.section .debug_macro,"",@progbits
.Ldebug_macro0:
	.uahalf	0x4
	.byte	0x2
	.uaword	.Ldebug_line0
	.byte	0x3
	.uleb128 0
	.uleb128 0x1
	.byte	0x1
	.uleb128 0x1
	.string	"__STDC__ 1"
	.byte	0x1
	.uleb128 0x2
	.string	"__STDC_VERSION__ 199901L"
	.byte	0x1
	.uleb128 0x3
	.string	"__STDC_HOSTED__ 1"
	.byte	0x1
	.uleb128 0x4
	.string	"__GNUC__ 4"
	.byte	0x1
	.uleb128 0x5
	.string	"__GNUC_MINOR__ 9"
	.byte	0x1
	.uleb128 0x6
	.string	"__GNUC_PATCHLEVEL__ 4"
	.byte	0x1
	.uleb128 0x7
	.string	"__VERSION__ \"4.9.4 build on 2020-09-01\""
	.byte	0x1
	.uleb128 0x8
	.string	"__ATOMIC_RELAXED 0"
	.byte	0x1
	.uleb128 0x9
	.string	"__ATOMIC_SEQ_CST 5"
	.byte	0x1
	.uleb128 0xa
	.string	"__ATOMIC_ACQUIRE 2"
	.byte	0x1
	.uleb128 0xb
	.string	"__ATOMIC_RELEASE 3"
	.byte	0x1
	.uleb128 0xc
	.string	"__ATOMIC_ACQ_REL 4"
	.byte	0x1
	.uleb128 0xd
	.string	"__ATOMIC_CONSUME 1"
	.byte	0x1
	.uleb128 0xe
	.string	"__OPTIMIZE__ 1"
	.byte	0x1
	.uleb128 0xf
	.string	"__FAST_MATH__ 1"
	.byte	0x1
	.uleb128 0x10
	.string	"__FINITE_MATH_ONLY__ 1"
	.byte	0x1
	.uleb128 0x11
	.string	"__SIZEOF_INT__ 4"
	.byte	0x1
	.uleb128 0x12
	.string	"__SIZEOF_LONG__ 4"
	.byte	0x1
	.uleb128 0x13
	.string	"__SIZEOF_LONG_LONG__ 8"
	.byte	0x1
	.uleb128 0x14
	.string	"__SIZEOF_SHORT__ 2"
	.byte	0x1
	.uleb128 0x15
	.string	"__SIZEOF_FLOAT__ 4"
	.byte	0x1
	.uleb128 0x16
	.string	"__SIZEOF_DOUBLE__ 8"
	.byte	0x1
	.uleb128 0x17
	.string	"__SIZEOF_LONG_DOUBLE__ 8"
	.byte	0x1
	.uleb128 0x18
	.string	"__SIZEOF_SIZE_T__ 4"
	.byte	0x1
	.uleb128 0x19
	.string	"__CHAR_BIT__ 8"
	.byte	0x1
	.uleb128 0x1a
	.string	"__BIGGEST_ALIGNMENT__ 4"
	.byte	0x1
	.uleb128 0x1b
	.string	"__ORDER_LITTLE_ENDIAN__ 1234"
	.byte	0x1
	.uleb128 0x1c
	.string	"__ORDER_BIG_ENDIAN__ 4321"
	.byte	0x1
	.uleb128 0x1d
	.string	"__ORDER_PDP_ENDIAN__ 3412"
	.byte	0x1
	.uleb128 0x1e
	.string	"__BYTE_ORDER__ __ORDER_LITTLE_ENDIAN__"
	.byte	0x1
	.uleb128 0x1f
	.string	"__FLOAT_WORD_ORDER__ __ORDER_LITTLE_ENDIAN__"
	.byte	0x1
	.uleb128 0x20
	.string	"__SIZEOF_POINTER__ 4"
	.byte	0x1
	.uleb128 0x21
	.string	"__SIZE_TYPE__ long unsigned int"
	.byte	0x1
	.uleb128 0x22
	.string	"__PTRDIFF_TYPE__ long int"
	.byte	0x1
	.uleb128 0x23
	.string	"__WCHAR_TYPE__ int"
	.byte	0x1
	.uleb128 0x24
	.string	"__WINT_TYPE__ unsigned int"
	.byte	0x1
	.uleb128 0x25
	.string	"__INTMAX_TYPE__ long long int"
	.byte	0x1
	.uleb128 0x26
	.string	"__UINTMAX_TYPE__ long long unsigned int"
	.byte	0x1
	.uleb128 0x27
	.string	"__CHAR16_TYPE__ short unsigned int"
	.byte	0x1
	.uleb128 0x28
	.string	"__CHAR32_TYPE__ long unsigned int"
	.byte	0x1
	.uleb128 0x29
	.string	"__SIG_ATOMIC_TYPE__ int"
	.byte	0x1
	.uleb128 0x2a
	.string	"__INT8_TYPE__ signed char"
	.byte	0x1
	.uleb128 0x2b
	.string	"__INT16_TYPE__ short int"
	.byte	0x1
	.uleb128 0x2c
	.string	"__INT32_TYPE__ long int"
	.byte	0x1
	.uleb128 0x2d
	.string	"__INT64_TYPE__ long long int"
	.byte	0x1
	.uleb128 0x2e
	.string	"__UINT8_TYPE__ unsigned char"
	.byte	0x1
	.uleb128 0x2f
	.string	"__UINT16_TYPE__ short unsigned int"
	.byte	0x1
	.uleb128 0x30
	.string	"__UINT32_TYPE__ long unsigned int"
	.byte	0x1
	.uleb128 0x31
	.string	"__UINT64_TYPE__ long long unsigned int"
	.byte	0x1
	.uleb128 0x32
	.string	"__INT_LEAST8_TYPE__ signed char"
	.byte	0x1
	.uleb128 0x33
	.string	"__INT_LEAST16_TYPE__ short int"
	.byte	0x1
	.uleb128 0x34
	.string	"__INT_LEAST32_TYPE__ long int"
	.byte	0x1
	.uleb128 0x35
	.string	"__INT_LEAST64_TYPE__ long long int"
	.byte	0x1
	.uleb128 0x36
	.string	"__UINT_LEAST8_TYPE__ unsigned char"
	.byte	0x1
	.uleb128 0x37
	.string	"__UINT_LEAST16_TYPE__ short unsigned int"
	.byte	0x1
	.uleb128 0x38
	.string	"__UINT_LEAST32_TYPE__ long unsigned int"
	.byte	0x1
	.uleb128 0x39
	.string	"__UINT_LEAST64_TYPE__ long long unsigned int"
	.byte	0x1
	.uleb128 0x3a
	.string	"__INT_FAST8_TYPE__ int"
	.byte	0x1
	.uleb128 0x3b
	.string	"__INT_FAST16_TYPE__ int"
	.byte	0x1
	.uleb128 0x3c
	.string	"__INT_FAST32_TYPE__ int"
	.byte	0x1
	.uleb128 0x3d
	.string	"__INT_FAST64_TYPE__ long long int"
	.byte	0x1
	.uleb128 0x3e
	.string	"__UINT_FAST8_TYPE__ unsigned int"
	.byte	0x1
	.uleb128 0x3f
	.string	"__UINT_FAST16_TYPE__ unsigned int"
	.byte	0x1
	.uleb128 0x40
	.string	"__UINT_FAST32_TYPE__ unsigned int"
	.byte	0x1
	.uleb128 0x41
	.string	"__UINT_FAST64_TYPE__ long long unsigned int"
	.byte	0x1
	.uleb128 0x42
	.string	"__INTPTR_TYPE__ long int"
	.byte	0x1
	.uleb128 0x43
	.string	"__UINTPTR_TYPE__ long unsigned int"
	.byte	0x1
	.uleb128 0x44
	.string	"__has_include(STR) __has_include__(STR)"
	.byte	0x1
	.uleb128 0x45
	.string	"__has_include_next(STR) __has_include_next__(STR)"
	.byte	0x1
	.uleb128 0x46
	.string	"__GXX_ABI_VERSION 1002"
	.byte	0x1
	.uleb128 0x47
	.string	"__USING_SJLJ_EXCEPTIONS__ 1"
	.byte	0x1
	.uleb128 0x48
	.string	"__SCHAR_MAX__ 127"
	.byte	0x1
	.uleb128 0x49
	.string	"__SHRT_MAX__ 32767"
	.byte	0x1
	.uleb128 0x4a
	.string	"__INT_MAX__ 2147483647"
	.byte	0x1
	.uleb128 0x4b
	.string	"__LONG_MAX__ 2147483647L"
	.byte	0x1
	.uleb128 0x4c
	.string	"__LONG_LONG_MAX__ 9223372036854775807LL"
	.byte	0x1
	.uleb128 0x4d
	.string	"__WCHAR_MAX__ 2147483647"
	.byte	0x1
	.uleb128 0x4e
	.string	"__WCHAR_MIN__ (-__WCHAR_MAX__ - 1)"
	.byte	0x1
	.uleb128 0x4f
	.string	"__WINT_MAX__ 4294967295U"
	.byte	0x1
	.uleb128 0x50
	.string	"__WINT_MIN__ 0U"
	.byte	0x1
	.uleb128 0x51
	.string	"__PTRDIFF_MAX__ 2147483647L"
	.byte	0x1
	.uleb128 0x52
	.string	"__SIZE_MAX__ 4294967295UL"
	.byte	0x1
	.uleb128 0x53
	.string	"__INTMAX_MAX__ 9223372036854775807LL"
	.byte	0x1
	.uleb128 0x54
	.string	"__INTMAX_C(c) c ## LL"
	.byte	0x1
	.uleb128 0x55
	.string	"__UINTMAX_MAX__ 18446744073709551615ULL"
	.byte	0x1
	.uleb128 0x56
	.string	"__UINTMAX_C(c) c ## ULL"
	.byte	0x1
	.uleb128 0x57
	.string	"__SIG_ATOMIC_MAX__ 2147483647"
	.byte	0x1
	.uleb128 0x58
	.string	"__SIG_ATOMIC_MIN__ (-__SIG_ATOMIC_MAX__ - 1)"
	.byte	0x1
	.uleb128 0x59
	.string	"__INT8_MAX__ 127"
	.byte	0x1
	.uleb128 0x5a
	.string	"__INT16_MAX__ 32767"
	.byte	0x1
	.uleb128 0x5b
	.string	"__INT32_MAX__ 2147483647L"
	.byte	0x1
	.uleb128 0x5c
	.string	"__INT64_MAX__ 9223372036854775807LL"
	.byte	0x1
	.uleb128 0x5d
	.string	"__UINT8_MAX__ 255"
	.byte	0x1
	.uleb128 0x5e
	.string	"__UINT16_MAX__ 65535"
	.byte	0x1
	.uleb128 0x5f
	.string	"__UINT32_MAX__ 4294967295UL"
	.byte	0x1
	.uleb128 0x60
	.string	"__UINT64_MAX__ 18446744073709551615ULL"
	.byte	0x1
	.uleb128 0x61
	.string	"__INT_LEAST8_MAX__ 127"
	.byte	0x1
	.uleb128 0x62
	.string	"__INT8_C(c) c"
	.byte	0x1
	.uleb128 0x63
	.string	"__INT_LEAST16_MAX__ 32767"
	.byte	0x1
	.uleb128 0x64
	.string	"__INT16_C(c) c"
	.byte	0x1
	.uleb128 0x65
	.string	"__INT_LEAST32_MAX__ 2147483647L"
	.byte	0x1
	.uleb128 0x66
	.string	"__INT32_C(c) c ## L"
	.byte	0x1
	.uleb128 0x67
	.string	"__INT_LEAST64_MAX__ 9223372036854775807LL"
	.byte	0x1
	.uleb128 0x68
	.string	"__INT64_C(c) c ## LL"
	.byte	0x1
	.uleb128 0x69
	.string	"__UINT_LEAST8_MAX__ 255"
	.byte	0x1
	.uleb128 0x6a
	.string	"__UINT8_C(c) c"
	.byte	0x1
	.uleb128 0x6b
	.string	"__UINT_LEAST16_MAX__ 65535"
	.byte	0x1
	.uleb128 0x6c
	.string	"__UINT16_C(c) c"
	.byte	0x1
	.uleb128 0x6d
	.string	"__UINT_LEAST32_MAX__ 4294967295UL"
	.byte	0x1
	.uleb128 0x6e
	.string	"__UINT32_C(c) c ## UL"
	.byte	0x1
	.uleb128 0x6f
	.string	"__UINT_LEAST64_MAX__ 18446744073709551615ULL"
	.byte	0x1
	.uleb128 0x70
	.string	"__UINT64_C(c) c ## ULL"
	.byte	0x1
	.uleb128 0x71
	.string	"__INT_FAST8_MAX__ 2147483647"
	.byte	0x1
	.uleb128 0x72
	.string	"__INT_FAST16_MAX__ 2147483647"
	.byte	0x1
	.uleb128 0x73
	.string	"__INT_FAST32_MAX__ 2147483647"
	.byte	0x1
	.uleb128 0x74
	.string	"__INT_FAST64_MAX__ 9223372036854775807LL"
	.byte	0x1
	.uleb128 0x75
	.string	"__UINT_FAST8_MAX__ 4294967295U"
	.byte	0x1
	.uleb128 0x76
	.string	"__UINT_FAST16_MAX__ 4294967295U"
	.byte	0x1
	.uleb128 0x77
	.string	"__UINT_FAST32_MAX__ 4294967295U"
	.byte	0x1
	.uleb128 0x78
	.string	"__UINT_FAST64_MAX__ 18446744073709551615ULL"
	.byte	0x1
	.uleb128 0x79
	.string	"__INTPTR_MAX__ 2147483647L"
	.byte	0x1
	.uleb128 0x7a
	.string	"__UINTPTR_MAX__ 4294967295UL"
	.byte	0x1
	.uleb128 0x7b
	.string	"__GCC_IEC_559 0"
	.byte	0x1
	.uleb128 0x7c
	.string	"__GCC_IEC_559_COMPLEX 0"
	.byte	0x1
	.uleb128 0x7d
	.string	"__FLT_EVAL_METHOD__ 0"
	.byte	0x1
	.uleb128 0x7e
	.string	"__DEC_EVAL_METHOD__ 2"
	.byte	0x1
	.uleb128 0x7f
	.string	"__FLT_RADIX__ 2"
	.byte	0x1
	.uleb128 0x80
	.string	"__FLT_MANT_DIG__ 24"
	.byte	0x1
	.uleb128 0x81
	.string	"__FLT_DIG__ 6"
	.byte	0x1
	.uleb128 0x82
	.string	"__FLT_MIN_EXP__ (-125)"
	.byte	0x1
	.uleb128 0x83
	.string	"__FLT_MIN_10_EXP__ (-37)"
	.byte	0x1
	.uleb128 0x84
	.string	"__FLT_MAX_EXP__ 128"
	.byte	0x1
	.uleb128 0x85
	.string	"__FLT_MAX_10_EXP__ 38"
	.byte	0x1
	.uleb128 0x86
	.string	"__FLT_DECIMAL_DIG__ 9"
	.byte	0x1
	.uleb128 0x87
	.string	"__FLT_MAX__ 3.4028234663852886e+38F"
	.byte	0x1
	.uleb128 0x88
	.string	"__FLT_MIN__ 1.1754943508222875e-38F"
	.byte	0x1
	.uleb128 0x89
	.string	"__FLT_EPSILON__ 1.1920928955078125e-7F"
	.byte	0x1
	.uleb128 0x8a
	.string	"__FLT_DENORM_MIN__ 1.4012984643248171e-45F"
	.byte	0x1
	.uleb128 0x8b
	.string	"__FLT_HAS_DENORM__ 1"
	.byte	0x1
	.uleb128 0x8c
	.string	"__FLT_HAS_INFINITY__ 1"
	.byte	0x1
	.uleb128 0x8d
	.string	"__FLT_HAS_QUIET_NAN__ 1"
	.byte	0x1
	.uleb128 0x8e
	.string	"__FP_FAST_FMAF 1"
	.byte	0x1
	.uleb128 0x8f
	.string	"__DBL_MANT_DIG__ 53"
	.byte	0x1
	.uleb128 0x90
	.string	"__DBL_DIG__ 15"
	.byte	0x1
	.uleb128 0x91
	.string	"__DBL_MIN_EXP__ (-1021)"
	.byte	0x1
	.uleb128 0x92
	.string	"__DBL_MIN_10_EXP__ (-307)"
	.byte	0x1
	.uleb128 0x93
	.string	"__DBL_MAX_EXP__ 1024"
	.byte	0x1
	.uleb128 0x94
	.string	"__DBL_MAX_10_EXP__ 308"
	.byte	0x1
	.uleb128 0x95
	.string	"__DBL_DECIMAL_DIG__ 17"
	.byte	0x1
	.uleb128 0x96
	.string	"__DBL_MAX__ ((double)1.7976931348623157e+308L)"
	.byte	0x1
	.uleb128 0x97
	.string	"__DBL_MIN__ ((double)2.2250738585072014e-308L)"
	.byte	0x1
	.uleb128 0x98
	.string	"__DBL_EPSILON__ ((double)2.2204460492503131e-16L)"
	.byte	0x1
	.uleb128 0x99
	.string	"__DBL_DENORM_MIN__ ((double)4.9406564584124654e-324L)"
	.byte	0x1
	.uleb128 0x9a
	.string	"__DBL_HAS_DENORM__ 1"
	.byte	0x1
	.uleb128 0x9b
	.string	"__DBL_HAS_INFINITY__ 1"
	.byte	0x1
	.uleb128 0x9c
	.string	"__DBL_HAS_QUIET_NAN__ 1"
	.byte	0x1
	.uleb128 0x9d
	.string	"__LDBL_MANT_DIG__ 53"
	.byte	0x1
	.uleb128 0x9e
	.string	"__LDBL_DIG__ 15"
	.byte	0x1
	.uleb128 0x9f
	.string	"__LDBL_MIN_EXP__ (-1021)"
	.byte	0x1
	.uleb128 0xa0
	.string	"__LDBL_MIN_10_EXP__ (-307)"
	.byte	0x1
	.uleb128 0xa1
	.string	"__LDBL_MAX_EXP__ 1024"
	.byte	0x1
	.uleb128 0xa2
	.string	"__LDBL_MAX_10_EXP__ 308"
	.byte	0x1
	.uleb128 0xa3
	.string	"__DECIMAL_DIG__ 17"
	.byte	0x1
	.uleb128 0xa4
	.string	"__LDBL_MAX__ 1.7976931348623157e+308L"
	.byte	0x1
	.uleb128 0xa5
	.string	"__LDBL_MIN__ 2.2250738585072014e-308L"
	.byte	0x1
	.uleb128 0xa6
	.string	"__LDBL_EPSILON__ 2.2204460492503131e-16L"
	.byte	0x1
	.uleb128 0xa7
	.string	"__LDBL_DENORM_MIN__ 4.9406564584124654e-324L"
	.byte	0x1
	.uleb128 0xa8
	.string	"__LDBL_HAS_DENORM__ 1"
	.byte	0x1
	.uleb128 0xa9
	.string	"__LDBL_HAS_INFINITY__ 1"
	.byte	0x1
	.uleb128 0xaa
	.string	"__LDBL_HAS_QUIET_NAN__ 1"
	.byte	0x1
	.uleb128 0xab
	.string	"__DEC32_MANT_DIG__ 7"
	.byte	0x1
	.uleb128 0xac
	.string	"__DEC32_MIN_EXP__ (-94)"
	.byte	0x1
	.uleb128 0xad
	.string	"__DEC32_MAX_EXP__ 97"
	.byte	0x1
	.uleb128 0xae
	.string	"__DEC32_MIN__ 1E-95DF"
	.byte	0x1
	.uleb128 0xaf
	.string	"__DEC32_MAX__ 9.999999E96DF"
	.byte	0x1
	.uleb128 0xb0
	.string	"__DEC32_EPSILON__ 1E-6DF"
	.byte	0x1
	.uleb128 0xb1
	.string	"__DEC32_SUBNORMAL_MIN__ 0.000001E-95DF"
	.byte	0x1
	.uleb128 0xb2
	.string	"__DEC64_MANT_DIG__ 16"
	.byte	0x1
	.uleb128 0xb3
	.string	"__DEC64_MIN_EXP__ (-382)"
	.byte	0x1
	.uleb128 0xb4
	.string	"__DEC64_MAX_EXP__ 385"
	.byte	0x1
	.uleb128 0xb5
	.string	"__DEC64_MIN__ 1E-383DD"
	.byte	0x1
	.uleb128 0xb6
	.string	"__DEC64_MAX__ 9.999999999999999E384DD"
	.byte	0x1
	.uleb128 0xb7
	.string	"__DEC64_EPSILON__ 1E-15DD"
	.byte	0x1
	.uleb128 0xb8
	.string	"__DEC64_SUBNORMAL_MIN__ 0.000000000000001E-383DD"
	.byte	0x1
	.uleb128 0xb9
	.string	"__DEC128_MANT_DIG__ 34"
	.byte	0x1
	.uleb128 0xba
	.string	"__DEC128_MIN_EXP__ (-6142)"
	.byte	0x1
	.uleb128 0xbb
	.string	"__DEC128_MAX_EXP__ 6145"
	.byte	0x1
	.uleb128 0xbc
	.string	"__DEC128_MIN__ 1E-6143DL"
	.byte	0x1
	.uleb128 0xbd
	.string	"__DEC128_MAX__ 9.999999999999999999999999999999999E6144DL"
	.byte	0x1
	.uleb128 0xbe
	.string	"__DEC128_EPSILON__ 1E-33DL"
	.byte	0x1
	.uleb128 0xbf
	.string	"__DEC128_SUBNORMAL_MIN__ 0.000000000000000000000000000000001E-6143DL"
	.byte	0x1
	.uleb128 0xc0
	.string	"__REGISTER_PREFIX__ %"
	.byte	0x1
	.uleb128 0xc1
	.string	"__USER_LABEL_PREFIX__ "
	.byte	0x1
	.uleb128 0xc2
	.string	"__GNUC_STDC_INLINE__ 1"
	.byte	0x1
	.uleb128 0xc3
	.string	"__STRICT_ANSI__ 1"
	.byte	0x1
	.uleb128 0xc4
	.string	"__GCC_ATOMIC_BOOL_LOCK_FREE 1"
	.byte	0x1
	.uleb128 0xc5
	.string	"__GCC_ATOMIC_CHAR_LOCK_FREE 1"
	.byte	0x1
	.uleb128 0xc6
	.string	"__GCC_ATOMIC_CHAR16_T_LOCK_FREE 1"
	.byte	0x1
	.uleb128 0xc7
	.string	"__GCC_ATOMIC_CHAR32_T_LOCK_FREE 1"
	.byte	0x1
	.uleb128 0xc8
	.string	"__GCC_ATOMIC_WCHAR_T_LOCK_FREE 1"
	.byte	0x1
	.uleb128 0xc9
	.string	"__GCC_ATOMIC_SHORT_LOCK_FREE 1"
	.byte	0x1
	.uleb128 0xca
	.string	"__GCC_ATOMIC_INT_LOCK_FREE 1"
	.byte	0x1
	.uleb128 0xcb
	.string	"__GCC_ATOMIC_LONG_LOCK_FREE 1"
	.byte	0x1
	.uleb128 0xcc
	.string	"__GCC_ATOMIC_LLONG_LOCK_FREE 1"
	.byte	0x1
	.uleb128 0xcd
	.string	"__GCC_ATOMIC_TEST_AND_SET_TRUEVAL 1"
	.byte	0x1
	.uleb128 0xce
	.string	"__GCC_ATOMIC_POINTER_LOCK_FREE 1"
	.byte	0x1
	.uleb128 0xcf
	.string	"__PRAGMA_REDEFINE_EXTNAME 1"
	.byte	0x1
	.uleb128 0xd0
	.string	"__SIZEOF_WCHAR_T__ 4"
	.byte	0x1
	.uleb128 0xd1
	.string	"__SIZEOF_WINT_T__ 4"
	.byte	0x1
	.uleb128 0xd2
	.string	"__SIZEOF_PTRDIFF_T__ 4"
	.byte	0x1
	.uleb128 0xd3
	.string	"__HIGHTEC__ 1"
	.byte	0x1
	.uleb128 0xd4
	.string	"__tricore 1"
	.byte	0x1
	.uleb128 0xd5
	.string	"__tricore__ 1"
	.byte	0x1
	.uleb128 0xd6
	.string	"__TRICORE__ 1"
	.byte	0x1
	.uleb128 0xd7
	.string	"__TC162__ 1"
	.byte	0x1
	.uleb128 0xd8
	.string	"__TRICORE_CORE__ 0x162"
	.byte	0x1
	.uleb128 0xd9
	.string	"__TC39XX__ 1"
	.byte	0x1
	.uleb128 0xda
	.string	"__TRICORE_NAME__ 0x3900"
	.byte	0x1
	.uleb128 0xdb
	.string	"__TRICORE_HAVE_DIV__ 1"
	.byte	0x1
	.uleb128 0xdc
	.string	"__TRICORE_HAVE_FTOIZ__ 1"
	.byte	0x1
	.uleb128 0xdd
	.string	"__TRICORE_HAVE_MOV64__ 1"
	.byte	0x1
	.uleb128 0xde
	.string	"__TRICORE_HAVE_POPCNT__ 1"
	.byte	0x1
	.uleb128 0xdf
	.string	"__TRICORE_HAVE_LHA__ 1"
	.byte	0x1
	.uleb128 0xe0
	.string	"__TRICORE_HAVE_CRCN__ 1"
	.byte	0x1
	.uleb128 0xe1
	.string	"__TRICORE_HAVE_SHUFFLE__ 1"
	.byte	0x1
	.uleb128 0xe2
	.string	"__TRICORE_HAVE_FTOHP__ 1"
	.byte	0x1
	.uleb128 0xe3
	.string	"__TRICORE_HAVE_HPTOF__ 1"
	.byte	0x1
	.uleb128 0xe4
	.string	"__TRICORE_HAVE_FLOAT16__ 1"
	.byte	0x1
	.uleb128 0xe5
	.string	"__BUILTIN_TRICORE_NOP 1"
	.byte	0x1
	.uleb128 0xe6
	.string	"__BUILTIN_TRICORE_LROTATE 1"
	.byte	0x1
	.uleb128 0xe7
	.string	"__BUILTIN_TRICORE_RROTATE 1"
	.byte	0x1
	.uleb128 0xe8
	.string	"__BUILTIN_TRICORE_INSERT 1"
	.byte	0x1
	.uleb128 0xe9
	.string	"__BUILTIN_TRICORE_IMASK 1"
	.byte	0x1
	.uleb128 0xea
	.string	"__BUILTIN_TRICORE_SWAPW 1"
	.byte	0x1
	.uleb128 0xeb
	.string	"__BUILTIN_TRICORE_SWAPMSKW 1"
	.byte	0x1
	.uleb128 0xec
	.string	"__BUILTIN_TRICORE_CMPSWAPW 1"
	.byte	0x1
	.uleb128 0xed
	.string	"__BUILTIN_TRICORE_SATB 1"
	.byte	0x1
	.uleb128 0xee
	.string	"__BUILTIN_TRICORE_SATH 1"
	.byte	0x1
	.uleb128 0xef
	.string	"__BUILTIN_TRICORE_SATBU 1"
	.byte	0x1
	.uleb128 0xf0
	.string	"__BUILTIN_TRICORE_SATHU 1"
	.byte	0x1
	.uleb128 0xf1
	.string	"__BUILTIN_TRICORE_LDMST 1"
	.byte	0x1
	.uleb128 0xf2
	.string	"__ELF__ 1"
	.byte	0x1
	.uleb128 0x1
	.string	"_TTC_BUILD_DATE_YEAR_ 2026"
	.byte	0x1
	.uleb128 0x2
	.string	"_TTC_BUILD_DATE_MONTH_ 12"
	.byte	0x1
	.uleb128 0x3
	.string	"_TTC_BUILD_DATE_DAY_ 16"
	.byte	0x1
	.uleb128 0x4
	.string	"_TTC_BUILD_DATE_HOUR_ 15"
	.byte	0x1
	.uleb128 0x5
	.string	"_TTC_BUILD_DATE_MINUTE_ 19"
	.byte	0x1
	.uleb128 0x6
	.string	"_MAKE_CORE_COUNT_ 6"
	.byte	0x1
	.uleb128 0x7
	.string	"LFS_NO_MALLOC 1"
	.byte	0x1
	.uleb128 0x8
	.string	"LFS_NO_DEBUG 1"
	.byte	0x1
	.uleb128 0x9
	.string	"LFS_NO_WARN 1"
	.byte	0x1
	.uleb128 0xa
	.string	"LFS_NO_ERROR 1"
	.byte	0x1
	.uleb128 0xb
	.string	"LFS_THREADSAFE 1"
	.file 20 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\stdc-predef.h"
	.byte	0x3
	.uleb128 0xc
	.uleb128 0x14
	.byte	0x7
	.uaword	.Ldebug_macro1
	.byte	0x4
	.byte	0x3
	.uleb128 0x10
	.uleb128 0x13
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCORELIB__ "
	.byte	0x3
	.uleb128 0xe
	.uleb128 0x3
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFTYPES__ "
	.file 21 "./src/autoconfig.h"
	.byte	0x3
	.uleb128 0xd
	.uleb128 0x15
	.byte	0x7
	.uaword	.Ldebug_macro2
	.byte	0x4
	.file 22 "./src/appconfig.h"
	.byte	0x3
	.uleb128 0xe
	.uleb128 0x16
	.byte	0x1
	.uleb128 0x11
	.string	"COMPILER_VERIFICATION_FRAMEWORK "
	.byte	0x4
	.byte	0x3
	.uleb128 0xf
	.uleb128 0x2
	.byte	0x7
	.uaword	.Ldebug_macro3
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro4
	.byte	0x4
	.file 23 "./include/core/ItfCore.h"
	.byte	0x3
	.uleb128 0xf
	.uleb128 0x17
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCORE__ "
	.byte	0x3
	.uleb128 0x10
	.uleb128 0x4
	.byte	0x7
	.uaword	.Ldebug_macro5
	.byte	0x3
	.uleb128 0x49
	.uleb128 0x5
	.byte	0x1
	.uleb128 0x10
	.string	"__CFGLIBREGISTRY__ "
	.file 24 "./src/apps/App01/AUTO_CEN_TTC2390/Cfg_PtcDmx.h"
	.byte	0x3
	.uleb128 0x12
	.uleb128 0x18
	.byte	0x1
	.uleb128 0x10
	.string	"__CFG_PTCDMX_H__ "
	.byte	0x4
	.file 25 "./src/apps/App01/AUTO_CEN_TTC2390/Cfg_PtcUds.h"
	.byte	0x3
	.uleb128 0x13
	.uleb128 0x19
	.byte	0x1
	.uleb128 0x10
	.string	"__CFG_PTCUDS_H__ "
	.byte	0x4
	.byte	0x4
	.byte	0x4
	.byte	0x3
	.uleb128 0x11
	.uleb128 0xa
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREVER__ "
	.byte	0x3
	.uleb128 0xf
	.uleb128 0x9
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCORECAN__ "
	.file 26 "./include/core/ItfCoreBoard.h"
	.byte	0x3
	.uleb128 0xf
	.uleb128 0x1a
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREBORD__ "
	.byte	0x3
	.uleb128 0xf
	.uleb128 0x6
	.byte	0x7
	.uaword	.Ldebug_macro6
	.byte	0x4
	.byte	0x3
	.uleb128 0x12
	.uleb128 0x8
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBOARDCENTTC2XXXALL__ "
	.byte	0x3
	.uleb128 0x19
	.uleb128 0x7
	.byte	0x7
	.uaword	.Ldebug_macro7
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro8
	.byte	0x4
	.byte	0x1
	.uleb128 0x4c
	.string	"WAKEUP_NO_EXIT U16_MAX"
	.byte	0x4
	.byte	0x1
	.uleb128 0x11
	.string	"CAN_DATA_LENGTH 8"
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro9
	.byte	0x4
	.file 27 "./include/core/ItfCoreEcu.h"
	.byte	0x3
	.uleb128 0x12
	.uleb128 0x1b
	.byte	0x7
	.uaword	.Ldebug_macro10
	.byte	0x4
	.file 28 "./include/core/ItfCorePin.h"
	.byte	0x3
	.uleb128 0x14
	.uleb128 0x1c
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREPIN__ "
	.file 29 "./include/core/pin/ItfCorePinTtc2xxx.h"
	.byte	0x3
	.uleb128 0x20
	.uleb128 0x1d
	.byte	0x7
	.uaword	.Ldebug_macro11
	.byte	0x4
	.byte	0x4
	.file 30 "./include/core/ItfCoreApp.h"
	.byte	0x3
	.uleb128 0x15
	.uleb128 0x1e
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREAPP__ "
	.byte	0x3
	.uleb128 0xd
	.uleb128 0xb
	.byte	0x7
	.uaword	.Ldebug_macro12
	.byte	0x4
	.byte	0x3
	.uleb128 0xf
	.uleb128 0xc
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCORETYPES__ "
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro13
	.byte	0x4
	.file 31 "./src/apps/App01/AUTO_CEN_TTC2390/App_ErrDefine.h"
	.byte	0x3
	.uleb128 0x18
	.uleb128 0x1f
	.byte	0x1
	.uleb128 0x10
	.string	"__APP_ERRDEFINE_H__ "
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro14
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro15
	.byte	0x4
	.file 32 "./include/core/ItfCoreAllObj.h"
	.byte	0x3
	.uleb128 0x11
	.uleb128 0x20
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREALLOBJ__ "
	.file 33 "./include/basic/ItfBasEleErr.h"
	.byte	0x3
	.uleb128 0xf
	.uleb128 0x21
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBASELEERR__ "
	.byte	0x4
	.file 34 "./include/core/ItfCoreExc.h"
	.byte	0x3
	.uleb128 0x11
	.uleb128 0x22
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREEXC__ "
	.byte	0x4
	.file 35 "./include/core/ItfCoreDb.h"
	.byte	0x3
	.uleb128 0x12
	.uleb128 0x23
	.byte	0x7
	.uaword	.Ldebug_macro16
	.byte	0x4
	.file 36 "./include/core/ItfCoreCanSigRec.h"
	.byte	0x3
	.uleb128 0x13
	.uleb128 0x24
	.byte	0x1
	.uleb128 0x3c
	.string	"__ITFCORECANSIGREC__ "
	.file 37 "./include/basic/ItfBasConv.h"
	.byte	0x3
	.uleb128 0x41
	.uleb128 0x25
	.byte	0x1
	.uleb128 0x6e
	.string	"__ITFBASCONV__ "
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro17
	.byte	0x4
	.file 38 "./include/library/standard/ItfBloFla.h"
	.byte	0x3
	.uleb128 0x18
	.uleb128 0x26
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREFLASET__ "
	.file 39 "./src/apps/App01/AUTO_CEN_TTC2390/App_Db.h"
	.byte	0x3
	.uleb128 0x11
	.uleb128 0x27
	.byte	0x1
	.uleb128 0x10
	.string	"__APP_DB_H__ "
	.file 40 "./src/apps/App01/AUTO_CEN_TTC2390/App_DefEnu.h"
	.byte	0x3
	.uleb128 0x15
	.uleb128 0x28
	.byte	0x7
	.uaword	.Ldebug_macro18
	.byte	0x4
	.byte	0x4
	.byte	0x1
	.uleb128 0x15
	.string	"FLA_SET_MAX_REC 126"
	.byte	0x4
	.file 41 "./include/library/standard/ItfBloSil.h"
	.byte	0x3
	.uleb128 0x19
	.uleb128 0x29
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCORESIL__ "
	.file 42 "./include/library/standard/ItfBloErr.h"
	.byte	0x3
	.uleb128 0x10
	.uleb128 0x2a
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBLOERR__ "
	.file 43 "./src/apps/App01/AUTO_CEN_TTC2390/App_ErrBitPos.h"
	.byte	0x3
	.uleb128 0x11
	.uleb128 0x2b
	.byte	0x7
	.uaword	.Ldebug_macro19
	.byte	0x4
	.byte	0x1
	.uleb128 0x15
	.string	"DM_ERR_CNT_MAX 8"
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro20
	.byte	0x4
	.file 44 "./include/library/standard/ItfBloAdc.h"
	.byte	0x3
	.uleb128 0x1b
	.uleb128 0x2c
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBLOADC__ "
	.byte	0x4
	.file 45 "./include/library/standard/ItfBloDac.h"
	.byte	0x3
	.uleb128 0x1c
	.uleb128 0x2d
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBLODAC__ "
	.byte	0x4
	.byte	0x3
	.uleb128 0x1d
	.uleb128 0xd
	.byte	0x7
	.uaword	.Ldebug_macro21
	.byte	0x4
	.byte	0x3
	.uleb128 0x1e
	.uleb128 0xe
	.byte	0x7
	.uaword	.Ldebug_macro22
	.byte	0x4
	.byte	0x3
	.uleb128 0x1f
	.uleb128 0xf
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBLOCSND__ "
	.byte	0x4
	.byte	0x3
	.uleb128 0x20
	.uleb128 0x10
	.byte	0x7
	.uaword	.Ldebug_macro23
	.byte	0x4
	.file 46 "./include/library/standard/ItfBloLBus.h"
	.byte	0x3
	.uleb128 0x21
	.uleb128 0x2e
	.byte	0x1
	.uleb128 0x9
	.string	"__ITFBLOLBUS__ "
	.file 47 "./include/core/ItfCoreLin.h"
	.byte	0x3
	.uleb128 0xc
	.uleb128 0x2f
	.byte	0x7
	.uaword	.Ldebug_macro24
	.byte	0x4
	.byte	0x4
	.file 48 "./src/apps/App01/AUTO_CEN_TTC2390/Cfg_LibCustomer.h"
	.byte	0x3
	.uleb128 0x24
	.uleb128 0x30
	.byte	0x1
	.uleb128 0x10
	.string	"__CFGLIBCUSTOMER__ "
	.file 49 "./include/library/signal/SigDbo/ItfSigDbo.h"
	.byte	0x3
	.uleb128 0x16
	.uleb128 0x31
	.byte	0x1
	.uleb128 0x52
	.string	"__ITFSIGDBO__ "
	.byte	0x4
	.file 50 "./include/library/signal/SigDeadTim/ItfSigDeadTim.h"
	.byte	0x3
	.uleb128 0x17
	.uleb128 0x32
	.byte	0x1
	.uleb128 0x5e
	.string	"__ITFSIGDEADTIM__ "
	.byte	0x4
	.file 51 "./include/library/signal/SigDelay/ItfSigDelay.h"
	.byte	0x3
	.uleb128 0x18
	.uleb128 0x33
	.byte	0x1
	.uleb128 0x69
	.string	"__ITFSIGDELAY__ "
	.file 52 "./include/basic/ItfBasMath.h"
	.byte	0x3
	.uleb128 0x6d
	.uleb128 0x34
	.byte	0x7
	.uaword	.Ldebug_macro25
	.byte	0x4
	.file 53 "./include/basic/ItfBasOut.h"
	.byte	0x3
	.uleb128 0x6e
	.uleb128 0x35
	.byte	0x7
	.uaword	.Ldebug_macro26
	.byte	0x4
	.byte	0x4
	.file 54 "./include/library/signal/SigFloatMath/ItfSigFloatMath.h"
	.byte	0x3
	.uleb128 0x19
	.uleb128 0x36
	.byte	0x7
	.uaword	.Ldebug_macro27
	.byte	0x4
	.file 55 "./include/library/signal/SigI/ItfSigI.h"
	.byte	0x3
	.uleb128 0x1a
	.uleb128 0x37
	.byte	0x1
	.uleb128 0x73
	.string	"__ITFSIGI__ "
	.file 56 "./include/basic/ItfBasStruc.h"
	.byte	0x3
	.uleb128 0x77
	.uleb128 0x38
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBASSTRUC__ "
	.byte	0x4
	.byte	0x4
	.file 57 "./include/library/signal/SigInAnaDbl/ItfSigInAnaDbl.h"
	.byte	0x3
	.uleb128 0x1b
	.uleb128 0x39
	.byte	0x7
	.uaword	.Ldebug_macro28
	.byte	0x4
	.file 58 "./include/library/signal/SigLut/ItfSigLut.h"
	.byte	0x3
	.uleb128 0x1c
	.uleb128 0x3a
	.byte	0x1
	.uleb128 0xb0
	.string	"__ITFSIGLUT__ "
	.file 59 "./include/basic/ItfBasEleTimer.h"
	.byte	0x3
	.uleb128 0xb6
	.uleb128 0x3b
	.byte	0x7
	.uaword	.Ldebug_macro29
	.byte	0x4
	.byte	0x4
	.file 60 "./include/library/signal/SigLutd/ItfSigLutd.h"
	.byte	0x3
	.uleb128 0x1d
	.uleb128 0x3c
	.byte	0x1
	.uleb128 0xc6
	.string	"__ITFSIGLUTD__ "
	.byte	0x4
	.file 61 "./include/library/signal/SigPdt1/ItfSigPdt1.h"
	.byte	0x3
	.uleb128 0x1e
	.uleb128 0x3d
	.byte	0x1
	.uleb128 0xa2
	.string	"__ItfSIGPDT1__ "
	.byte	0x4
	.file 62 "./include/library/signal/SigPid/ItfSigPid.h"
	.byte	0x3
	.uleb128 0x1f
	.uleb128 0x3e
	.byte	0x1
	.uleb128 0xe0
	.string	"__ITFSIGPWMPID__ "
	.byte	0x4
	.file 63 "./include/library/signal/SigPt1/ItfSigPt1.h"
	.byte	0x3
	.uleb128 0x20
	.uleb128 0x3f
	.byte	0x1
	.uleb128 0x85
	.string	"__ITFSIGPT1__ "
	.byte	0x4
	.file 64 "./include/library/signal/SigRamp/ItfSigRamp.h"
	.byte	0x3
	.uleb128 0x21
	.uleb128 0x40
	.byte	0x1
	.uleb128 0xc1
	.string	"__ITFSIGRAMP__ "
	.byte	0x4
	.file 65 "./include/library/signal/SigSwd/ItfSigSwd.h"
	.byte	0x3
	.uleb128 0x22
	.uleb128 0x41
	.byte	0x1
	.uleb128 0x3b
	.string	"__ITFSIGSWD__ "
	.byte	0x4
	.file 66 "./include/library/signal/SigSwiDbl/ItfSigSwiDbl.h"
	.byte	0x3
	.uleb128 0x23
	.uleb128 0x42
	.byte	0x1
	.uleb128 0x69
	.string	"ITFSIGSWIDBL_H_ "
	.byte	0x4
	.file 67 "./include/library/signal/SigTrigger/ItfSigTrigger.h"
	.byte	0x3
	.uleb128 0x24
	.uleb128 0x43
	.byte	0x1
	.uleb128 0x5a
	.string	"ITFSIGTRIGGER_H_ "
	.byte	0x4
	.byte	0x3
	.uleb128 0x28
	.uleb128 0x11
	.byte	0x7
	.uaword	.Ldebug_macro30
	.byte	0x4
	.byte	0x3
	.uleb128 0x29
	.uleb128 0x12
	.byte	0x7
	.uaword	.Ldebug_macro31
	.byte	0x4
	.byte	0x4
	.byte	0x4
	.byte	0x4
	.byte	0
.section .debug_macro,"G",@progbits,wm4.stdcpredef.h.28.a97e2c55a5d159ef4c22e41180407e32,comdat
.Ldebug_macro1:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x1c
	.string	"_STDC_PREDEF_H 1"
	.byte	0x2
	.uleb128 0x2a
	.string	"__STDC_IEC_559__"
	.byte	0x2
	.uleb128 0x2f
	.string	"__STDC_IEC_559_COMPLEX__"
	.byte	0x1
	.uleb128 0x35
	.string	"__STDC_ISO_10646__ 200009L"
	.byte	0x2
	.uleb128 0x3a
	.string	"__STDC_NO_THREADS__"
	.byte	0x1
	.uleb128 0x3b
	.string	"__STDC_NO_THREADS__ 1"
	.byte	0x2
	.uleb128 0x3f
	.string	"__STDC_NO_ATOMICS__"
	.byte	0x1
	.uleb128 0x40
	.string	"__STDC_NO_ATOMICS__ 1"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.autoconfig.h.9.44b6aed3e13c7ac5b1ac70c1066b6cf1,comdat
.Ldebug_macro2:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x9
	.string	"__AUTOCONFIG__ "
	.byte	0x1
	.uleb128 0xb
	.string	"COMPILER_SWITCH_COM_HIGHTEC "
	.byte	0x1
	.uleb128 0xc
	.string	"COMPILER_SWITCH_ENV_CEN "
	.byte	0x1
	.uleb128 0xd
	.string	"COMPILER_SWITCH_DATA_INTEL "
	.byte	0x1
	.uleb128 0xe
	.string	"COMPILER_SWITCH_TAR_HW "
	.byte	0x1
	.uleb128 0xf
	.string	"COMPILER_SWITCH_OEM_TTC "
	.byte	0x1
	.uleb128 0x10
	.string	"COMPILER_SWITCH_OS_PXROS "
	.byte	0x1
	.uleb128 0x11
	.string	"COMPILER_SWITCH_PLATFORM_TTC2XXX "
	.byte	0x1
	.uleb128 0x12
	.string	"COMPILER_SWITCH_FAM_TTC23XX "
	.byte	0x1
	.uleb128 0x13
	.string	"COMPILER_SWITCH_ECU_TTC2390 "
	.byte	0x1
	.uleb128 0x14
	.string	"COMPILER_SWITCH_MULTICORE "
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfGlobal.h.11.e6d7adb6c451d65b02e72592220870eb,comdat
.Ldebug_macro3:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFGLOBAL__ "
	.byte	0x1
	.uleb128 0x12
	.string	"OFF 0"
	.byte	0x1
	.uleb128 0x13
	.string	"ON 1"
	.byte	0x1
	.uleb128 0x14
	.string	"ERR 2"
	.byte	0x1
	.uleb128 0x16
	.string	"HIGH 1"
	.byte	0x1
	.uleb128 0x17
	.string	"LOW 0"
	.byte	0x1
	.uleb128 0x25
	.string	"TRUE ((TBoolean)1)"
	.byte	0x1
	.uleb128 0x26
	.string	"FALSE ((TBoolean)0)"
	.byte	0x1
	.uleb128 0x33
	.string	"NULL (0L)"
	.byte	0x1
	.uleb128 0x34
	.string	"NONE (-1)"
	.byte	0x1
	.uleb128 0x7f
	.string	"BI2_OFF ((TBit2)0x00)"
	.byte	0x1
	.uleb128 0x80
	.string	"BI2_ON ((TBit2)0x01)"
	.byte	0x1
	.uleb128 0x81
	.string	"BI2_ERROR ((TBit2)0x02)"
	.byte	0x1
	.uleb128 0x82
	.string	"BI2_NOT ((TBit2)0x03)"
	.byte	0x1
	.uleb128 0x83
	.string	"BI2_UNDEF ((TBit2)0x03)"
	.byte	0x1
	.uleb128 0x86
	.string	"BI3_NEU ((TBit3)0x00)"
	.byte	0x1
	.uleb128 0x87
	.string	"BI3_POS ((TBit3)0x01)"
	.byte	0x1
	.uleb128 0x88
	.string	"BI3_NEG ((TBit3)0x02)"
	.byte	0x1
	.uleb128 0x89
	.string	"BI3_CTLERR ((TBit3)0x05)"
	.byte	0x1
	.uleb128 0x8a
	.string	"BI3_ERROR ((TBit3)0x06)"
	.byte	0x1
	.uleb128 0x8b
	.string	"BI3_NOT ((TBit3)0x07)"
	.byte	0x1
	.uleb128 0x8c
	.string	"BI3_UNDEF ((TBit3)0x07)"
	.byte	0x1
	.uleb128 0x8e
	.string	"BI4_ERROR ((TBit4)0x0E)"
	.byte	0x1
	.uleb128 0x8f
	.string	"BI4_NOT ((TBit4)0x0F)"
	.byte	0x1
	.uleb128 0x91
	.string	"BI5_ERROR ((TBit5)0x1E)"
	.byte	0x1
	.uleb128 0x92
	.string	"BI5_NOT ((TBit5)0x1F)"
	.byte	0x1
	.uleb128 0x94
	.string	"BI6_ERROR ((TBit6)0x3E)"
	.byte	0x1
	.uleb128 0x95
	.string	"BI6_NOT ((TBit6)0x3F)"
	.byte	0x1
	.uleb128 0x97
	.string	"BI7_ERROR ((TBit7)0x7E)"
	.byte	0x1
	.uleb128 0x98
	.string	"BI7_NOT ((TBit7)0x7F)"
	.byte	0x1
	.uleb128 0x9b
	.string	"BI2_MIN ((TBit2)0x00)"
	.byte	0x1
	.uleb128 0x9c
	.string	"BI2_MAX ((TBit2)0x03)"
	.byte	0x1
	.uleb128 0x9e
	.string	"BI3_MIN ((TBit3)0x00)"
	.byte	0x1
	.uleb128 0x9f
	.string	"BI3_MAX ((TBit3)0x07)"
	.byte	0x1
	.uleb128 0xa1
	.string	"BI4_MIN ((TBit4)0x00)"
	.byte	0x1
	.uleb128 0xa2
	.string	"BI4_MAX ((TBit4)0x0F)"
	.byte	0x1
	.uleb128 0xa4
	.string	"BI5_MIN ((TBit5)0x00)"
	.byte	0x1
	.uleb128 0xa5
	.string	"BI5_MAX ((TBit5)0x1F)"
	.byte	0x1
	.uleb128 0xa7
	.string	"BI6_MIN ((TBit6)0x00)"
	.byte	0x1
	.uleb128 0xa8
	.string	"BI6_MAX ((TBit6)0x3F)"
	.byte	0x1
	.uleb128 0xaa
	.string	"BI7_MIN ((TBit7)0x00)"
	.byte	0x1
	.uleb128 0xab
	.string	"BI7_MAX ((TBit7)0x7F)"
	.byte	0x1
	.uleb128 0xb4
	.string	"CH_MIN ((TChar)(-128))"
	.byte	0x1
	.uleb128 0xb5
	.string	"CH_MAX ((TChar)( 127))"
	.byte	0x1
	.uleb128 0xb9
	.string	"I8_MIN ((TInt8)(-128))"
	.byte	0x1
	.uleb128 0xba
	.string	"I8_MAX ((TInt8)( 127))"
	.byte	0x1
	.uleb128 0xbb
	.string	"I8_LIMIT ((TInt8)(0x79))"
	.byte	0x1
	.uleb128 0xbc
	.string	"I8_ERROR ((TInt8)(0x7E))"
	.byte	0x1
	.uleb128 0xbd
	.string	"I8_UNDEF ((TInt8)(0x7F))"
	.byte	0x1
	.uleb128 0xbf
	.string	"U8_MIN ((TUint8)( 0))"
	.byte	0x1
	.uleb128 0xc0
	.string	"U8_MAX ((TUint8)( 255))"
	.byte	0x1
	.uleb128 0xc1
	.string	"U8_LIMIT ((TUint8)(0xF9))"
	.byte	0x1
	.uleb128 0xc2
	.string	"U8_ERROR ((TUint8)(0xFE))"
	.byte	0x1
	.uleb128 0xc3
	.string	"U8_UNDEF ((TUint8)(0xFF))"
	.byte	0x1
	.uleb128 0xc5
	.string	"I16_MIN ((TInt16)(-32768))"
	.byte	0x1
	.uleb128 0xc6
	.string	"I16_MAX ((TInt16)( 32767))"
	.byte	0x1
	.uleb128 0xc7
	.string	"I16_LIMIT ((TInt16)(0x7FF9))"
	.byte	0x1
	.uleb128 0xc8
	.string	"I16_ERROR ((TInt16)(0x7FFE))"
	.byte	0x1
	.uleb128 0xc9
	.string	"I16_UNDEF ((TInt16)(0x7FFF))"
	.byte	0x1
	.uleb128 0xcb
	.string	"U16_MIN ((TUint16)( 0))"
	.byte	0x1
	.uleb128 0xcc
	.string	"U16_MAX ((TUint16)( 65535))"
	.byte	0x1
	.uleb128 0xcd
	.string	"U16_OFFSET ((TUint16)( 65535/2+1))"
	.byte	0x1
	.uleb128 0xce
	.string	"U16_LIMIT ((TUint16)(0xFFF9))"
	.byte	0x1
	.uleb128 0xcf
	.string	"U16_ERROR ((TUint16)(0xFFFE))"
	.byte	0x1
	.uleb128 0xd0
	.string	"U16_UNDEF ((TUint16)(0xFFFF))"
	.byte	0x1
	.uleb128 0xd2
	.string	"I32_MIN ((TInt32)(-2147483647-1))"
	.byte	0x1
	.uleb128 0xd3
	.string	"I32_MAX ((TInt32)( 2147483646+1))"
	.byte	0x1
	.uleb128 0xd4
	.string	"I32_LIMIT ((TInt32)( 0x7FFFFFF9))"
	.byte	0x1
	.uleb128 0xd5
	.string	"I32_ERROR ((TInt32)( 0x7FFFFFFE))"
	.byte	0x1
	.uleb128 0xd6
	.string	"I32_UNDEF ((TInt32)( 0x7FFFFFFF))"
	.byte	0x1
	.uleb128 0xd8
	.string	"U32_MIN ((TUint32)( 0))"
	.byte	0x1
	.uleb128 0xd9
	.string	"U32_MAX ((TUint32)(4294967295U))"
	.byte	0x1
	.uleb128 0xda
	.string	"U32_LIMIT ((TUint32)(0xFFFFFFF9))"
	.byte	0x1
	.uleb128 0xdb
	.string	"U32_ERROR ((TUint32)(0xFFFFFFFE))"
	.byte	0x1
	.uleb128 0xdc
	.string	"U32_UNDEF ((TUint32)(0xFFFFFFFF))"
	.byte	0x1
	.uleb128 0xde
	.string	"U64_BITMASK_32L ((TUint64)(0x00000000FFFFFFFF))"
	.byte	0x1
	.uleb128 0xdf
	.string	"U64_BITMASK_32H ((TUint64)(0xFFFFFFFF00000000))"
	.byte	0x1
	.uleb128 0xe0
	.string	"U64_MIN ((TUint64)( 0U))"
	.byte	0x1
	.uleb128 0xe1
	.string	"U64_MAX ((TUint64)(18446744073709551615U))"
	.byte	0x1
	.uleb128 0xe3
	.string	"I64_MIN ((TInt64)(-9223372036854775807-1))"
	.byte	0x1
	.uleb128 0xe4
	.string	"I64_MAX ((TInt64)( 9223372036854775806+1))"
	.byte	0x1
	.uleb128 0xe6
	.string	"F32_MIN_POS ((TFloat32)1.1754943508e-38)"
	.byte	0x1
	.uleb128 0xe7
	.string	"F32_MAX_POS ((TFloat32)3.4028234664e+38)"
	.byte	0x1
	.uleb128 0xe8
	.string	"F32_MIN_NEG ((TFloat32)-1.1754943508e-38)"
	.byte	0x1
	.uleb128 0xe9
	.string	"F32_MAX_NEG ((TFloat32)-3.4028234664e+38)"
	.byte	0x1
	.uleb128 0xea
	.string	"F32_MIN F32_MAX_NEG"
	.byte	0x1
	.uleb128 0xeb
	.string	"F32_MAX F32_MAX_POS"
	.byte	0x1
	.uleb128 0xec
	.string	"F32_EPSILON ((TFloat32)1.192092896e-07)"
	.byte	0x1
	.uleb128 0xf0
	.string	"DECI5 100000"
	.byte	0x1
	.uleb128 0xf1
	.string	"DECI4 10000"
	.byte	0x1
	.uleb128 0xf2
	.string	"DECI3 1000"
	.byte	0x1
	.uleb128 0xf3
	.string	"DECI2 100"
	.byte	0x1
	.uleb128 0xf4
	.string	"DECI1 10"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfTypes.h.20.cf5369f68d95e97cba1e2dd8899ef2e7,comdat
.Ldebug_macro4:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x14
	.string	"PUBLIC_VAR "
	.byte	0x1
	.uleb128 0x1a
	.string	"EXPORT "
	.byte	0x1
	.uleb128 0x24
	.string	"member_fct static"
	.byte	0x1
	.uleb128 0x25
	.string	"member static"
	.byte	0x1
	.uleb128 0x28
	.string	"member_var static"
	.byte	0x1
	.uleb128 0x2b
	.string	"AVOID_WARRNING(param) if((param) != 0){ }"
	.byte	0x1
	.uleb128 0x2c
	.string	"AVOID_WARRNING_FLOAT(param) if((param) > 0){ param+=1; }"
	.byte	0x1
	.uleb128 0x2e
	.string	"ARRAY_SIZE(x) (sizeof(x) / sizeof(x[0]))"
	.byte	0x1
	.uleb128 0x9d
	.string	"TVoid void"
	.byte	0x2
	.uleb128 0xb5
	.string	"_STRINGIFY"
	.byte	0x1
	.uleb128 0xb6
	.string	"_STRINGIFY(x) #x"
	.byte	0x1
	.uleb128 0xb7
	.string	"_DEF_SYM(n,v) __asm(\".global       \" #n); __asm(\".set  \" #n \",\" _STRINGIFY(v)); __asm(\".type \" #n \",STT_OBJECT\")"
	.byte	0x1
	.uleb128 0xbd
	.string	"DEF_SYM(name,val) _DEF_SYM(name, val)"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfCoreLibTab.h.11.b5ab0fa7d3fcd416760eaf8e882a2b9a,comdat
.Ldebug_macro5:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREBLOTAB__ "
	.byte	0x1
	.uleb128 0x12
	.string	"CORE_OBJ_OFFSET 200"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfCoreBoardBasic.h.11.58fbf53e03b7fcbeb73e91844f6902c1,comdat
.Ldebug_macro6:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREBOARDBASIC__ "
	.byte	0x1
	.uleb128 0x195
	.string	"PIN_CFG 0xFFFF"
	.byte	0x1
	.uleb128 0x198
	.string	"CFG_NA 0xFF"
	.byte	0x1
	.uleb128 0x19a
	.string	"PINTHR_NA (U16_MAX)"
	.byte	0x1
	.uleb128 0x19c
	.string	"PINFB_NA (U8_MAX)"
	.byte	0x1
	.uleb128 0x19e
	.string	"PINPWM_NA (U16_MAX)"
	.byte	0x1
	.uleb128 0x19f
	.string	"PINPWM_DFLT (U16_MAX-1)"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfBoardCenTtc23xx.h.11.1261ee15b5d743330ac1b6c0ed76daae,comdat
.Ldebug_macro7:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBOARDCENTTC23XX__ "
	.byte	0x1
	.uleb128 0x13
	.string	"COMPILER_SWITCH_BSP_DIAGSTATE_MACHINE "
	.byte	0x1
	.uleb128 0x14
	.string	"COMPILER_SWITCH_FLASH_SETTING "
	.byte	0x1
	.uleb128 0x15
	.string	"COMPILER_SWITCH_WAKE_UP_PIN "
	.byte	0x1
	.uleb128 0x16
	.string	"COMPILER_SWITCH_WAKE_UP_CAN "
	.byte	0x1
	.uleb128 0x17
	.string	"COMPILER_SWITCH_SSP_VAR "
	.byte	0x1
	.uleb128 0x18
	.string	"COMPILER_SWITCH_EMERGENCY_STOP "
	.byte	0x1
	.uleb128 0x19
	.string	"COMPILER_SWITCH_FORCE_FEATURE "
	.byte	0x1
	.uleb128 0x1b
	.string	"COMPILER_SWITCH_FORCED_SHUTDOWN "
	.byte	0x1
	.uleb128 0x1f
	.string	"COMPILER_SWITCH_INIT_WATCHDOG "
	.byte	0x1
	.uleb128 0x21
	.string	"COMPILER_SWITCH_DB_LIST_64 "
	.byte	0x1
	.uleb128 0x22
	.string	"COMPILER_SWITCH_BLO_60_SIG_60 "
	.byte	0x1
	.uleb128 0x24
	.string	"COMPILER_SWITCH_LINBUS "
	.byte	0x1
	.uleb128 0x26
	.string	"COMPILER_SWITCH_ETHBUS "
	.byte	0x1
	.uleb128 0x2a
	.string	"COMPILER_SWITCH_SENT "
	.byte	0x1
	.uleb128 0x2c
	.string	"COMPILER_SWITCH_LFS_FEATURE "
	.byte	0x1
	.uleb128 0x30
	.string	"COMPILER_SWITCH_CANBUS "
	.byte	0x1
	.uleb128 0x31
	.string	"_CS_CANBUS_4_ "
	.byte	0x1
	.uleb128 0xb9
	.string	"FIRST_OUTPUT_PIN IDX_25"
	.byte	0x1
	.uleb128 0xba
	.string	"FIRST_MULTI_PIN IDX_25"
	.byte	0x1
	.uleb128 0x123
	.string	"PIN_SYS_K15_IDX (0)"
	.byte	0x1
	.uleb128 0x124
	.string	"PIN_SYS_WAKEUP_IDX (1)"
	.byte	0x1
	.uleb128 0x125
	.string	"PIN_SYS_SSW_A_IDX (2)"
	.byte	0x1
	.uleb128 0x126
	.string	"PIN_SYS_SSW_B_IDX (3)"
	.byte	0x1
	.uleb128 0x127
	.string	"PIN_SYS_S0_IDX (4)"
	.byte	0x1
	.uleb128 0x128
	.string	"PIN_SYS_S1_IDX (5)"
	.byte	0x1
	.uleb128 0x129
	.string	"PIN_SYS_S2_IDX (6)"
	.byte	0x1
	.uleb128 0x12a
	.string	"PIN_SYS_BAT_IDX (7)"
	.byte	0x1
	.uleb128 0x12b
	.string	"PIN_SYS_BAT_CPU_IDX (8)"
	.byte	0x1
	.uleb128 0x12c
	.string	"PIN_SYS_TEMP_IDX (9)"
	.byte	0x1
	.uleb128 0x12e
	.string	"SYSPIN_MAX 10"
	.byte	0x1
	.uleb128 0x131
	.string	"PIN_SYS_K15 (IDX_MAX+PIN_SYS_K15_IDX)"
	.byte	0x1
	.uleb128 0x132
	.string	"PIN_SYS_WAKEUP (IDX_MAX+PIN_SYS_WAKEUP_IDX)"
	.byte	0x1
	.uleb128 0x133
	.string	"PIN_SYS_SSW_A (IDX_MAX+PIN_SYS_SSW_A_IDX)"
	.byte	0x1
	.uleb128 0x134
	.string	"PIN_SYS_SSW_B (IDX_MAX+PIN_SYS_SSW_B_IDX)"
	.byte	0x1
	.uleb128 0x135
	.string	"PIN_SYS_S0 (IDX_MAX+PIN_SYS_S0_IDX)"
	.byte	0x1
	.uleb128 0x136
	.string	"PIN_SYS_S1 (IDX_MAX+PIN_SYS_S1_IDX)"
	.byte	0x1
	.uleb128 0x137
	.string	"PIN_SYS_S2 (IDX_MAX+PIN_SYS_S2_IDX)"
	.byte	0x1
	.uleb128 0x138
	.string	"PIN_SYS_BAT (IDX_MAX+PIN_SYS_BAT_IDX)"
	.byte	0x1
	.uleb128 0x139
	.string	"PIN_SYS_BAT_CPU (IDX_MAX+PIN_SYS_BAT_CPU_IDX)"
	.byte	0x1
	.uleb128 0x13a
	.string	"PIN_SYS_TEMP (IDX_MAX+PIN_SYS_TEMP_IDX)"
	.byte	0x1
	.uleb128 0x13c
	.string	"PIN_SYS_START PIN_SYS_K15"
	.byte	0x1
	.uleb128 0x13d
	.string	"PIN_SYS_END PIN_SYS_TEMP"
	.byte	0x1
	.uleb128 0x13f
	.string	"PIN_OVER_ALL (IDX_MAX + SYSPIN_MAX)"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfBoardCenTtc2xxxAll.h.71.ddd1f9786e93ba1081b62afb1d9123f5,comdat
.Ldebug_macro8:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x47
	.string	"PINTHR_DFLT (U16_MAX-1)"
	.byte	0x1
	.uleb128 0x4a
	.string	"PINTHR_VIN_THR_LO 2000"
	.byte	0x1
	.uleb128 0x4b
	.string	"PINTHR_VIN_THR_HI 3500"
	.byte	0x1
	.uleb128 0x4c
	.string	"PINTHR_CIN_THR_LO 5000"
	.byte	0x1
	.uleb128 0x4d
	.string	"PINTHR_CIN_THR_HI 15000"
	.byte	0x1
	.uleb128 0x4f
	.string	"PWM_FREQDFLT_VAL 200"
	.byte	0x1
	.uleb128 0x51
	.string	"ECU_PWM_DOU_MAX_DUTY 0xFFFF"
	.byte	0x1
	.uleb128 0x57
	.string	"PINPWM_4000 4000"
	.byte	0x1
	.uleb128 0x58
	.string	"PINPWM_2000 2000"
	.byte	0x1
	.uleb128 0x59
	.string	"PINPWM_1333 1333"
	.byte	0x1
	.uleb128 0x5a
	.string	"PINPWM_1000 1000"
	.byte	0x1
	.uleb128 0x5b
	.string	"PINPWM_800 800"
	.byte	0x1
	.uleb128 0x5c
	.string	"PINPWM_667 667"
	.byte	0x1
	.uleb128 0x5d
	.string	"PINPWM_571 571"
	.byte	0x1
	.uleb128 0x5e
	.string	"PINPWM_500 500"
	.byte	0x1
	.uleb128 0x5f
	.string	"PINPWM_444 444"
	.byte	0x1
	.uleb128 0x60
	.string	"PINPWM_400 400"
	.byte	0x1
	.uleb128 0x61
	.string	"PINPWM_364 364"
	.byte	0x1
	.uleb128 0x62
	.string	"PINPWM_333 333"
	.byte	0x1
	.uleb128 0x63
	.string	"PINPWM_307 307"
	.byte	0x1
	.uleb128 0x64
	.string	"PINPWM_286 286"
	.byte	0x1
	.uleb128 0x65
	.string	"PINPWM_267 267"
	.byte	0x1
	.uleb128 0x66
	.string	"PINPWM_250 250"
	.byte	0x1
	.uleb128 0x67
	.string	"PINPWM_235 235"
	.byte	0x1
	.uleb128 0x68
	.string	"PINPWM_222 222"
	.byte	0x1
	.uleb128 0x69
	.string	"PINPWM_210 210"
	.byte	0x1
	.uleb128 0x6a
	.string	"PINPWM_200 200"
	.byte	0x1
	.uleb128 0x6b
	.string	"PINPWM_182 182"
	.byte	0x1
	.uleb128 0x6c
	.string	"PINPWM_167 167"
	.byte	0x1
	.uleb128 0x6d
	.string	"PINPWM_152 152"
	.byte	0x1
	.uleb128 0x6e
	.string	"PINPWM_143 143"
	.byte	0x1
	.uleb128 0x6f
	.string	"PINPWM_133 133"
	.byte	0x1
	.uleb128 0x70
	.string	"PINPWM_125 125"
	.byte	0x1
	.uleb128 0x71
	.string	"PINPWM_118 118"
	.byte	0x1
	.uleb128 0x72
	.string	"PINPWM_111 111"
	.byte	0x1
	.uleb128 0x73
	.string	"PINPWM_105 105"
	.byte	0x1
	.uleb128 0x74
	.string	"PINPWM_100 100"
	.byte	0x1
	.uleb128 0x75
	.string	"PINPWM_91 91"
	.byte	0x1
	.uleb128 0x76
	.string	"PINPWM_83 83"
	.byte	0x1
	.uleb128 0x77
	.string	"PINPWM_77 77"
	.byte	0x1
	.uleb128 0x78
	.string	"PINPWM_71 71"
	.byte	0x1
	.uleb128 0x79
	.string	"PINPWM_67 67"
	.byte	0x1
	.uleb128 0x7a
	.string	"PINPWM_63 63"
	.byte	0x1
	.uleb128 0x7b
	.string	"PINPWM_59 59"
	.byte	0x1
	.uleb128 0x7c
	.string	"PINPWM_56 56"
	.byte	0x1
	.uleb128 0x7d
	.string	"PINPWM_53 53"
	.byte	0x1
	.uleb128 0x7e
	.string	"PINPWM_50 50"
	.byte	0x1
	.uleb128 0x218
	.string	"DIAG_SAFESTATE_APP_TRIGGERED 0x1U"
	.byte	0x1
	.uleb128 0x219
	.string	"DIAG_SAFESTATE_PIN_TRIGGERED 0x2U"
	.byte	0x1
	.uleb128 0x21b
	.string	"ECU_USR_SAFESTATE ( TT_STATUS_SEVERITY_FATAL | TT_STATUS_SCOPE_OFFS_ECU_USR | DIAG_SAFESTATE_APP_TRIGGERED )"
	.byte	0x1
	.uleb128 0x21d
	.string	"ECU_PIN_SAFESTATE ( TT_STATUS_SEVERITY_FATAL | TT_STATUS_SCOPE_OFFS_ECU_USR | DIAG_SAFESTATE_PIN_TRIGGERED )"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfCoreVer.h.19.1d5e6f7167f59e05c35a1df4a94790ac,comdat
.Ldebug_macro9:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x13
	.string	"VERVEHI_STR_8 ( 8+1)"
	.byte	0x1
	.uleb128 0x14
	.string	"VERINFO_STR_16 (16+1)"
	.byte	0x1
	.uleb128 0x15
	.string	"VERINFO_STR_32 (32+1)"
	.byte	0x1
	.uleb128 0x16
	.string	"VEREXTE_STR_16 (16+1)"
	.byte	0x1
	.uleb128 0x17
	.string	"VERDATE_STR_16 (16+1)"
	.byte	0x1
	.uleb128 0x18
	.string	"VERTIME_STR_16 (16+1)"
	.byte	0x1
	.uleb128 0x1a
	.string	"VER_EXT_REC_MAX 82"
	.byte	0x1
	.uleb128 0x1b
	.string	"VER_NA 0xFF"
	.byte	0x1
	.uleb128 0x1d
	.string	"VER_DIGIT_DONTCARE_U8 0xFF"
	.byte	0x1
	.uleb128 0x1e
	.string	"VER_DIGIT_DONTCARE_U16 0xFFFF"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfCoreEcu.h.11.d44ce4f716bbb3bd8d65a65c8b82aa3e,comdat
.Ldebug_macro10:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREECU__ "
	.byte	0x1
	.uleb128 0x13
	.string	"VAL_NA 0xFF"
	.byte	0x1
	.uleb128 0x14
	.string	"ECU_FEATURE_STR_LEN (16+1)"
	.byte	0x1
	.uleb128 0x16
	.string	"ECU_NA 0xFF"
	.byte	0x1
	.uleb128 0x19
	.string	"PIN_GET_IMMEDIATE 0"
	.byte	0x1
	.uleb128 0x1a
	.string	"PIN_GET_CYCLIC 1"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfCorePinTtc2xxx.h.11.0f19c90f4b637749a61345647ee1e1ab,comdat
.Ldebug_macro11:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREPINTTC2XXX_H__ "
	.byte	0x1
	.uleb128 0xb4
	.string	"ADC_SYS_START ADC_SYS_UB_ECU_MAX"
	.byte	0x1
	.uleb128 0xb5
	.string	"DAC_SYS_START DAC_SYS_K15"
	.byte	0x1
	.uleb128 0xc6
	.string	"PINSTA_BSP_OFFSET 0x80"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfBasEleErrCfg.h.10.a14eb878e23b198d1f405443aad6b568,comdat
.Ldebug_macro12:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xa
	.string	"__ITFBASERRCFG__ "
	.byte	0x1
	.uleb128 0xf
	.string	"LIST_ERR_ROW_MAX 32"
	.byte	0x1
	.uleb128 0x10
	.string	"LIST_DEV_ROW_MAX 32"
	.byte	0x1
	.uleb128 0x11
	.string	"LIST_EVE_ROW_MAX 32"
	.byte	0x1
	.uleb128 0x1e
	.string	"ACC_ALL_NO 0x0000"
	.byte	0x1
	.uleb128 0x1f
	.string	"ACC_ALL_RD 0x5555"
	.byte	0x1
	.uleb128 0x20
	.string	"ACC_ALL_CL1 0xAAAA"
	.byte	0x1
	.uleb128 0x21
	.string	"ACC_ALL_CL2 0xFFFF"
	.byte	0x1
	.uleb128 0x23
	.string	"ACC_OEMNO_ENGRD 0x0004"
	.byte	0x1
	.uleb128 0x24
	.string	"ACC_OEMRD_ENGCL1 0x0048"
	.byte	0x1
	.uleb128 0x25
	.string	"ACC_OEMCL1_ENGCL2 0x008C"
	.byte	0x1
	.uleb128 0x26
	.string	"ACC_OEMCL2_ENGNO 0x00C0"
	.byte	0x1
	.uleb128 0x9d
	.string	"ERR_CNT_DFLT 0xFF"
	.byte	0x1
	.uleb128 0xa0
	.string	"RM_NONE 0xFF"
	.byte	0x1
	.uleb128 0xa1
	.string	"SC_NONE 0xFF"
	.byte	0x1
	.uleb128 0xa2
	.string	"RC_NONE 0xFF"
	.byte	0x1
	.uleb128 0xa3
	.string	"EG_NONE 0xFF"
	.byte	0x1
	.uleb128 0xa4
	.string	"INF_NONE 0xFF"
	.byte	0x1
	.uleb128 0xa5
	.string	"DIS_NONE 0xFF"
	.byte	0x1
	.uleb128 0xa6
	.string	"FMI_NONE 0xFF"
	.byte	0x1
	.uleb128 0xa7
	.string	"FMIEX_NONE 0xFF"
	.byte	0x1
	.uleb128 0xa9
	.string	"ERR_RM_UPDATE 0x01"
	.byte	0x1
	.uleb128 0xaa
	.string	"ERR_SC_UPDATE 0x02"
	.byte	0x1
	.uleb128 0xab
	.string	"ERR_RC_UPDATE 0x04"
	.byte	0x1
	.uleb128 0xac
	.string	"ERR_EX_UPDATE 0x08"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfCoreApp.h.29.b63d36803833bf28ad6be196de65c92e,comdat
.Ldebug_macro13:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x1d
	.string	"SAF_QM 0"
	.byte	0x1
	.uleb128 0x1e
	.string	"SAF_PLA 1"
	.byte	0x1
	.uleb128 0x1f
	.string	"SAF_PLB 2"
	.byte	0x1
	.uleb128 0x20
	.string	"SAF_PLC 3"
	.byte	0x1
	.uleb128 0x21
	.string	"SAF_PLD 4"
	.byte	0x1
	.uleb128 0x24
	.string	"ALL_BITS_8 0xFF"
	.byte	0x1
	.uleb128 0x25
	.string	"ALL_BITS_16 0xFFFF"
	.byte	0x1
	.uleb128 0x26
	.string	"ALL_BITS_32 0xFFFFFFFF"
	.byte	0x1
	.uleb128 0x27
	.string	"ALL_BITS_64 0xFFFFFFFFFFFFFFFF"
	.byte	0x1
	.uleb128 0x2a
	.string	"APP_NAME_STR_LEN (32+1)"
	.byte	0x1
	.uleb128 0x2b
	.string	"APP_DATE_STR_16 (16+1)"
	.byte	0x1
	.uleb128 0x2c
	.string	"APP_TIME_STR_16 (16+1)"
	.byte	0x1
	.uleb128 0x30
	.string	"PIN_SET_IMMEDIATE 0"
	.byte	0x1
	.uleb128 0x31
	.string	"PIN_SET_COLLECT 1"
	.byte	0x1
	.uleb128 0x34
	.string	"APP_ID_NA -1"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfCore.h.28.e72cd6f21b6b017732abf3e59cfdc330,comdat
.Ldebug_macro14:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x1c
	.string	"CORE_RCV_MSG_MAX 16"
	.byte	0x1
	.uleb128 0x1e
	.string	"ADC_KELVIN_OFFSET 273"
	.byte	0x1
	.uleb128 0x20
	.string	"OBJ_TYP_NAME_STR_LEN (32+1)"
	.byte	0x1
	.uleb128 0x21
	.string	"OBJ_NAME_STR_LEN (32+1)"
	.byte	0x1
	.uleb128 0x22
	.string	"BLO_NAME_STR_LEN (32+1)"
	.byte	0x1
	.uleb128 0x23
	.string	"SIG_NAME_STR_LEN (32+1)"
	.byte	0x1
	.uleb128 0x24
	.string	"PTC_NAME_STR_LEN (32+1)"
	.byte	0x1
	.uleb128 0x26
	.string	"PIN_UNDEF 0"
	.byte	0x1
	.uleb128 0x28
	.string	"BSP_DIAG_MEM_REC_MAX 6"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfCoreLib.h.18.9a572bf147fd9c041cc3ad6adf05f077,comdat
.Ldebug_macro15:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x12
	.string	"NO_BLOCK_ENUMTYPE_NUM ((TUint16) 0xFFFF)"
	.byte	0x1
	.uleb128 0x13
	.string	"NO_SIGNAL_ENUMTYPE_NUM ((TUint16) 0xFFFF)"
	.byte	0x1
	.uleb128 0x18
	.string	"BLO_INFO_CUST_MAX 60"
	.byte	0x1
	.uleb128 0x19
	.string	"SIG_INFO_CUST_MAX 60"
	.byte	0x1
	.uleb128 0x1f
	.string	"PTC_INFO_CUST_MAX 6"
	.byte	0x1
	.uleb128 0x20
	.string	"PTC_INFO_CUST_INSTANCE_MAX 12"
	.byte	0x1
	.uleb128 0x28
	.string	"BLOCAN_INFO_CUST_MAX 8"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfCoreDb.h.11.d102305007e6d25305e583722776387e,comdat
.Ldebug_macro16:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREDB__ "
	.byte	0x1
	.uleb128 0x14
	.string	"DB_STAMP 0xA05A"
	.byte	0x1
	.uleb128 0x16
	.string	"DB_NAME_STR_LEN (32+1)"
	.byte	0x1
	.uleb128 0x18
	.string	"DB_EXT_LIST_FLA 250"
	.byte	0x1
	.uleb128 0x1a
	.string	"DB_COMID_UNDEF 0xFFFF"
	.byte	0x1
	.uleb128 0x80
	.string	"DB_LIST_MAX 64"
	.byte	0x1
	.uleb128 0x8b
	.string	"DB_SINGLE 0"
	.byte	0x1
	.uleb128 0x8c
	.string	"DB_DOUBLE 1"
	.byte	0x1
	.uleb128 0x8f
	.string	"DB_FCT 0"
	.byte	0x1
	.uleb128 0x90
	.string	"DB_VAR 1"
	.byte	0x1
	.uleb128 0x92
	.string	"DB_ARR_MF 0x20"
	.byte	0x1
	.uleb128 0x93
	.string	"DB_ARR_SMF 0x40"
	.byte	0x1
	.uleb128 0x94
	.string	"DB_ARR_MR 0x60"
	.byte	0x1
	.uleb128 0x95
	.string	"DB_ARR_SMR 0x80"
	.byte	0x1
	.uleb128 0x99
	.string	"DB_ADR_NA U16_MAX"
	.byte	0x1
	.uleb128 0xa8
	.string	"DFLT_SET_FALSE 0"
	.byte	0x1
	.uleb128 0x13f
	.string	"DB_LINK_NA 0xFF"
	.byte	0x1
	.uleb128 0x140
	.string	"VAR_NA 0"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfCoreCanSigRec.h.72.231884eea86759f878bc3b64af8cfd85,comdat
.Ldebug_macro17:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x48
	.string	"CSR_STAMP 0xA06A"
	.byte	0x1
	.uleb128 0x49
	.string	"CANREC_NAME_STR_LEN (32+1)"
	.byte	0x1
	.uleb128 0x4a
	.string	"CANREC_SPECIAL_DIM 4"
	.byte	0x1
	.uleb128 0x4c
	.string	"CRCMUX_START 5000"
	.byte	0x1
	.uleb128 0x4d
	.string	"REC_NO_2APP_OPFFSET 10000"
	.byte	0x1
	.uleb128 0x4e
	.string	"CRCMUX_START_2APP (REC_NO_2APP_OPFFSET + CRCMUX_START)"
	.byte	0x1
	.uleb128 0x55
	.string	"CRCMUX_NONE U16_MAX"
	.byte	0x1
	.uleb128 0x56
	.string	"CRCMUX_UNDEF I16_MAX"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.App_DefEnu.h.16.47fedda58011f2f0b49d2f956bc13d8e,comdat
.Ldebug_macro18:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x10
	.string	"__APP_DEFENU_H__ "
	.byte	0x1
	.uleb128 0x16
	.string	"GU32_PARAM_DATASET_ID ((TUint32) 51)"
	.byte	0x1
	.uleb128 0x2e
	.string	"EEENUM01_TYPE TINT16"
	.byte	0x1
	.uleb128 0x2f
	.string	"EEENUM02_TYPE TUINT16"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.App_ErrBitPos.h.16.f0dad9259b8cc5242b2fcd868591f0e5,comdat
.Ldebug_macro19:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x10
	.string	"__APP_ERRBITPOS_H__ "
	.byte	0x1
	.uleb128 0x13
	.string	"DM_APP01_DST_MISSING 0"
	.byte	0x1
	.uleb128 0x15
	.string	"DM_APP02_DST_MISSING 0"
	.byte	0x1
	.uleb128 0x17
	.string	"DM_APP02_DST_SYNC_TIMEOUT 0"
	.byte	0x1
	.uleb128 0x19
	.string	"DM_APP01_TRAP_DETECTED 0"
	.byte	0x1
	.uleb128 0x1b
	.string	"DM_BRBL_INVALID 0"
	.byte	0x1
	.uleb128 0x1f
	.string	"DM_APP01_DST_READ 1"
	.byte	0x1
	.uleb128 0x21
	.string	"DM_APP02_DST_READ 1"
	.byte	0x1
	.uleb128 0x23
	.string	"DM_APP02_DST_SYNC_INVALID 1"
	.byte	0x1
	.uleb128 0x25
	.string	"DM_APP02_TRAP_DETECTED 1"
	.byte	0x1
	.uleb128 0x27
	.string	"DM_BRBL_UDS_NOT_READY 1"
	.byte	0x1
	.uleb128 0x2b
	.string	"DM_APP01_DST_CRC 2"
	.byte	0x1
	.uleb128 0x2d
	.string	"DM_APP02_DST_CRC 2"
	.byte	0x1
	.uleb128 0x2f
	.string	"DM_APP02_DST_SYNC_VERSION 2"
	.byte	0x1
	.uleb128 0x31
	.string	"DM_ERR_02 2"
	.byte	0x1
	.uleb128 0x33
	.string	"DM_BRBL_UDS_CONFIG 2"
	.byte	0x1
	.uleb128 0x37
	.string	"DM_APP01_DST_COMPAT 3"
	.byte	0x1
	.uleb128 0x39
	.string	"DM_APP02_DST_COMPAT 3"
	.byte	0x1
	.uleb128 0x3b
	.string	"DM_ERR_03 3"
	.byte	0x1
	.uleb128 0x41
	.string	"DM_APP01_DST_RANGE 4"
	.byte	0x1
	.uleb128 0x43
	.string	"DM_APP02_DST_RANGE 4"
	.byte	0x1
	.uleb128 0x45
	.string	"DM_ERR_04 4"
	.byte	0x1
	.uleb128 0x4b
	.string	"DM_APP01_DST_STORE 5"
	.byte	0x1
	.uleb128 0x4d
	.string	"DM_APP02_DST_STORE 5"
	.byte	0x1
	.uleb128 0x4f
	.string	"DM_ERR_05 5"
	.byte	0x1
	.uleb128 0x55
	.string	"DM_ERR_06 6"
	.byte	0x1
	.uleb128 0x5d
	.string	"DM_ERR_07 7"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfBloSil.h.20.a331f57c333bbaa5530b6b4850450099,comdat
.Ldebug_macro20:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x14
	.string	"DIAG_NO_FAULT 0xFF"
	.byte	0x1
	.uleb128 0x78
	.string	"SIL_TYPE_ERRLIST SIL_TYPE_APP_ERR"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfBloCBus.h.11.9e2dbb93b7493597ee22e3a1596fe4b9,comdat
.Ldebug_macro21:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBLOCBUS__ "
	.byte	0x1
	.uleb128 0x1c
	.string	"CBUS_BUF_HW_RCV_MAX_CFG 8U"
	.byte	0x1
	.uleb128 0x1d
	.string	"CBUS_BUF_HW_RCV_MAX 2U"
	.byte	0x1
	.uleb128 0x1e
	.string	"CBUS_BUF_HW_SND_MAX_CFG 6U"
	.byte	0x1
	.uleb128 0x1f
	.string	"CBUS_BUF_HW_SND_MAX 5U"
	.byte	0x1
	.uleb128 0x27
	.string	"CBUSX_HWBUF_MAX (((TUint8)CAN_BUS_MAX)*(CBUS_BUF_HW_RCV_MAX+CBUS_BUF_HW_SND_MAX))"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfBloCBuf.h.11.f760cee1cf1f9a447301cf10d4aea7b0,comdat
.Ldebug_macro22:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBLOCBUF__ "
	.byte	0x1
	.uleb128 0x20
	.string	"BUF_SW_RCV_MAX 16"
	.byte	0x1
	.uleb128 0x21
	.string	"BUF_SW_SND_MAX 16"
	.byte	0x1
	.uleb128 0x25
	.string	"SWBUF_NA 0xFF"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfBloCRcv.h.11.09779d6909a2f5de1900cf81b65bdeeb,comdat
.Ldebug_macro23:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBLOCRCV__ "
	.byte	0x1
	.uleb128 0x27
	.string	"RCV_MASK_NA 0x1FFFFFFF"
	.byte	0x1
	.uleb128 0x28
	.string	"RCV_MASK_PGN 0x3FFFF00"
	.byte	0x1
	.uleb128 0x29
	.string	"RCV_MASK_PGN_SA 0x3FFFFFF"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfCoreLin.h.95.78be613af5b7b7ecdbbbd8c06926a0c7,comdat
.Ldebug_macro24:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x5f
	.string	"__ITFCORELIN__ "
	.byte	0x1
	.uleb128 0xed
	.string	"LIN_ID_MAX 63U"
	.byte	0x1
	.uleb128 0xf0
	.string	"LIN_DATA_LENGTH_MIN 1U"
	.byte	0x1
	.uleb128 0xf1
	.string	"LIN_DATA_LENGTH_MAX 8U"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfBasMath.h.11.2daa29159bbf752a90b5796f3cdccea0,comdat
.Ldebug_macro25:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBASMATH__ "
	.byte	0x1
	.uleb128 0x10
	.string	"CRC_VALUE_IMPOSSIBLE 0"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfBasOut.h.11.d7aa328f72c33fa0ca13b7aa667cc352,comdat
.Ldebug_macro26:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBASOUT__ "
	.byte	0x1
	.uleb128 0x11
	.string	"DEBUG_STR_LEN (64+1)"
	.byte	0x1
	.uleb128 0x18
	.string	"ERR_NA 0"
	.byte	0x1
	.uleb128 0x19
	.string	"ERR_DFLT 1"
	.byte	0x1
	.uleb128 0x1b
	.string	"WAR_NA 0"
	.byte	0x1
	.uleb128 0x1c
	.string	"WAR_DFLT 1"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfSigFloatMath.h.87.449e82e883ad31d6d7ab974d76c41fc4,comdat
.Ldebug_macro27:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x57
	.string	"__ITFSIGFLOATMATH__ "
	.byte	0x1
	.uleb128 0x65
	.string	"COMPILER_SWITCH_FLOAT_FULL_ACCESS "
	.byte	0x1
	.uleb128 0x68
	.string	"F32_ZERO 0.0f"
	.byte	0x1
	.uleb128 0x69
	.string	"F64_ZERO 0.0"
	.byte	0x1
	.uleb128 0x6a
	.string	"F32_ONE 1.0f"
	.byte	0x1
	.uleb128 0x6b
	.string	"F64_ONE 1.0"
	.byte	0x1
	.uleb128 0x6d
	.string	"PID_PRO_GAIN 0"
	.byte	0x1
	.uleb128 0x6e
	.string	"PID_INT_GAIN 1"
	.byte	0x1
	.uleb128 0x6f
	.string	"PID_DER_GAIN 2"
	.byte	0x1
	.uleb128 0x70
	.string	"PID_GAIN_CNT 3"
	.byte	0x1
	.uleb128 0x72
	.string	"PID_INT_STATE 0"
	.byte	0x1
	.uleb128 0x73
	.string	"PID_DER_STATE 1"
	.byte	0x1
	.uleb128 0x74
	.string	"PID_STATE_CNT 2"
	.byte	0x1
	.uleb128 0x76
	.string	"HIGH_PASS_STATE_IN 0"
	.byte	0x1
	.uleb128 0x77
	.string	"HIGH_PASS_STATE_OUT 1"
	.byte	0x1
	.uleb128 0x78
	.string	"HIGH_PASS_STATE_CNT 2"
	.byte	0x1
	.uleb128 0x7a
	.string	"F32_PI 3.14159265358979323846f"
	.byte	0x1
	.uleb128 0x7b
	.string	"F64_PI 3.14159265358979323846"
	.byte	0x1
	.uleb128 0x7d
	.string	"F32_DECIP1 10.0f"
	.byte	0x1
	.uleb128 0x7e
	.string	"F32_DECIP2 100.0f"
	.byte	0x1
	.uleb128 0x7f
	.string	"F32_DECIP3 1000.0f"
	.byte	0x1
	.uleb128 0x80
	.string	"F32_DECIP4 10000.0f"
	.byte	0x1
	.uleb128 0x81
	.string	"F32_DECIP5 100000.0f"
	.byte	0x1
	.uleb128 0x82
	.string	"F32_DECIP6 1000000.0f"
	.byte	0x1
	.uleb128 0x83
	.string	"F32_DECIP7 10000000.0f"
	.byte	0x1
	.uleb128 0x84
	.string	"F32_DECIP8 100000000.0f"
	.byte	0x1
	.uleb128 0x85
	.string	"F32_DECIP9 1000000000.0f"
	.byte	0x1
	.uleb128 0x87
	.string	"F32_DECIN1 0.1f"
	.byte	0x1
	.uleb128 0x88
	.string	"F32_DECIN2 0.01f"
	.byte	0x1
	.uleb128 0x89
	.string	"F32_DECIN3 0.001f"
	.byte	0x1
	.uleb128 0x8a
	.string	"F32_DECIN4 0.0001f"
	.byte	0x1
	.uleb128 0x8b
	.string	"F32_DECIN5 0.00001f"
	.byte	0x1
	.uleb128 0x8c
	.string	"F32_DECIN6 0.000001f"
	.byte	0x1
	.uleb128 0x8d
	.string	"F32_DECIN7 0.0000001f"
	.byte	0x1
	.uleb128 0x8e
	.string	"F32_DECIN8 0.00000001f"
	.byte	0x1
	.uleb128 0x8f
	.string	"F32_DECIN9 0.000000001f"
	.byte	0x1
	.uleb128 0x91
	.string	"F64_DECIP1 10.0"
	.byte	0x1
	.uleb128 0x92
	.string	"F64_DECIP2 100.0"
	.byte	0x1
	.uleb128 0x93
	.string	"F64_DECIP3 1000.0"
	.byte	0x1
	.uleb128 0x94
	.string	"F64_DECIP4 10000.0"
	.byte	0x1
	.uleb128 0x95
	.string	"F64_DECIP5 100000.0"
	.byte	0x1
	.uleb128 0x96
	.string	"F64_DECIP6 1000000.0"
	.byte	0x1
	.uleb128 0x97
	.string	"F64_DECIP7 10000000.0"
	.byte	0x1
	.uleb128 0x98
	.string	"F64_DECIP8 100000000.0"
	.byte	0x1
	.uleb128 0x99
	.string	"F64_DECIP9 1000000000.0"
	.byte	0x1
	.uleb128 0x9b
	.string	"F64_DECIN1 0.1"
	.byte	0x1
	.uleb128 0x9c
	.string	"F64_DECIN2 0.01"
	.byte	0x1
	.uleb128 0x9d
	.string	"F64_DECIN3 0.001"
	.byte	0x1
	.uleb128 0x9e
	.string	"F64_DECIN4 0.0001"
	.byte	0x1
	.uleb128 0x9f
	.string	"F64_DECIN5 0.00001"
	.byte	0x1
	.uleb128 0xa0
	.string	"F64_DECIN6 0.000001"
	.byte	0x1
	.uleb128 0xa1
	.string	"F64_DECIN7 0.0000001"
	.byte	0x1
	.uleb128 0xa2
	.string	"F64_DECIN8 0.00000001"
	.byte	0x1
	.uleb128 0xa3
	.string	"F64_DECIN9 0.000000001"
	.byte	0x1
	.uleb128 0xa8
	.string	"U8_F32_POLY_MAX 10"
	.byte	0x1
	.uleb128 0xad
	.string	"U8_F64_POLY_MAX 20"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfSigInAnaDbl.h.89.c595caec12b5de653b01b2353a1113a6,comdat
.Ldebug_macro28:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x59
	.string	"_ITFSIGINANADBL_H "
	.byte	0x1
	.uleb128 0x61
	.string	"SIGINANADBL_SIZE_3 3"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfBasEleTimer.h.11.542ec3b9dd9e8485ad6ebedc6bf35ba1,comdat
.Ldebug_macro29:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBASTIMER__ "
	.byte	0x1
	.uleb128 0x12
	.string	"CTRL_MAX_DT 500"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfPtcDmx.h.32.8ff4782da06c885a4db3a6ab89411dac,comdat
.Ldebug_macro30:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x20
	.string	"__ITFPTCDMX__ "
	.byte	0x1
	.uleb128 0x28
	.string	"DM_PTC_DMX_OVERFLOW 0"
	.byte	0x1
	.uleb128 0x29
	.string	"DM_PTC_DMX_FAULT_MAX 1"
	.byte	0x1
	.uleb128 0x2b
	.string	"DM_PTC_DMX_SPN_MAP_MEMBER 10"
	.byte	0x1
	.uleb128 0x2f
	.string	"DMX_PGN_ACL 0x00EE00"
	.byte	0x1
	.uleb128 0x30
	.string	"DMX_PGN_SOFT 0x00FEDA"
	.byte	0x1
	.uleb128 0x31
	.string	"DMX_PGN_ECUID 0x00FDC5"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfPtcUds.h.52.c06c048f83dd5b9f63d65cc15f1dbbe5,comdat
.Ldebug_macro31:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x34
	.string	"__ITFPTCUDS__ "
	.byte	0x1
	.uleb128 0x3b
	.string	"DM_PTC_UDS_OVERFLOW 0"
	.byte	0x1
	.uleb128 0x3c
	.string	"DM_PTC_UDS_FAULT_MAX 1"
	.byte	0x1
	.uleb128 0x3f
	.string	"UDS_ACCESS_MAPPING_TABLE_LEN 8"
	.byte	0
.section .debug_line,"",@progbits
.Ldebug_line0:
.section .debug_str,"",@progbits
.LASF0:
	.string	"atErrFea"
	.extern	gPtc_tUdsPtcUdsCfg,STT_OBJECT,112
	.extern	boPtcUdsVersionCheck,STT_FUNC,0
	.extern	cptPtcUdsVersionsInfo,STT_FUNC,0
	.extern	boPtcUdsSndHwBuf,STT_FUNC,0
	.extern	boPtcUdsRcvHwBuf,STT_FUNC,0
	.extern	vPtcUdsAppCall,STT_FUNC,0
	.extern	eCorePtcRegistry,STT_FUNC,0
	.extern	gPtc_tDmxPtcDmxCfg,STT_OBJECT,164
	.extern	boPtcDmxVersionCheck,STT_FUNC,0
	.extern	cptPtcDmxVersionsInfo,STT_FUNC,0
	.extern	boPtcDmxSndHwBuf,STT_FUNC,0
	.extern	boPtcDmxRcvHwBuf,STT_FUNC,0
	.extern	vPtcDmxAppCall,STT_FUNC,0
	.extern	boSigTriggerVersionCheck,STT_FUNC,0
	.extern	cptSigTriggerVersionsInfo,STT_FUNC,0
	.extern	boSigSwiDblVersionCheck,STT_FUNC,0
	.extern	cptSigSwiDblVersionsInfo,STT_FUNC,0
	.extern	boSigSwdVersionCheck,STT_FUNC,0
	.extern	cptSigSwdVersionsInfo,STT_FUNC,0
	.extern	boSigRampVersionCheck,STT_FUNC,0
	.extern	cptSigRampVersionsInfo,STT_FUNC,0
	.extern	boSigPt1VersionCheck,STT_FUNC,0
	.extern	cptSigPt1VersionsInfo,STT_FUNC,0
	.extern	boSigPidVersionCheck,STT_FUNC,0
	.extern	cptSigPidVersionsInfo,STT_FUNC,0
	.extern	boSigPdt1VersionCheck,STT_FUNC,0
	.extern	cptSigPdt1VersionsInfo,STT_FUNC,0
	.extern	boSigLutdVersionCheck,STT_FUNC,0
	.extern	cptSigLutdVersionsInfo,STT_FUNC,0
	.extern	boSigLutVersionCheck,STT_FUNC,0
	.extern	cptSigLutVersionsInfo,STT_FUNC,0
	.extern	boSigInAnaDblVersionCheck,STT_FUNC,0
	.extern	cptSigInAnaDblVersionsInfo,STT_FUNC,0
	.extern	boSigIVersionCheck,STT_FUNC,0
	.extern	cptSigIVersionsInfo,STT_FUNC,0
	.extern	boSigFloatMathVersionCheck,STT_FUNC,0
	.extern	cptSigFloatMathVersionsInfo,STT_FUNC,0
	.extern	boSigDelayVersionCheck,STT_FUNC,0
	.extern	cptSigDelayVersionsInfo,STT_FUNC,0
	.extern	boSigDeadTimVersionCheck,STT_FUNC,0
	.extern	cptSigDeadTimVersionsInfo,STT_FUNC,0
	.extern	eCoreSigRegistry,STT_FUNC,0
	.extern	boSigDboVersionCheck,STT_FUNC,0
	.extern	cptSigDboVersionsInfo,STT_FUNC,0
	.ident	"GCC: (HighTec Release HDP-v4.9.4.1-11fcedf) 4.9.4 build on 2020-09-01"
