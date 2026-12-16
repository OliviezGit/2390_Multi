	.file	"AppCode.c"
.section .text,"ax",@progbits
.Ltext0:
.section .rodata.a1,"a",@progbits
.LC2:
	.string	"AppCode.c vAppTestStart entered\n"
.section .text.vAppTestStart,"ax",@progbits
	.align 1
	.global	vAppTestStart
	.type	vAppTestStart, @function
vAppTestStart:
.LFB0:
	.file 1 "src/apps/App01/AppCode.c"
	.loc 1 48 0
	mov.aa	%a14, %SP
.LCFI0:
	.loc 1 51 0
	movh.a	%a15, hi:gDb_tRamGeneralApp1_1
	lea	%a15, [%a15] lo:gDb_tRamGeneralApp1_1
	ld.bu	%d15, [%a15] 60
	add	%d15, 1
	st.b	[%a15] 60, %d15
	.loc 1 53 0
	movh.a	%a4, hi:.LC2
	lea	%a4, [%a4] lo:.LC2
	call	vPrint
.LVL0:
	ret
.LFE0:
	.size	vAppTestStart, .-vAppTestStart
.section .rodata.a1,"a",@progbits
.LC3:
	.string	"AppCode.c vAppFixInit entered\n"
.section .text.vAppFixInit,"ax",@progbits
	.align 1
	.global	vAppFixInit
	.type	vAppFixInit, @function
vAppFixInit:
.LFB1:
	.loc 1 76 0
	mov.aa	%a14, %SP
.LCFI1:
	.loc 1 89 0
	movh.a	%a15, hi:gDb_tRamGeneralApp1_1
	lea	%a15, [%a15] lo:gDb_tRamGeneralApp1_1
	ld.bu	%d15, [%a15] 61
	add	%d15, 1
	st.b	[%a15] 61, %d15
	.loc 1 91 0
	movh.a	%a4, hi:.LC3
	lea	%a4, [%a4] lo:.LC3
	call	vPrint
.LVL1:
	ret
.LFE1:
	.size	vAppFixInit, .-vAppFixInit
.section .rodata.a1,"a",@progbits
.LC4:
	.string	"AppCode.c vAppSafetyInit entered\n"
.section .text.vAppSafetyInit,"ax",@progbits
	.align 1
	.global	vAppSafetyInit
	.type	vAppSafetyInit, @function
vAppSafetyInit:
.LFB2:
	.loc 1 101 0
	mov.aa	%a14, %SP
.LCFI2:
	.loc 1 103 0
	movh.a	%a15, hi:gDb_tRamGeneralApp1_1
	lea	%a15, [%a15] lo:gDb_tRamGeneralApp1_1
	ld.bu	%d15, [%a15] 62
	add	%d15, 1
	st.b	[%a15] 62, %d15
	.loc 1 105 0
	movh.a	%a4, hi:.LC4
	lea	%a4, [%a4] lo:.LC4
	call	vPrint
.LVL2:
	ret
.LFE2:
	.size	vAppSafetyInit, .-vAppSafetyInit
.section .rodata.a1,"a",@progbits
.LC5:
	.string	"AppCode.c eAppPreStart entered\n"
.section .text.eAppPreStart,"ax",@progbits
	.align 1
	.global	eAppPreStart
	.type	eAppPreStart, @function
eAppPreStart:
.LFB3:
	.loc 1 116 0
	mov.aa	%a14, %SP
.LCFI3:
	.loc 1 128 0
	movh.a	%a15, hi:gDb_tRamGeneralApp1_1
	lea	%a15, [%a15] lo:gDb_tRamGeneralApp1_1
	ld.bu	%d15, [%a15] 63
	add	%d15, 1
	st.b	[%a15] 63, %d15
	.loc 1 130 0
	movh.a	%a4, hi:.LC5
	lea	%a4, [%a4] lo:.LC5
	call	vPrint
.LVL3:
	.loc 1 132 0
	call	vDatasetAppTrapCheck
.LVL4:
	.loc 1 134 0
	mov	%d2, 0
	ret
.LFE3:
	.size	eAppPreStart, .-eAppPreStart
.section .rodata.a1,"a",@progbits
.LC6:
	.string	"AppCode.c eAppStartUp entered\n"
.section .text.eAppStartUp,"ax",@progbits
	.align 1
	.global	eAppStartUp
	.type	eAppStartUp, @function
eAppStartUp:
.LFB4:
	.loc 1 144 0
	mov.aa	%a14, %SP
.LCFI4:
	.loc 1 146 0
	movh.a	%a15, hi:gDb_tRamGeneralApp1_1
	lea	%a15, [%a15] lo:gDb_tRamGeneralApp1_1
	ld.bu	%d15, [%a15] 64
	add	%d15, 1
	st.b	[%a15] 64, %d15
	.loc 1 148 0
	movh.a	%a4, hi:.LC6
	lea	%a4, [%a4] lo:.LC6
	call	vPrint
.LVL5:
	.loc 1 149 0
	call	eDatasetAppStartUp
.LVL6:
	.loc 1 150 0
	ret
.LFE4:
	.size	eAppStartUp, .-eAppStartUp
.section .rodata.a1,"a",@progbits
.LC7:
	.string	"AppCode.c vSetAppVersion entered\n"
.LC8:
	.string	"0123456789"
.section .rodata.a2,"a",@progbits
	.align 1
.LC0:
	.byte	0
	.byte	0
	.byte	0
	.zero	1
	.short	1
	.string	"2023/05/15"
	.zero	6
	.string	"00:00"
	.zero	11
	.align 1
.LC1:
	.string	"0000"
	.zero	12
	.string	"0000"
	.zero	12
	.string	"0000"
	.zero	12
	.string	"0000"
	.zero	12
.section .text.vSetAppVersion,"ax",@progbits
	.align 1
	.global	vSetAppVersion
	.type	vSetAppVersion, @function
vSetAppVersion:
.LFB5:
	.loc 1 157 0
	mov.aa	%a14, %SP
.LCFI5:
	sub.a	%SP, 112
	.loc 1 159 0
	movh.a	%a15, hi:gDb_tRamGeneralApp1_1
	lea	%a15, [%a15] lo:gDb_tRamGeneralApp1_1
	ld.bu	%d15, [%a15] 65
	add	%d15, 1
	st.b	[%a15] 65, %d15
	.loc 1 161 0
	movh.a	%a4, hi:.LC7
	lea	%a4, [%a4] lo:.LC7
	call	vPrint
.LVL7:
	.loc 1 164 0
	lea	%a4, [%a14] -40
	movh.a	%a15, hi:.LC0
	lea	%a15, [%a15] lo:.LC0
	mov.aa	%a2, %a4
		# #chunks=20, chunksize=2, remains=0
	lea	%a3, 20-1
	0:
	ld.h	%d15, [%a15+]2
	st.h	[%a2+]2, %d15
	loop	%a3, 0b
	.loc 1 165 0
	call	eCoreVersSetAppInfo
.LVL8:
	.loc 1 168 0
	lea	%a5, [%a14] -108
	movh.a	%a15, hi:.LC1
	lea	%a15, [%a15] lo:.LC1
	mov.aa	%a2, %a5
		# #chunks=34, chunksize=2, remains=0
	lea	%a3, 34-1
	0:
	ld.h	%d15, [%a15+]2
	st.h	[%a2+]2, %d15
	loop	%a3, 0b
	.loc 1 169 0
	movh.a	%a4, hi:.LC8
	lea	%a4, [%a4] lo:.LC8
	mov	%d4, 2023
	call	eCoreVersSetAppInfoExtended
.LVL9:
	ret
.LFE5:
	.size	vSetAppVersion, .-vSetAppVersion
.section .rodata.a1,"a",@progbits
.LC9:
	.string	"AppCode.c vGetVersionInfo entered\n"
.LC10:
	.string	"-- APP-VERSION --"
.LC11:
	.string	"EcuType: %s / %s-Version"
.LC12:
	.string	"AppVer:  %d %d %d %d"
.LC13:
	.string	"HcpBios: %d %d %d %d"
.LC14:
	.string	"EcuInfo: LastTime:%lusec Err:%d"
.LC15:
	.string	"--"
.section .text.vGetVersionInfo,"ax",@progbits
	.align 1
	.global	vGetVersionInfo
	.type	vGetVersionInfo, @function
vGetVersionInfo:
.LFB6:
	.loc 1 178 0
.LVL10:
	mov.aa	%a14, %SP
.LCFI6:
	sub.a	%SP, 16
	mov.aa	%a15, %a4
	.loc 1 181 0
	movh.a	%a2, hi:gDb_tRamGeneralApp1_1
	lea	%a2, [%a2] lo:gDb_tRamGeneralApp1_1
	ld.bu	%d15, [%a2] 66
	add	%d15, 1
	st.b	[%a2] 66, %d15
	.loc 1 183 0
	movh.a	%a4, hi:.LC9
.LVL11:
	lea	%a4, [%a4] lo:.LC9
	call	vPrint
.LVL12:
	.loc 1 186 0
	movh.a	%a4, hi:.LC10
	lea	%a4, [%a4] lo:.LC10
	call	vPrint
.LVL13:
	.loc 1 187 0
	call	cpchCoreEcuType
.LVL14:
	mov.aa	%a12, %a2
	call	cpchCoreEnvType
.LVL15:
	st.a	[%SP]0, %a12
	st.a	[%SP] 4, %a2
	movh.a	%a4, hi:.LC11
	lea	%a4, [%a4] lo:.LC11
	call	vPrint
.LVL16:
	.loc 1 188 0
	ld.bu	%d4, [%a15] 278
	.loc 1 189 0
	ld.bu	%d3, [%a15] 279
	.loc 1 190 0
	ld.bu	%d2, [%a15] 280
	.loc 1 191 0
	ld.hu	%d15, [%a15] 282
	.loc 1 188 0
	st.w	[%SP]0, %d4
	st.w	[%SP] 4, %d3
	st.w	[%SP] 8, %d2
	st.w	[%SP] 12, %d15
	movh.a	%a4, hi:.LC12
	lea	%a4, [%a4] lo:.LC12
	call	vPrint
.LVL17:
	.loc 1 192 0
	ld.bu	%d4, [%a15] 454
	.loc 1 193 0
	ld.bu	%d3, [%a15] 455
	.loc 1 194 0
	ld.bu	%d2, [%a15] 456
	.loc 1 195 0
	ld.hu	%d15, [%a15] 458
	.loc 1 192 0
	st.w	[%SP]0, %d4
	st.w	[%SP] 4, %d3
	st.w	[%SP] 8, %d2
	st.w	[%SP] 12, %d15
	movh.a	%a4, hi:.LC13
	lea	%a4, [%a4] lo:.LC13
	call	vPrint
.LVL18:
	.loc 1 198 0
	ld.w	%d15, [%a15] 688
	movh	%d2, 4194
	addi	%d2, %d2, 19923
	mul.u	%e2, %d15, %d2
	sh	%d15, %d3, -6
	.loc 1 199 0
	ld.bu	%d2, [%a15] 708
	.loc 1 197 0
	st.w	[%SP]0, %d15
	st.w	[%SP] 4, %d2
	movh.a	%a4, hi:.LC14
	lea	%a4, [%a4] lo:.LC14
	call	vPrint
.LVL19:
	.loc 1 200 0
	movh.a	%a4, hi:.LC15
	lea	%a4, [%a4] lo:.LC15
	call	vPrint
.LVL20:
	ret
.LFE6:
	.size	vGetVersionInfo, .-vGetVersionInfo
.section .rodata.a1,"a",@progbits
.LC16:
	.string	"AppCode.c eAppInit entered\n"
.section .text.eAppInit,"ax",@progbits
	.align 1
	.global	eAppInit
	.type	eAppInit, @function
eAppInit:
.LFB7:
	.loc 1 211 0
	mov.aa	%a14, %SP
.LCFI7:
	.loc 1 214 0
	movh.a	%a15, hi:gDb_tRamGeneralApp1_1
	lea	%a15, [%a15] lo:gDb_tRamGeneralApp1_1
	ld.bu	%d15, [%a15] 67
	add	%d15, 1
	st.b	[%a15] 67, %d15
	.loc 1 216 0
	movh.a	%a4, hi:.LC16
	lea	%a4, [%a4] lo:.LC16
	call	vPrint
.LVL21:
	.loc 1 219 0
	mov	%d4, 1
	call	vCoreSetEngineOn
.LVL22:
	.loc 1 220 0
	call	vUdsMngtInit
.LVL23:
	.loc 1 221 0
	call	vDatasetAppInit
.LVL24:
	.loc 1 222 0
	call	vUdsDatasetReadReset
.LVL25:
	.loc 1 224 0
	mov	%d2, 0
	ret
.LFE7:
	.size	eAppInit, .-eAppInit
.section .rodata.a1,"a",@progbits
.LC17:
	.string	"AppCode.c vAppRun entered\n"
.section .text.vAppRun,"ax",@progbits
	.align 1
	.global	vAppRun
	.type	vAppRun, @function
vAppRun:
.LFB8:
	.loc 1 236 0
.LVL26:
	mov.aa	%a14, %SP
.LCFI8:
	.loc 1 242 0
	movh.a	%a15, hi:gDb_tRamGeneralApp1_1
	lea	%a15, [%a15] lo:gDb_tRamGeneralApp1_1
	ld.bu	%d15, [%a15] 68
	add	%d15, 1
	st.b	[%a15] 68, %d15
	.loc 1 244 0
	movh.a	%a4, hi:.LC17
.LVL27:
	lea	%a4, [%a4] lo:.LC17
	call	vPrint
.LVL28:
	.loc 1 248 0
	call	vDatasetAppRun
.LVL29:
	.loc 1 249 0
	call	vUdsMngtRun
.LVL30:
	.loc 1 251 0
	call	vUdsDatasetReadRun
.LVL31:
	.loc 1 252 0
	call	vUdsDatasetWriteRun
.LVL32:
	.loc 1 253 0
	call	boUdsDatasetWriteAllowsCalibrationUse
.LVL33:
	ret
.LFE8:
	.size	vAppRun, .-vAppRun
.section .rodata.a1,"a",@progbits
.LC18:
	.string	"AppCode.c eAppShutDown entered\n"
.section .text.eAppShutDown,"ax",@progbits
	.align 1
	.global	eAppShutDown
	.type	eAppShutDown, @function
eAppShutDown:
.LFB9:
	.loc 1 272 0
.LVL34:
	mov.aa	%a14, %SP
.LCFI9:
	.loc 1 278 0
	movh.a	%a15, hi:gDb_tRamGeneralApp1_1
	lea	%a15, [%a15] lo:gDb_tRamGeneralApp1_1
	ld.bu	%d15, [%a15] 69
	add	%d15, 1
	st.b	[%a15] 69, %d15
	.loc 1 280 0
	movh.a	%a4, hi:.LC18
.LVL35:
	lea	%a4, [%a4] lo:.LC18
	call	vPrint
.LVL36:
	.loc 1 283 0
	call	eDatasetAppShutDown
.LVL37:
	mov	%d15, %d2
.LVL38:
	.loc 1 284 0
	call	eUdsDatasetWriteShutdown
.LVL39:
	mov	%d8, %d2
.LVL40:
	.loc 1 285 0
	call	vUdsDatasetReadReset
.LVL41:
	.loc 1 286 0
	call	vUdsMngtShutdown
.LVL42:
	.loc 1 287 0
	eq	%d3, %d15, -1
	or.eq	%d3, %d8, -1
	jnz	%d3, .L13
	.loc 1 291 0
	jz	%d15, .L14
	mov	%d2, %d15
	ret
.L14:
	mov	%d2, %d8
	ret
.L13:
	.loc 1 289 0
	mov	%d2, -1
	.loc 1 292 0
	ret
.LFE9:
	.size	eAppShutDown, .-eAppShutDown
.section .rodata.a1,"a",@progbits
.LC19:
	.string	"AppCode.c vAppTestEnd entered\n"
.section .text.vAppTestEnd,"ax",@progbits
	.align 1
	.global	vAppTestEnd
	.type	vAppTestEnd, @function
vAppTestEnd:
.LFB10:
	.loc 1 299 0
	mov.aa	%a14, %SP
.LCFI10:
	.loc 1 301 0
	movh.a	%a15, hi:gDb_tRamGeneralApp1_1
	lea	%a15, [%a15] lo:gDb_tRamGeneralApp1_1
	ld.bu	%d15, [%a15] 70
	add	%d15, 1
	st.b	[%a15] 70, %d15
	.loc 1 303 0
	movh.a	%a4, hi:.LC19
	lea	%a4, [%a4] lo:.LC19
	call	vPrint
.LVL43:
	ret
.LFE10:
	.size	vAppTestEnd, .-vAppTestEnd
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
.LSFDE2:
	.uaword	.LEFDE2-.LASFDE2
.LASFDE2:
	.uaword	.Lframe0
	.uaword	.LFB1
	.uaword	.LFE1-.LFB1
	.byte	0x4
	.uaword	.LCFI1-.LFB1
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE2:
.LSFDE4:
	.uaword	.LEFDE4-.LASFDE4
.LASFDE4:
	.uaword	.Lframe0
	.uaword	.LFB2
	.uaword	.LFE2-.LFB2
	.byte	0x4
	.uaword	.LCFI2-.LFB2
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE4:
.LSFDE6:
	.uaword	.LEFDE6-.LASFDE6
.LASFDE6:
	.uaword	.Lframe0
	.uaword	.LFB3
	.uaword	.LFE3-.LFB3
	.byte	0x4
	.uaword	.LCFI3-.LFB3
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE6:
.LSFDE8:
	.uaword	.LEFDE8-.LASFDE8
.LASFDE8:
	.uaword	.Lframe0
	.uaword	.LFB4
	.uaword	.LFE4-.LFB4
	.byte	0x4
	.uaword	.LCFI4-.LFB4
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE8:
.LSFDE10:
	.uaword	.LEFDE10-.LASFDE10
.LASFDE10:
	.uaword	.Lframe0
	.uaword	.LFB5
	.uaword	.LFE5-.LFB5
	.byte	0x4
	.uaword	.LCFI5-.LFB5
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE10:
.LSFDE12:
	.uaword	.LEFDE12-.LASFDE12
.LASFDE12:
	.uaword	.Lframe0
	.uaword	.LFB6
	.uaword	.LFE6-.LFB6
	.byte	0x4
	.uaword	.LCFI6-.LFB6
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE12:
.LSFDE14:
	.uaword	.LEFDE14-.LASFDE14
.LASFDE14:
	.uaword	.Lframe0
	.uaword	.LFB7
	.uaword	.LFE7-.LFB7
	.byte	0x4
	.uaword	.LCFI7-.LFB7
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE14:
.LSFDE16:
	.uaword	.LEFDE16-.LASFDE16
.LASFDE16:
	.uaword	.Lframe0
	.uaword	.LFB8
	.uaword	.LFE8-.LFB8
	.byte	0x4
	.uaword	.LCFI8-.LFB8
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE16:
.LSFDE18:
	.uaword	.LEFDE18-.LASFDE18
.LASFDE18:
	.uaword	.Lframe0
	.uaword	.LFB9
	.uaword	.LFE9-.LFB9
	.byte	0x4
	.uaword	.LCFI9-.LFB9
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE18:
.LSFDE20:
	.uaword	.LEFDE20-.LASFDE20
.LASFDE20:
	.uaword	.Lframe0
	.uaword	.LFB10
	.uaword	.LFE10-.LFB10
	.byte	0x4
	.uaword	.LCFI10-.LFB10
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE20:
.section .text,"ax",@progbits
.Letext0:
	.file 2 "./include/ItfGlobal.h"
	.file 3 "./include/ItfTypes.h"
	.file 4 "./include/core/ItfCoreVer.h"
	.file 5 "./include/basic/ItfBasEleErrCfg.h"
	.file 6 "./include/core/ItfCoreTypes.h"
	.file 7 "./include/core/ItfCoreDb.h"
	.file 8 "./src/apps/App01/AUTO_CEN_TTC2390/App_Db.h"
	.file 9 "src/apps/App01/Dataset/Dataset.h"
	.file 10 "./include/core/ItfCore.h"
	.file 11 "./include/basic/ItfBasOut.h"
	.file 12 "src/apps/App01/UDS/UdsMngt.h"
	.file 13 "src/apps/App01/UDS/ReadHardwareInfo.h"
	.file 14 "src/apps/App01/UDS/UdsDatasetWrite.h"
.section .debug_info,"",@progbits
.Ldebug_info0:
	.uaword	0x1cfe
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
	.string	"src/apps/App01/AppCode.c"
	.string	"C:\\\\Match\\\\Projects\\\\2390_Multi\\\\C0_C"
	.uaword	.Ldebug_ranges0+0
	.uaword	0
	.uaword	0
	.uaword	.Ldebug_line0
	.uaword	.Ldebug_macro0
	.uleb128 0x2
	.byte	0x4
	.byte	0x5
	.string	"long int"
	.uleb128 0x2
	.byte	0x4
	.byte	0x7
	.string	"long unsigned int"
	.uleb128 0x2
	.byte	0x8
	.byte	0x5
	.string	"long long int"
	.uleb128 0x2
	.byte	0x8
	.byte	0x7
	.string	"long long unsigned int"
	.uleb128 0x2
	.byte	0x4
	.byte	0x5
	.string	"int"
	.uleb128 0x2
	.byte	0x4
	.byte	0x7
	.string	"unsigned int"
	.uleb128 0x2
	.byte	0x1
	.byte	0x6
	.string	"char"
	.uleb128 0x3
	.byte	0x2
	.byte	0x2
	.byte	0x38
	.uaword	0x5fa
	.uleb128 0x4
	.string	"R_OKAY"
	.sleb128 0
	.uleb128 0x4
	.string	"R_BUSY"
	.sleb128 -1
	.uleb128 0x4
	.string	"R_UNKNOWN"
	.sleb128 -2
	.uleb128 0x4
	.string	"R_WARN"
	.sleb128 -3
	.uleb128 0x4
	.string	"R_DEFAULT"
	.sleb128 -4
	.uleb128 0x4
	.string	"R_RANGE"
	.sleb128 -5
	.uleb128 0x4
	.string	"R_OVERFLOW"
	.sleb128 -6
	.uleb128 0x4
	.string	"R_NOACT"
	.sleb128 -7
	.uleb128 0x4
	.string	"R_CONFIG"
	.sleb128 -8
	.uleb128 0x4
	.string	"R_CHECKSUM"
	.sleb128 -9
	.uleb128 0x4
	.string	"R_SUPPORT"
	.sleb128 -10
	.uleb128 0x4
	.string	"R_EMPTY"
	.sleb128 -11
	.uleb128 0x4
	.string	"R_PARAMETER"
	.sleb128 -12
	.uleb128 0x4
	.string	"R_INCONSISTENT"
	.sleb128 -13
	.uleb128 0x4
	.string	"R_TIMEOUT"
	.sleb128 -14
	.uleb128 0x4
	.string	"R_COMMUNICA"
	.sleb128 -15
	.uleb128 0x4
	.string	"R_PTC_SUPPORT"
	.sleb128 -16
	.uleb128 0x4
	.string	"R_RD_WR"
	.sleb128 -17
	.uleb128 0x4
	.string	"R_ACCESSLEVEL"
	.sleb128 -18
	.uleb128 0x4
	.string	"R_MEMORY"
	.sleb128 -19
	.uleb128 0x4
	.string	"R_ADDRESS"
	.sleb128 -20
	.uleb128 0x4
	.string	"R_USERADDRESS"
	.sleb128 -21
	.uleb128 0x4
	.string	"R_NV_LOAD"
	.sleb128 -22
	.uleb128 0x4
	.string	"R_NV_STORE"
	.sleb128 -23
	.uleb128 0x4
	.string	"R_DB_LIST"
	.sleb128 -24
	.uleb128 0x4
	.string	"R_DB_TYPE"
	.sleb128 -25
	.uleb128 0x4
	.string	"R_DB_VAR"
	.sleb128 -26
	.uleb128 0x4
	.string	"R_DB_DIM"
	.sleb128 -27
	.uleb128 0x4
	.string	"R_DB_LOAD"
	.sleb128 -28
	.uleb128 0x4
	.string	"R_DB_STORE"
	.sleb128 -29
	.uleb128 0x4
	.string	"R_DB_CRC"
	.sleb128 -30
	.uleb128 0x4
	.string	"R_DB_PARM"
	.sleb128 -31
	.uleb128 0x4
	.string	"R_DB_COM"
	.sleb128 -32
	.uleb128 0x4
	.string	"R_DB_DEFSET"
	.sleb128 -33
	.uleb128 0x4
	.string	"R_MONOTONY"
	.sleb128 -34
	.uleb128 0x4
	.string	"R_ZERO"
	.sleb128 -35
	.uleb128 0x4
	.string	"R_MINMAX"
	.sleb128 -36
	.uleb128 0x4
	.string	"R_MINIMUM"
	.sleb128 -37
	.uleb128 0x4
	.string	"R_MAXIMUM"
	.sleb128 -38
	.uleb128 0x4
	.string	"R_SIL_CRITICAL"
	.sleb128 -39
	.uleb128 0x4
	.string	"R_NULL_POINTER"
	.sleb128 -40
	.uleb128 0x4
	.string	"R_NOT_INITIALIZED"
	.sleb128 -41
	.uleb128 0x4
	.string	"R_NOT_REGISTRY"
	.sleb128 -42
	.uleb128 0x4
	.string	"R_NOT_NAME"
	.sleb128 -43
	.uleb128 0x4
	.string	"R_DOUBLE"
	.sleb128 -44
	.uleb128 0x4
	.string	"R_DEBUGMODE"
	.sleb128 -45
	.uleb128 0x4
	.string	"R_PHASE"
	.sleb128 -46
	.uleb128 0x4
	.string	"R_PIN"
	.sleb128 -47
	.uleb128 0x4
	.string	"R_PIN_FIX"
	.sleb128 -48
	.uleb128 0x4
	.string	"R_BSP"
	.sleb128 -49
	.uleb128 0x4
	.string	"R_LOGIN"
	.sleb128 -50
	.uleb128 0x4
	.string	"R_LOCKED"
	.sleb128 -51
	.uleb128 0x4
	.string	"R_DOUBLE_CALL"
	.sleb128 -52
	.uleb128 0x4
	.string	"R_FRAME_LENGTH"
	.sleb128 -53
	.uleb128 0x4
	.string	"R_FRAME_SYN"
	.sleb128 -54
	.uleb128 0x4
	.string	"R_PTC_ERR"
	.sleb128 -55
	.uleb128 0x4
	.string	"R_BUFFER_FULL"
	.sleb128 -56
	.uleb128 0x4
	.string	"R_APP_ACCESS"
	.sleb128 -57
	.uleb128 0x4
	.string	"R_CORE_CHAN_REMIT"
	.sleb128 -1001
	.uleb128 0x4
	.string	"R_CORE_CHAN_TRANS"
	.sleb128 -1002
	.uleb128 0x4
	.string	"R_CVT_TEST_NA"
	.sleb128 -1003
	.byte	0
	.uleb128 0x5
	.string	"ERetVal"
	.byte	0x2
	.byte	0x79
	.uaword	0x2df
	.uleb128 0x5
	.string	"TChar"
	.byte	0x3
	.byte	0x9e
	.uaword	0x2d7
	.uleb128 0x2
	.byte	0x1
	.byte	0x8
	.string	"unsigned char"
	.uleb128 0x5
	.string	"TBoolean"
	.byte	0x3
	.byte	0xa0
	.uaword	0x616
	.uleb128 0x5
	.string	"TUint8"
	.byte	0x3
	.byte	0xa7
	.uaword	0x616
	.uleb128 0x2
	.byte	0x1
	.byte	0x6
	.string	"signed char"
	.uleb128 0x5
	.string	"TUint16"
	.byte	0x3
	.byte	0xa9
	.uaword	0x663
	.uleb128 0x2
	.byte	0x2
	.byte	0x7
	.string	"short unsigned int"
	.uleb128 0x2
	.byte	0x2
	.byte	0x5
	.string	"short int"
	.uleb128 0x5
	.string	"TUint32"
	.byte	0x3
	.byte	0xab
	.uaword	0x2c7
	.uleb128 0x5
	.string	"TUint64"
	.byte	0x3
	.byte	0xad
	.uaword	0x2a6
	.uleb128 0x2
	.byte	0x4
	.byte	0x4
	.string	"float"
	.uleb128 0x2
	.byte	0x8
	.byte	0x4
	.string	"double"
	.uleb128 0x5
	.string	"TPriU32"
	.byte	0x3
	.byte	0xb1
	.uaword	0x280
	.uleb128 0x2
	.byte	0x4
	.byte	0x7
	.string	"sizetype"
	.uleb128 0x6
	.uaword	0x637
	.uleb128 0x7
	.byte	0x4
	.uleb128 0x8
	.byte	0x28
	.byte	0x4
	.byte	0x21
	.uaword	0x732
	.uleb128 0x9
	.uaword	.LASF0
	.byte	0x4
	.byte	0x23
	.uaword	0x637
	.byte	0
	.uleb128 0x9
	.uaword	.LASF1
	.byte	0x4
	.byte	0x24
	.uaword	0x637
	.byte	0x1
	.uleb128 0x9
	.uaword	.LASF2
	.byte	0x4
	.byte	0x25
	.uaword	0x637
	.byte	0x2
	.uleb128 0x9
	.uaword	.LASF3
	.byte	0x4
	.byte	0x26
	.uaword	0x654
	.byte	0x4
	.uleb128 0xa
	.string	"achDate"
	.byte	0x4
	.byte	0x27
	.uaword	0x732
	.byte	0x6
	.uleb128 0xa
	.string	"achTime"
	.byte	0x4
	.byte	0x28
	.uaword	0x732
	.byte	0x17
	.byte	0
	.uleb128 0xb
	.uaword	0x609
	.uaword	0x742
	.uleb128 0xc
	.uaword	0x6c6
	.byte	0x10
	.byte	0
	.uleb128 0x5
	.string	"TVerChapCom"
	.byte	0x4
	.byte	0x29
	.uaword	0x6d9
	.uleb128 0x8
	.byte	0x44
	.byte	0x4
	.byte	0x2c
	.uaword	0x7ba
	.uleb128 0xa
	.string	"achAppSwPartNo"
	.byte	0x4
	.byte	0x2e
	.uaword	0x732
	.byte	0
	.uleb128 0xa
	.string	"achAppSwVerNo"
	.byte	0x4
	.byte	0x2f
	.uaword	0x732
	.byte	0x11
	.uleb128 0xa
	.string	"achAppParPartNo"
	.byte	0x4
	.byte	0x30
	.uaword	0x732
	.byte	0x22
	.uleb128 0xa
	.string	"achAppParVerNo"
	.byte	0x4
	.byte	0x31
	.uaword	0x732
	.byte	0x33
	.byte	0
	.uleb128 0x5
	.string	"TVerAppSwNo"
	.byte	0x4
	.byte	0x32
	.uaword	0x755
	.uleb128 0x8
	.byte	0x2a
	.byte	0x4
	.byte	0x35
	.uaword	0x84d
	.uleb128 0x9
	.uaword	.LASF0
	.byte	0x4
	.byte	0x37
	.uaword	0x637
	.byte	0
	.uleb128 0x9
	.uaword	.LASF1
	.byte	0x4
	.byte	0x38
	.uaword	0x637
	.byte	0x1
	.uleb128 0x9
	.uaword	.LASF2
	.byte	0x4
	.byte	0x39
	.uaword	0x637
	.byte	0x2
	.uleb128 0xa
	.string	"u8DbParIdx"
	.byte	0x4
	.byte	0x3a
	.uaword	0x637
	.byte	0x3
	.uleb128 0xa
	.string	"u8FlaParIdx"
	.byte	0x4
	.byte	0x3b
	.uaword	0x637
	.byte	0x4
	.uleb128 0x9
	.uaword	.LASF3
	.byte	0x4
	.byte	0x3c
	.uaword	0x654
	.byte	0x6
	.uleb128 0xa
	.string	"achDate"
	.byte	0x4
	.byte	0x3d
	.uaword	0x732
	.byte	0x8
	.uleb128 0xa
	.string	"achTime"
	.byte	0x4
	.byte	0x3e
	.uaword	0x732
	.byte	0x19
	.byte	0
	.uleb128 0x5
	.string	"TVerChapFra"
	.byte	0x4
	.byte	0x3f
	.uaword	0x7cd
	.uleb128 0x8
	.byte	0x4
	.byte	0x4
	.byte	0x42
	.uaword	0x88d
	.uleb128 0x9
	.uaword	.LASF0
	.byte	0x4
	.byte	0x44
	.uaword	0x637
	.byte	0
	.uleb128 0x9
	.uaword	.LASF1
	.byte	0x4
	.byte	0x45
	.uaword	0x637
	.byte	0x1
	.uleb128 0x9
	.uaword	.LASF3
	.byte	0x4
	.byte	0x46
	.uaword	0x654
	.byte	0x2
	.byte	0
	.uleb128 0x5
	.string	"TVerChapNumShort"
	.byte	0x4
	.byte	0x47
	.uaword	0x860
	.uleb128 0x8
	.byte	0x6
	.byte	0x4
	.byte	0x4a
	.uaword	0x8de
	.uleb128 0x9
	.uaword	.LASF0
	.byte	0x4
	.byte	0x4c
	.uaword	0x637
	.byte	0
	.uleb128 0x9
	.uaword	.LASF1
	.byte	0x4
	.byte	0x4d
	.uaword	0x637
	.byte	0x1
	.uleb128 0x9
	.uaword	.LASF2
	.byte	0x4
	.byte	0x4e
	.uaword	0x637
	.byte	0x2
	.uleb128 0x9
	.uaword	.LASF3
	.byte	0x4
	.byte	0x4f
	.uaword	0x654
	.byte	0x4
	.byte	0
	.uleb128 0x5
	.string	"TVerChapNum"
	.byte	0x4
	.byte	0x50
	.uaword	0x8a5
	.uleb128 0x8
	.byte	0x24
	.byte	0x4
	.byte	0x53
	.uaword	0x938
	.uleb128 0xa
	.string	"achSupplier"
	.byte	0x4
	.byte	0x55
	.uaword	0x732
	.byte	0
	.uleb128 0xa
	.string	"achVersion"
	.byte	0x4
	.byte	0x56
	.uaword	0x732
	.byte	0x11
	.uleb128 0xa
	.string	"u16BuildProcNo"
	.byte	0x4
	.byte	0x57
	.uaword	0x654
	.byte	0x22
	.byte	0
	.uleb128 0x5
	.string	"TVerCompiler"
	.byte	0x4
	.byte	0x58
	.uaword	0x8f1
	.uleb128 0x8
	.byte	0x18
	.byte	0x4
	.byte	0x5b
	.uaword	0xa07
	.uleb128 0xa
	.string	"u32EcuLastRunTime"
	.byte	0x4
	.byte	0x5d
	.uaword	0x686
	.byte	0
	.uleb128 0xa
	.string	"u32EcuOnSwitch"
	.byte	0x4
	.byte	0x5e
	.uaword	0x686
	.byte	0x4
	.uleb128 0xa
	.string	"u32NvmDbStoreCnt"
	.byte	0x4
	.byte	0x5f
	.uaword	0x686
	.byte	0x8
	.uleb128 0xa
	.string	"u32NvmMemStoreCnt"
	.byte	0x4
	.byte	0x60
	.uaword	0x686
	.byte	0xc
	.uleb128 0xa
	.string	"u32NvmErrStoreCnt"
	.byte	0x4
	.byte	0x61
	.uaword	0x686
	.byte	0x10
	.uleb128 0xa
	.string	"u8RestartReaInfo"
	.byte	0x4
	.byte	0x62
	.uaword	0x637
	.byte	0x14
	.uleb128 0xa
	.string	"u8RestartReaDetail"
	.byte	0x4
	.byte	0x63
	.uaword	0x637
	.byte	0x15
	.byte	0
	.uleb128 0x5
	.string	"TVerEcuMem"
	.byte	0x4
	.byte	0x64
	.uaword	0x94c
	.uleb128 0x8
	.byte	0x6
	.byte	0x4
	.byte	0x67
	.uaword	0xa70
	.uleb128 0xa
	.string	"u16Year"
	.byte	0x4
	.byte	0x69
	.uaword	0x654
	.byte	0
	.uleb128 0xa
	.string	"u8Month"
	.byte	0x4
	.byte	0x6a
	.uaword	0x637
	.byte	0x2
	.uleb128 0xa
	.string	"u8Day"
	.byte	0x4
	.byte	0x6b
	.uaword	0x637
	.byte	0x3
	.uleb128 0xa
	.string	"u8Hour"
	.byte	0x4
	.byte	0x6c
	.uaword	0x637
	.byte	0x4
	.uleb128 0xa
	.string	"u8Minute"
	.byte	0x4
	.byte	0x6d
	.uaword	0x637
	.byte	0x5
	.byte	0
	.uleb128 0x5
	.string	"TVerFlashDate"
	.byte	0x4
	.byte	0x6e
	.uaword	0xa19
	.uleb128 0xd
	.uahalf	0x318
	.byte	0x4
	.byte	0x71
	.uaword	0xe58
	.uleb128 0xa
	.string	"achHistory"
	.byte	0x4
	.byte	0x76
	.uaword	0x732
	.byte	0
	.uleb128 0xa
	.string	"achVehicleCode"
	.byte	0x4
	.byte	0x78
	.uaword	0xe58
	.byte	0x11
	.uleb128 0xa
	.string	"achManufacturer"
	.byte	0x4
	.byte	0x7b
	.uaword	0x732
	.byte	0x1a
	.uleb128 0xa
	.string	"achManuLocation"
	.byte	0x4
	.byte	0x7c
	.uaword	0x732
	.byte	0x2b
	.uleb128 0xa
	.string	"achBrand"
	.byte	0x4
	.byte	0x7d
	.uaword	0x732
	.byte	0x3c
	.uleb128 0xa
	.string	"achType"
	.byte	0x4
	.byte	0x7e
	.uaword	0x732
	.byte	0x4d
	.uleb128 0xa
	.string	"achVehPartNo"
	.byte	0x4
	.byte	0x7f
	.uaword	0x732
	.byte	0x5e
	.uleb128 0xa
	.string	"achVehSalesName"
	.byte	0x4
	.byte	0x80
	.uaword	0xe68
	.byte	0x6f
	.uleb128 0xa
	.string	"achVehSerNo"
	.byte	0x4
	.byte	0x81
	.uaword	0xe68
	.byte	0x90
	.uleb128 0xa
	.string	"achVehProdDate"
	.byte	0x4
	.byte	0x82
	.uaword	0x732
	.byte	0xb1
	.uleb128 0xa
	.string	"achVehProdTime"
	.byte	0x4
	.byte	0x83
	.uaword	0x732
	.byte	0xc2
	.uleb128 0xa
	.string	"achVehMaxSpeed"
	.byte	0x4
	.byte	0x84
	.uaword	0x732
	.byte	0xd3
	.uleb128 0xa
	.string	"achVehProdCode"
	.byte	0x4
	.byte	0x85
	.uaword	0xe68
	.byte	0xe4
	.uleb128 0xe
	.string	"achVehProdType"
	.byte	0x4
	.byte	0x86
	.uaword	0x732
	.uahalf	0x105
	.uleb128 0xe
	.string	"tAppVersion"
	.byte	0x4
	.byte	0x89
	.uaword	0x742
	.uahalf	0x116
	.uleb128 0xe
	.string	"achAppHydSwNo"
	.byte	0x4
	.byte	0x8a
	.uaword	0x732
	.uahalf	0x13e
	.uleb128 0xe
	.string	"tAppCusSwNo"
	.byte	0x4
	.byte	0x8b
	.uaword	0x7ba
	.uahalf	0x150
	.uleb128 0xe
	.string	"u32SapArtCodeApp"
	.byte	0x4
	.byte	0x8e
	.uaword	0x686
	.uahalf	0x194
	.uleb128 0xe
	.string	"u32SapArtCodeCore"
	.byte	0x4
	.byte	0x8f
	.uaword	0x686
	.uahalf	0x198
	.uleb128 0xe
	.string	"tFrameVersion"
	.byte	0x4
	.byte	0x92
	.uaword	0x84d
	.uahalf	0x19c
	.uleb128 0xe
	.string	"tHcpBios"
	.byte	0x4
	.byte	0x93
	.uaword	0x742
	.uahalf	0x1c6
	.uleb128 0xe
	.string	"tBootOrRtsBios"
	.byte	0x4
	.byte	0x94
	.uaword	0x88d
	.uahalf	0x1ee
	.uleb128 0xe
	.string	"tIoDriver"
	.byte	0x4
	.byte	0x95
	.uaword	0x88d
	.uahalf	0x1f2
	.uleb128 0xe
	.string	"tMiniModul"
	.byte	0x4
	.byte	0x96
	.uaword	0x88d
	.uahalf	0x1f6
	.uleb128 0xe
	.string	"tCompiler"
	.byte	0x4
	.byte	0x97
	.uaword	0x938
	.uahalf	0x1fa
	.uleb128 0xe
	.string	"achEcuType"
	.byte	0x4
	.byte	0x9a
	.uaword	0x732
	.uahalf	0x21e
	.uleb128 0xe
	.string	"achEcuVerNo"
	.byte	0x4
	.byte	0x9b
	.uaword	0xe68
	.uahalf	0x22f
	.uleb128 0xe
	.string	"achEcuSerNo"
	.byte	0x4
	.byte	0x9c
	.uaword	0x732
	.uahalf	0x250
	.uleb128 0xe
	.string	"achEcuPartNo"
	.byte	0x4
	.byte	0x9d
	.uaword	0x732
	.uahalf	0x261
	.uleb128 0xe
	.string	"achEcuAssPartNo"
	.byte	0x4
	.byte	0x9e
	.uaword	0x732
	.uahalf	0x272
	.uleb128 0xe
	.string	"achEcuSapPartNo"
	.byte	0x4
	.byte	0x9f
	.uaword	0x732
	.uahalf	0x283
	.uleb128 0xe
	.string	"achEcuSapVerNo"
	.byte	0x4
	.byte	0xa0
	.uaword	0x732
	.uahalf	0x294
	.uleb128 0xe
	.string	"tWatchdog"
	.byte	0x4
	.byte	0xa1
	.uaword	0x88d
	.uahalf	0x2a6
	.uleb128 0xe
	.string	"tFlash"
	.byte	0x4
	.byte	0xa2
	.uaword	0xa70
	.uahalf	0x2aa
	.uleb128 0xe
	.string	"tEcuMem"
	.byte	0x4
	.byte	0xa5
	.uaword	0xa07
	.uahalf	0x2b0
	.uleb128 0xe
	.string	"achEnvVer"
	.byte	0x4
	.byte	0xa6
	.uaword	0x732
	.uahalf	0x2c8
	.uleb128 0xe
	.string	"achExeVer"
	.byte	0x4
	.byte	0xa7
	.uaword	0x732
	.uahalf	0x2d9
	.uleb128 0xe
	.string	"achPatVer"
	.byte	0x4
	.byte	0xa8
	.uaword	0x732
	.uahalf	0x2ea
	.uleb128 0xe
	.string	"u32ErrMstFileCrc"
	.byte	0x4
	.byte	0xab
	.uaword	0x686
	.uahalf	0x2fc
	.uleb128 0xe
	.string	"u32IomMstFileCrc"
	.byte	0x4
	.byte	0xac
	.uaword	0x686
	.uahalf	0x300
	.uleb128 0xe
	.string	"u32TbcMstFileCrc"
	.byte	0x4
	.byte	0xad
	.uaword	0x686
	.uahalf	0x304
	.uleb128 0xe
	.string	"u32AutoCodePreCrc"
	.byte	0x4
	.byte	0xb0
	.uaword	0x686
	.uahalf	0x308
	.uleb128 0xe
	.string	"u32AutCodePostCrc"
	.byte	0x4
	.byte	0xb1
	.uaword	0x686
	.uahalf	0x30c
	.uleb128 0xe
	.string	"tCoreFrameCheck"
	.byte	0x4
	.byte	0xb4
	.uaword	0x8de
	.uahalf	0x310
	.byte	0
	.uleb128 0xb
	.uaword	0x609
	.uaword	0xe68
	.uleb128 0xc
	.uaword	0x6c6
	.byte	0x8
	.byte	0
	.uleb128 0xb
	.uaword	0x609
	.uaword	0xe78
	.uleb128 0xc
	.uaword	0x6c6
	.byte	0x20
	.byte	0
	.uleb128 0x5
	.string	"TVerInf"
	.byte	0x4
	.byte	0xb5
	.uaword	0xa85
	.uleb128 0x8
	.byte	0x8
	.byte	0x5
	.byte	0x75
	.uaword	0xeaa
	.uleb128 0xa
	.string	"pvObj"
	.byte	0x5
	.byte	0x77
	.uaword	0x6d7
	.byte	0
	.uleb128 0x9
	.uaword	.LASF4
	.byte	0x5
	.byte	0x78
	.uaword	0x654
	.byte	0x4
	.byte	0
	.uleb128 0x5
	.string	"TEleErrAdr"
	.byte	0x5
	.byte	0x79
	.uaword	0xe87
	.uleb128 0x3
	.byte	0x1
	.byte	0x6
	.byte	0x67
	.uaword	0xf06
	.uleb128 0x4
	.string	"ERR_SIG_OFF"
	.sleb128 0
	.uleb128 0x4
	.string	"ERR_SIG_ON"
	.sleb128 1
	.uleb128 0x4
	.string	"ERR_SIG_FLA_SLOW"
	.sleb128 2
	.uleb128 0x4
	.string	"ERR_SIG_FLA_FAST"
	.sleb128 3
	.byte	0
	.uleb128 0x5
	.string	"EErrSig"
	.byte	0x6
	.byte	0x6c
	.uaword	0xebc
	.uleb128 0x8
	.byte	0x8
	.byte	0x6
	.byte	0x6f
	.uaword	0xf36
	.uleb128 0x9
	.uaword	.LASF5
	.byte	0x6
	.byte	0x71
	.uaword	0x686
	.byte	0
	.uleb128 0x9
	.uaword	.LASF6
	.byte	0x6
	.byte	0x72
	.uaword	0x686
	.byte	0x4
	.byte	0
	.uleb128 0x5
	.string	"TCoreErrInp"
	.byte	0x6
	.byte	0x73
	.uaword	0xf15
	.uleb128 0x8
	.byte	0xc
	.byte	0x6
	.byte	0x76
	.uaword	0xf75
	.uleb128 0xa
	.string	"boEngineOn"
	.byte	0x6
	.byte	0x79
	.uaword	0x627
	.byte	0
	.uleb128 0xa
	.string	"tErrInp"
	.byte	0x6
	.byte	0x7a
	.uaword	0xf36
	.byte	0x4
	.byte	0
	.uleb128 0x5
	.string	"TCoreInp"
	.byte	0x6
	.byte	0x7b
	.uaword	0xf49
	.uleb128 0x8
	.byte	0x10
	.byte	0x6
	.byte	0x7e
	.uaword	0xffa
	.uleb128 0xa
	.string	"eCat1Whi"
	.byte	0x6
	.byte	0x80
	.uaword	0xf06
	.byte	0
	.uleb128 0xa
	.string	"eCat2Yel"
	.byte	0x6
	.byte	0x81
	.uaword	0xf06
	.byte	0x1
	.uleb128 0xa
	.string	"eCat3Amb"
	.byte	0x6
	.byte	0x82
	.uaword	0xf06
	.byte	0x2
	.uleb128 0xa
	.string	"eCat4Red"
	.byte	0x6
	.byte	0x83
	.uaword	0xf06
	.byte	0x3
	.uleb128 0xa
	.string	"eCat5Mal"
	.byte	0x6
	.byte	0x84
	.uaword	0xf06
	.byte	0x4
	.uleb128 0xa
	.string	"u64DispOutBits"
	.byte	0x6
	.byte	0x85
	.uaword	0x695
	.byte	0x8
	.byte	0
	.uleb128 0x5
	.string	"TErrSignal"
	.byte	0x6
	.byte	0x86
	.uaword	0xf85
	.uleb128 0x8
	.byte	0x28
	.byte	0x6
	.byte	0x89
	.uaword	0x106d
	.uleb128 0xa
	.string	"u64RestModeBits"
	.byte	0x6
	.byte	0x8b
	.uaword	0x695
	.byte	0
	.uleb128 0xa
	.string	"u64ExtGroupBits"
	.byte	0x6
	.byte	0x8c
	.uaword	0x695
	.byte	0x8
	.uleb128 0x9
	.uaword	.LASF5
	.byte	0x6
	.byte	0x8d
	.uaword	0x686
	.byte	0x10
	.uleb128 0x9
	.uaword	.LASF6
	.byte	0x6
	.byte	0x8e
	.uaword	0x686
	.byte	0x14
	.uleb128 0xa
	.string	"tSigCat"
	.byte	0x6
	.byte	0x8f
	.uaword	0xffa
	.byte	0x18
	.byte	0
	.uleb128 0x5
	.string	"TCoreErrOut"
	.byte	0x6
	.byte	0x90
	.uaword	0x100c
	.uleb128 0x8
	.byte	0x28
	.byte	0x6
	.byte	0x94
	.uaword	0x1099
	.uleb128 0xa
	.string	"tErrOut"
	.byte	0x6
	.byte	0x97
	.uaword	0x106d
	.byte	0
	.byte	0
	.uleb128 0x5
	.string	"TCoreOut"
	.byte	0x6
	.byte	0x98
	.uaword	0x1080
	.uleb128 0x8
	.byte	0x4
	.byte	0x6
	.byte	0xb3
	.uaword	0x10e1
	.uleb128 0xa
	.string	"u16SetErrBitOn"
	.byte	0x6
	.byte	0xb5
	.uaword	0x654
	.byte	0
	.uleb128 0xa
	.string	"u16SetErrBitOff"
	.byte	0x6
	.byte	0xb6
	.uaword	0x654
	.byte	0x2
	.byte	0
	.uleb128 0x5
	.string	"TBehErrCntl"
	.byte	0x6
	.byte	0xb7
	.uaword	0x10a9
	.uleb128 0x8
	.byte	0xc
	.byte	0x6
	.byte	0xba
	.uaword	0x118b
	.uleb128 0xa
	.string	"u16ErrSta"
	.byte	0x6
	.byte	0xbc
	.uaword	0x654
	.byte	0
	.uleb128 0xa
	.string	"u16ErrEveDetect"
	.byte	0x6
	.byte	0xbf
	.uaword	0x654
	.byte	0x2
	.uleb128 0xa
	.string	"u16ErrEveDelete"
	.byte	0x6
	.byte	0xc0
	.uaword	0x654
	.byte	0x4
	.uleb128 0xa
	.string	"u16ErrReqSta"
	.byte	0x6
	.byte	0xc1
	.uaword	0x654
	.byte	0x6
	.uleb128 0xa
	.string	"u16ErrBypassRestore"
	.byte	0x6
	.byte	0xc4
	.uaword	0x654
	.byte	0x8
	.uleb128 0xa
	.string	"u16ErrBypassChange"
	.byte	0x6
	.byte	0xc7
	.uaword	0x654
	.byte	0xa
	.byte	0
	.uleb128 0x5
	.string	"TBehErrSta"
	.byte	0x6
	.byte	0xcb
	.uaword	0x10f4
	.uleb128 0x8
	.byte	0x10
	.byte	0x6
	.byte	0xce
	.uaword	0x11c7
	.uleb128 0xa
	.string	"tErrSta"
	.byte	0x6
	.byte	0xd0
	.uaword	0x118b
	.byte	0
	.uleb128 0xa
	.string	"tErrCntl"
	.byte	0x6
	.byte	0xd1
	.uaword	0x10e1
	.byte	0xc
	.byte	0
	.uleb128 0x5
	.string	"TBehErr"
	.byte	0x6
	.byte	0xd2
	.uaword	0x119d
	.uleb128 0xf
	.byte	0x4
	.uaword	0x11dc
	.uleb128 0x6
	.uaword	0x609
	.uleb128 0x3
	.byte	0x1
	.byte	0x7
	.byte	0x55
	.uaword	0x121b
	.uleb128 0x4
	.string	"DB_LIST_DFLT"
	.sleb128 0
	.uleb128 0x4
	.string	"DB_LIST_READY"
	.sleb128 1
	.uleb128 0x4
	.string	"DB_LIST_LOADING"
	.sleb128 2
	.byte	0
	.uleb128 0x5
	.string	"EListStatus"
	.byte	0x7
	.byte	0x59
	.uaword	0x11e1
	.uleb128 0x8
	.byte	0xc
	.byte	0x7
	.byte	0x9e
	.uaword	0x12ae
	.uleb128 0xa
	.string	"u16DfltParamIdx"
	.byte	0x7
	.byte	0xa0
	.uaword	0x654
	.byte	0
	.uleb128 0xa
	.string	"u16FlaParamIdx"
	.byte	0x7
	.byte	0xa1
	.uaword	0x654
	.byte	0x2
	.uleb128 0xa
	.string	"u16Crc"
	.byte	0x7
	.byte	0xa2
	.uaword	0x654
	.byte	0x4
	.uleb128 0xa
	.string	"u16VarMax"
	.byte	0x7
	.byte	0xa3
	.uaword	0x654
	.byte	0x6
	.uleb128 0xa
	.string	"u16ShadowBytes"
	.byte	0x7
	.byte	0xa4
	.uaword	0x654
	.byte	0x8
	.uleb128 0xa
	.string	"u16User"
	.byte	0x7
	.byte	0xa5
	.uaword	0x654
	.byte	0xa
	.byte	0
	.uleb128 0x5
	.string	"TDbHeadNvm"
	.byte	0x7
	.byte	0xa6
	.uaword	0x122e
	.uleb128 0x8
	.byte	0x8
	.byte	0x7
	.byte	0xab
	.uaword	0x1383
	.uleb128 0xa
	.string	"u8ComandDfltSet"
	.byte	0x7
	.byte	0xae
	.uaword	0x637
	.byte	0
	.uleb128 0xa
	.string	"boComandFlashSetUpdate"
	.byte	0x7
	.byte	0xaf
	.uaword	0x627
	.byte	0x1
	.uleb128 0xa
	.string	"cu8DfltSetParamIdx"
	.byte	0x7
	.byte	0xb2
	.uaword	0x6d2
	.byte	0x2
	.uleb128 0xa
	.string	"cu8DfltSetFoundErr"
	.byte	0x7
	.byte	0xb3
	.uaword	0x6d2
	.byte	0x3
	.uleb128 0xa
	.string	"cboFlashChaParIdx"
	.byte	0x7
	.byte	0xb4
	.uaword	0x1383
	.byte	0x4
	.uleb128 0xa
	.string	"cboFlashFoundErr"
	.byte	0x7
	.byte	0xb5
	.uaword	0x1383
	.byte	0x5
	.uleb128 0xa
	.string	"cboFlashChaFlaSet"
	.byte	0x7
	.byte	0xb6
	.uaword	0x1383
	.byte	0x6
	.byte	0
	.uleb128 0x6
	.uaword	0x627
	.uleb128 0x5
	.string	"TDbChaOpt"
	.byte	0x7
	.byte	0xb7
	.uaword	0x12c0
	.uleb128 0x8
	.byte	0x24
	.byte	0x7
	.byte	0xba
	.uaword	0x13cf
	.uleb128 0xa
	.string	"tBehErr"
	.byte	0x7
	.byte	0xbd
	.uaword	0x11c7
	.byte	0
	.uleb128 0xa
	.string	"tChaOpt"
	.byte	0x7
	.byte	0xbe
	.uaword	0x1388
	.byte	0x10
	.uleb128 0xa
	.string	"tNvm"
	.byte	0x7
	.byte	0xbf
	.uaword	0x12ae
	.byte	0x18
	.byte	0
	.uleb128 0x5
	.string	"TDbHead"
	.byte	0x7
	.byte	0xc0
	.uaword	0x1399
	.uleb128 0x8
	.byte	0x14
	.byte	0x7
	.byte	0xc3
	.uaword	0x142a
	.uleb128 0xa
	.string	"u8ListIdx"
	.byte	0x7
	.byte	0xc5
	.uaword	0x637
	.byte	0
	.uleb128 0xa
	.string	"pvListPoi"
	.byte	0x7
	.byte	0xc6
	.uaword	0x6d7
	.byte	0x4
	.uleb128 0xa
	.string	"tEleErrAdr"
	.byte	0x7
	.byte	0xc7
	.uaword	0xeaa
	.byte	0x8
	.uleb128 0x9
	.uaword	.LASF4
	.byte	0x7
	.byte	0xc8
	.uaword	0x654
	.byte	0x10
	.byte	0
	.uleb128 0x5
	.string	"TDbListRef"
	.byte	0x7
	.byte	0xc9
	.uaword	0x13de
	.uleb128 0x8
	.byte	0x3c
	.byte	0x7
	.byte	0xcc
	.uaword	0x1477
	.uleb128 0xa
	.string	"eStatus"
	.byte	0x7
	.byte	0xce
	.uaword	0x121b
	.byte	0
	.uleb128 0xa
	.string	"tHead"
	.byte	0x7
	.byte	0xcf
	.uaword	0x13cf
	.byte	0x2
	.uleb128 0xa
	.string	"tPrivateRef"
	.byte	0x7
	.byte	0xd0
	.uaword	0x142a
	.byte	0x28
	.byte	0
	.uleb128 0x5
	.string	"TDbListRoot"
	.byte	0x7
	.byte	0xd1
	.uaword	0x143c
	.uleb128 0x8
	.byte	0x48
	.byte	0x8
	.byte	0x65
	.uaword	0x15eb
	.uleb128 0xa
	.string	"tListRoot"
	.byte	0x8
	.byte	0x67
	.uaword	0x1477
	.byte	0
	.uleb128 0xa
	.string	"u8LifeByteAppTestStart"
	.byte	0x8
	.byte	0x68
	.uaword	0x637
	.byte	0x3c
	.uleb128 0xa
	.string	"u8LifeByteAppFixInit"
	.byte	0x8
	.byte	0x69
	.uaword	0x637
	.byte	0x3d
	.uleb128 0xa
	.string	"u8LifeByteAppSafetyInit"
	.byte	0x8
	.byte	0x6a
	.uaword	0x637
	.byte	0x3e
	.uleb128 0xa
	.string	"u8LifeByteAppPreStart"
	.byte	0x8
	.byte	0x6b
	.uaword	0x637
	.byte	0x3f
	.uleb128 0xa
	.string	"u8LifeByteAppStartUp"
	.byte	0x8
	.byte	0x6c
	.uaword	0x637
	.byte	0x40
	.uleb128 0xa
	.string	"u8LifeByteSetAppVersion"
	.byte	0x8
	.byte	0x6d
	.uaword	0x637
	.byte	0x41
	.uleb128 0xa
	.string	"u8LifeByteGetVersionInfo"
	.byte	0x8
	.byte	0x6e
	.uaword	0x637
	.byte	0x42
	.uleb128 0xa
	.string	"u8LifeByteAppInit"
	.byte	0x8
	.byte	0x6f
	.uaword	0x637
	.byte	0x43
	.uleb128 0xa
	.string	"u8LifeByteAppRun"
	.byte	0x8
	.byte	0x70
	.uaword	0x637
	.byte	0x44
	.uleb128 0xa
	.string	"u8LifeByteAppShutDown"
	.byte	0x8
	.byte	0x71
	.uaword	0x637
	.byte	0x45
	.uleb128 0xa
	.string	"u8LifeByteAppTestEnd"
	.byte	0x8
	.byte	0x72
	.uaword	0x637
	.byte	0x46
	.byte	0
	.uleb128 0x5
	.string	"TDbRamGeneralApp1_1"
	.byte	0x8
	.byte	0x73
	.uaword	0x148a
	.uleb128 0x10
	.byte	0x1
	.string	"vAppTestStart"
	.byte	0x1
	.byte	0x2f
	.byte	0x1
	.uaword	.LFB0
	.uaword	.LFE0
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x163c
	.uleb128 0x11
	.uaword	.LVL0
	.uaword	0x1ac3
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC2
	.byte	0
	.byte	0
	.uleb128 0x10
	.byte	0x1
	.string	"vAppFixInit"
	.byte	0x1
	.byte	0x4b
	.byte	0x1
	.uaword	.LFB1
	.uaword	.LFE1
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x1670
	.uleb128 0x11
	.uaword	.LVL1
	.uaword	0x1ac3
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC3
	.byte	0
	.byte	0
	.uleb128 0x10
	.byte	0x1
	.string	"vAppSafetyInit"
	.byte	0x1
	.byte	0x64
	.byte	0x1
	.uaword	.LFB2
	.uaword	.LFE2
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x16a7
	.uleb128 0x11
	.uaword	.LVL2
	.uaword	0x1ac3
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC4
	.byte	0
	.byte	0
	.uleb128 0x13
	.byte	0x1
	.string	"eAppPreStart"
	.byte	0x1
	.byte	0x73
	.byte	0x1
	.uaword	0x5fa
	.uaword	.LFB3
	.uaword	.LFE3
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x16ed
	.uleb128 0x14
	.uaword	.LVL3
	.uaword	0x1ac3
	.uaword	0x16e3
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC5
	.byte	0
	.uleb128 0x15
	.uaword	.LVL4
	.uaword	0x1adb
	.byte	0
	.uleb128 0x13
	.byte	0x1
	.string	"eAppStartUp"
	.byte	0x1
	.byte	0x8f
	.byte	0x1
	.uaword	0x5fa
	.uaword	.LFB4
	.uaword	.LFE4
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x1732
	.uleb128 0x14
	.uaword	.LVL5
	.uaword	0x1ac3
	.uaword	0x1728
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC6
	.byte	0
	.uleb128 0x15
	.uaword	.LVL6
	.uaword	0x1af7
	.byte	0
	.uleb128 0x10
	.byte	0x1
	.string	"vSetAppVersion"
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	.LFB5
	.uaword	.LFE5
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x17c6
	.uleb128 0x16
	.string	"tAppVer"
	.byte	0x1
	.byte	0xa4
	.uaword	0x742
	.byte	0x2
	.byte	0x8e
	.sleb128 -40
	.uleb128 0x16
	.string	"tAppSw"
	.byte	0x1
	.byte	0xa8
	.uaword	0x7ba
	.byte	0x3
	.byte	0x8e
	.sleb128 -108
	.uleb128 0x14
	.uaword	.LVL7
	.uaword	0x1ac3
	.uaword	0x1790
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC7
	.byte	0
	.uleb128 0x14
	.uaword	.LVL8
	.uaword	0x1b15
	.uaword	0x17a4
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8e
	.sleb128 -40
	.byte	0
	.uleb128 0x11
	.uaword	.LVL9
	.uaword	0x1b43
	.uleb128 0x12
	.byte	0x1
	.byte	0x54
	.byte	0x3
	.byte	0xa
	.uahalf	0x7e7
	.uleb128 0x12
	.byte	0x1
	.byte	0x65
	.byte	0x3
	.byte	0x8e
	.sleb128 -108
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC8
	.byte	0
	.byte	0
	.uleb128 0x10
	.byte	0x1
	.string	"vGetVersionInfo"
	.byte	0x1
	.byte	0xb1
	.byte	0x1
	.uaword	.LFB6
	.uaword	.LFE6
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x18c7
	.uleb128 0x17
	.string	"ptVer"
	.byte	0x1
	.byte	0xb1
	.uaword	0x18c7
	.uaword	.LLST0
	.uleb128 0x14
	.uaword	.LVL12
	.uaword	0x1ac3
	.uaword	0x1812
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC9
	.byte	0
	.uleb128 0x14
	.uaword	.LVL13
	.uaword	0x1ac3
	.uaword	0x1829
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC10
	.byte	0
	.uleb128 0x15
	.uaword	.LVL14
	.uaword	0x1b83
	.uleb128 0x15
	.uaword	.LVL15
	.uaword	0x1b9d
	.uleb128 0x14
	.uaword	.LVL16
	.uaword	0x1ac3
	.uaword	0x1859
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC11
	.uleb128 0x12
	.byte	0x2
	.byte	0x8a
	.sleb128 0
	.byte	0x2
	.byte	0x8c
	.sleb128 0
	.byte	0
	.uleb128 0x14
	.uaword	.LVL17
	.uaword	0x1ac3
	.uaword	0x1877
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC12
	.uleb128 0x12
	.byte	0x2
	.byte	0x8a
	.sleb128 12
	.byte	0x2
	.byte	0x7f
	.sleb128 0
	.byte	0
	.uleb128 0x14
	.uaword	.LVL18
	.uaword	0x1ac3
	.uaword	0x1895
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC13
	.uleb128 0x12
	.byte	0x2
	.byte	0x8a
	.sleb128 12
	.byte	0x2
	.byte	0x7f
	.sleb128 0
	.byte	0
	.uleb128 0x14
	.uaword	.LVL19
	.uaword	0x1ac3
	.uaword	0x18b3
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC14
	.uleb128 0x12
	.byte	0x2
	.byte	0x8a
	.sleb128 0
	.byte	0x2
	.byte	0x7f
	.sleb128 0
	.byte	0
	.uleb128 0x11
	.uaword	.LVL20
	.uaword	0x1ac3
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC15
	.byte	0
	.byte	0
	.uleb128 0xf
	.byte	0x4
	.uaword	0xe78
	.uleb128 0x13
	.byte	0x1
	.string	"eAppInit"
	.byte	0x1
	.byte	0xd2
	.byte	0x1
	.uaword	0x5fa
	.uaword	.LFB7
	.uaword	.LFE7
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x1934
	.uleb128 0x14
	.uaword	.LVL21
	.uaword	0x1ac3
	.uaword	0x1905
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC16
	.byte	0
	.uleb128 0x14
	.uaword	.LVL22
	.uaword	0x1bb7
	.uaword	0x1918
	.uleb128 0x12
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x31
	.byte	0
	.uleb128 0x15
	.uaword	.LVL23
	.uaword	0x1bd8
	.uleb128 0x15
	.uaword	.LVL24
	.uaword	0x1beb
	.uleb128 0x15
	.uaword	.LVL25
	.uaword	0x1c02
	.byte	0
	.uleb128 0x10
	.byte	0x1
	.string	"vAppRun"
	.byte	0x1
	.byte	0xeb
	.byte	0x1
	.uaword	.LFB8
	.uaword	.LFE8
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x19b3
	.uleb128 0x18
	.uaword	.LASF7
	.byte	0x1
	.byte	0xeb
	.uaword	0x19b3
	.uaword	.LLST1
	.uleb128 0x18
	.uaword	.LASF8
	.byte	0x1
	.byte	0xeb
	.uaword	0x19b9
	.uaword	.LLST2
	.uleb128 0x14
	.uaword	.LVL28
	.uaword	0x1ac3
	.uaword	0x1985
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC17
	.byte	0
	.uleb128 0x15
	.uaword	.LVL29
	.uaword	0x1c1d
	.uleb128 0x15
	.uaword	.LVL30
	.uaword	0x1c33
	.uleb128 0x15
	.uaword	.LVL31
	.uaword	0x1c45
	.uleb128 0x15
	.uaword	.LVL32
	.uaword	0x1c5e
	.uleb128 0x15
	.uaword	.LVL33
	.uaword	0x1c78
	.byte	0
	.uleb128 0xf
	.byte	0x4
	.uaword	0xf75
	.uleb128 0xf
	.byte	0x4
	.uaword	0x1099
	.uleb128 0x19
	.byte	0x1
	.string	"eAppShutDown"
	.byte	0x1
	.uahalf	0x10f
	.byte	0x1
	.uaword	0x5fa
	.uaword	.LFB9
	.uaword	.LFE9
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x1a69
	.uleb128 0x1a
	.uaword	.LASF7
	.byte	0x1
	.uahalf	0x10f
	.uaword	0x19b3
	.uaword	.LLST3
	.uleb128 0x1a
	.uaword	.LASF8
	.byte	0x1
	.uahalf	0x10f
	.uaword	0x19b9
	.uaword	.LLST4
	.uleb128 0x1b
	.string	"eDataset"
	.byte	0x1
	.uahalf	0x11b
	.uaword	0x1a69
	.uaword	.LLST5
	.uleb128 0x1b
	.string	"eWrite"
	.byte	0x1
	.uahalf	0x11c
	.uaword	0x1a69
	.uaword	.LLST6
	.uleb128 0x14
	.uaword	.LVL36
	.uaword	0x1ac3
	.uaword	0x1a44
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC18
	.byte	0
	.uleb128 0x15
	.uaword	.LVL37
	.uaword	0x1ca8
	.uleb128 0x15
	.uaword	.LVL39
	.uaword	0x1cc7
	.uleb128 0x15
	.uaword	.LVL41
	.uaword	0x1c02
	.uleb128 0x15
	.uaword	.LVL42
	.uaword	0x1cea
	.byte	0
	.uleb128 0x6
	.uaword	0x5fa
	.uleb128 0x1c
	.byte	0x1
	.string	"vAppTestEnd"
	.byte	0x1
	.uahalf	0x12a
	.byte	0x1
	.uaword	.LFB10
	.uaword	.LFE10
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x1aa3
	.uleb128 0x11
	.uaword	.LVL43
	.uaword	0x1ac3
	.uleb128 0x12
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	.LC19
	.byte	0
	.byte	0
	.uleb128 0x1d
	.string	"gDb_tRamGeneralApp1_1"
	.byte	0x8
	.uahalf	0x165
	.uaword	0x15eb
	.byte	0x1
	.byte	0x1
	.uleb128 0x1e
	.byte	0x1
	.string	"vPrint"
	.byte	0xb
	.byte	0x75
	.byte	0x1
	.byte	0x1
	.uaword	0x1adb
	.uleb128 0x1f
	.uaword	0x11d6
	.uleb128 0x20
	.byte	0
	.uleb128 0x21
	.byte	0x1
	.string	"vDatasetAppTrapCheck"
	.byte	0x9
	.uahalf	0x120
	.byte	0x1
	.byte	0x1
	.uleb128 0x22
	.byte	0x1
	.string	"eDatasetAppStartUp"
	.byte	0x9
	.uahalf	0x124
	.byte	0x1
	.uaword	0x5fa
	.byte	0x1
	.uleb128 0x23
	.byte	0x1
	.string	"eCoreVersSetAppInfo"
	.byte	0x4
	.byte	0xe9
	.byte	0x1
	.uaword	0x5fa
	.byte	0x1
	.uaword	0x1b3d
	.uleb128 0x1f
	.uaword	0x1b3d
	.byte	0
	.uleb128 0xf
	.byte	0x4
	.uaword	0x742
	.uleb128 0x23
	.byte	0x1
	.string	"eCoreVersSetAppInfoExtended"
	.byte	0x4
	.byte	0xf3
	.byte	0x1
	.uaword	0x5fa
	.byte	0x1
	.uaword	0x1b7d
	.uleb128 0x1f
	.uaword	0x11d6
	.uleb128 0x1f
	.uaword	0x1b7d
	.uleb128 0x1f
	.uaword	0x686
	.byte	0
	.uleb128 0xf
	.byte	0x4
	.uaword	0x7ba
	.uleb128 0x24
	.byte	0x1
	.string	"cpchCoreEcuType"
	.byte	0xa
	.byte	0x7c
	.byte	0x1
	.uaword	0x11d6
	.byte	0x1
	.uleb128 0x24
	.byte	0x1
	.string	"cpchCoreEnvType"
	.byte	0xa
	.byte	0x76
	.byte	0x1
	.uaword	0x11d6
	.byte	0x1
	.uleb128 0x1e
	.byte	0x1
	.string	"vCoreSetEngineOn"
	.byte	0xa
	.byte	0xf8
	.byte	0x1
	.byte	0x1
	.uaword	0x1bd8
	.uleb128 0x1f
	.uaword	0x627
	.byte	0
	.uleb128 0x25
	.byte	0x1
	.string	"vUdsMngtInit"
	.byte	0xc
	.byte	0xf
	.byte	0x1
	.byte	0x1
	.uleb128 0x21
	.byte	0x1
	.string	"vDatasetAppInit"
	.byte	0x9
	.uahalf	0x126
	.byte	0x1
	.byte	0x1
	.uleb128 0x25
	.byte	0x1
	.string	"vUdsDatasetReadReset"
	.byte	0xd
	.byte	0xb
	.byte	0x1
	.byte	0x1
	.uleb128 0x21
	.byte	0x1
	.string	"vDatasetAppRun"
	.byte	0x9
	.uahalf	0x128
	.byte	0x1
	.byte	0x1
	.uleb128 0x25
	.byte	0x1
	.string	"vUdsMngtRun"
	.byte	0xc
	.byte	0x1c
	.byte	0x1
	.byte	0x1
	.uleb128 0x25
	.byte	0x1
	.string	"vUdsDatasetReadRun"
	.byte	0xd
	.byte	0xd
	.byte	0x1
	.byte	0x1
	.uleb128 0x25
	.byte	0x1
	.string	"vUdsDatasetWriteRun"
	.byte	0xe
	.byte	0x1b
	.byte	0x1
	.byte	0x1
	.uleb128 0x24
	.byte	0x1
	.string	"boUdsDatasetWriteAllowsCalibrationUse"
	.byte	0xe
	.byte	0x1f
	.byte	0x1
	.uaword	0x627
	.byte	0x1
	.uleb128 0x22
	.byte	0x1
	.string	"eDatasetAppShutDown"
	.byte	0x9
	.uahalf	0x130
	.byte	0x1
	.uaword	0x5fa
	.byte	0x1
	.uleb128 0x24
	.byte	0x1
	.string	"eUdsDatasetWriteShutdown"
	.byte	0xe
	.byte	0x25
	.byte	0x1
	.uaword	0x5fa
	.byte	0x1
	.uleb128 0x25
	.byte	0x1
	.string	"vUdsMngtShutdown"
	.byte	0xc
	.byte	0x1e
	.byte	0x1
	.byte	0x1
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
	.uleb128 0x3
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
	.uleb128 0x4
	.uleb128 0x28
	.byte	0
	.uleb128 0x3
	.uleb128 0x8
	.uleb128 0x1c
	.uleb128 0xd
	.byte	0
	.byte	0
	.uleb128 0x5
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
	.uleb128 0x6
	.uleb128 0x26
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x7
	.uleb128 0xf
	.byte	0
	.uleb128 0xb
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0x8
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
	.uleb128 0x9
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
	.uleb128 0xa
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
	.uleb128 0xb
	.uleb128 0x1
	.byte	0x1
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0xc
	.uleb128 0x21
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x2f
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0xd
	.uleb128 0x13
	.byte	0x1
	.uleb128 0xb
	.uleb128 0x5
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0xe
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
	.uleb128 0x5
	.byte	0
	.byte	0
	.uleb128 0xf
	.uleb128 0xf
	.byte	0
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x10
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
	.uleb128 0x11
	.uleb128 0x4109
	.byte	0x1
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x31
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x12
	.uleb128 0x410a
	.byte	0
	.uleb128 0x2
	.uleb128 0xa
	.uleb128 0x2111
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x13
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
	.uleb128 0x14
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
	.uleb128 0x15
	.uleb128 0x4109
	.byte	0
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x31
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x16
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
	.uleb128 0x2
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x17
	.uleb128 0x5
	.byte	0
	.uleb128 0x3
	.uleb128 0x8
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x2
	.uleb128 0x6
	.byte	0
	.byte	0
	.uleb128 0x18
	.uleb128 0x5
	.byte	0
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x2
	.uleb128 0x6
	.byte	0
	.byte	0
	.uleb128 0x19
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
	.uleb128 0x1a
	.uleb128 0x5
	.byte	0
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0x5
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x2
	.uleb128 0x6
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
	.uleb128 0x5
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x2
	.uleb128 0x6
	.byte	0
	.byte	0
	.uleb128 0x1c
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
	.uleb128 0x1d
	.uleb128 0x34
	.byte	0
	.uleb128 0x3
	.uleb128 0x8
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0x5
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x3f
	.uleb128 0xc
	.uleb128 0x3c
	.uleb128 0xc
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
	.uleb128 0xb
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x3c
	.uleb128 0xc
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x1f
	.uleb128 0x5
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x20
	.uleb128 0x18
	.byte	0
	.byte	0
	.byte	0
	.uleb128 0x21
	.uleb128 0x2e
	.byte	0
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
	.uleb128 0x3c
	.uleb128 0xc
	.byte	0
	.byte	0
	.uleb128 0x22
	.uleb128 0x2e
	.byte	0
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
	.uleb128 0x23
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
	.uleb128 0x24
	.uleb128 0x2e
	.byte	0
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
	.byte	0
	.byte	0
	.uleb128 0x25
	.uleb128 0x2e
	.byte	0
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
	.uleb128 0x3c
	.uleb128 0xc
	.byte	0
	.byte	0
	.byte	0
.section .debug_loc,"",@progbits
.Ldebug_loc0:
.LLST0:
	.uaword	.LVL10
	.uaword	.LVL11
	.uahalf	0x1
	.byte	0x64
	.uaword	.LVL11
	.uaword	.LFE6
	.uahalf	0x1
	.byte	0x6f
	.uaword	0
	.uaword	0
.LLST1:
	.uaword	.LVL26
	.uaword	.LVL27
	.uahalf	0x1
	.byte	0x64
	.uaword	.LVL27
	.uaword	.LFE8
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x64
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST2:
	.uaword	.LVL26
	.uaword	.LVL28-1
	.uahalf	0x1
	.byte	0x65
	.uaword	.LVL28-1
	.uaword	.LFE8
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x65
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST3:
	.uaword	.LVL34
	.uaword	.LVL35
	.uahalf	0x1
	.byte	0x64
	.uaword	.LVL35
	.uaword	.LFE9
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x64
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST4:
	.uaword	.LVL34
	.uaword	.LVL36-1
	.uahalf	0x1
	.byte	0x65
	.uaword	.LVL36-1
	.uaword	.LFE9
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x65
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST5:
	.uaword	.LVL38
	.uaword	.LVL39-1
	.uahalf	0x1
	.byte	0x52
	.uaword	.LVL39-1
	.uaword	.LFE9
	.uahalf	0x1
	.byte	0x5f
	.uaword	0
	.uaword	0
.LLST6:
	.uaword	.LVL40
	.uaword	.LVL41-1
	.uahalf	0x1
	.byte	0x52
	.uaword	.LVL41-1
	.uaword	.LFE9
	.uahalf	0x1
	.byte	0x58
	.uaword	0
	.uaword	0
.section .debug_aranges,"",@progbits
	.uaword	0x6c
	.uahalf	0x2
	.uaword	.Ldebug_info0
	.byte	0x4
	.byte	0
	.uahalf	0
	.uahalf	0
	.uaword	.LFB0
	.uaword	.LFE0-.LFB0
	.uaword	.LFB1
	.uaword	.LFE1-.LFB1
	.uaword	.LFB2
	.uaword	.LFE2-.LFB2
	.uaword	.LFB3
	.uaword	.LFE3-.LFB3
	.uaword	.LFB4
	.uaword	.LFE4-.LFB4
	.uaword	.LFB5
	.uaword	.LFE5-.LFB5
	.uaword	.LFB6
	.uaword	.LFE6-.LFB6
	.uaword	.LFB7
	.uaword	.LFE7-.LFB7
	.uaword	.LFB8
	.uaword	.LFE8-.LFB8
	.uaword	.LFB9
	.uaword	.LFE9-.LFB9
	.uaword	.LFB10
	.uaword	.LFE10-.LFB10
	.uaword	0
	.uaword	0
.section .debug_ranges,"",@progbits
.Ldebug_ranges0:
	.uaword	.LFB0
	.uaword	.LFE0
	.uaword	.LFB1
	.uaword	.LFE1
	.uaword	.LFB2
	.uaword	.LFE2
	.uaword	.LFB3
	.uaword	.LFE3
	.uaword	.LFB4
	.uaword	.LFE4
	.uaword	.LFB5
	.uaword	.LFE5
	.uaword	.LFB6
	.uaword	.LFE6
	.uaword	.LFB7
	.uaword	.LFE7
	.uaword	.LFB8
	.uaword	.LFE8
	.uaword	.LFB9
	.uaword	.LFE9
	.uaword	.LFB10
	.uaword	.LFE10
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
	.file 15 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\stdc-predef.h"
	.byte	0x3
	.uleb128 0xc
	.uleb128 0xf
	.byte	0x7
	.uaword	.Ldebug_macro1
	.byte	0x4
	.file 16 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\string.h"
	.byte	0x3
	.uleb128 0x13
	.uleb128 0x10
	.byte	0x1
	.uleb128 0x3
	.string	"_STRING "
	.file 17 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\yvals.h"
	.byte	0x3
	.uleb128 0x6
	.uleb128 0x11
	.file 18 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\xkeycheck.h"
	.byte	0x3
	.uleb128 0x3
	.uleb128 0x12
	.byte	0x1
	.uleb128 0x3
	.string	"_XKEYCHECK "
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro2
	.file 19 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\stdarg.h"
	.byte	0x3
	.uleb128 0x3a3
	.uleb128 0x13
	.byte	0x7
	.uaword	.Ldebug_macro3
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro4
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro5
	.byte	0x4
	.byte	0x3
	.uleb128 0x14
	.uleb128 0x2
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFGLOBAL__ "
	.file 20 "./src/autoconfig.h"
	.byte	0x3
	.uleb128 0xd
	.uleb128 0x14
	.byte	0x7
	.uaword	.Ldebug_macro6
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro7
	.byte	0x4
	.file 21 "./include/core/ItfCoreCan.h"
	.byte	0x3
	.uleb128 0x15
	.uleb128 0x15
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCORECAN__ "
	.byte	0x3
	.uleb128 0xe
	.uleb128 0x3
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFTYPES__ "
	.file 22 "./src/appconfig.h"
	.byte	0x3
	.uleb128 0xe
	.uleb128 0x16
	.byte	0x1
	.uleb128 0x11
	.string	"COMPILER_VERIFICATION_FRAMEWORK "
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro8
	.byte	0x4
	.file 23 "./include/core/ItfCoreBoard.h"
	.byte	0x3
	.uleb128 0xf
	.uleb128 0x17
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREBORD__ "
	.file 24 "./include/core/board/ItfCoreBoardBasic.h"
	.byte	0x3
	.uleb128 0xf
	.uleb128 0x18
	.byte	0x7
	.uaword	.Ldebug_macro9
	.byte	0x4
	.file 25 "./include/core/board/ItfBoardCenTtc2xxxAll.h"
	.byte	0x3
	.uleb128 0x12
	.uleb128 0x19
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBOARDCENTTC2XXXALL__ "
	.file 26 "./include/core/board/ItfBoardCenTtc23xx.h"
	.byte	0x3
	.uleb128 0x19
	.uleb128 0x1a
	.byte	0x7
	.uaword	.Ldebug_macro10
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro11
	.byte	0x4
	.byte	0x1
	.uleb128 0x4c
	.string	"WAKEUP_NO_EXIT U16_MAX"
	.byte	0x4
	.byte	0x1
	.uleb128 0x11
	.string	"CAN_DATA_LENGTH 8"
	.byte	0x4
	.file 27 "./include/core/ItfCoreLib.h"
	.byte	0x3
	.uleb128 0x16
	.uleb128 0x1b
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCORELIB__ "
	.byte	0x3
	.uleb128 0xf
	.uleb128 0xa
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCORE__ "
	.file 28 "./include/core/ItfCoreLibTab.h"
	.byte	0x3
	.uleb128 0x10
	.uleb128 0x1c
	.byte	0x7
	.uaword	.Ldebug_macro12
	.file 29 "./src/apps/App01/AUTO_CEN_TTC2390/Cfg_LibRegistry.h"
	.byte	0x3
	.uleb128 0x49
	.uleb128 0x1d
	.byte	0x1
	.uleb128 0x10
	.string	"__CFGLIBREGISTRY__ "
	.file 30 "./src/apps/App01/AUTO_CEN_TTC2390/Cfg_PtcDmx.h"
	.byte	0x3
	.uleb128 0x12
	.uleb128 0x1e
	.byte	0x1
	.uleb128 0x10
	.string	"__CFG_PTCDMX_H__ "
	.byte	0x4
	.file 31 "./src/apps/App01/AUTO_CEN_TTC2390/Cfg_PtcUds.h"
	.byte	0x3
	.uleb128 0x13
	.uleb128 0x1f
	.byte	0x1
	.uleb128 0x10
	.string	"__CFG_PTCUDS_H__ "
	.byte	0x4
	.byte	0x4
	.byte	0x4
	.byte	0x3
	.uleb128 0x11
	.uleb128 0x4
	.byte	0x7
	.uaword	.Ldebug_macro13
	.byte	0x4
	.file 32 "./include/core/ItfCoreEcu.h"
	.byte	0x3
	.uleb128 0x12
	.uleb128 0x20
	.byte	0x7
	.uaword	.Ldebug_macro14
	.byte	0x4
	.file 33 "./include/core/ItfCorePin.h"
	.byte	0x3
	.uleb128 0x14
	.uleb128 0x21
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREPIN__ "
	.file 34 "./include/core/pin/ItfCorePinTtc2xxx.h"
	.byte	0x3
	.uleb128 0x20
	.uleb128 0x22
	.byte	0x7
	.uaword	.Ldebug_macro15
	.byte	0x4
	.byte	0x4
	.file 35 "./include/core/ItfCoreApp.h"
	.byte	0x3
	.uleb128 0x15
	.uleb128 0x23
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREAPP__ "
	.byte	0x3
	.uleb128 0xd
	.uleb128 0x5
	.byte	0x7
	.uaword	.Ldebug_macro16
	.byte	0x4
	.byte	0x3
	.uleb128 0xf
	.uleb128 0x6
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCORETYPES__ "
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro17
	.byte	0x4
	.file 36 "./src/apps/App01/AUTO_CEN_TTC2390/App_ErrDefine.h"
	.byte	0x3
	.uleb128 0x18
	.uleb128 0x24
	.byte	0x1
	.uleb128 0x10
	.string	"__APP_ERRDEFINE_H__ "
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro18
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro19
	.byte	0x4
	.byte	0x3
	.uleb128 0x17
	.uleb128 0xb
	.byte	0x7
	.uaword	.Ldebug_macro20
	.byte	0x4
	.file 37 "./include/basic/ItfBasMath.h"
	.byte	0x3
	.uleb128 0x18
	.uleb128 0x25
	.byte	0x7
	.uaword	.Ldebug_macro21
	.byte	0x4
	.file 38 "./include/ItfAppCode.h"
	.byte	0x3
	.uleb128 0x1a
	.uleb128 0x26
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFAPPCODE__ "
	.file 39 "./src/apps/App01/AUTO_CEN_TTC2390/App_LibTab.h"
	.byte	0x3
	.uleb128 0x10
	.uleb128 0x27
	.byte	0x1
	.uleb128 0x10
	.string	"__APP_LIBTAB_H__ "
	.file 40 "./include/core/ItfCoreAllObj.h"
	.byte	0x3
	.uleb128 0x13
	.uleb128 0x28
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREALLOBJ__ "
	.file 41 "./include/basic/ItfBasEleErr.h"
	.byte	0x3
	.uleb128 0xf
	.uleb128 0x29
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBASELEERR__ "
	.byte	0x4
	.file 42 "./include/core/ItfCoreExc.h"
	.byte	0x3
	.uleb128 0x11
	.uleb128 0x2a
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREEXC__ "
	.byte	0x4
	.byte	0x3
	.uleb128 0x12
	.uleb128 0x7
	.byte	0x7
	.uaword	.Ldebug_macro22
	.byte	0x4
	.file 43 "./include/core/ItfCoreCanSigRec.h"
	.byte	0x3
	.uleb128 0x13
	.uleb128 0x2b
	.byte	0x1
	.uleb128 0x3c
	.string	"__ITFCORECANSIGREC__ "
	.file 44 "./include/basic/ItfBasConv.h"
	.byte	0x3
	.uleb128 0x41
	.uleb128 0x2c
	.byte	0x1
	.uleb128 0x6e
	.string	"__ITFBASCONV__ "
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro23
	.byte	0x4
	.file 45 "./include/library/standard/ItfBloFla.h"
	.byte	0x3
	.uleb128 0x18
	.uleb128 0x2d
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREFLASET__ "
	.byte	0x3
	.uleb128 0x11
	.uleb128 0x8
	.byte	0x1
	.uleb128 0x10
	.string	"__APP_DB_H__ "
	.file 46 "./src/apps/App01/AUTO_CEN_TTC2390/App_DefEnu.h"
	.byte	0x3
	.uleb128 0x15
	.uleb128 0x2e
	.byte	0x7
	.uaword	.Ldebug_macro24
	.byte	0x4
	.byte	0x4
	.byte	0x1
	.uleb128 0x15
	.string	"FLA_SET_MAX_REC 126"
	.byte	0x4
	.file 47 "./include/library/standard/ItfBloSil.h"
	.byte	0x3
	.uleb128 0x19
	.uleb128 0x2f
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCORESIL__ "
	.file 48 "./include/library/standard/ItfBloErr.h"
	.byte	0x3
	.uleb128 0x10
	.uleb128 0x30
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBLOERR__ "
	.file 49 "./src/apps/App01/AUTO_CEN_TTC2390/App_ErrBitPos.h"
	.byte	0x3
	.uleb128 0x11
	.uleb128 0x31
	.byte	0x7
	.uaword	.Ldebug_macro25
	.byte	0x4
	.byte	0x1
	.uleb128 0x15
	.string	"DM_ERR_CNT_MAX 8"
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro26
	.byte	0x4
	.file 50 "./include/library/standard/ItfBloAdc.h"
	.byte	0x3
	.uleb128 0x1b
	.uleb128 0x32
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBLOADC__ "
	.byte	0x4
	.file 51 "./include/library/standard/ItfBloDac.h"
	.byte	0x3
	.uleb128 0x1c
	.uleb128 0x33
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBLODAC__ "
	.byte	0x4
	.file 52 "./include/library/standard/ItfBloCBus.h"
	.byte	0x3
	.uleb128 0x1d
	.uleb128 0x34
	.byte	0x7
	.uaword	.Ldebug_macro27
	.byte	0x4
	.file 53 "./include/library/standard/ItfBloCBuf.h"
	.byte	0x3
	.uleb128 0x1e
	.uleb128 0x35
	.byte	0x7
	.uaword	.Ldebug_macro28
	.byte	0x4
	.file 54 "./include/library/standard/ItfBloCSnd.h"
	.byte	0x3
	.uleb128 0x1f
	.uleb128 0x36
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBLOCSND__ "
	.byte	0x4
	.file 55 "./include/library/standard/ItfBloCRcv.h"
	.byte	0x3
	.uleb128 0x20
	.uleb128 0x37
	.byte	0x7
	.uaword	.Ldebug_macro29
	.byte	0x4
	.file 56 "./include/library/standard/ItfBloLBus.h"
	.byte	0x3
	.uleb128 0x21
	.uleb128 0x38
	.byte	0x1
	.uleb128 0x9
	.string	"__ITFBLOLBUS__ "
	.file 57 "./include/core/ItfCoreLin.h"
	.byte	0x3
	.uleb128 0xc
	.uleb128 0x39
	.byte	0x7
	.uaword	.Ldebug_macro30
	.byte	0x4
	.byte	0x4
	.file 58 "./src/apps/App01/AUTO_CEN_TTC2390/Cfg_LibCustomer.h"
	.byte	0x3
	.uleb128 0x24
	.uleb128 0x3a
	.byte	0x1
	.uleb128 0x10
	.string	"__CFGLIBCUSTOMER__ "
	.file 59 "./include/library/signal/SigDbo/ItfSigDbo.h"
	.byte	0x3
	.uleb128 0x16
	.uleb128 0x3b
	.byte	0x1
	.uleb128 0x52
	.string	"__ITFSIGDBO__ "
	.byte	0x4
	.file 60 "./include/library/signal/SigDeadTim/ItfSigDeadTim.h"
	.byte	0x3
	.uleb128 0x17
	.uleb128 0x3c
	.byte	0x1
	.uleb128 0x5e
	.string	"__ITFSIGDEADTIM__ "
	.byte	0x4
	.file 61 "./include/library/signal/SigDelay/ItfSigDelay.h"
	.byte	0x3
	.uleb128 0x18
	.uleb128 0x3d
	.byte	0x1
	.uleb128 0x69
	.string	"__ITFSIGDELAY__ "
	.byte	0x4
	.file 62 "./include/library/signal/SigFloatMath/ItfSigFloatMath.h"
	.byte	0x3
	.uleb128 0x19
	.uleb128 0x3e
	.byte	0x7
	.uaword	.Ldebug_macro31
	.byte	0x4
	.file 63 "./include/library/signal/SigI/ItfSigI.h"
	.byte	0x3
	.uleb128 0x1a
	.uleb128 0x3f
	.byte	0x1
	.uleb128 0x73
	.string	"__ITFSIGI__ "
	.file 64 "./include/basic/ItfBasStruc.h"
	.byte	0x3
	.uleb128 0x77
	.uleb128 0x40
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBASSTRUC__ "
	.byte	0x4
	.byte	0x4
	.file 65 "./include/library/signal/SigInAnaDbl/ItfSigInAnaDbl.h"
	.byte	0x3
	.uleb128 0x1b
	.uleb128 0x41
	.byte	0x7
	.uaword	.Ldebug_macro32
	.byte	0x4
	.file 66 "./include/library/signal/SigLut/ItfSigLut.h"
	.byte	0x3
	.uleb128 0x1c
	.uleb128 0x42
	.byte	0x1
	.uleb128 0xb0
	.string	"__ITFSIGLUT__ "
	.file 67 "./include/basic/ItfBasEleTimer.h"
	.byte	0x3
	.uleb128 0xb6
	.uleb128 0x43
	.byte	0x7
	.uaword	.Ldebug_macro33
	.byte	0x4
	.byte	0x4
	.file 68 "./include/library/signal/SigLutd/ItfSigLutd.h"
	.byte	0x3
	.uleb128 0x1d
	.uleb128 0x44
	.byte	0x1
	.uleb128 0xc6
	.string	"__ITFSIGLUTD__ "
	.byte	0x4
	.file 69 "./include/library/signal/SigPdt1/ItfSigPdt1.h"
	.byte	0x3
	.uleb128 0x1e
	.uleb128 0x45
	.byte	0x1
	.uleb128 0xa2
	.string	"__ItfSIGPDT1__ "
	.byte	0x4
	.file 70 "./include/library/signal/SigPid/ItfSigPid.h"
	.byte	0x3
	.uleb128 0x1f
	.uleb128 0x46
	.byte	0x1
	.uleb128 0xe0
	.string	"__ITFSIGPWMPID__ "
	.byte	0x4
	.file 71 "./include/library/signal/SigPt1/ItfSigPt1.h"
	.byte	0x3
	.uleb128 0x20
	.uleb128 0x47
	.byte	0x1
	.uleb128 0x85
	.string	"__ITFSIGPT1__ "
	.byte	0x4
	.file 72 "./include/library/signal/SigRamp/ItfSigRamp.h"
	.byte	0x3
	.uleb128 0x21
	.uleb128 0x48
	.byte	0x1
	.uleb128 0xc1
	.string	"__ITFSIGRAMP__ "
	.byte	0x4
	.file 73 "./include/library/signal/SigSwd/ItfSigSwd.h"
	.byte	0x3
	.uleb128 0x22
	.uleb128 0x49
	.byte	0x1
	.uleb128 0x3b
	.string	"__ITFSIGSWD__ "
	.byte	0x4
	.file 74 "./include/library/signal/SigSwiDbl/ItfSigSwiDbl.h"
	.byte	0x3
	.uleb128 0x23
	.uleb128 0x4a
	.byte	0x1
	.uleb128 0x69
	.string	"ITFSIGSWIDBL_H_ "
	.byte	0x4
	.file 75 "./include/library/signal/SigTrigger/ItfSigTrigger.h"
	.byte	0x3
	.uleb128 0x24
	.uleb128 0x4b
	.byte	0x1
	.uleb128 0x5a
	.string	"ITFSIGTRIGGER_H_ "
	.byte	0x4
	.file 76 "./include/protocol/PtcDmx/ItfPtcDmx.h"
	.byte	0x3
	.uleb128 0x28
	.uleb128 0x4c
	.byte	0x7
	.uaword	.Ldebug_macro34
	.byte	0x4
	.file 77 "./include/protocol/PtcUds/ItfPtcUds.h"
	.byte	0x3
	.uleb128 0x29
	.uleb128 0x4d
	.byte	0x7
	.uaword	.Ldebug_macro35
	.byte	0x4
	.byte	0x4
	.byte	0x4
	.file 78 "./src/apps/App01/AUTO_CEN_TTC2390/App_Db_Acc.h"
	.byte	0x3
	.uleb128 0x15
	.uleb128 0x4e
	.byte	0x1
	.uleb128 0x10
	.string	"__APP_DB_ACC_H__ "
	.byte	0x4
	.byte	0x4
	.byte	0x4
	.file 79 "./src/apps/App01/AppCode.h"
	.byte	0x3
	.uleb128 0x1b
	.uleb128 0x4f
	.byte	0x1
	.uleb128 0xa
	.string	"__APPCODE__ "
	.byte	0x4
	.byte	0x3
	.uleb128 0x1c
	.uleb128 0x9
	.byte	0x1
	.uleb128 0x7
	.string	"DATASET_H "
	.file 80 "src/apps/App01/Dataset/ReadParametersIntFlash.h"
	.byte	0x3
	.uleb128 0xc
	.uleb128 0x50
	.byte	0x7
	.uaword	.Ldebug_macro36
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro37
	.byte	0x4
	.byte	0x3
	.uleb128 0x1d
	.uleb128 0xc
	.byte	0x1
	.uleb128 0x7
	.string	"BMS_MULTIC_UDS_MNGT_H "
	.byte	0x4
	.byte	0x3
	.uleb128 0x1e
	.uleb128 0xe
	.byte	0x1
	.uleb128 0x7
	.string	"UDS_DATASET_WRITE_H "
	.byte	0x4
	.byte	0x3
	.uleb128 0x1f
	.uleb128 0xd
	.byte	0x1
	.uleb128 0x6
	.string	"READHARDWAREINFO_H "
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
.section .debug_macro,"G",@progbits,wm4.yvals.h.19.b1f5e423a4a48e04899f32c8ec8873fb,comdat
.Ldebug_macro2:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x13
	.string	"_YVALS "
	.byte	0x1
	.uleb128 0x14
	.string	"_GCC0X (4 <= __GNUC__ && 3 <= __GNUC_MINOR__)"
	.byte	0x1
	.uleb128 0x16
	.string	"_CPPLIB_VER 530"
	.byte	0x1
	.uleb128 0x5d
	.string	"_C99 "
	.byte	0x1
	.uleb128 0x60
	.string	"_ECPP "
	.byte	0x1
	.uleb128 0x63
	.string	"_NO_MT "
	.byte	0x2
	.uleb128 0x70
	.string	"__STDC_IEC_559__"
	.byte	0x2
	.uleb128 0x75
	.string	"__STDC_IEC_559_COMPLEX__"
	.byte	0x1
	.uleb128 0x7f
	.string	"__STDC_LIB_EXT1__ 200509L"
	.byte	0x1
	.uleb128 0x83
	.string	"__STDC_WANT_LIB_EXT1__ 1"
	.byte	0x1
	.uleb128 0x18b
	.string	"_D0 3"
	.byte	0x1
	.uleb128 0x18c
	.string	"_DLONG 0"
	.byte	0x1
	.uleb128 0x18d
	.string	"_LBIAS 0x3fe"
	.byte	0x1
	.uleb128 0x18e
	.string	"_LOFF 4"
	.byte	0x1
	.uleb128 0x18f
	.string	"_FPP_TYPE _FPP_TRICORE"
	.byte	0x1
	.uleb128 0x191
	.string	"_MACH_PDT __PTRDIFF_TYPE__"
	.byte	0x1
	.uleb128 0x192
	.string	"_GCC_PTRDIFF_T "
	.byte	0x1
	.uleb128 0x195
	.string	"_MACH_SZT __SIZE_TYPE__"
	.byte	0x1
	.uleb128 0x196
	.string	"_GCC_SIZE_T "
	.byte	0x1
	.uleb128 0x199
	.string	"_MACH_I32 __INT32_TYPE__"
	.byte	0x1
	.uleb128 0x19d
	.string	"_FARDATA __attribute__((fardata))"
	.byte	0x1
	.uleb128 0x19e
	.string	"_FARBSS __attribute__((fardata))"
	.byte	0x1
	.uleb128 0x1e6
	.string	"_LLONG 0"
	.byte	0x1
	.uleb128 0x1ea
	.string	"_RSIZE_MAX ((_Sizet)(-1) >> 1)"
	.byte	0x2
	.uleb128 0x1f7
	.string	"_HAS_POSIX_C_LIB"
	.byte	0x1
	.uleb128 0x1f9
	.string	"_BINARY 0x10000"
	.byte	0x1
	.uleb128 0x1fa
	.string	"_TEXT 0x0"
	.byte	0x1
	.uleb128 0x202
	.string	"_HAS_C9X 1"
	.byte	0x1
	.uleb128 0x20d
	.string	"_IS_WRS 0"
	.byte	0x1
	.uleb128 0x22a
	.string	"_HAS_C9X_IMAGINARY_TYPE 0"
	.byte	0x1
	.uleb128 0x22e
	.string	"_IS_EMBEDDED 1"
	.byte	0x1
	.uleb128 0x242
	.string	"_HAS_EXCEPTIONS 1"
	.byte	0x1
	.uleb128 0x250
	.string	"_HAS_NAMESPACE 1"
	.byte	0x1
	.uleb128 0x271
	.string	"_MULTI_THREAD 0"
	.byte	0x1
	.uleb128 0x277
	.string	"_GLOBAL_LOCALE 0"
	.byte	0x1
	.uleb128 0x278
	.string	"_FILE_OP_LOCKS 0"
	.byte	0x1
	.uleb128 0x279
	.string	"_IOSTREAM_OP_LOCKS 0"
	.byte	0x1
	.uleb128 0x27c
	.string	"_COMPILER_TLS 0"
	.byte	0x1
	.uleb128 0x27d
	.string	"_TLS_QUAL "
	.byte	0x1
	.uleb128 0x280
	.string	"_ADDED_C_LIB 1"
	.byte	0x1
	.uleb128 0x284
	.string	"_HAS_CHAR16_T_LANGUAGE_SUPPORT (defined(__cplusplus) && 4 <= __GNUC__ && 4 <= __GNUC_MINOR__)"
	.byte	0x1
	.uleb128 0x289
	.string	"_HAS_FIXED_POINT 1"
	.byte	0x1
	.uleb128 0x28d
	.string	"_HAS_IMMUTABLE_SETS 1"
	.byte	0x1
	.uleb128 0x296
	.string	"_HAS_STRICT_CONFORMANCE 0"
	.byte	0x1
	.uleb128 0x29a
	.string	"_HAS_TRADITIONAL_IOSTREAMS (!_HAS_STRICT_CONFORMANCE)"
	.byte	0x1
	.uleb128 0x29f
	.string	"_HAS_TRADITIONAL_ITERATORS 0"
	.byte	0x1
	.uleb128 0x2a3
	.string	"_HAS_TRADITIONAL_POS_TYPE 0"
	.byte	0x1
	.uleb128 0x2a7
	.string	"_HAS_TRADITIONAL_STL (!_HAS_STRICT_CONFORMANCE)"
	.byte	0x1
	.uleb128 0x2ac
	.string	"_HAS_TR1 0"
	.byte	0x1
	.uleb128 0x2af
	.string	"_HAS_TR1_DECLARATIONS _HAS_TR1"
	.byte	0x1
	.uleb128 0x2b2
	.string	"_HAS_TR1_IMPORTS _HAS_TR1"
	.byte	0x1
	.uleb128 0x2b6
	.string	"_HAS_CONSTEXPR 0"
	.byte	0x1
	.uleb128 0x2b8
	.string	"_CONST_DATA const"
	.byte	0x1
	.uleb128 0x2b9
	.string	"_CONST_FUN "
	.byte	0x1
	.uleb128 0x2bc
	.string	"_HAS_CPP0X 0"
	.byte	0x1
	.uleb128 0x2c0
	.string	"_HAS_DECLTYPE 0"
	.byte	0x1
	.uleb128 0x2c4
	.string	"_HAS_FUNCTION_DELETE 0"
	.byte	0x1
	.uleb128 0x2c8
	.string	"_HAS_INITIALIZER_LISTS !_IS_EMBEDDED"
	.byte	0x1
	.uleb128 0x2ce
	.string	"_HAS_RVALUE_REFERENCES 0"
	.byte	0x1
	.uleb128 0x2da
	.string	"_HAS_NEW_RVALUE_REFERENCES 0"
	.byte	0x1
	.uleb128 0x2e2
	.string	"_REFREF &"
	.byte	0x1
	.uleb128 0x2e3
	.string	"_VALREF "
	.byte	0x1
	.uleb128 0x2e8
	.string	"_HAS_STATIC_ASSERT 1"
	.byte	0x1
	.uleb128 0x2f4
	.string	"_HAS_VARIADIC_TEMPLATES 0"
	.byte	0x1
	.uleb128 0x2f6
	.string	"_DOTS "
	.byte	0x1
	.uleb128 0x2fc
	.string	"_EXP_OP "
	.byte	0x1
	.uleb128 0x300
	.string	"_USE_EXISTING_SYSTEM_NAMES 1"
	.byte	0x1
	.uleb128 0x37e
	.string	"_STD_BEGIN "
	.byte	0x1
	.uleb128 0x37f
	.string	"_STD_END "
	.byte	0x1
	.uleb128 0x380
	.string	"_STD "
	.byte	0x1
	.uleb128 0x382
	.string	"_X_STD_BEGIN "
	.byte	0x1
	.uleb128 0x383
	.string	"_X_STD_END "
	.byte	0x1
	.uleb128 0x384
	.string	"_XSTD "
	.byte	0x1
	.uleb128 0x386
	.string	"_C_STD_BEGIN "
	.byte	0x1
	.uleb128 0x387
	.string	"_C_STD_END "
	.byte	0x1
	.uleb128 0x388
	.string	"_CSTD "
	.byte	0x1
	.uleb128 0x38a
	.string	"_C_LIB_DECL "
	.byte	0x1
	.uleb128 0x38b
	.string	"_END_C_LIB_DECL "
	.byte	0x1
	.uleb128 0x38c
	.string	"_EXTERN_C "
	.byte	0x1
	.uleb128 0x38d
	.string	"_END_EXTERN_C "
	.byte	0x1
	.uleb128 0x393
	.string	"_Restrict "
	.byte	0
.section .debug_macro,"G",@progbits,wm4.stdarg.h.6.927f96d2f7c6706c1c52d43526dd1a9e,comdat
.Ldebug_macro3:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x6
	.string	"_STDARG "
	.byte	0x2
	.uleb128 0xa
	.string	"__need___va_list"
	.byte	0x1
	.uleb128 0xb
	.string	"__GNUC_VA_LIST "
	.byte	0x1
	.uleb128 0xd
	.string	"va_start(v,l) __builtin_va_start(v,l)"
	.byte	0x1
	.uleb128 0xe
	.string	"va_end(v) __builtin_va_end(v)"
	.byte	0x1
	.uleb128 0xf
	.string	"va_arg(v,l) __builtin_va_arg(v,l)"
	.byte	0x1
	.uleb128 0x10
	.string	"va_copy(d,s) __builtin_va_copy(d,s)"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.yvals.h.934.a87f2c1e73c44c25874f2a1c70874d47,comdat
.Ldebug_macro4:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x3a6
	.string	"_CDECL "
	.byte	0x1
	.uleb128 0x3a7
	.string	"_CCDECL "
	.byte	0x1
	.uleb128 0x3a8
	.string	"_CRTDECL "
	.byte	0x1
	.uleb128 0x3a9
	.string	"_CTHIS "
	.byte	0x1
	.uleb128 0x3aa
	.string	"_PCDECL "
	.byte	0x1
	.uleb128 0x3ab
	.string	"_THIS "
	.byte	0x1
	.uleb128 0x3ad
	.string	"_CRTIMP "
	.byte	0x1
	.uleb128 0x3ae
	.string	"_CRTIMP2 "
	.byte	0x1
	.uleb128 0x3af
	.string	"_CRTIMP2P "
	.byte	0x1
	.uleb128 0x3b0
	.string	"_CRTIMPX "
	.byte	0x1
	.uleb128 0x3b1
	.string	"_MRTIMP2 _CRTIMP2"
	.byte	0x1
	.uleb128 0x3b2
	.string	"_MRTIMP2NP "
	.byte	0x1
	.uleb128 0x3b4
	.string	"_MRTIMP2_NCEE "
	.byte	0x1
	.uleb128 0x3b5
	.string	"_MRTIMP2_NCEEPURE "
	.byte	0x1
	.uleb128 0x3b6
	.string	"_MRTIMP2_NPURE_NCEEPURE "
	.byte	0x1
	.uleb128 0x3b8
	.string	"_THROW_N(x,y) _THROW_NCEE(x, y)"
	.byte	0x1
	.uleb128 0x3d8
	.string	"_LONGLONG long long"
	.byte	0x1
	.uleb128 0x3d9
	.string	"_ULONGLONG unsigned long long"
	.byte	0x1
	.uleb128 0x3da
	.string	"_LLONG_MAX 0x7fffffffffffffffLL"
	.byte	0x1
	.uleb128 0x3db
	.string	"_ULLONG_MAX 0xffffffffffffffffULL"
	.byte	0x1
	.uleb128 0x40a
	.string	"_DBIAS 0x3fe"
	.byte	0x1
	.uleb128 0x40b
	.string	"_DOFF 4"
	.byte	0x1
	.uleb128 0x40c
	.string	"_FBIAS 0x7e"
	.byte	0x1
	.uleb128 0x40d
	.string	"_FOFF 7"
	.byte	0x1
	.uleb128 0x410
	.string	"_BITS_BYTE 8"
	.byte	0x1
	.uleb128 0x411
	.string	"_C2 1"
	.byte	0x1
	.uleb128 0x412
	.string	"_MBMAX 8"
	.byte	0x1
	.uleb128 0x413
	.string	"_ILONG 1"
	.byte	0x1
	.uleb128 0x41a
	.string	"_CSIGN 1"
	.byte	0x1
	.uleb128 0x41d
	.string	"_MAX_EXP_DIG 8"
	.byte	0x1
	.uleb128 0x41e
	.string	"_MAX_INT_DIG 32"
	.byte	0x1
	.uleb128 0x41f
	.string	"_MAX_SIG_DIG 48"
	.byte	0x1
	.uleb128 0x455
	.string	"_WCMIN (-_WCMAX - _C2)"
	.byte	0x1
	.uleb128 0x456
	.string	"_WCMAX 0x7fffffff"
	.byte	0x1
	.uleb128 0x46d
	.string	"NULL ((void *)0)"
	.byte	0x1
	.uleb128 0x47b
	.string	"_SIGABRT 6"
	.byte	0x1
	.uleb128 0x47c
	.string	"_SIGMAX 44"
	.byte	0x1
	.uleb128 0x493
	.string	"_EXFAIL 1"
	.byte	0x1
	.uleb128 0x49a
	.string	"_FNAMAX 260"
	.byte	0x1
	.uleb128 0x49b
	.string	"_FOPMAX 20"
	.byte	0x1
	.uleb128 0x49c
	.string	"_TNAMAX 16"
	.byte	0x1
	.uleb128 0x49e
	.string	"_FD_TYPE signed char"
	.byte	0x2
	.uleb128 0x49f
	.string	"_FD_TYPE"
	.byte	0x1
	.uleb128 0x4a0
	.string	"_FD_TYPE signed long"
	.byte	0x1
	.uleb128 0x4a1
	.string	"_FD_NO(str) ((str)->_Handle)"
	.byte	0x1
	.uleb128 0x4a2
	.string	"_FD_VALID(fd) (0 <= (fd))"
	.byte	0x1
	.uleb128 0x4a3
	.string	"_FD_INVALID (-1)"
	.byte	0x1
	.uleb128 0x4a4
	.string	"_SYSCH(x) x"
	.byte	0x1
	.uleb128 0x4ad
	.string	"_MEMBND 3U"
	.byte	0x1
	.uleb128 0x4b1
	.string	"_CPS 1000"
	.byte	0x1
	.uleb128 0x4b2
	.string	"_TBIAS ((70 * 365LU + 17) * 86400)"
	.byte	0x1
	.uleb128 0x4cd
	.string	"_BEGIN_LOCK(kind) {"
	.byte	0x1
	.uleb128 0x4ce
	.string	"_END_LOCK() }"
	.byte	0x1
	.uleb128 0x4d0
	.string	"_Locksyslock(x) (void)0"
	.byte	0x1
	.uleb128 0x4d1
	.string	"_Unlocksyslock(x) (void)0"
	.byte	0x1
	.uleb128 0x4d5
	.string	"_LOCK_LOCALE 0"
	.byte	0x1
	.uleb128 0x4d6
	.string	"_LOCK_MALLOC 1"
	.byte	0x1
	.uleb128 0x4d7
	.string	"_LOCK_STREAM 2"
	.byte	0x1
	.uleb128 0x4d8
	.string	"_LOCK_DEBUG 3"
	.byte	0x1
	.uleb128 0x4d9
	.string	"_MAX_LOCK 4"
	.byte	0x1
	.uleb128 0x4df
	.string	"_MAYBE_LOCK if (_Locktype == _LOCK_MALLOC || _Locktype == _LOCK_DEBUG)"
	.byte	0x1
	.uleb128 0x549
	.string	"_NO_RETURN(fun) void fun __attribute__((__noreturn__))"
	.byte	0x1
	.uleb128 0x55a
	.string	"_NO_RETURN_MEMBER(fun) void fun"
	.byte	0x1
	.uleb128 0x55e
	.string	"offsetof(T,M) __builtin_offsetof(T,M)"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.string.h.19.8d3bbc671aa6283962681b5054f9e85b,comdat
.Ldebug_macro5:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x13
	.string	"_SIZE_T "
	.byte	0x1
	.uleb128 0x14
	.string	"_SIZET "
	.byte	0x1
	.uleb128 0x15
	.string	"_BSD_SIZE_T_DEFINED_ "
	.byte	0x1
	.uleb128 0x16
	.string	"_SIZE_T_DEFINED "
	.byte	0x1
	.uleb128 0x17
	.string	"_STD_USING_SIZE_T "
	.byte	0x1
	.uleb128 0x5c
	.string	"_Const_return "
	.byte	0x1
	.uleb128 0x66
	.string	"_MEMCHR "
	.byte	0x1
	.uleb128 0x80
	.string	"_ERRNO_T_DEFINED "
	.byte	0x1
	.uleb128 0x85
	.string	"_RSIZE_T_DEFINED "
	.byte	0
.section .debug_macro,"G",@progbits,wm4.autoconfig.h.9.44b6aed3e13c7ac5b1ac70c1066b6cf1,comdat
.Ldebug_macro6:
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
.section .debug_macro,"G",@progbits,wm4.ItfGlobal.h.18.07fa853e50f59d021413b1d08a248072,comdat
.Ldebug_macro7:
	.uahalf	0x4
	.byte	0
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
	.byte	0x2
	.uleb128 0x2e
	.string	"NULL"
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
.Ldebug_macro8:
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
.section .debug_macro,"G",@progbits,wm4.ItfCoreBoardBasic.h.11.58fbf53e03b7fcbeb73e91844f6902c1,comdat
.Ldebug_macro9:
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
.Ldebug_macro10:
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
.Ldebug_macro11:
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
.section .debug_macro,"G",@progbits,wm4.ItfCoreLibTab.h.11.b5ab0fa7d3fcd416760eaf8e882a2b9a,comdat
.Ldebug_macro12:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREBLOTAB__ "
	.byte	0x1
	.uleb128 0x12
	.string	"CORE_OBJ_OFFSET 200"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfCoreVer.h.11.ad83a067d58661b9b43e6d7e29482970,comdat
.Ldebug_macro13:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREVER__ "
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
.Ldebug_macro14:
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
.Ldebug_macro15:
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
.Ldebug_macro16:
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
.Ldebug_macro17:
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
.Ldebug_macro18:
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
.Ldebug_macro19:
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
.section .debug_macro,"G",@progbits,wm4.ItfBasOut.h.11.d7aa328f72c33fa0ca13b7aa667cc352,comdat
.Ldebug_macro20:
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
.section .debug_macro,"G",@progbits,wm4.ItfBasMath.h.11.2daa29159bbf752a90b5796f3cdccea0,comdat
.Ldebug_macro21:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBASMATH__ "
	.byte	0x1
	.uleb128 0x10
	.string	"CRC_VALUE_IMPOSSIBLE 0"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfCoreDb.h.11.d102305007e6d25305e583722776387e,comdat
.Ldebug_macro22:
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
.Ldebug_macro23:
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
.Ldebug_macro24:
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
.Ldebug_macro25:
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
.Ldebug_macro26:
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
.Ldebug_macro27:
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
.Ldebug_macro28:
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
.Ldebug_macro29:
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
.Ldebug_macro30:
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
.section .debug_macro,"G",@progbits,wm4.ItfSigFloatMath.h.87.449e82e883ad31d6d7ab974d76c41fc4,comdat
.Ldebug_macro31:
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
.Ldebug_macro32:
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
.Ldebug_macro33:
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
.Ldebug_macro34:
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
.Ldebug_macro35:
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
.section .debug_macro,"G",@progbits,wm4.ReadParametersIntFlash.h.8.38407d9e7e8b91d7759a886000f32761,comdat
.Ldebug_macro36:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x8
	.string	"READ_PARAMETERS_INT_FLASH_H "
	.byte	0x1
	.uleb128 0x18
	.string	"DATASET_PAIR_SIZE (32U)"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.Dataset.h.20.4b0e40e4fdbe3513f86dcab34104a60c,comdat
.Ldebug_macro37:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x14
	.string	"DATASET_LIFECYCLE_TIMEOUT_MS (1000UL)"
	.byte	0x1
	.uleb128 0x17
	.string	"DATASET_LIFECYCLE_FALLBACK_MS (2000UL)"
	.byte	0x1
	.uleb128 0x1a
	.string	"DATASET_TRAP_LOCK_FDS0 (0x01U)"
	.byte	0x1
	.uleb128 0x1c
	.string	"DATASET_TRAP_LOCK_FDS1 (0x02U)"
	.byte	0x1
	.uleb128 0x1e
	.string	"DATASET_TRAP_INFO_SIZE (20U)"
	.byte	0x1
	.uleb128 0x21
	.string	"DATASET_TRAP_TYPE_NONE ((TUint8)TRAP_TYPE_NONE)"
	.byte	0x1
	.uleb128 0x22
	.string	"DATASET_TRAP_TYPE_UNKNOWN ((TUint8)TRAP_TYPE_UNKNOWN)"
	.byte	0x1
	.uleb128 0x23
	.string	"DATASET_TRAP_TTC_C4_T6_DIE ((TUint8)E_TTC_TRAP_C4_T6_DIE)"
	.byte	0
.section .debug_line,"",@progbits
.Ldebug_line0:
.section .debug_str,"",@progbits
.LASF8:
	.string	"ptCoreOut"
.LASF2:
	.string	"u8Index"
.LASF3:
	.string	"u16DevStp"
.LASF6:
	.string	"u32RelCondBits"
.LASF0:
	.string	"u8Major"
.LASF4:
	.string	"u16Stamp"
.LASF1:
	.string	"u8Minor"
.LASF7:
	.string	"ptCoreInp"
.LASF5:
	.string	"u32SetCondBits"
	.extern	vUdsMngtShutdown,STT_FUNC,0
	.extern	eUdsDatasetWriteShutdown,STT_FUNC,0
	.extern	eDatasetAppShutDown,STT_FUNC,0
	.extern	boUdsDatasetWriteAllowsCalibrationUse,STT_FUNC,0
	.extern	vUdsDatasetWriteRun,STT_FUNC,0
	.extern	vUdsDatasetReadRun,STT_FUNC,0
	.extern	vUdsMngtRun,STT_FUNC,0
	.extern	vDatasetAppRun,STT_FUNC,0
	.extern	vUdsDatasetReadReset,STT_FUNC,0
	.extern	vDatasetAppInit,STT_FUNC,0
	.extern	vUdsMngtInit,STT_FUNC,0
	.extern	vCoreSetEngineOn,STT_FUNC,0
	.extern	cpchCoreEnvType,STT_FUNC,0
	.extern	cpchCoreEcuType,STT_FUNC,0
	.extern	eCoreVersSetAppInfoExtended,STT_FUNC,0
	.extern	eCoreVersSetAppInfo,STT_FUNC,0
	.extern	eDatasetAppStartUp,STT_FUNC,0
	.extern	vDatasetAppTrapCheck,STT_FUNC,0
	.extern	vPrint,STT_FUNC,0
	.extern	gDb_tRamGeneralApp1_1,STT_OBJECT,72
	.ident	"GCC: (HighTec Release HDP-v4.9.4.1-11fcedf) 4.9.4 build on 2020-09-01"
