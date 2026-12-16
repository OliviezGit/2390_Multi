	.file	"Dataset.c"
.section .text,"ax",@progbits
.Ltext0:
.section .text.eDatasetStatus,"ax",@progbits
	.align 1
	.type	eDatasetStatus, @function
eDatasetStatus:
.LFB0:
	.file 1 "src/apps/App01/Dataset/Dataset.c"
	.loc 1 26 0
.LVL0:
	mov.aa	%a14, %SP
.LCFI0:
	.loc 1 27 0
	addi	%d4, %d4, 30
.LVL1:
	ge.u	%d15, %d4, 31
	jnz	%d15, .L2
	movh.a	%a15, hi:.L4
	lea	%a15, [%a15] lo:.L4
	addsc.a	%a15, %a15, %d4, 2
	ji	%a15
	.align 2
	.align 2
.L4:
	.code32
	j	.L3
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L5
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L9
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L7
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L2
	.code32
	j	.L8
.L8:
	.loc 1 29 0
	mov	%d2, 1
	ret
.L3:
	.loc 1 31 0
	mov	%d2, 4
	ret
.L5:
	.loc 1 32 0
	mov	%d2, 5
	ret
.L7:
	.loc 1 33 0
	mov	%d2, 6
	ret
.L2:
	.loc 1 34 0
	mov	%d2, 3
	ret
.L9:
	.loc 1 30 0
	mov	%d2, 2
	.loc 1 36 0
	ret
.LFE0:
	.size	eDatasetStatus, .-eDatasetStatus
.section .text.boDatasetListMappingValid,"ax",@progbits
	.align 1
	.type	boDatasetListMappingValid, @function
boDatasetListMappingValid:
.LFB1:
	.loc 1 44 0
.LVL2:
	mov.aa	%a14, %SP
.LCFI1:
	.loc 1 48 0
	ld.hu	%d7, [%a4] 6
.LVL3:
	.loc 1 51 0
	ld.w	%d2, [%a4] 20
	jz	%d2, .L18
	.loc 1 51 0 is_stmt 0 discriminator 1
	ld.w	%d1, [%a4] 28
	jz	%d1, .L19
	.loc 1 52 0 is_stmt 1
	ld.hu	%d5, [%a4] 24
	jz	%d5, .L20
	.loc 1 52 0 is_stmt 0 discriminator 1
	jlt.u	%d7, %d5, .L21
	.loc 1 53 0 is_stmt 1
	mov	%d15, 1001
	jge.u	%d7, %d15, .L22
	mov	%d8, %d7
	mov	%d3, 0
	j	.L12
.LVL4:
.L15:
.LBB2:
	.loc 1 61 0
	madd	%d4, %d2, %d3, 16
	mov.a	%a15, %d4
.LVL5:
	.loc 1 64 0
	ld.w	%d6, [%a15]0
	jz	%d6, .L23
	.loc 1 64 0 is_stmt 0 discriminator 1
	ld.w	%d15, [%a15] 4
	jz	%d15, .L24
	.loc 1 64 0 discriminator 2
	ld.w	%d15, [%a15] 8
	jz	%d15, .L25
	.loc 1 65 0 is_stmt 1
	ld.hu	%d0, [%a15] 12
	jz	%d0, .L26
	.loc 1 65 0 is_stmt 0 discriminator 1
	jlt.u	%d8, %d0, .L27
	mov	%d15, 0
	j	.L13
.LVL6:
.L14:
	.loc 1 72 0 is_stmt 1
	madd	%d4, %d2, %d15, 16
	mov.a	%a15, %d4
	ld.w	%d4, [%a15]0
	jeq	%d6, %d4, .L28
	.loc 1 70 0 discriminator 2
	add	%d15, 1
.LVL7:
	extr.u	%d15, %d15, 0, 16
.LVL8:
.L13:
	.loc 1 70 0 is_stmt 0 discriminator 1
	jlt.u	%d15, %d3, .L14
	.loc 1 77 0 is_stmt 1 discriminator 2
	sub	%d8, %d0
.LVL9:
	extr.u	%d8, %d8, 0, 16
.LVL10:
.LBE2:
	.loc 1 59 0 discriminator 2
	add	%d3, 1
.LVL11:
	extr.u	%d3, %d3, 0, 16
.LVL12:
.L12:
	.loc 1 59 0 is_stmt 0 discriminator 1
	jlt.u	%d3, %d5, .L15
	.loc 1 81 0 is_stmt 1
	jnz	%d8, .L29
	mov	%d15, 0
	j	.L16
.LVL13:
.L17:
	.loc 1 89 0
	mov.a	%a2, %d1
	addsc.a	%a15, %a2, %d15, 2
	ld.w	%d2, [%a15]0
	jz	%d2, .L30
	.loc 1 87 0 discriminator 2
	add	%d15, 1
.LVL14:
	extr.u	%d15, %d15, 0, 16
.LVL15:
.L16:
	.loc 1 87 0 is_stmt 0 discriminator 1
	jlt.u	%d15, %d7, .L17
	.loc 1 94 0 is_stmt 1
	mov	%d2, 1
	ret
.LVL16:
.L18:
	.loc 1 55 0
	mov	%d2, 0
	ret
.L19:
	mov	%d2, 0
	ret
.L20:
	mov	%d2, 0
	ret
.L21:
	mov	%d2, 0
	ret
.L22:
	mov	%d2, 0
	ret
.LVL17:
.L23:
.LBB3:
	.loc 1 67 0
	mov	%d2, 0
	ret
.L24:
	mov	%d2, 0
	ret
.L25:
	mov	%d2, 0
	ret
.L26:
	mov	%d2, 0
	ret
.L27:
	mov	%d2, 0
	ret
.LVL18:
.L28:
	.loc 1 74 0
	mov	%d2, 0
.LVL19:
	ret
.LVL20:
.L29:
.LBE3:
	.loc 1 83 0
	mov	%d2, 0
	ret
.LVL21:
.L30:
	.loc 1 91 0
	mov	%d2, 0
	.loc 1 95 0
	ret
.LFE1:
	.size	boDatasetListMappingValid, .-boDatasetListMappingValid
.section .text.vDatasetAdvanceList,"ax",@progbits
	.align 1
	.type	vDatasetAdvanceList, @function
vDatasetAdvanceList:
.LFB6:
	.loc 1 214 0
.LVL22:
	mov.aa	%a14, %SP
.LCFI2:
	.loc 1 216 0
	ld.h	%d15, [%a4] 4054
	add	%d4, %d15
.LVL23:
	st.h	[%a4] 4054, %d4
	.loc 1 217 0
	ld.hu	%d15, [%a4] 4052
	add	%d15, 1
	st.h	[%a4] 4052, %d15
	.loc 1 218 0
	mov	%d15, 0
	st.b	[%a4] 4056, %d15
	.loc 1 219 0
	st.b	[%a4] 4057, %d15
	ret
.LFE6:
	.size	vDatasetAdvanceList, .-vDatasetAdvanceList
.section .text.boDatasetLifecycleAccept,"ax",@progbits
	.align 1
	.type	boDatasetLifecycleAccept, @function
boDatasetLifecycleAccept:
.LFB10:
	.loc 1 311 0
.LVL24:
	mov.aa	%a14, %SP
.LCFI3:
	.loc 1 313 0
	jz.a	%a4, .L35
	.loc 1 318 0
	jge.u	%d4, 3, .L36
	.loc 1 322 0
	jnz	%d4, .L34
	.loc 1 325 0
	mov	%d15, 0
	st.b	[%a4]0, %d15
	.loc 1 326 0
	mov	%d2, 0
	ret
.L34:
	.loc 1 329 0
	ld.bu	%d15, [%a4]0
	jeq	%d15, %d4, .L37
	.loc 1 329 0 is_stmt 0 discriminator 1
	jeq	%d15, 2, .L38
	.loc 1 333 0 is_stmt 1
	st.b	[%a4]0, %d4
	.loc 1 334 0
	mov	%d2, 1
	ret
.L35:
	.loc 1 315 0
	mov	%d2, 0
	ret
.L36:
	.loc 1 320 0
	mov	%d2, 0
	ret
.L37:
	.loc 1 331 0
	mov	%d2, 0
	ret
.L38:
	mov	%d2, 0
	.loc 1 335 0
	ret
.LFE10:
	.size	boDatasetLifecycleAccept, .-boDatasetLifecycleAccept
.section .text.vDatasetMapList,"ax",@progbits
	.align 1
	.type	vDatasetMapList, @function
vDatasetMapList:
.LFB4:
	.loc 1 163 0
.LVL25:
	mov.aa	%a14, %SP
.LCFI4:
	mov.aa	%a15, %a4
	mov.aa	%a12, %a5
	.loc 1 165 0
	ld.hu	%d15, [%a4] 4054
	ld.hu	%d8, [%a5] 12
	add	%d8, %d15
	extr.u	%d8, %d8, 0, 16
.LVL26:
	.loc 1 168 0
	j	.L40
.LVL27:
.L41:
	.loc 1 171 0 discriminator 3
	ld.a	%a2, [%a15]0
	ld.a	%a3, [%a2] 28
	addsc.a	%a3, %a3, %d15, 2
	.loc 1 172 0 discriminator 3
	ld.a	%a5, [%a2] 12
	.loc 1 171 0 discriminator 3
	addsc.a	%a2, %a15, %d15, 2
	ld.a	%a4, [%a3]0
	mul	%d2, %d15, 28
	addsc.a	%a5, %a5, %d2, 0
	ld.w	%d4, [%a2] 44
	call	vDatasetWriteConfiguredValue
.LVL28:
	.loc 1 168 0 discriminator 3
	add	%d15, 1
.LVL29:
	extr.u	%d15, %d15, 0, 16
.LVL30:
.L40:
	.loc 1 168 0 is_stmt 0 discriminator 1
	jlt.u	%d15, %d8, .L41
	.loc 1 176 0 is_stmt 1
	ld.a	%a2, [%a12] 4
	ld.w	%d15, [%a15] 4
.LVL31:
	st.w	[%a2]0, %d15
	.loc 1 177 0
	ld.a	%a2, [%a12] 8
	ld.w	%d2, [%a15] 8
	st.w	[%a2]0, %d2
	.loc 1 178 0
	mov	%d15, 1
	st.b	[%a15] 4056, %d15
	ret
.LFE4:
	.size	vDatasetMapList, .-vDatasetMapList
.section .text.eDatasetConfirmStore,"ax",@progbits
	.align 1
	.type	eDatasetConfirmStore, @function
eDatasetConfirmStore:
.LFB5:
	.loc 1 189 0
.LVL32:
	mov.aa	%a14, %SP
.LCFI5:
	sub.a	%SP, 8
	mov.aa	%a12, %a4
	.loc 1 190 0
	mov	%d15, 0
	st.h	[%a14] -2, %d15
	.loc 1 191 0
	mov.aa	%a4, %a14
.LVL33:
	mov	%d15, -1
	st.h	[+%a4]-4, %d15
	.loc 1 192 0
	lea	%a5, [%a14] -2
	call	eCoreNvmServerStatus
.LVL34:
	.loc 1 195 0
	ld.hu	%d4, [%a12] 4050
	ld.hu	%d3, [%a14] -2
	jne	%d4, %d3, .L43
	.loc 1 195 0 is_stmt 0 discriminator 1
	ld.h	%d15, [%a14] -4
	jeq	%d15, -1, .L44
.L43:
	.loc 1 200 0 is_stmt 1
	jne	%d4, %d3, .L45
	.loc 1 200 0 is_stmt 0 discriminator 1
	jnz	%d2, .L45
	.loc 1 200 0 discriminator 2
	ld.h	%d15, [%a14] -4
	jz	%d15, .L44
.L45:
	.loc 1 202 0 is_stmt 1
	mov	%d15, 7
	st.b	[%a12] 4044, %d15
	.loc 1 203 0
	mov	%d15, -17
.L44:
	.loc 1 206 0
	mov	%d2, %d15
.LVL35:
	ret
.LFE5:
	.size	eDatasetConfirmStore, .-eDatasetConfirmStore
.section .text.eDatasetRequestStore,"ax",@progbits
	.align 1
	.type	eDatasetRequestStore, @function
eDatasetRequestStore:
.LFB3:
	.loc 1 139 0
.LVL36:
	mov.aa	%a14, %SP
.LCFI6:
	mov.aa	%a15, %a4
	.loc 1 140 0
	mov.aa	%a4, %a5
.LVL37:
	call	eCoreDbStoreList
.LVL38:
	.loc 1 143 0
	jnz	%d2, .L53
	.loc 1 145 0
	call	u16CoreNvmServerReqNo
.LVL39:
	st.h	[%a15] 4050, %d2
	.loc 1 146 0
	mov	%d15, 1
	st.b	[%a15] 4057, %d15
	.loc 1 154 0
	mov	%d2, -1
	ret
.LVL40:
.L53:
	.loc 1 148 0
	jeq	%d2, -1, .L55
	.loc 1 151 0
	mov	%d15, 7
	st.b	[%a15] 4044, %d15
	.loc 1 152 0
	mov	%d2, -17
.LVL41:
	ret
.LVL42:
.L55:
	.loc 1 154 0
	mov	%d2, -1
.LVL43:
	.loc 1 155 0
	ret
.LFE3:
	.size	eDatasetRequestStore, .-eDatasetRequestStore
.section .text.vDatasetInit,"ax",@progbits
	.align 1
	.global	vDatasetInit
	.type	vDatasetInit, @function
vDatasetInit:
.LFB2:
	.loc 1 99 0
.LVL44:
	mov.aa	%a14, %SP
.LCFI7:
	sub.a	%SP, 8
	mov.aa	%a15, %a4
	mov.aa	%a12, %a5
	.loc 1 103 0
	mov	%d4, 0
	mov	%d5, 4060
	call	memset
.LVL45:
	.loc 1 104 0
	st.a	[%a15]0, %a12
	.loc 1 105 0
	mov	%d15, -8
	st.h	[%a15] 4046, %d15
	.loc 1 106 0
	jz.a	%a12, .L57
	.loc 1 106 0 is_stmt 0 discriminator 1
	mov.aa	%a4, %a12
	call	boDatasetListMappingValid
.LVL46:
	jeq	%d2, 1, .L58
.L57:
	.loc 1 109 0 is_stmt 1
	mov	%d15, 3
	st.b	[%a15] 4044, %d15
	.loc 1 110 0
	ret
.L58:
	.loc 1 118 0
	movh.a	%a13, hi:m_au8Block
	lea	%a13, [%a13] lo:m_au8Block
	mov.aa	%a4, %a13
	ld.a	%a5, [%a12] 16
	mov	%d4, 4096
	call	memcpy
.LVL47:
	.loc 1 124 0
	mov.d	%d2, %a15
	addi	%d15, %d2, 4048
	st.w	[%SP]0, %d15
	mov.aa	%a4, %a12
	mov.aa	%a5, %a13
	mov	%d4, 4096
	lea	%a6, [%a15] 4
	lea	%a7, [%a15] 44
	call	eReadParametersIntFlashDetailed
.LVL48:
	.loc 1 127 0
	st.h	[%a15] 4046, %d2
	.loc 1 128 0
	mov	%d4, %d2
	call	eDatasetStatus
.LVL49:
	st.b	[%a15] 4044, %d2
	ret
.LFE2:
	.size	vDatasetInit, .-vDatasetInit
.section .text.eDatasetLoadParameters,"ax",@progbits
	.align 1
	.global	eDatasetLoadParameters
	.type	eDatasetLoadParameters, @function
eDatasetLoadParameters:
.LFB7:
	.loc 1 224 0
.LVL50:
	mov.aa	%a14, %SP
.LCFI8:
	mov.aa	%a15, %a4
	.loc 1 225 0
	ld.a	%a13, [%a4]0
.LVL51:
	.loc 1 226 0
	ld.bu	%d15, [%a4] 4044
	jeq	%d15, 1, .L65
	j	.L73
.LVL52:
.L72:
.LBB4:
	.loc 1 233 0
	ld.w	%d2, [%a13] 20
	madd	%d3, %d2, %d15, 16
	mov.a	%a12, %d3
.LVL53:
	.loc 1 234 0
	ld.bu	%d15, [%a15] 4056
	jnz	%d15, .L66
	.loc 1 237 0
	ld.a	%a2, [%a12] 8
	ld.w	%d15, [%a2]0
	ld.w	%d2, [%a15] 8
	jne	%d15, %d2, .L67
	.loc 1 238 0
	ld.a	%a2, [%a12] 4
	ld.w	%d15, [%a2]0
	ld.w	%d2, [%a15] 4
	jne	%d15, %d2, .L67
	.loc 1 240 0
	mov.aa	%a4, %a15
	ld.hu	%d4, [%a12] 12
	call	vDatasetAdvanceList
.LVL54:
	.loc 1 241 0
	j	.L65
.LVL55:
.L67:
	.loc 1 245 0
	mov.aa	%a4, %a15
	mov.aa	%a5, %a12
	call	vDatasetMapList
.LVL56:
.L66:
	.loc 1 249 0
	ld.bu	%d15, [%a15] 4057
	jne	%d15, 1, .L69
	.loc 1 249 0 is_stmt 0 discriminator 1
	mov.aa	%a4, %a15
	call	eDatasetConfirmStore
.LVL57:
	j	.L70
.L69:
	.loc 1 249 0 discriminator 2
	mov.aa	%a4, %a15
	ld.a	%a5, [%a12]0
	call	eDatasetRequestStore
.LVL58:
.L70:
	.loc 1 251 0 is_stmt 1 discriminator 4
	jnz	%d2, .L64
	.loc 1 255 0
	mov.aa	%a4, %a15
	ld.hu	%d4, [%a12] 12
	call	vDatasetAdvanceList
.LVL59:
.L65:
.LBE4:
	.loc 1 231 0
	ld.hu	%d15, [%a15] 4052
	ld.hu	%d2, [%a13] 24
	jlt.u	%d15, %d2, .L72
	.loc 1 259 0
	mov	%d15, 1
	st.b	[%a15] 4058, %d15
	.loc 1 260 0
	mov	%d2, 0
	ret
.LVL60:
.L73:
	.loc 1 228 0
	mov	%d2, -8
.LVL61:
.L64:
	.loc 1 261 0
	ret
.LFE7:
	.size	eDatasetLoadParameters, .-eDatasetLoadParameters
.section .text.eDatasetSync,"ax",@progbits
	.align 1
	.global	eDatasetSync
	.type	eDatasetSync, @function
eDatasetSync:
.LFB8:
	.loc 1 265 0
.LVL62:
	mov.aa	%a14, %SP
.LCFI9:
	sub.a	%SP, 8
	mov.aa	%a15, %a4
	.loc 1 267 0
	ld.a	%a4, [%a4]0
.LVL63:
	lea	%a5, [%a14] -8
	call	eCoreDbSyncListStatusGet
.LVL64:
	.loc 1 269 0
	jnz	%d2, .L75
	.loc 1 273 0
	ld.bu	%d15, [%a14] -2
	jeq	%d15, 1, .L79
	.loc 1 277 0
	ld.bu	%d15, [%a15] 5
	jne	%d15, 1, .L76
	.loc 1 280 0
	mov	%d15, 0
	st.b	[%a15] 5, %d15
	.loc 1 281 0
	ld.bu	%d2, [%a14] -3
.LVL65:
	ld.bu	%d15, [%a15] 4
	jeq	%d2, %d15, .L80
	mov	%d2, 0
	ret
.L80:
	mov	%d2, -1
	ret
.LVL66:
.L76:
	.loc 1 284 0
	ld.bu	%d15, [%a14] -3
	st.b	[%a15] 4, %d15
	.loc 1 285 0
	ld.a	%a4, [%a15]0
	call	eCoreDbSyncList
.LVL67:
	.loc 1 286 0
	jnz	%d2, .L75
	.loc 1 289 0
	mov	%d15, 1
	st.b	[%a15] 5, %d15
	.loc 1 290 0
	mov	%d2, -1
.LVL68:
	ret
.LVL69:
.L79:
	.loc 1 275 0
	mov	%d2, -1
.LVL70:
.L75:
	.loc 1 293 0
	ret
.LFE8:
	.size	eDatasetSync, .-eDatasetSync
.section .text.boDatasetMatches,"ax",@progbits
	.align 1
	.global	boDatasetMatches
	.type	boDatasetMatches, @function
boDatasetMatches:
.LFB9:
	.loc 1 298 0
.LVL71:
	mov.aa	%a14, %SP
.LCFI10:
.LVL72:
	.loc 1 303 0
	jz	%d4, .L84
	.loc 1 301 0
	ld.w	%d15, [%a4] 4
	jne	%d15, %d4, .L85
	mov.aa	%a12, %a6
	mov.aa	%a15, %a4
	.loc 1 302 0
	lea	%a4, [%a4] 8
.LVL73:
	mov	%d4, 16
.LVL74:
	call	memcmp
.LVL75:
	mov	%d15, %d2
	jnz	%d2, .L86
	.loc 1 303 0 discriminator 3
	lea	%a4, [%a15] 24
	mov.aa	%a5, %a12
	mov	%d4, 16
	call	memcmp
.LVL76:
	jnz	%d2, .L83
	.loc 1 303 0 is_stmt 0
	mov	%d15, 1
	j	.L83
.LVL77:
.L84:
	mov	%d15, 0
	j	.L83
.L85:
	mov	%d15, 0
	j	.L83
.LVL78:
.L86:
	mov	%d15, 0
.LVL79:
.L83:
	.loc 1 304 0 is_stmt 1
	and	%d2, %d15, 255
	ret
.LFE9:
	.size	boDatasetMatches, .-boDatasetMatches
.section .text.boDatasetLossLatched,"ax",@progbits
	.align 1
	.global	boDatasetLossLatched
	.type	boDatasetLossLatched, @function
boDatasetLossLatched:
.LFB11:
	.loc 1 339 0
.LVL80:
	mov.aa	%a14, %SP
.LCFI11:
	.loc 1 340 0
	ne	%d15, %d5, 1
	and.eq	%d15, %d4, 1
	jz	%d15, .L89
	.loc 1 340 0 is_stmt 0 discriminator 1
	jne	%d6, 1, .L90
	.loc 1 340 0
	mov	%d2, 0
	ret
.L89:
	mov	%d2, 0
	ret
.L90:
	mov	%d2, 1
	.loc 1 341 0 is_stmt 1
	ret
.LFE11:
	.size	boDatasetLossLatched, .-boDatasetLossLatched
.section .text.eDatasetLifecycleCreate,"ax",@progbits
	.align 1
	.global	eDatasetLifecycleCreate
	.type	eDatasetLifecycleCreate, @function
eDatasetLifecycleCreate:
.LFB12:
	.loc 1 345 0
.LVL81:
	mov.aa	%a14, %SP
.LCFI12:
	.loc 1 346 0
	jz.a	%a4, .L94
	mov.aa	%a15, %a4
	.loc 1 351 0
	ld.bu	%d15, [%a4] 18
	jnz	%d15, .L93
	.loc 1 353 0
	mov	%d15, 1
	st.b	[%a4] 18, %d15
	.loc 1 354 0
	call	eSigDelayCreate
.LVL82:
	st.h	[%a15] 8, %d2
.L93:
	.loc 1 356 0
	ld.h	%d2, [%a15] 8
	ret
.LVL83:
.L94:
	.loc 1 348 0
	mov	%d2, -40
	.loc 1 357 0
	ret
.LFE12:
	.size	eDatasetLifecycleCreate, .-eDatasetLifecycleCreate
.section .text.vDatasetLifecycleInit,"ax",@progbits
	.align 1
	.global	vDatasetLifecycleInit
	.type	vDatasetLifecycleInit, @function
vDatasetLifecycleInit:
.LFB13:
	.loc 1 361 0
.LVL84:
	mov.aa	%a14, %SP
.LCFI13:
	.loc 1 362 0
	jz.a	%a4, .L95
	.loc 1 367 0
	ld.bu	%d15, [%a4] 12
	jne	%d15, 2, .L97
	.loc 1 369 0
	mov	%d15, 3
	st.b	[%a4] 12, %d15
.L97:
	mov.aa	%a15, %a4
	.loc 1 372 0
	ld.h	%d2, [%a4] 8
	jnz	%d2, .L98
	.loc 1 372 0 is_stmt 0 discriminator 1
	mov	%d4, 0
	mov	%d5, 1000
	mov	%d6, 0
	call	eSigDelayInit
.LVL85:
.L98:
	.loc 1 372 0 discriminator 4
	st.h	[%a15] 10, %d2
	.loc 1 375 0 is_stmt 1 discriminator 4
	mov	%d15, 0
	st.h	[%a15] 16, %d15
	.loc 1 376 0 discriminator 4
	st.b	[%a15] 19, %d15
.LVL86:
.L95:
	ret
.LFE13:
	.size	vDatasetLifecycleInit, .-vDatasetLifecycleInit
.section .text.eDatasetLifecyclePublished,"ax",@progbits
	.align 1
	.global	eDatasetLifecyclePublished
	.type	eDatasetLifecyclePublished, @function
eDatasetLifecyclePublished:
.LFB14:
	.loc 1 381 0
.LVL87:
	mov.aa	%a14, %SP
.LCFI14:
	.loc 1 382 0
	jz.a	%a4, .L104
	.loc 1 382 0 is_stmt 0 discriminator 1
	ld.bu	%d15, [%a4] 12
	.loc 1 383 0 is_stmt 1 discriminator 1
	add	%d15, -1
	and	%d15, 255
	.loc 1 382 0 discriminator 1
	jge.u	%d15, 2, .L105
	.loc 1 385 0
	ld.bu	%d2, [%a4] 13
	ret
.L104:
	.loc 1 387 0
	mov	%d2, 0
	ret
.L105:
	mov	%d2, 0
	.loc 1 388 0
	ret
.LFE14:
	.size	eDatasetLifecyclePublished, .-eDatasetLifecyclePublished
.section .text.boDatasetLifecycleOpen,"ax",@progbits
	.align 1
	.global	boDatasetLifecycleOpen
	.type	boDatasetLifecycleOpen, @function
boDatasetLifecycleOpen:
.LFB15:
	.loc 1 393 0
.LVL88:
	mov.aa	%a14, %SP
.LCFI15:
	.loc 1 394 0
	jz.a	%a4, .L110
	.loc 1 394 0 is_stmt 0 discriminator 1
	ld.bu	%d15, [%a4] 19
	jeq	%d15, 1, .L111
	.loc 1 398 0 is_stmt 1
	ld.bu	%d15, [%a4] 12
	jnz	%d15, .L108
	.loc 1 402 0
	jeq	%d4, 2, .L109
	.loc 1 403 0 discriminator 1
	eq	%d15, %d5, 1
	and.eq	%d15, %d4, 1
	.loc 1 402 0 discriminator 1
	jz	%d15, .L117
	.loc 1 403 0
	ld.bu	%d15, [%a4] 14
	jnz	%d15, .L117
.L109:
	.loc 1 405 0
	st.b	[%a4] 13, %d4
	.loc 1 406 0
	mov	%d15, 1
	st.b	[%a4] 12, %d15
	j	.L112
.L108:
	.loc 1 410 0
	jeq	%d15, 1, .L112
.L117:
	.loc 1 412 0
	mov	%d15, 1
	st.b	[%a4] 19, %d15
	.loc 1 413 0
	mov	%d2, 0
	ret
.L110:
	.loc 1 396 0
	mov	%d2, 0
	ret
.L111:
	mov	%d2, 0
	ret
.L112:
	.loc 1 415 0
	mov	%d2, 1
	.loc 1 416 0
	ret
.LFE15:
	.size	boDatasetLifecycleOpen, .-boDatasetLifecycleOpen
.section .text.boDatasetLifecycleTrack,"ax",@progbits
	.align 1
	.global	boDatasetLifecycleTrack
	.type	boDatasetLifecycleTrack, @function
boDatasetLifecycleTrack:
.LFB16:
	.loc 1 421 0
.LVL89:
	mov.aa	%a14, %SP
.LCFI16:
	.loc 1 424 0
	jz.a	%a4, .L125
	mov	%d9, %d6
	mov	%d8, %d5
	mov.aa	%a15, %a4
	.loc 1 428 0
	lea	%a4, [%a4] 14
.LVL90:
	call	boDatasetLifecycleAccept
.LVL91:
	.loc 1 429 0
	ld.bu	%d15, [%a15] 12
	jne	%d15, 1, .L122
	.loc 1 429 0 is_stmt 0 discriminator 1
	ld.bu	%d15, [%a15] 13
	jne	%d15, %d8, .L121
	.loc 1 433 0 is_stmt 1
	jne	%d9, 1, .L126
	mov	%d15, 2
	j	.L123
.L126:
	mov	%d15, 3
.L123:
	.loc 1 433 0 is_stmt 0 discriminator 4
	st.b	[%a15] 12, %d15
	ret
.L122:
	.loc 1 435 0 is_stmt 1
	jne	%d15, 3, .L121
	.loc 1 436 0
	jnz	%d8, .L121
	.loc 1 439 0
	mov	%d15, 0
	st.b	[%a15] 12, %d15
	.loc 1 445 0
	ret
.LVL92:
.L125:
	.loc 1 426 0
	mov	%d2, 0
.LVL93:
.L121:
	.loc 1 446 0
	ret
.LFE16:
	.size	boDatasetLifecycleTrack, .-boDatasetLifecycleTrack
.section .text.u16DatasetCallsForMs,"ax",@progbits
	.align 1
	.global	u16DatasetCallsForMs
	.type	u16DatasetCallsForMs, @function
u16DatasetCallsForMs:
.LFB17:
	.loc 1 450 0
.LVL94:
	mov.aa	%a14, %SP
.LCFI17:
	mov	%d15, %d4
	.loc 1 451 0
	call	u16CoreGetCycleTime
.LVL95:
	.loc 1 453 0
	jz	%d2, .L132
	.loc 1 457 0
	div.u	%e2, %d15, %d2
.LVL96:
	mov	%d15, %d3
.LVL97:
	jz	%d3, .L129
	mov	%d15, 1
.L129:
	.loc 1 457 0 is_stmt 0 discriminator 4
	add	%d2, %d15
.LVL98:
	.loc 1 458 0 is_stmt 1 discriminator 4
	jge.u	%d2, 2, .L130
	.loc 1 458 0 is_stmt 0
	mov	%d2, 2
.LVL99:
.L130:
	.loc 1 459 0 is_stmt 1
	movh	%d15, 1
	jge.u	%d2, %d15, .L134
	.loc 1 459 0 is_stmt 0 discriminator 1
	extr.u	%d2, %d2, 0, 16
.LVL100:
	ret
.LVL101:
.L134:
	.loc 1 459 0
	mov.u	%d2, 65535
.LVL102:
	ret
.LVL103:
.L132:
	.loc 1 455 0 is_stmt 1
	mov	%d2, 2
.LVL104:
	.loc 1 460 0
	ret
.LFE17:
	.size	u16DatasetCallsForMs, .-u16DatasetCallsForMs
.section .text.eDatasetLifecycleWait,"ax",@progbits
	.align 1
	.global	eDatasetLifecycleWait
	.type	eDatasetLifecycleWait, @function
eDatasetLifecycleWait:
.LFB18:
	.loc 1 464 0
.LVL105:
	mov.aa	%a14, %SP
.LCFI18:
	sub.a	%SP, 8
	mov.aa	%a15, %a4
	.loc 1 465 0
	mov	%d4, 2000
	call	u16DatasetCallsForMs
.LVL106:
	mov	%d8, %d2
.LVL107:
	.loc 1 466 0
	mov	%d15, 0
	st.b	[%a14] -1, %d15
	.loc 1 469 0
	jz.a	%a15, .L144
	.loc 1 473 0
	ld.bu	%d15, [%a15] 19
	jnz	%d15, .L140
	.loc 1 473 0 is_stmt 0 discriminator 1
	ld.bu	%d15, [%a15] 12
	jne	%d15, 1, .L140
	.loc 1 476 0 is_stmt 1
	ld.hu	%d15, [%a15] 16
	jge.u	%d15, %d2, .L141
	.loc 1 478 0
	add	%d15, 1
	st.h	[%a15] 16, %d15
.L141:
	.loc 1 480 0
	ld.h	%d2, [%a15] 10
.LVL108:
	jnz	%d2, .L142
	.loc 1 480 0 is_stmt 0 discriminator 1
	mov.aa	%a4, %a15
	mov	%d4, 1
	lea	%a5, [%a14] -1
	call	eSigDelay
.LVL109:
.L142:
	.loc 1 483 0 is_stmt 1 discriminator 4
	jnz	%d2, .L143
	.loc 1 483 0 is_stmt 0 discriminator 1
	ld.bu	%d15, [%a14] -1
	jeq	%d15, 1, .L140
.L143:
	.loc 1 484 0 is_stmt 1
	ld.hu	%d15, [%a15] 16
	jlt.u	%d15, %d8, .L146
.LVL110:
.L140:
	.loc 1 490 0
	mov	%d15, 1
	st.b	[%a15] 19, %d15
	.loc 1 491 0
	mov	%d2, 0
	ret
.LVL111:
.L144:
	.loc 1 471 0
	mov	%d2, 0
.LVL112:
	ret
.LVL113:
.L146:
	.loc 1 486 0
	mov	%d2, -1
.LVL114:
	.loc 1 492 0
	ret
.LFE18:
	.size	eDatasetLifecycleWait, .-eDatasetLifecycleWait
	.local	m_au8Block
.section .bss.a1,"aw",@nobits
	.align 0
	.type		 m_au8Block,@object
	.size		 m_au8Block,4096
m_au8Block:
	.space	4096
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
	.uaword	.LFB6
	.uaword	.LFE6-.LFB6
	.byte	0x4
	.uaword	.LCFI2-.LFB6
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE4:
.LSFDE6:
	.uaword	.LEFDE6-.LASFDE6
.LASFDE6:
	.uaword	.Lframe0
	.uaword	.LFB10
	.uaword	.LFE10-.LFB10
	.byte	0x4
	.uaword	.LCFI3-.LFB10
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
	.uaword	.LFB3
	.uaword	.LFE3-.LFB3
	.byte	0x4
	.uaword	.LCFI6-.LFB3
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE12:
.LSFDE14:
	.uaword	.LEFDE14-.LASFDE14
.LASFDE14:
	.uaword	.Lframe0
	.uaword	.LFB2
	.uaword	.LFE2-.LFB2
	.byte	0x4
	.uaword	.LCFI7-.LFB2
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE14:
.LSFDE16:
	.uaword	.LEFDE16-.LASFDE16
.LASFDE16:
	.uaword	.Lframe0
	.uaword	.LFB7
	.uaword	.LFE7-.LFB7
	.byte	0x4
	.uaword	.LCFI8-.LFB7
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE16:
.LSFDE18:
	.uaword	.LEFDE18-.LASFDE18
.LASFDE18:
	.uaword	.Lframe0
	.uaword	.LFB8
	.uaword	.LFE8-.LFB8
	.byte	0x4
	.uaword	.LCFI9-.LFB8
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE18:
.LSFDE20:
	.uaword	.LEFDE20-.LASFDE20
.LASFDE20:
	.uaword	.Lframe0
	.uaword	.LFB9
	.uaword	.LFE9-.LFB9
	.byte	0x4
	.uaword	.LCFI10-.LFB9
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE20:
.LSFDE22:
	.uaword	.LEFDE22-.LASFDE22
.LASFDE22:
	.uaword	.Lframe0
	.uaword	.LFB11
	.uaword	.LFE11-.LFB11
	.byte	0x4
	.uaword	.LCFI11-.LFB11
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE22:
.LSFDE24:
	.uaword	.LEFDE24-.LASFDE24
.LASFDE24:
	.uaword	.Lframe0
	.uaword	.LFB12
	.uaword	.LFE12-.LFB12
	.byte	0x4
	.uaword	.LCFI12-.LFB12
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE24:
.LSFDE26:
	.uaword	.LEFDE26-.LASFDE26
.LASFDE26:
	.uaword	.Lframe0
	.uaword	.LFB13
	.uaword	.LFE13-.LFB13
	.byte	0x4
	.uaword	.LCFI13-.LFB13
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE26:
.LSFDE28:
	.uaword	.LEFDE28-.LASFDE28
.LASFDE28:
	.uaword	.Lframe0
	.uaword	.LFB14
	.uaword	.LFE14-.LFB14
	.byte	0x4
	.uaword	.LCFI14-.LFB14
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE28:
.LSFDE30:
	.uaword	.LEFDE30-.LASFDE30
.LASFDE30:
	.uaword	.Lframe0
	.uaword	.LFB15
	.uaword	.LFE15-.LFB15
	.byte	0x4
	.uaword	.LCFI15-.LFB15
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE30:
.LSFDE32:
	.uaword	.LEFDE32-.LASFDE32
.LASFDE32:
	.uaword	.Lframe0
	.uaword	.LFB16
	.uaword	.LFE16-.LFB16
	.byte	0x4
	.uaword	.LCFI16-.LFB16
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE32:
.LSFDE34:
	.uaword	.LEFDE34-.LASFDE34
.LASFDE34:
	.uaword	.Lframe0
	.uaword	.LFB17
	.uaword	.LFE17-.LFB17
	.byte	0x4
	.uaword	.LCFI17-.LFB17
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE34:
.LSFDE36:
	.uaword	.LEFDE36-.LASFDE36
.LASFDE36:
	.uaword	.Lframe0
	.uaword	.LFB18
	.uaword	.LFE18-.LFB18
	.byte	0x4
	.uaword	.LCFI18-.LFB18
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE36:
.section .text,"ax",@progbits
.Letext0:
	.file 2 "./include/ItfGlobal.h"
	.file 3 "./include/ItfTypes.h"
	.file 4 "./include/basic/ItfBasEleErrCfg.h"
	.file 5 "./include/core/board/ItfCoreBoardBasic.h"
	.file 6 "./include/core/board/ItfBoardCenTtc23xx.h"
	.file 7 "./include/core/board/ItfBoardCenTtc2xxxAll.h"
	.file 8 "./include/core/ItfCoreTypes.h"
	.file 9 "./include/core/ItfCoreDb.h"
	.file 10 "./include/library/signal/SigDelay/ItfSigDelay.h"
	.file 11 "src/apps/App01/Dataset/ReadParametersIntFlash.h"
	.file 12 "src/apps/App01/Dataset/Dataset.h"
	.file 13 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\yvals.h"
	.file 14 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\string.h"
	.file 15 "./include/core/ItfCore.h"
.section .debug_info,"",@progbits
.Ldebug_info0:
	.uaword	0x369a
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
	.string	"src/apps/App01/Dataset/Dataset.c"
	.string	"C:\\\\Match\\\\Projects\\\\2390_Multi\\\\C0_C"
	.uaword	.Ldebug_ranges0+0x18
	.uaword	0
	.uaword	0
	.uaword	.Ldebug_line0
	.uaword	.Ldebug_macro0
	.uleb128 0x2
	.byte	0x2
	.byte	0x2
	.byte	0x38
	.uaword	0x597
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
	.uaword	0x27c
	.uleb128 0x4
	.string	"TChar"
	.byte	0x3
	.byte	0x9e
	.uaword	0x5b3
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
	.uaword	0x5bb
	.uleb128 0x4
	.string	"TUint8"
	.byte	0x3
	.byte	0xa7
	.uaword	0x5bb
	.uleb128 0x5
	.byte	0x1
	.byte	0x6
	.string	"signed char"
	.uleb128 0x4
	.string	"TUint16"
	.byte	0x3
	.byte	0xa9
	.uaword	0x608
	.uleb128 0x5
	.byte	0x2
	.byte	0x7
	.string	"short unsigned int"
	.uleb128 0x5
	.byte	0x2
	.byte	0x5
	.string	"short int"
	.uleb128 0x4
	.string	"TUint32"
	.byte	0x3
	.byte	0xab
	.uaword	0x63a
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
	.uleb128 0x2
	.byte	0x1
	.byte	0x4
	.byte	0x33
	.uaword	0x72d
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
	.uleb128 0x6
	.byte	0x8
	.byte	0x4
	.byte	0x75
	.uaword	0x750
	.uleb128 0x7
	.string	"pvObj"
	.byte	0x4
	.byte	0x77
	.uaword	0x750
	.byte	0
	.uleb128 0x8
	.uaword	.LASF0
	.byte	0x4
	.byte	0x78
	.uaword	0x5f9
	.byte	0x4
	.byte	0
	.uleb128 0x9
	.byte	0x4
	.uleb128 0x4
	.string	"TEleErrAdr"
	.byte	0x4
	.byte	0x79
	.uaword	0x72d
	.uleb128 0x2
	.byte	0x1
	.byte	0x5
	.byte	0x12
	.uaword	0x8f1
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
	.byte	0x5
	.byte	0x34
	.uaword	0x10dc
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
	.byte	0x5
	.byte	0xc3
	.uaword	0x12f2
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
	.byte	0x5
	.byte	0xf9
	.uaword	0x15af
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
	.uleb128 0xa
	.byte	0x2
	.byte	0x5
	.uahalf	0x11e
	.uaword	0x16dc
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
	.byte	0x6
	.byte	0x35
	.uaword	0x171f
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
	.byte	0x6
	.byte	0x73
	.uaword	0x1973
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
	.uleb128 0xa
	.byte	0x1
	.byte	0x6
	.uahalf	0x11a
	.uaword	0x19b9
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
	.byte	0x7
	.byte	0x24
	.uaword	0x1a5d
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
	.uleb128 0xb
	.uaword	0x5dc
	.uleb128 0x6
	.byte	0x4
	.byte	0x8
	.byte	0xb3
	.uaword	0x1a9a
	.uleb128 0x7
	.string	"u16SetErrBitOn"
	.byte	0x8
	.byte	0xb5
	.uaword	0x5f9
	.byte	0
	.uleb128 0x7
	.string	"u16SetErrBitOff"
	.byte	0x8
	.byte	0xb6
	.uaword	0x5f9
	.byte	0x2
	.byte	0
	.uleb128 0x4
	.string	"TBehErrCntl"
	.byte	0x8
	.byte	0xb7
	.uaword	0x1a62
	.uleb128 0x6
	.byte	0xc
	.byte	0x8
	.byte	0xba
	.uaword	0x1b44
	.uleb128 0x7
	.string	"u16ErrSta"
	.byte	0x8
	.byte	0xbc
	.uaword	0x5f9
	.byte	0
	.uleb128 0x7
	.string	"u16ErrEveDetect"
	.byte	0x8
	.byte	0xbf
	.uaword	0x5f9
	.byte	0x2
	.uleb128 0x7
	.string	"u16ErrEveDelete"
	.byte	0x8
	.byte	0xc0
	.uaword	0x5f9
	.byte	0x4
	.uleb128 0x7
	.string	"u16ErrReqSta"
	.byte	0x8
	.byte	0xc1
	.uaword	0x5f9
	.byte	0x6
	.uleb128 0x7
	.string	"u16ErrBypassRestore"
	.byte	0x8
	.byte	0xc4
	.uaword	0x5f9
	.byte	0x8
	.uleb128 0x7
	.string	"u16ErrBypassChange"
	.byte	0x8
	.byte	0xc7
	.uaword	0x5f9
	.byte	0xa
	.byte	0
	.uleb128 0x4
	.string	"TBehErrSta"
	.byte	0x8
	.byte	0xcb
	.uaword	0x1aad
	.uleb128 0x6
	.byte	0x10
	.byte	0x8
	.byte	0xce
	.uaword	0x1b80
	.uleb128 0x7
	.string	"tErrSta"
	.byte	0x8
	.byte	0xd0
	.uaword	0x1b44
	.byte	0
	.uleb128 0x7
	.string	"tErrCntl"
	.byte	0x8
	.byte	0xd1
	.uaword	0x1a9a
	.byte	0xc
	.byte	0
	.uleb128 0x4
	.string	"TBehErr"
	.byte	0x8
	.byte	0xd2
	.uaword	0x1b56
	.uleb128 0x2
	.byte	0x1
	.byte	0x9
	.byte	0x1e
	.uaword	0x1c60
	.uleb128 0x3
	.string	"TBOOLEAN"
	.sleb128 0
	.uleb128 0x3
	.string	"TBIT2"
	.sleb128 1
	.uleb128 0x3
	.string	"TBIT3"
	.sleb128 2
	.uleb128 0x3
	.string	"TBIT4"
	.sleb128 3
	.uleb128 0x3
	.string	"TBIT5"
	.sleb128 4
	.uleb128 0x3
	.string	"TBIT6"
	.sleb128 5
	.uleb128 0x3
	.string	"TBIT7"
	.sleb128 6
	.uleb128 0x3
	.string	"TCHAR"
	.sleb128 7
	.uleb128 0x3
	.string	"TINT8"
	.sleb128 8
	.uleb128 0x3
	.string	"TUINT8"
	.sleb128 9
	.uleb128 0x3
	.string	"TINT16"
	.sleb128 10
	.uleb128 0x3
	.string	"TUINT16"
	.sleb128 11
	.uleb128 0x3
	.string	"TINT32"
	.sleb128 12
	.uleb128 0x3
	.string	"TUINT32"
	.sleb128 13
	.uleb128 0x3
	.string	"TFLOAT32"
	.sleb128 14
	.uleb128 0x3
	.string	"TCNTU8"
	.sleb128 15
	.uleb128 0x3
	.string	"TMUXU8"
	.sleb128 16
	.uleb128 0x3
	.string	"TCNTU16"
	.sleb128 17
	.uleb128 0x3
	.string	"TMUXU16"
	.sleb128 18
	.uleb128 0x3
	.string	"TINCU8"
	.sleb128 19
	.uleb128 0x3
	.string	"TSTRING"
	.sleb128 20
	.uleb128 0x3
	.string	"TYPE_NA"
	.sleb128 21
	.byte	0
	.uleb128 0x4
	.string	"EVarTyp"
	.byte	0x9
	.byte	0x35
	.uaword	0x1b8f
	.uleb128 0x2
	.byte	0x1
	.byte	0x9
	.byte	0x55
	.uaword	0x1ca9
	.uleb128 0x3
	.string	"DB_LIST_DFLT"
	.sleb128 0
	.uleb128 0x3
	.string	"DB_LIST_READY"
	.sleb128 1
	.uleb128 0x3
	.string	"DB_LIST_LOADING"
	.sleb128 2
	.byte	0
	.uleb128 0x4
	.string	"EListStatus"
	.byte	0x9
	.byte	0x59
	.uaword	0x1c6f
	.uleb128 0x2
	.byte	0x1
	.byte	0x9
	.byte	0x65
	.uaword	0x1e62
	.uleb128 0x3
	.string	"NVM_SERVER_STA_FREE"
	.sleb128 0
	.uleb128 0x3
	.string	"NVM_SERVER_STA_NVM_LOCKED"
	.sleb128 1
	.uleb128 0x3
	.string	"NVM_SERVER_STA_DB_VAR_LOAD"
	.sleb128 2
	.uleb128 0x3
	.string	"NVM_SERVER_STA_DB_VAR_STORE"
	.sleb128 3
	.uleb128 0x3
	.string	"NVM_SERVER_STA_DB_LIST_LOAD"
	.sleb128 4
	.uleb128 0x3
	.string	"NVM_SERVER_STA_DB_LIST_STORE"
	.sleb128 5
	.uleb128 0x3
	.string	"NVM_SERVER_STA_DB_LIST_HEAD_STORE"
	.sleb128 6
	.uleb128 0x3
	.string	"NVM_SERVER_STA_FAULT_STORE"
	.sleb128 7
	.uleb128 0x3
	.string	"NVM_SERVER_STA_SERVICE"
	.sleb128 8
	.uleb128 0x3
	.string	"NVM_SERVER_STA_DB_STAT_FLAG_STORE"
	.sleb128 9
	.uleb128 0x3
	.string	"NVM_SERVER_STA_LICENSE_STORE"
	.sleb128 10
	.uleb128 0x3
	.string	"NVM_SERVER_STA_FLASH_READ"
	.sleb128 11
	.uleb128 0x3
	.string	"NVM_SERVER_STA_FLASH_WRITE"
	.sleb128 12
	.uleb128 0x3
	.string	"NVM_SERVER_STA_FLASH_CLEAR"
	.sleb128 13
	.byte	0
	.uleb128 0x4
	.string	"ENvmServerSta"
	.byte	0x9
	.byte	0x7c
	.uaword	0x1cbc
	.uleb128 0x6
	.byte	0xc
	.byte	0x9
	.byte	0x9e
	.uaword	0x1ef7
	.uleb128 0x7
	.string	"u16DfltParamIdx"
	.byte	0x9
	.byte	0xa0
	.uaword	0x5f9
	.byte	0
	.uleb128 0x7
	.string	"u16FlaParamIdx"
	.byte	0x9
	.byte	0xa1
	.uaword	0x5f9
	.byte	0x2
	.uleb128 0x7
	.string	"u16Crc"
	.byte	0x9
	.byte	0xa2
	.uaword	0x5f9
	.byte	0x4
	.uleb128 0x7
	.string	"u16VarMax"
	.byte	0x9
	.byte	0xa3
	.uaword	0x5f9
	.byte	0x6
	.uleb128 0x7
	.string	"u16ShadowBytes"
	.byte	0x9
	.byte	0xa4
	.uaword	0x5f9
	.byte	0x8
	.uleb128 0x7
	.string	"u16User"
	.byte	0x9
	.byte	0xa5
	.uaword	0x5f9
	.byte	0xa
	.byte	0
	.uleb128 0x4
	.string	"TDbHeadNvm"
	.byte	0x9
	.byte	0xa6
	.uaword	0x1e77
	.uleb128 0x6
	.byte	0x8
	.byte	0x9
	.byte	0xab
	.uaword	0x1fcc
	.uleb128 0x7
	.string	"u8ComandDfltSet"
	.byte	0x9
	.byte	0xae
	.uaword	0x5dc
	.byte	0
	.uleb128 0x7
	.string	"boComandFlashSetUpdate"
	.byte	0x9
	.byte	0xaf
	.uaword	0x5cc
	.byte	0x1
	.uleb128 0x7
	.string	"cu8DfltSetParamIdx"
	.byte	0x9
	.byte	0xb2
	.uaword	0x1a5d
	.byte	0x2
	.uleb128 0x7
	.string	"cu8DfltSetFoundErr"
	.byte	0x9
	.byte	0xb3
	.uaword	0x1a5d
	.byte	0x3
	.uleb128 0x7
	.string	"cboFlashChaParIdx"
	.byte	0x9
	.byte	0xb4
	.uaword	0x1fcc
	.byte	0x4
	.uleb128 0x7
	.string	"cboFlashFoundErr"
	.byte	0x9
	.byte	0xb5
	.uaword	0x1fcc
	.byte	0x5
	.uleb128 0x7
	.string	"cboFlashChaFlaSet"
	.byte	0x9
	.byte	0xb6
	.uaword	0x1fcc
	.byte	0x6
	.byte	0
	.uleb128 0xb
	.uaword	0x5cc
	.uleb128 0x4
	.string	"TDbChaOpt"
	.byte	0x9
	.byte	0xb7
	.uaword	0x1f09
	.uleb128 0x6
	.byte	0x24
	.byte	0x9
	.byte	0xba
	.uaword	0x2018
	.uleb128 0x7
	.string	"tBehErr"
	.byte	0x9
	.byte	0xbd
	.uaword	0x1b80
	.byte	0
	.uleb128 0x7
	.string	"tChaOpt"
	.byte	0x9
	.byte	0xbe
	.uaword	0x1fd1
	.byte	0x10
	.uleb128 0x7
	.string	"tNvm"
	.byte	0x9
	.byte	0xbf
	.uaword	0x1ef7
	.byte	0x18
	.byte	0
	.uleb128 0x4
	.string	"TDbHead"
	.byte	0x9
	.byte	0xc0
	.uaword	0x1fe2
	.uleb128 0x6
	.byte	0x14
	.byte	0x9
	.byte	0xc3
	.uaword	0x2073
	.uleb128 0x7
	.string	"u8ListIdx"
	.byte	0x9
	.byte	0xc5
	.uaword	0x5dc
	.byte	0
	.uleb128 0x7
	.string	"pvListPoi"
	.byte	0x9
	.byte	0xc6
	.uaword	0x750
	.byte	0x4
	.uleb128 0x7
	.string	"tEleErrAdr"
	.byte	0x9
	.byte	0xc7
	.uaword	0x752
	.byte	0x8
	.uleb128 0x8
	.uaword	.LASF0
	.byte	0x9
	.byte	0xc8
	.uaword	0x5f9
	.byte	0x10
	.byte	0
	.uleb128 0x4
	.string	"TDbListRef"
	.byte	0x9
	.byte	0xc9
	.uaword	0x2027
	.uleb128 0x6
	.byte	0x3c
	.byte	0x9
	.byte	0xcc
	.uaword	0x20c0
	.uleb128 0x7
	.string	"eStatus"
	.byte	0x9
	.byte	0xce
	.uaword	0x1ca9
	.byte	0
	.uleb128 0x7
	.string	"tHead"
	.byte	0x9
	.byte	0xcf
	.uaword	0x2018
	.byte	0x2
	.uleb128 0x7
	.string	"tPrivateRef"
	.byte	0x9
	.byte	0xd0
	.uaword	0x2073
	.byte	0x28
	.byte	0
	.uleb128 0x4
	.string	"TDbListRoot"
	.byte	0x9
	.byte	0xd1
	.uaword	0x2085
	.uleb128 0xc
	.byte	0x4
	.uaword	0x20d9
	.uleb128 0xd
	.uleb128 0xb
	.uaword	0x5f9
	.uleb128 0xc
	.byte	0x4
	.uaword	0x20c0
	.uleb128 0xa
	.byte	0x1
	.byte	0x9
	.uahalf	0x1a1
	.uaword	0x211e
	.uleb128 0x3
	.string	"DB_SYNC_MANUAL"
	.sleb128 0
	.uleb128 0x3
	.string	"DB_SYNC_AUTO"
	.sleb128 1
	.uleb128 0x3
	.string	"DB_SYNC_NONE"
	.sleb128 2
	.byte	0
	.uleb128 0xe
	.string	"EDbSyncMode"
	.byte	0x9
	.uahalf	0x1a5
	.uaword	0x20e5
	.uleb128 0xb
	.uaword	0x750
	.uleb128 0xf
	.byte	0x8
	.byte	0x9
	.uahalf	0x1c1
	.uaword	0x21a5
	.uleb128 0x10
	.string	"u32Timestamp"
	.byte	0x9
	.uahalf	0x1c3
	.uaword	0x62b
	.byte	0
	.uleb128 0x10
	.string	"u8LastError"
	.byte	0x9
	.uahalf	0x1c4
	.uaword	0x5dc
	.byte	0x4
	.uleb128 0x11
	.uaword	.LASF1
	.byte	0x9
	.uahalf	0x1c5
	.uaword	0x5dc
	.byte	0x5
	.uleb128 0x10
	.string	"boTriggerActive"
	.byte	0x9
	.uahalf	0x1c6
	.uaword	0x5cc
	.byte	0x6
	.uleb128 0x10
	.string	"eSyncMode"
	.byte	0x9
	.uahalf	0x1c7
	.uaword	0x211e
	.byte	0x7
	.byte	0
	.uleb128 0xe
	.string	"TDbSyncListStatus"
	.byte	0x9
	.uahalf	0x1c8
	.uaword	0x2137
	.uleb128 0xc
	.byte	0x4
	.uaword	0x21c5
	.uleb128 0xb
	.uaword	0x5a6
	.uleb128 0xc
	.byte	0x4
	.uaword	0x597
	.uleb128 0x2
	.byte	0x1
	.byte	0xa
	.byte	0x78
	.uaword	0x220e
	.uleb128 0x3
	.string	"DELAY_TYPE0_TON"
	.sleb128 0
	.uleb128 0x3
	.string	"DELAY_TYPE1_TOF"
	.sleb128 1
	.uleb128 0x3
	.string	"DELAY_TYPE_MAX"
	.sleb128 2
	.byte	0
	.uleb128 0x4
	.string	"ESigDelayType"
	.byte	0xa
	.byte	0x8f
	.uaword	0x21d0
	.uleb128 0x6
	.byte	0x8
	.byte	0xa
	.byte	0x93
	.uaword	0x2246
	.uleb128 0x7
	.string	"pvObj"
	.byte	0xa
	.byte	0x95
	.uaword	0x750
	.byte	0
	.uleb128 0x8
	.uaword	.LASF0
	.byte	0xa
	.byte	0x96
	.uaword	0x5f9
	.byte	0x4
	.byte	0
	.uleb128 0x4
	.string	"TSigDelayAdr"
	.byte	0xa
	.byte	0x97
	.uaword	0x2223
	.uleb128 0x2
	.byte	0x2
	.byte	0xb
	.byte	0xf
	.uaword	0x22d4
	.uleb128 0x3
	.string	"DATASET_BLOCK_SIZE"
	.sleb128 4096
	.uleb128 0x3
	.string	"DATASET_HEADER_SIZE"
	.sleb128 96
	.uleb128 0x3
	.string	"DATASET_SLOT_SIZE"
	.sleb128 4
	.uleb128 0x3
	.string	"DATASET_SCHEMA_SIZE"
	.sleb128 32
	.uleb128 0x3
	.string	"DATASET_MAX_PARAMETERS"
	.sleb128 1000
	.byte	0
	.uleb128 0x4
	.string	"TDatasetValueWriter"
	.byte	0xb
	.byte	0x1b
	.uaword	0x22ef
	.uleb128 0xc
	.byte	0x4
	.uaword	0x22f5
	.uleb128 0x12
	.byte	0x1
	.uaword	0x2306
	.uleb128 0x13
	.uaword	0x750
	.uleb128 0x13
	.uaword	0x62b
	.byte	0
	.uleb128 0x6
	.byte	0x1c
	.byte	0xb
	.byte	0x1d
	.uaword	0x2396
	.uleb128 0x7
	.string	"eType"
	.byte	0xb
	.byte	0x1f
	.uaword	0x1c60
	.byte	0
	.uleb128 0x7
	.string	"u32Minimum"
	.byte	0xb
	.byte	0x20
	.uaword	0x62b
	.byte	0x4
	.uleb128 0x7
	.string	"u32Maximum"
	.byte	0xb
	.byte	0x21
	.uaword	0x62b
	.byte	0x8
	.uleb128 0x7
	.string	"pcu32Allowed"
	.byte	0xb
	.byte	0x22
	.uaword	0x2396
	.byte	0xc
	.uleb128 0x7
	.string	"u16AllowedCount"
	.byte	0xb
	.byte	0x23
	.uaword	0x5f9
	.byte	0x10
	.uleb128 0x7
	.string	"u32NativeSize"
	.byte	0xb
	.byte	0x24
	.uaword	0x62b
	.byte	0x14
	.uleb128 0x7
	.string	"pfWrite"
	.byte	0xb
	.byte	0x25
	.uaword	0x22d4
	.byte	0x18
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x239c
	.uleb128 0xb
	.uaword	0x62b
	.uleb128 0x4
	.string	"TDatasetValueCfg"
	.byte	0xb
	.byte	0x26
	.uaword	0x2306
	.uleb128 0x6
	.byte	0x10
	.byte	0xb
	.byte	0x28
	.uaword	0x241c
	.uleb128 0x7
	.string	"u32Compatibility"
	.byte	0xb
	.byte	0x2a
	.uaword	0x62b
	.byte	0
	.uleb128 0x7
	.string	"u8Owner"
	.byte	0xb
	.byte	0x2b
	.uaword	0x5dc
	.byte	0x4
	.uleb128 0x8
	.uaword	.LASF2
	.byte	0xb
	.byte	0x2c
	.uaword	0x5f9
	.byte	0x6
	.uleb128 0x7
	.string	"pcu8Schema"
	.byte	0xb
	.byte	0x2d
	.uaword	0x241c
	.byte	0x8
	.uleb128 0x7
	.string	"pctValues"
	.byte	0xb
	.byte	0x2e
	.uaword	0x2422
	.byte	0xc
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x1a5d
	.uleb128 0xc
	.byte	0x4
	.uaword	0x2428
	.uleb128 0xb
	.uaword	0x23a1
	.uleb128 0x4
	.string	"TDatasetBlockCfg"
	.byte	0xb
	.byte	0x2f
	.uaword	0x23b9
	.uleb128 0x6
	.byte	0x28
	.byte	0xb
	.byte	0x31
	.uaword	0x2479
	.uleb128 0x7
	.string	"u32Crc"
	.byte	0xb
	.byte	0x33
	.uaword	0x62b
	.byte	0
	.uleb128 0x8
	.uaword	.LASF3
	.byte	0xb
	.byte	0x34
	.uaword	0x62b
	.byte	0x4
	.uleb128 0x7
	.string	"au8Pair"
	.byte	0xb
	.byte	0x35
	.uaword	0x2479
	.byte	0x8
	.byte	0
	.uleb128 0x14
	.uaword	0x5dc
	.uaword	0x2489
	.uleb128 0x15
	.uaword	0x6b0
	.byte	0x1f
	.byte	0
	.uleb128 0x4
	.string	"TDatasetBlockInfo"
	.byte	0xb
	.byte	0x36
	.uaword	0x2445
	.uleb128 0x2
	.byte	0x1
	.byte	0xc
	.byte	0x2d
	.uaword	0x254d
	.uleb128 0x3
	.string	"DATASET_UNCHECKED"
	.sleb128 0
	.uleb128 0x3
	.string	"DATASET_VALID"
	.sleb128 1
	.uleb128 0x3
	.string	"DATASET_MISSING"
	.sleb128 2
	.uleb128 0x3
	.string	"DATASET_READ_ERROR"
	.sleb128 3
	.uleb128 0x3
	.string	"DATASET_CRC_ERROR"
	.sleb128 4
	.uleb128 0x3
	.string	"DATASET_COMPAT_ERROR"
	.sleb128 5
	.uleb128 0x3
	.string	"DATASET_RANGE_ERROR"
	.sleb128 6
	.uleb128 0x3
	.string	"DATASET_STORE_ERROR"
	.sleb128 7
	.byte	0
	.uleb128 0x4
	.string	"EDatasetStatus"
	.byte	0xc
	.byte	0x36
	.uaword	0x24a2
	.uleb128 0x2
	.byte	0x1
	.byte	0xc
	.byte	0x44
	.uaword	0x25c1
	.uleb128 0x3
	.string	"DATASET_LIFECYCLE_NONE"
	.sleb128 0
	.uleb128 0x3
	.string	"DATASET_LIFECYCLE_SHUTDOWN"
	.sleb128 1
	.uleb128 0x3
	.string	"DATASET_LIFECYCLE_WARM_RESET"
	.sleb128 2
	.byte	0
	.uleb128 0x4
	.string	"EDatasetLifecycle"
	.byte	0xc
	.byte	0x48
	.uaword	0x2563
	.uleb128 0x2
	.byte	0x1
	.byte	0xc
	.byte	0x4c
	.uaword	0x264a
	.uleb128 0x3
	.string	"DATASET_EXCHANGE_IDLE"
	.sleb128 0
	.uleb128 0x3
	.string	"DATASET_EXCHANGE_REQUEST"
	.sleb128 1
	.uleb128 0x3
	.string	"DATASET_EXCHANGE_ACKED"
	.sleb128 2
	.uleb128 0x3
	.string	"DATASET_EXCHANGE_CLOSING"
	.sleb128 3
	.byte	0
	.uleb128 0x4
	.string	"EDatasetExchangeStep"
	.byte	0xc
	.byte	0x51
	.uaword	0x25da
	.uleb128 0x6
	.byte	0x10
	.byte	0xc
	.byte	0x5d
	.uaword	0x26bb
	.uleb128 0x7
	.string	"ptList"
	.byte	0xc
	.byte	0x5f
	.uaword	0x20df
	.byte	0
	.uleb128 0x7
	.string	"pu32StoredCrc"
	.byte	0xc
	.byte	0x60
	.uaword	0x26bb
	.byte	0x4
	.uleb128 0x7
	.string	"pu32StoredRevision"
	.byte	0xc
	.byte	0x61
	.uaword	0x26bb
	.byte	0x8
	.uleb128 0x8
	.uaword	.LASF2
	.byte	0xc
	.byte	0x62
	.uaword	0x5f9
	.byte	0xc
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x62b
	.uleb128 0x4
	.string	"TDatasetListCfg"
	.byte	0xc
	.byte	0x63
	.uaword	0x2666
	.uleb128 0x6
	.byte	0x28
	.byte	0xc
	.byte	0x65
	.uaword	0x278f
	.uleb128 0x7
	.string	"tFormat"
	.byte	0xc
	.byte	0x67
	.uaword	0x242d
	.byte	0
	.uleb128 0x7
	.string	"u32FlashAddress"
	.byte	0xc
	.byte	0x68
	.uaword	0x62b
	.byte	0x10
	.uleb128 0x7
	.string	"pctLists"
	.byte	0xc
	.byte	0x69
	.uaword	0x278f
	.byte	0x14
	.uleb128 0x7
	.string	"u16ListCount"
	.byte	0xc
	.byte	0x6a
	.uaword	0x5f9
	.byte	0x18
	.uleb128 0x7
	.string	"cppvParameters"
	.byte	0xc
	.byte	0x6b
	.uaword	0x279a
	.byte	0x1c
	.uleb128 0x7
	.string	"pcu8PartNumber"
	.byte	0xc
	.byte	0x6c
	.uaword	0x241c
	.byte	0x20
	.uleb128 0x7
	.string	"u16PartNumberSize"
	.byte	0xc
	.byte	0x6d
	.uaword	0x5f9
	.byte	0x24
	.uleb128 0x7
	.string	"u8PeerPartition"
	.byte	0xc
	.byte	0x6e
	.uaword	0x5dc
	.byte	0x26
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x2795
	.uleb128 0xb
	.uaword	0x26c1
	.uleb128 0xc
	.byte	0x4
	.uaword	0x2132
	.uleb128 0x4
	.string	"TDatasetCfg"
	.byte	0xc
	.byte	0x6f
	.uaword	0x26d8
	.uleb128 0x16
	.uahalf	0xfdc
	.byte	0xc
	.byte	0x71
	.uaword	0x28a0
	.uleb128 0x8
	.uaword	.LASF4
	.byte	0xc
	.byte	0x73
	.uaword	0x28a0
	.byte	0
	.uleb128 0x7
	.string	"tBlock"
	.byte	0xc
	.byte	0x74
	.uaword	0x2489
	.byte	0x4
	.uleb128 0x7
	.string	"au32Values"
	.byte	0xc
	.byte	0x75
	.uaword	0x28ab
	.byte	0x2c
	.uleb128 0x17
	.string	"eStatus"
	.byte	0xc
	.byte	0x76
	.uaword	0x254d
	.uahalf	0xfcc
	.uleb128 0x17
	.string	"eReadResult"
	.byte	0xc
	.byte	0x77
	.uaword	0x597
	.uahalf	0xfce
	.uleb128 0x17
	.string	"u16InvalidRow"
	.byte	0xc
	.byte	0x78
	.uaword	0x5f9
	.uahalf	0xfd0
	.uleb128 0x17
	.string	"u16StoreRequest"
	.byte	0xc
	.byte	0x79
	.uaword	0x5f9
	.uahalf	0xfd2
	.uleb128 0x18
	.uaword	.LASF5
	.byte	0xc
	.byte	0x7a
	.uaword	0x5f9
	.uahalf	0xfd4
	.uleb128 0x17
	.string	"u16FirstValue"
	.byte	0xc
	.byte	0x7b
	.uaword	0x5f9
	.uahalf	0xfd6
	.uleb128 0x17
	.string	"boMapped"
	.byte	0xc
	.byte	0x7c
	.uaword	0x5cc
	.uahalf	0xfd8
	.uleb128 0x17
	.string	"boStorePending"
	.byte	0xc
	.byte	0x7d
	.uaword	0x5cc
	.uahalf	0xfd9
	.uleb128 0x17
	.string	"boReady"
	.byte	0xc
	.byte	0x7e
	.uaword	0x5cc
	.uahalf	0xfda
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x28a6
	.uleb128 0xb
	.uaword	0x27a0
	.uleb128 0x14
	.uaword	0x62b
	.uaword	0x28bc
	.uleb128 0x19
	.uaword	0x6b0
	.uahalf	0x3e7
	.byte	0
	.uleb128 0x4
	.string	"TDataset"
	.byte	0xc
	.byte	0x7f
	.uaword	0x27b3
	.uleb128 0x6
	.byte	0x8
	.byte	0xc
	.byte	0x81
	.uaword	0x2904
	.uleb128 0x7
	.string	"pvList"
	.byte	0xc
	.byte	0x83
	.uaword	0x750
	.byte	0
	.uleb128 0x8
	.uaword	.LASF1
	.byte	0xc
	.byte	0x84
	.uaword	0x5dc
	.byte	0x4
	.uleb128 0x7
	.string	"boRequested"
	.byte	0xc
	.byte	0x85
	.uaword	0x5cc
	.byte	0x5
	.byte	0
	.uleb128 0x4
	.string	"TDatasetSync"
	.byte	0xc
	.byte	0x86
	.uaword	0x28cc
	.uleb128 0x6
	.byte	0x14
	.byte	0xc
	.byte	0x8a
	.uaword	0x29c8
	.uleb128 0x7
	.string	"tTimer"
	.byte	0xc
	.byte	0x8c
	.uaword	0x2246
	.byte	0
	.uleb128 0x7
	.string	"eCreateResult"
	.byte	0xc
	.byte	0x8d
	.uaword	0x597
	.byte	0x8
	.uleb128 0x7
	.string	"eTimerResult"
	.byte	0xc
	.byte	0x8e
	.uaword	0x597
	.byte	0xa
	.uleb128 0x7
	.string	"eStep"
	.byte	0xc
	.byte	0x8f
	.uaword	0x264a
	.byte	0xc
	.uleb128 0x8
	.uaword	.LASF6
	.byte	0xc
	.byte	0x90
	.uaword	0x25c1
	.byte	0xd
	.uleb128 0x7
	.string	"ePeerHandled"
	.byte	0xc
	.byte	0x91
	.uaword	0x25c1
	.byte	0xe
	.uleb128 0x7
	.string	"u16Calls"
	.byte	0xc
	.byte	0x92
	.uaword	0x5f9
	.byte	0x10
	.uleb128 0x7
	.string	"boCreateAttempted"
	.byte	0xc
	.byte	0x93
	.uaword	0x5cc
	.byte	0x12
	.uleb128 0x7
	.string	"boWaitDone"
	.byte	0xc
	.byte	0x94
	.uaword	0x5cc
	.byte	0x13
	.byte	0
	.uleb128 0x4
	.string	"TDatasetLifecycle"
	.byte	0xc
	.byte	0x95
	.uaword	0x2918
	.uleb128 0xe
	.string	"_Sizet"
	.byte	0xd
	.uahalf	0x1df
	.uaword	0x68f
	.uleb128 0x4
	.string	"size_t"
	.byte	0xe
	.byte	0x18
	.uaword	0x29e1
	.uleb128 0x1a
	.string	"eDatasetStatus"
	.byte	0x1
	.byte	0x19
	.byte	0x1
	.uaword	0x254d
	.uaword	.LFB0
	.uaword	.LFE0
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2a34
	.uleb128 0x1b
	.uaword	.LASF7
	.byte	0x1
	.byte	0x19
	.uaword	0x597
	.uaword	.LLST0
	.byte	0
	.uleb128 0x1a
	.string	"boDatasetListMappingValid"
	.byte	0x1
	.byte	0x2b
	.byte	0x1
	.uaword	0x5cc
	.uaword	.LFB1
	.uaword	.LFE1
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2adf
	.uleb128 0x1c
	.uaword	.LASF4
	.byte	0x1
	.byte	0x2b
	.uaword	0x28a0
	.byte	0x1
	.byte	0x64
	.uleb128 0x1d
	.uaword	.LASF5
	.byte	0x1
	.byte	0x2d
	.uaword	0x5f9
	.uaword	.LLST1
	.uleb128 0x1e
	.string	"u16Previous"
	.byte	0x1
	.byte	0x2e
	.uaword	0x5f9
	.uaword	.LLST2
	.uleb128 0x1e
	.string	"u16ValueIndex"
	.byte	0x1
	.byte	0x2f
	.uaword	0x5f9
	.uaword	.LLST3
	.uleb128 0x1e
	.string	"u16Remaining"
	.byte	0x1
	.byte	0x30
	.uaword	0x5f9
	.uaword	.LLST4
	.uleb128 0x1f
	.uaword	.Ldebug_ranges0+0
	.uleb128 0x1d
	.uaword	.LASF8
	.byte	0x1
	.byte	0x3d
	.uaword	0x2adf
	.uaword	.LLST5
	.byte	0
	.byte	0
	.uleb128 0xb
	.uaword	0x278f
	.uleb128 0x20
	.string	"vDatasetAdvanceList"
	.byte	0x1
	.byte	0xd5
	.byte	0x1
	.uaword	.LFB6
	.uaword	.LFE6
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2b28
	.uleb128 0x1c
	.uaword	.LASF9
	.byte	0x1
	.byte	0xd5
	.uaword	0x2b28
	.byte	0x1
	.byte	0x64
	.uleb128 0x1b
	.uaword	.LASF2
	.byte	0x1
	.byte	0xd5
	.uaword	0x5f9
	.uaword	.LLST6
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x28bc
	.uleb128 0x21
	.string	"boDatasetLifecycleAccept"
	.byte	0x1
	.uahalf	0x136
	.byte	0x1
	.uaword	0x5cc
	.uaword	.LFB10
	.uaword	.LFE10
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2b8c
	.uleb128 0x22
	.string	"pePeerHandled"
	.byte	0x1
	.uahalf	0x136
	.uaword	0x2b8c
	.byte	0x1
	.byte	0x64
	.uleb128 0x22
	.string	"u8Request"
	.byte	0x1
	.uahalf	0x136
	.uaword	0x5dc
	.byte	0x1
	.byte	0x54
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x25c1
	.uleb128 0x20
	.string	"vDatasetMapList"
	.byte	0x1
	.byte	0xa2
	.byte	0x1
	.uaword	.LFB4
	.uaword	.LFE4
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2c01
	.uleb128 0x1b
	.uaword	.LASF9
	.byte	0x1
	.byte	0xa2
	.uaword	0x2b28
	.uaword	.LLST7
	.uleb128 0x1b
	.uaword	.LASF8
	.byte	0x1
	.byte	0xa2
	.uaword	0x278f
	.uaword	.LLST8
	.uleb128 0x1e
	.string	"u16Index"
	.byte	0x1
	.byte	0xa4
	.uaword	0x5f9
	.uaword	.LLST9
	.uleb128 0x23
	.string	"u16End"
	.byte	0x1
	.byte	0xa5
	.uaword	0x20da
	.byte	0x1
	.byte	0x58
	.uleb128 0x24
	.uaword	.LVL28
	.uaword	0x3411
	.byte	0
	.uleb128 0x1a
	.string	"eDatasetConfirmStore"
	.byte	0x1
	.byte	0xbc
	.byte	0x1
	.uaword	0x597
	.uaword	.LFB5
	.uaword	.LFE5
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2c87
	.uleb128 0x1b
	.uaword	.LASF9
	.byte	0x1
	.byte	0xbc
	.uaword	0x2b28
	.uaword	.LLST10
	.uleb128 0x23
	.string	"u16ReqNo"
	.byte	0x1
	.byte	0xbe
	.uaword	0x5f9
	.byte	0x2
	.byte	0x8e
	.sleb128 -2
	.uleb128 0x25
	.uaword	.LASF7
	.byte	0x1
	.byte	0xbf
	.uaword	0x597
	.byte	0x2
	.byte	0x8e
	.sleb128 -4
	.uleb128 0x1e
	.string	"eServer"
	.byte	0x1
	.byte	0xc0
	.uaword	0x2c87
	.uaword	.LLST11
	.uleb128 0x26
	.uaword	.LVL34
	.uaword	0x3448
	.uleb128 0x27
	.byte	0x1
	.byte	0x65
	.byte	0x2
	.byte	0x8e
	.sleb128 -2
	.uleb128 0x27
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8e
	.sleb128 -4
	.byte	0
	.byte	0
	.uleb128 0xb
	.uaword	0x1e62
	.uleb128 0x1a
	.string	"eDatasetRequestStore"
	.byte	0x1
	.byte	0x8a
	.byte	0x1
	.uaword	0x597
	.uaword	.LFB3
	.uaword	.LFE3
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2d07
	.uleb128 0x1b
	.uaword	.LASF9
	.byte	0x1
	.byte	0x8a
	.uaword	0x2b28
	.uaword	.LLST12
	.uleb128 0x28
	.string	"ptList"
	.byte	0x1
	.byte	0x8a
	.uaword	0x20df
	.uaword	.LLST13
	.uleb128 0x1d
	.uaword	.LASF7
	.byte	0x1
	.byte	0x8c
	.uaword	0x2d07
	.uaword	.LLST14
	.uleb128 0x29
	.uaword	.LVL38
	.uaword	0x347d
	.uaword	0x2cfd
	.uleb128 0x27
	.byte	0x1
	.byte	0x64
	.byte	0x3
	.byte	0xf3
	.uleb128 0x1
	.byte	0x65
	.byte	0
	.uleb128 0x24
	.uaword	.LVL39
	.uaword	0x34a3
	.byte	0
	.uleb128 0xb
	.uaword	0x597
	.uleb128 0x2a
	.byte	0x1
	.string	"vDatasetInit"
	.byte	0x1
	.byte	0x62
	.byte	0x1
	.uaword	.LFB2
	.uaword	.LFE2
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2de7
	.uleb128 0x1b
	.uaword	.LASF9
	.byte	0x1
	.byte	0x62
	.uaword	0x2b28
	.uaword	.LLST15
	.uleb128 0x1b
	.uaword	.LASF4
	.byte	0x1
	.byte	0x62
	.uaword	0x28a0
	.uaword	.LLST16
	.uleb128 0x1d
	.uaword	.LASF7
	.byte	0x1
	.byte	0x64
	.uaword	0x597
	.uaword	.LLST17
	.uleb128 0x29
	.uaword	.LVL45
	.uaword	0x34c4
	.uaword	0x2d7a
	.uleb128 0x27
	.byte	0x1
	.byte	0x55
	.byte	0x3
	.byte	0xa
	.uahalf	0xfdc
	.uleb128 0x27
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.uleb128 0x27
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8f
	.sleb128 0
	.byte	0
	.uleb128 0x29
	.uaword	.LVL46
	.uaword	0x2a34
	.uaword	0x2d8e
	.uleb128 0x27
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8c
	.sleb128 0
	.byte	0
	.uleb128 0x29
	.uaword	.LVL47
	.uaword	0x34e9
	.uaword	0x2da9
	.uleb128 0x27
	.byte	0x1
	.byte	0x54
	.byte	0x3
	.byte	0xa
	.uahalf	0x1000
	.uleb128 0x27
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0
	.uleb128 0x29
	.uaword	.LVL48
	.uaword	0x350e
	.uaword	0x2ddd
	.uleb128 0x27
	.byte	0x1
	.byte	0x67
	.byte	0x2
	.byte	0x8f
	.sleb128 44
	.uleb128 0x27
	.byte	0x1
	.byte	0x66
	.byte	0x2
	.byte	0x8f
	.sleb128 4
	.uleb128 0x27
	.byte	0x1
	.byte	0x54
	.byte	0x3
	.byte	0xa
	.uahalf	0x1000
	.uleb128 0x27
	.byte	0x1
	.byte	0x65
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.uleb128 0x27
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8c
	.sleb128 0
	.uleb128 0x27
	.byte	0x2
	.byte	0x8a
	.sleb128 0
	.byte	0x2
	.byte	0x7f
	.sleb128 0
	.byte	0
	.uleb128 0x24
	.uaword	.LVL49
	.uaword	0x29fe
	.byte	0
	.uleb128 0x2b
	.byte	0x1
	.string	"eDatasetLoadParameters"
	.byte	0x1
	.byte	0xdf
	.byte	0x1
	.uaword	0x597
	.uaword	.LFB7
	.uaword	.LFE7
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2ec1
	.uleb128 0x1b
	.uaword	.LASF9
	.byte	0x1
	.byte	0xdf
	.uaword	0x2b28
	.uaword	.LLST18
	.uleb128 0x25
	.uaword	.LASF4
	.byte	0x1
	.byte	0xe1
	.uaword	0x2ec1
	.byte	0x1
	.byte	0x6d
	.uleb128 0x2c
	.uaword	.LBB4
	.uaword	.LBE4
	.uleb128 0x1d
	.uaword	.LASF8
	.byte	0x1
	.byte	0xe9
	.uaword	0x2adf
	.uaword	.LLST19
	.uleb128 0x1d
	.uaword	.LASF7
	.byte	0x1
	.byte	0xf9
	.uaword	0x2d07
	.uaword	.LLST20
	.uleb128 0x29
	.uaword	.LVL54
	.uaword	0x2ae4
	.uaword	0x2e6d
	.uleb128 0x27
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8f
	.sleb128 0
	.byte	0
	.uleb128 0x29
	.uaword	.LVL56
	.uaword	0x2b92
	.uaword	0x2e87
	.uleb128 0x27
	.byte	0x1
	.byte	0x65
	.byte	0x2
	.byte	0x8c
	.sleb128 0
	.uleb128 0x27
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8f
	.sleb128 0
	.byte	0
	.uleb128 0x29
	.uaword	.LVL57
	.uaword	0x2c01
	.uaword	0x2e9b
	.uleb128 0x27
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8f
	.sleb128 0
	.byte	0
	.uleb128 0x29
	.uaword	.LVL58
	.uaword	0x2c8c
	.uaword	0x2eaf
	.uleb128 0x27
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8f
	.sleb128 0
	.byte	0
	.uleb128 0x26
	.uaword	.LVL59
	.uaword	0x2ae4
	.uleb128 0x27
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8f
	.sleb128 0
	.byte	0
	.byte	0
	.byte	0
	.uleb128 0xb
	.uaword	0x28a0
	.uleb128 0x2d
	.byte	0x1
	.string	"eDatasetSync"
	.byte	0x1
	.uahalf	0x108
	.byte	0x1
	.uaword	0x597
	.uaword	.LFB8
	.uaword	.LFE8
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2f40
	.uleb128 0x2e
	.string	"ptSync"
	.byte	0x1
	.uahalf	0x108
	.uaword	0x2f40
	.uaword	.LLST21
	.uleb128 0x2f
	.string	"tStatus"
	.byte	0x1
	.uahalf	0x10a
	.uaword	0x21a5
	.byte	0x2
	.byte	0x8e
	.sleb128 -8
	.uleb128 0x30
	.uaword	.LASF7
	.byte	0x1
	.uahalf	0x10b
	.uaword	0x597
	.uaword	.LLST22
	.uleb128 0x29
	.uaword	.LVL64
	.uaword	0x356c
	.uaword	0x2f36
	.uleb128 0x27
	.byte	0x1
	.byte	0x65
	.byte	0x2
	.byte	0x8e
	.sleb128 -8
	.byte	0
	.uleb128 0x24
	.uaword	.LVL67
	.uaword	0x35a5
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x2904
	.uleb128 0x2d
	.byte	0x1
	.string	"boDatasetMatches"
	.byte	0x1
	.uahalf	0x128
	.byte	0x1
	.uaword	0x5cc
	.uaword	.LFB9
	.uaword	.LFE9
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x300e
	.uleb128 0x2e
	.string	"pctLocal"
	.byte	0x1
	.uahalf	0x128
	.uaword	0x300e
	.uaword	.LLST23
	.uleb128 0x31
	.uaword	.LASF3
	.byte	0x1
	.uahalf	0x128
	.uaword	0x62b
	.uaword	.LLST24
	.uleb128 0x2e
	.string	"pcu8Part1"
	.byte	0x1
	.uahalf	0x129
	.uaword	0x241c
	.uaword	.LLST25
	.uleb128 0x2e
	.string	"pcu8Part2"
	.byte	0x1
	.uahalf	0x129
	.uaword	0x241c
	.uaword	.LLST26
	.uleb128 0x32
	.string	"u32Half"
	.byte	0x1
	.uahalf	0x12b
	.uaword	0x239c
	.byte	0x10
	.uleb128 0x29
	.uaword	.LVL75
	.uaword	0x35ca
	.uaword	0x2ff2
	.uleb128 0x27
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x40
	.uleb128 0x27
	.byte	0x1
	.byte	0x65
	.byte	0x3
	.byte	0xf3
	.uleb128 0x1
	.byte	0x65
	.uleb128 0x27
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8f
	.sleb128 8
	.byte	0
	.uleb128 0x26
	.uaword	.LVL76
	.uaword	0x35ca
	.uleb128 0x27
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x40
	.uleb128 0x27
	.byte	0x1
	.byte	0x65
	.byte	0x2
	.byte	0x8c
	.sleb128 0
	.uleb128 0x27
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8f
	.sleb128 24
	.byte	0
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x3014
	.uleb128 0xb
	.uaword	0x2489
	.uleb128 0x2d
	.byte	0x1
	.string	"boDatasetLossLatched"
	.byte	0x1
	.uahalf	0x152
	.byte	0x1
	.uaword	0x5cc
	.uaword	.LFB11
	.uaword	.LFE11
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x3085
	.uleb128 0x22
	.string	"boWasReady"
	.byte	0x1
	.uahalf	0x152
	.uaword	0x5cc
	.byte	0x1
	.byte	0x54
	.uleb128 0x22
	.string	"boReady"
	.byte	0x1
	.uahalf	0x152
	.uaword	0x5cc
	.byte	0x1
	.byte	0x55
	.uleb128 0x22
	.string	"boAnnounced"
	.byte	0x1
	.uahalf	0x152
	.uaword	0x5cc
	.byte	0x1
	.byte	0x56
	.byte	0
	.uleb128 0x2d
	.byte	0x1
	.string	"eDatasetLifecycleCreate"
	.byte	0x1
	.uahalf	0x158
	.byte	0x1
	.uaword	0x597
	.uaword	.LFB12
	.uaword	.LFE12
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x30f3
	.uleb128 0x31
	.uaword	.LASF10
	.byte	0x1
	.uahalf	0x158
	.uaword	0x30f3
	.uaword	.LLST27
	.uleb128 0x2e
	.string	"pcchName"
	.byte	0x1
	.uahalf	0x158
	.uaword	0x21bf
	.uaword	.LLST28
	.uleb128 0x26
	.uaword	.LVL82
	.uaword	0x35ef
	.uleb128 0x27
	.byte	0x1
	.byte	0x65
	.byte	0x3
	.byte	0xf3
	.uleb128 0x1
	.byte	0x65
	.uleb128 0x27
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8f
	.sleb128 0
	.byte	0
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x29c8
	.uleb128 0x33
	.byte	0x1
	.string	"vDatasetLifecycleInit"
	.byte	0x1
	.uahalf	0x168
	.byte	0x1
	.uaword	.LFB13
	.uaword	.LFE13
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x3156
	.uleb128 0x31
	.uaword	.LASF10
	.byte	0x1
	.uahalf	0x168
	.uaword	0x30f3
	.uaword	.LLST29
	.uleb128 0x26
	.uaword	.LVL85
	.uaword	0x361e
	.uleb128 0x27
	.byte	0x1
	.byte	0x56
	.byte	0x1
	.byte	0x30
	.uleb128 0x27
	.byte	0x1
	.byte	0x55
	.byte	0x3
	.byte	0xa
	.uahalf	0x3e8
	.uleb128 0x27
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.uleb128 0x27
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8f
	.sleb128 0
	.byte	0
	.byte	0
	.uleb128 0x2d
	.byte	0x1
	.string	"eDatasetLifecyclePublished"
	.byte	0x1
	.uahalf	0x17c
	.byte	0x1
	.uaword	0x25c1
	.uaword	.LFB14
	.uaword	.LFE14
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x319d
	.uleb128 0x22
	.string	"pctLife"
	.byte	0x1
	.uahalf	0x17c
	.uaword	0x319d
	.byte	0x1
	.byte	0x64
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x31a3
	.uleb128 0xb
	.uaword	0x29c8
	.uleb128 0x2d
	.byte	0x1
	.string	"boDatasetLifecycleOpen"
	.byte	0x1
	.uahalf	0x187
	.byte	0x1
	.uaword	0x5cc
	.uaword	.LFB15
	.uaword	.LFE15
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x3210
	.uleb128 0x34
	.uaword	.LASF10
	.byte	0x1
	.uahalf	0x187
	.uaword	0x30f3
	.byte	0x1
	.byte	0x64
	.uleb128 0x34
	.uaword	.LASF6
	.byte	0x1
	.uahalf	0x187
	.uaword	0x25c1
	.byte	0x1
	.byte	0x54
	.uleb128 0x22
	.string	"boPublishedValid"
	.byte	0x1
	.uahalf	0x188
	.uaword	0x5cc
	.byte	0x1
	.byte	0x55
	.byte	0
	.uleb128 0x2d
	.byte	0x1
	.string	"boDatasetLifecycleTrack"
	.byte	0x1
	.uahalf	0x1a3
	.byte	0x1
	.uaword	0x5cc
	.uaword	.LFB16
	.uaword	.LFE16
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x32bb
	.uleb128 0x31
	.uaword	.LASF10
	.byte	0x1
	.uahalf	0x1a3
	.uaword	0x30f3
	.uaword	.LLST30
	.uleb128 0x2e
	.string	"u8PeerRequest"
	.byte	0x1
	.uahalf	0x1a3
	.uaword	0x5dc
	.uaword	.LLST31
	.uleb128 0x2e
	.string	"u8PeerAck"
	.byte	0x1
	.uahalf	0x1a4
	.uaword	0x5dc
	.uaword	.LLST32
	.uleb128 0x2e
	.string	"boShutdown"
	.byte	0x1
	.uahalf	0x1a4
	.uaword	0x5cc
	.uaword	.LLST33
	.uleb128 0x35
	.string	"boNew"
	.byte	0x1
	.uahalf	0x1a6
	.uaword	0x5cc
	.uaword	.LLST34
	.uleb128 0x26
	.uaword	.LVL91
	.uaword	0x2b2e
	.uleb128 0x27
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8f
	.sleb128 14
	.byte	0
	.byte	0
	.uleb128 0x2d
	.byte	0x1
	.string	"u16DatasetCallsForMs"
	.byte	0x1
	.uahalf	0x1c1
	.byte	0x1
	.uaword	0x5f9
	.uaword	.LFB17
	.uaword	.LFE17
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x3336
	.uleb128 0x2e
	.string	"u32TimeoutMs"
	.byte	0x1
	.uahalf	0x1c1
	.uaword	0x62b
	.uaword	.LLST35
	.uleb128 0x35
	.string	"u16Cycle"
	.byte	0x1
	.uahalf	0x1c3
	.uaword	0x20da
	.uaword	.LLST36
	.uleb128 0x35
	.string	"u32Calls"
	.byte	0x1
	.uahalf	0x1c4
	.uaword	0x62b
	.uaword	.LLST37
	.uleb128 0x24
	.uaword	.LVL95
	.uaword	0x364f
	.byte	0
	.uleb128 0x2d
	.byte	0x1
	.string	"eDatasetLifecycleWait"
	.byte	0x1
	.uahalf	0x1cf
	.byte	0x1
	.uaword	0x597
	.uaword	.LFB18
	.uaword	.LFE18
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x33e8
	.uleb128 0x31
	.uaword	.LASF10
	.byte	0x1
	.uahalf	0x1cf
	.uaword	0x30f3
	.uaword	.LLST38
	.uleb128 0x35
	.string	"u16MaxCalls"
	.byte	0x1
	.uahalf	0x1d1
	.uaword	0x20da
	.uaword	.LLST39
	.uleb128 0x2f
	.string	"boTimerDone"
	.byte	0x1
	.uahalf	0x1d2
	.uaword	0x5cc
	.byte	0x2
	.byte	0x8e
	.sleb128 -1
	.uleb128 0x35
	.string	"eTimer"
	.byte	0x1
	.uahalf	0x1d3
	.uaword	0x597
	.uaword	.LLST40
	.uleb128 0x29
	.uaword	.LVL106
	.uaword	0x32bb
	.uaword	0x33cc
	.uleb128 0x27
	.byte	0x1
	.byte	0x54
	.byte	0x3
	.byte	0xa
	.uahalf	0x7d0
	.byte	0
	.uleb128 0x26
	.uaword	.LVL109
	.uaword	0x366e
	.uleb128 0x27
	.byte	0x1
	.byte	0x65
	.byte	0x2
	.byte	0x8e
	.sleb128 -1
	.uleb128 0x27
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x31
	.uleb128 0x27
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8f
	.sleb128 0
	.byte	0
	.byte	0
	.uleb128 0x14
	.uaword	0x5dc
	.uaword	0x33f9
	.uleb128 0x19
	.uaword	0x6b0
	.uahalf	0xfff
	.byte	0
	.uleb128 0x23
	.string	"m_au8Block"
	.byte	0x1
	.byte	0x10
	.uaword	0x33e8
	.byte	0x5
	.byte	0x3
	.uaword	m_au8Block
	.uleb128 0x36
	.byte	0x1
	.string	"vDatasetWriteConfiguredValue"
	.byte	0xb
	.byte	0x61
	.byte	0x1
	.byte	0x1
	.uaword	0x3448
	.uleb128 0x13
	.uaword	0x750
	.uleb128 0x13
	.uaword	0x2422
	.uleb128 0x13
	.uaword	0x62b
	.byte	0
	.uleb128 0x37
	.byte	0x1
	.string	"eCoreNvmServerStatus"
	.byte	0x9
	.uahalf	0x235
	.byte	0x1
	.uaword	0x1e62
	.byte	0x1
	.uaword	0x3477
	.uleb128 0x13
	.uaword	0x21ca
	.uleb128 0x13
	.uaword	0x3477
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x5f9
	.uleb128 0x37
	.byte	0x1
	.string	"eCoreDbStoreList"
	.byte	0x9
	.uahalf	0x2b9
	.byte	0x1
	.uaword	0x597
	.byte	0x1
	.uaword	0x34a3
	.uleb128 0x13
	.uaword	0x20df
	.byte	0
	.uleb128 0x38
	.byte	0x1
	.string	"u16CoreNvmServerReqNo"
	.byte	0x9
	.uahalf	0x241
	.byte	0x1
	.uaword	0x5f9
	.byte	0x1
	.uleb128 0x39
	.byte	0x1
	.string	"memset"
	.byte	0xe
	.byte	0x1f
	.byte	0x1
	.uaword	0x750
	.byte	0x1
	.uaword	0x34e9
	.uleb128 0x13
	.uaword	0x750
	.uleb128 0x13
	.uaword	0x64a
	.uleb128 0x13
	.uaword	0x29f0
	.byte	0
	.uleb128 0x39
	.byte	0x1
	.string	"memcpy"
	.byte	0xe
	.byte	0x1e
	.byte	0x1
	.uaword	0x750
	.byte	0x1
	.uaword	0x350e
	.uleb128 0x13
	.uaword	0x750
	.uleb128 0x13
	.uaword	0x20d3
	.uleb128 0x13
	.uaword	0x29f0
	.byte	0
	.uleb128 0x39
	.byte	0x1
	.string	"eReadParametersIntFlashDetailed"
	.byte	0xb
	.byte	0x4a
	.byte	0x1
	.uaword	0x597
	.byte	0x1
	.uaword	0x355b
	.uleb128 0x13
	.uaword	0x355b
	.uleb128 0x13
	.uaword	0x241c
	.uleb128 0x13
	.uaword	0x62b
	.uleb128 0x13
	.uaword	0x3566
	.uleb128 0x13
	.uaword	0x26bb
	.uleb128 0x13
	.uaword	0x3477
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x3561
	.uleb128 0xb
	.uaword	0x242d
	.uleb128 0xc
	.byte	0x4
	.uaword	0x2489
	.uleb128 0x37
	.byte	0x1
	.string	"eCoreDbSyncListStatusGet"
	.byte	0x9
	.uahalf	0x525
	.byte	0x1
	.uaword	0x597
	.byte	0x1
	.uaword	0x359f
	.uleb128 0x13
	.uaword	0x750
	.uleb128 0x13
	.uaword	0x359f
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x21a5
	.uleb128 0x37
	.byte	0x1
	.string	"eCoreDbSyncList"
	.byte	0x9
	.uahalf	0x4fc
	.byte	0x1
	.uaword	0x597
	.byte	0x1
	.uaword	0x35ca
	.uleb128 0x13
	.uaword	0x750
	.byte	0
	.uleb128 0x39
	.byte	0x1
	.string	"memcmp"
	.byte	0xe
	.byte	0x1d
	.byte	0x1
	.uaword	0x64a
	.byte	0x1
	.uaword	0x35ef
	.uleb128 0x13
	.uaword	0x20d3
	.uleb128 0x13
	.uaword	0x20d3
	.uleb128 0x13
	.uaword	0x29f0
	.byte	0
	.uleb128 0x39
	.byte	0x1
	.string	"eSigDelayCreate"
	.byte	0xa
	.byte	0xd5
	.byte	0x1
	.uaword	0x597
	.byte	0x1
	.uaword	0x3618
	.uleb128 0x13
	.uaword	0x3618
	.uleb128 0x13
	.uaword	0x21bf
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x2246
	.uleb128 0x39
	.byte	0x1
	.string	"eSigDelayInit"
	.byte	0xa
	.byte	0xe8
	.byte	0x1
	.uaword	0x597
	.byte	0x1
	.uaword	0x364f
	.uleb128 0x13
	.uaword	0x3618
	.uleb128 0x13
	.uaword	0x220e
	.uleb128 0x13
	.uaword	0x62b
	.uleb128 0x13
	.uaword	0x5cc
	.byte	0
	.uleb128 0x38
	.byte	0x1
	.string	"u16CoreGetCycleTime"
	.byte	0xf
	.uahalf	0x10c
	.byte	0x1
	.uaword	0x5f9
	.byte	0x1
	.uleb128 0x37
	.byte	0x1
	.string	"eSigDelay"
	.byte	0xa
	.uahalf	0x161
	.byte	0x1
	.uaword	0x597
	.byte	0x1
	.uaword	0x3697
	.uleb128 0x13
	.uaword	0x3618
	.uleb128 0x13
	.uaword	0x5cc
	.uleb128 0x13
	.uaword	0x3697
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x5cc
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
	.uleb128 0x7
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
	.uleb128 0x8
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
	.uleb128 0x9
	.uleb128 0xf
	.byte	0
	.uleb128 0xb
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0xa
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
	.uleb128 0xb
	.uleb128 0x26
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0xc
	.uleb128 0xf
	.byte	0
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0xd
	.uleb128 0x26
	.byte	0
	.byte	0
	.byte	0
	.uleb128 0xe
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
	.uleb128 0xf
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
	.uleb128 0x10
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
	.uleb128 0x11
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
	.uleb128 0x12
	.uleb128 0x15
	.byte	0x1
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x13
	.uleb128 0x5
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x14
	.uleb128 0x1
	.byte	0x1
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x15
	.uleb128 0x21
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x2f
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0x16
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
	.uleb128 0x17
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
	.uleb128 0x18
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
	.uleb128 0x5
	.byte	0
	.byte	0
	.uleb128 0x19
	.uleb128 0x21
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x2f
	.uleb128 0x5
	.byte	0
	.byte	0
	.uleb128 0x1a
	.uleb128 0x2e
	.byte	0x1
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
	.uleb128 0x1b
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
	.uleb128 0x1c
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
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x1d
	.uleb128 0x34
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
	.uleb128 0x1e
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
	.uleb128 0x6
	.byte	0
	.byte	0
	.uleb128 0x1f
	.uleb128 0xb
	.byte	0x1
	.uleb128 0x55
	.uleb128 0x6
	.byte	0
	.byte	0
	.uleb128 0x20
	.uleb128 0x2e
	.byte	0x1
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
	.uleb128 0x21
	.uleb128 0x2e
	.byte	0x1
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
	.uleb128 0x22
	.uleb128 0x5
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
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x23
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
	.uleb128 0x24
	.uleb128 0x4109
	.byte	0
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x31
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x25
	.uleb128 0x34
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
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x26
	.uleb128 0x4109
	.byte	0x1
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x31
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x27
	.uleb128 0x410a
	.byte	0
	.uleb128 0x2
	.uleb128 0xa
	.uleb128 0x2111
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x28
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
	.uleb128 0x29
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
	.uleb128 0x2a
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
	.uleb128 0x2b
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
	.uleb128 0x2c
	.uleb128 0xb
	.byte	0x1
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x12
	.uleb128 0x1
	.byte	0
	.byte	0
	.uleb128 0x2d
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
	.uleb128 0x2e
	.uleb128 0x5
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
	.uleb128 0x2f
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
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x30
	.uleb128 0x34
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
	.uleb128 0x31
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
	.uleb128 0x32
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
	.uleb128 0x1c
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0x33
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
	.uleb128 0x34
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
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x35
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
	.uleb128 0x36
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
	.uleb128 0x37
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
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x38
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
	.uleb128 0x39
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
	.byte	0
.section .debug_loc,"",@progbits
.Ldebug_loc0:
.LLST0:
	.uaword	.LVL0
	.uaword	.LVL1
	.uahalf	0x1
	.byte	0x54
	.uaword	.LVL1
	.uaword	.LFE0
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x54
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST1:
	.uaword	.LVL4
	.uaword	.LVL11
	.uahalf	0x1
	.byte	0x53
	.uaword	.LVL11
	.uaword	.LVL12
	.uahalf	0x3
	.byte	0x73
	.sleb128 -1
	.byte	0x9f
	.uaword	.LVL12
	.uaword	.LVL16
	.uahalf	0x1
	.byte	0x53
	.uaword	.LVL17
	.uaword	.LFE1
	.uahalf	0x1
	.byte	0x53
	.uaword	0
	.uaword	0
.LLST2:
	.uaword	.LVL6
	.uaword	.LVL7
	.uahalf	0x1
	.byte	0x5f
	.uaword	.LVL7
	.uaword	.LVL8
	.uahalf	0x3
	.byte	0x7f
	.sleb128 -1
	.byte	0x9f
	.uaword	.LVL8
	.uaword	.LVL12
	.uahalf	0x1
	.byte	0x5f
	.uaword	.LVL18
	.uaword	.LVL20
	.uahalf	0x1
	.byte	0x5f
	.uaword	0
	.uaword	0
.LLST3:
	.uaword	.LVL13
	.uaword	.LVL14
	.uahalf	0x1
	.byte	0x5f
	.uaword	.LVL14
	.uaword	.LVL15
	.uahalf	0x3
	.byte	0x7f
	.sleb128 -1
	.byte	0x9f
	.uaword	.LVL15
	.uaword	.LVL16
	.uahalf	0x1
	.byte	0x5f
	.uaword	.LVL21
	.uaword	.LFE1
	.uahalf	0x1
	.byte	0x5f
	.uaword	0
	.uaword	0
.LLST4:
	.uaword	.LVL3
	.uaword	.LVL4
	.uahalf	0x2
	.byte	0x84
	.sleb128 6
	.uaword	.LVL4
	.uaword	.LVL9
	.uahalf	0x1
	.byte	0x58
	.uaword	.LVL10
	.uaword	.LVL16
	.uahalf	0x1
	.byte	0x58
	.uaword	.LVL16
	.uaword	.LVL17
	.uahalf	0x2
	.byte	0x84
	.sleb128 6
	.uaword	.LVL17
	.uaword	.LFE1
	.uahalf	0x1
	.byte	0x58
	.uaword	0
	.uaword	0
.LLST5:
	.uaword	.LVL5
	.uaword	.LVL6
	.uahalf	0x1
	.byte	0x54
	.uaword	.LVL6
	.uaword	.LVL11
	.uahalf	0x8
	.byte	0x73
	.sleb128 0
	.byte	0x34
	.byte	0x24
	.byte	0x72
	.sleb128 0
	.byte	0x22
	.byte	0x9f
	.uaword	.LVL11
	.uaword	.LVL12
	.uahalf	0x8
	.byte	0x73
	.sleb128 -1
	.byte	0x34
	.byte	0x24
	.byte	0x72
	.sleb128 0
	.byte	0x22
	.byte	0x9f
	.uaword	.LVL17
	.uaword	.LVL18
	.uahalf	0x1
	.byte	0x54
	.uaword	.LVL18
	.uaword	.LVL19
	.uahalf	0x8
	.byte	0x73
	.sleb128 0
	.byte	0x34
	.byte	0x24
	.byte	0x72
	.sleb128 0
	.byte	0x22
	.byte	0x9f
	.uaword	.LVL19
	.uaword	.LVL20
	.uahalf	0x9
	.byte	0x73
	.sleb128 0
	.byte	0x34
	.byte	0x24
	.byte	0x84
	.sleb128 20
	.byte	0x6
	.byte	0x22
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST6:
	.uaword	.LVL22
	.uaword	.LVL23
	.uahalf	0x1
	.byte	0x54
	.uaword	.LVL23
	.uaword	.LFE6
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x54
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST7:
	.uaword	.LVL25
	.uaword	.LVL27
	.uahalf	0x1
	.byte	0x64
	.uaword	.LVL27
	.uaword	.LFE4
	.uahalf	0x1
	.byte	0x6f
	.uaword	0
	.uaword	0
.LLST8:
	.uaword	.LVL25
	.uaword	.LVL27
	.uahalf	0x1
	.byte	0x65
	.uaword	.LVL27
	.uaword	.LFE4
	.uahalf	0x1
	.byte	0x6c
	.uaword	0
	.uaword	0
.LLST9:
	.uaword	.LVL26
	.uaword	.LVL27
	.uahalf	0x3
	.byte	0x84
	.sleb128 4054
	.uaword	.LVL27
	.uaword	.LVL29
	.uahalf	0x1
	.byte	0x5f
	.uaword	.LVL29
	.uaword	.LVL30
	.uahalf	0x3
	.byte	0x7f
	.sleb128 -1
	.byte	0x9f
	.uaword	.LVL30
	.uaword	.LVL31
	.uahalf	0x1
	.byte	0x5f
	.uaword	0
	.uaword	0
.LLST10:
	.uaword	.LVL32
	.uaword	.LVL33
	.uahalf	0x1
	.byte	0x64
	.uaword	.LVL33
	.uaword	.LFE5
	.uahalf	0x1
	.byte	0x6c
	.uaword	0
	.uaword	0
.LLST11:
	.uaword	.LVL34
	.uaword	.LVL35
	.uahalf	0x1
	.byte	0x52
	.uaword	0
	.uaword	0
.LLST12:
	.uaword	.LVL36
	.uaword	.LVL37
	.uahalf	0x1
	.byte	0x64
	.uaword	.LVL37
	.uaword	.LFE3
	.uahalf	0x1
	.byte	0x6f
	.uaword	0
	.uaword	0
.LLST13:
	.uaword	.LVL36
	.uaword	.LVL38-1
	.uahalf	0x1
	.byte	0x65
	.uaword	.LVL38-1
	.uaword	.LFE3
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x65
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST14:
	.uaword	.LVL38
	.uaword	.LVL39-1
	.uahalf	0x1
	.byte	0x52
	.uaword	.LVL40
	.uaword	.LVL41
	.uahalf	0x1
	.byte	0x52
	.uaword	.LVL42
	.uaword	.LVL43
	.uahalf	0x1
	.byte	0x52
	.uaword	0
	.uaword	0
.LLST15:
	.uaword	.LVL44
	.uaword	.LVL45-1
	.uahalf	0x1
	.byte	0x64
	.uaword	.LVL45-1
	.uaword	.LFE2
	.uahalf	0x1
	.byte	0x6f
	.uaword	0
	.uaword	0
.LLST16:
	.uaword	.LVL44
	.uaword	.LVL45-1
	.uahalf	0x1
	.byte	0x65
	.uaword	.LVL45-1
	.uaword	.LFE2
	.uahalf	0x1
	.byte	0x6c
	.uaword	0
	.uaword	0
.LLST17:
	.uaword	.LVL47
	.uaword	.LVL48
	.uahalf	0x2
	.byte	0x30
	.byte	0x9f
	.uaword	.LVL48
	.uaword	.LVL49-1
	.uahalf	0x1
	.byte	0x52
	.uaword	0
	.uaword	0
.LLST18:
	.uaword	.LVL50
	.uaword	.LVL52
	.uahalf	0x1
	.byte	0x64
	.uaword	.LVL52
	.uaword	.LVL60
	.uahalf	0x1
	.byte	0x6f
	.uaword	.LVL60
	.uaword	.LVL61
	.uahalf	0x1
	.byte	0x64
	.uaword	.LVL61
	.uaword	.LFE7
	.uahalf	0x1
	.byte	0x6f
	.uaword	0
	.uaword	0
.LLST19:
	.uaword	.LVL53
	.uaword	.LVL54-1
	.uahalf	0x1
	.byte	0x53
	.uaword	.LVL54-1
	.uaword	.LVL55
	.uahalf	0x1
	.byte	0x6c
	.uaword	.LVL55
	.uaword	.LVL56-1
	.uahalf	0x1
	.byte	0x53
	.uaword	.LVL56-1
	.uaword	.LVL59
	.uahalf	0x1
	.byte	0x6c
	.uaword	0
	.uaword	0
.LLST20:
	.uaword	.LVL58
	.uaword	.LVL59-1
	.uahalf	0x1
	.byte	0x52
	.uaword	0
	.uaword	0
.LLST21:
	.uaword	.LVL62
	.uaword	.LVL63
	.uahalf	0x1
	.byte	0x64
	.uaword	.LVL63
	.uaword	.LFE8
	.uahalf	0x1
	.byte	0x6f
	.uaword	0
	.uaword	0
.LLST22:
	.uaword	.LVL64
	.uaword	.LVL65
	.uahalf	0x1
	.byte	0x52
	.uaword	.LVL66
	.uaword	.LVL67-1
	.uahalf	0x1
	.byte	0x52
	.uaword	.LVL67
	.uaword	.LVL68
	.uahalf	0x1
	.byte	0x52
	.uaword	.LVL69
	.uaword	.LVL70
	.uahalf	0x1
	.byte	0x52
	.uaword	0
	.uaword	0
.LLST23:
	.uaword	.LVL71
	.uaword	.LVL73
	.uahalf	0x1
	.byte	0x64
	.uaword	.LVL73
	.uaword	.LVL77
	.uahalf	0x1
	.byte	0x6f
	.uaword	.LVL77
	.uaword	.LVL78
	.uahalf	0x1
	.byte	0x64
	.uaword	.LVL78
	.uaword	.LVL79
	.uahalf	0x1
	.byte	0x6f
	.uaword	.LVL79
	.uaword	.LFE9
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x64
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST24:
	.uaword	.LVL71
	.uaword	.LVL74
	.uahalf	0x1
	.byte	0x54
	.uaword	.LVL74
	.uaword	.LVL77
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x54
	.byte	0x9f
	.uaword	.LVL77
	.uaword	.LVL78
	.uahalf	0x1
	.byte	0x54
	.uaword	.LVL78
	.uaword	.LFE9
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x54
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST25:
	.uaword	.LVL71
	.uaword	.LVL75-1
	.uahalf	0x1
	.byte	0x65
	.uaword	.LVL75-1
	.uaword	.LVL77
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x65
	.byte	0x9f
	.uaword	.LVL77
	.uaword	.LVL78
	.uahalf	0x1
	.byte	0x65
	.uaword	.LVL78
	.uaword	.LFE9
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x65
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST26:
	.uaword	.LVL71
	.uaword	.LVL75-1
	.uahalf	0x1
	.byte	0x66
	.uaword	.LVL75-1
	.uaword	.LVL77
	.uahalf	0x1
	.byte	0x6c
	.uaword	.LVL77
	.uaword	.LVL78
	.uahalf	0x1
	.byte	0x66
	.uaword	.LVL78
	.uaword	.LVL79
	.uahalf	0x1
	.byte	0x6c
	.uaword	.LVL79
	.uaword	.LFE9
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x66
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST27:
	.uaword	.LVL81
	.uaword	.LVL82-1
	.uahalf	0x1
	.byte	0x64
	.uaword	.LVL82-1
	.uaword	.LVL83
	.uahalf	0x1
	.byte	0x6f
	.uaword	.LVL83
	.uaword	.LFE12
	.uahalf	0x1
	.byte	0x64
	.uaword	0
	.uaword	0
.LLST28:
	.uaword	.LVL81
	.uaword	.LVL82-1
	.uahalf	0x1
	.byte	0x65
	.uaword	.LVL82-1
	.uaword	.LVL83
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x65
	.byte	0x9f
	.uaword	.LVL83
	.uaword	.LFE12
	.uahalf	0x1
	.byte	0x65
	.uaword	0
	.uaword	0
.LLST29:
	.uaword	.LVL84
	.uaword	.LVL85-1
	.uahalf	0x1
	.byte	0x64
	.uaword	.LVL85-1
	.uaword	.LVL86
	.uahalf	0x1
	.byte	0x6f
	.uaword	.LVL86
	.uaword	.LFE13
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x64
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST30:
	.uaword	.LVL89
	.uaword	.LVL90
	.uahalf	0x1
	.byte	0x64
	.uaword	.LVL90
	.uaword	.LVL92
	.uahalf	0x1
	.byte	0x6f
	.uaword	.LVL92
	.uaword	.LVL93
	.uahalf	0x1
	.byte	0x64
	.uaword	.LVL93
	.uaword	.LFE16
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x64
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST31:
	.uaword	.LVL89
	.uaword	.LVL91-1
	.uahalf	0x1
	.byte	0x54
	.uaword	.LVL91-1
	.uaword	.LVL92
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x54
	.byte	0x9f
	.uaword	.LVL92
	.uaword	.LVL93
	.uahalf	0x1
	.byte	0x54
	.uaword	.LVL93
	.uaword	.LFE16
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x54
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST32:
	.uaword	.LVL89
	.uaword	.LVL91-1
	.uahalf	0x1
	.byte	0x55
	.uaword	.LVL91-1
	.uaword	.LVL92
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x55
	.byte	0x9f
	.uaword	.LVL92
	.uaword	.LVL93
	.uahalf	0x1
	.byte	0x55
	.uaword	.LVL93
	.uaword	.LFE16
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x55
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST33:
	.uaword	.LVL89
	.uaword	.LVL91-1
	.uahalf	0x1
	.byte	0x56
	.uaword	.LVL91-1
	.uaword	.LVL92
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x56
	.byte	0x9f
	.uaword	.LVL92
	.uaword	.LVL93
	.uahalf	0x1
	.byte	0x56
	.uaword	.LVL93
	.uaword	.LFE16
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x56
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST34:
	.uaword	.LVL91
	.uaword	.LVL92
	.uahalf	0x1
	.byte	0x52
	.uaword	0
	.uaword	0
.LLST35:
	.uaword	.LVL94
	.uaword	.LVL95-1
	.uahalf	0x1
	.byte	0x54
	.uaword	.LVL95-1
	.uaword	.LVL97
	.uahalf	0x1
	.byte	0x5f
	.uaword	.LVL97
	.uaword	.LVL103
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x54
	.byte	0x9f
	.uaword	.LVL103
	.uaword	.LFE17
	.uahalf	0x1
	.byte	0x5f
	.uaword	0
	.uaword	0
.LLST36:
	.uaword	.LVL95
	.uaword	.LVL96
	.uahalf	0x1
	.byte	0x52
	.uaword	.LVL103
	.uaword	.LVL104
	.uahalf	0x1
	.byte	0x52
	.uaword	0
	.uaword	0
.LLST37:
	.uaword	.LVL98
	.uaword	.LVL100
	.uahalf	0x1
	.byte	0x52
	.uaword	.LVL101
	.uaword	.LVL102
	.uahalf	0x1
	.byte	0x52
	.uaword	0
	.uaword	0
.LLST38:
	.uaword	.LVL105
	.uaword	.LVL106-1
	.uahalf	0x1
	.byte	0x64
	.uaword	.LVL106-1
	.uaword	.LFE18
	.uahalf	0x1
	.byte	0x6f
	.uaword	0
	.uaword	0
.LLST39:
	.uaword	.LVL107
	.uaword	.LVL108
	.uahalf	0x1
	.byte	0x52
	.uaword	.LVL108
	.uaword	.LVL111
	.uahalf	0x1
	.byte	0x58
	.uaword	.LVL111
	.uaword	.LVL112
	.uahalf	0x1
	.byte	0x52
	.uaword	.LVL112
	.uaword	.LFE18
	.uahalf	0x1
	.byte	0x58
	.uaword	0
	.uaword	0
.LLST40:
	.uaword	.LVL109
	.uaword	.LVL110
	.uahalf	0x1
	.byte	0x52
	.uaword	.LVL113
	.uaword	.LVL114
	.uahalf	0x1
	.byte	0x52
	.uaword	0
	.uaword	0
.section .debug_aranges,"",@progbits
	.uaword	0xac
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
	.uaword	.LFB6
	.uaword	.LFE6-.LFB6
	.uaword	.LFB10
	.uaword	.LFE10-.LFB10
	.uaword	.LFB4
	.uaword	.LFE4-.LFB4
	.uaword	.LFB5
	.uaword	.LFE5-.LFB5
	.uaword	.LFB3
	.uaword	.LFE3-.LFB3
	.uaword	.LFB2
	.uaword	.LFE2-.LFB2
	.uaword	.LFB7
	.uaword	.LFE7-.LFB7
	.uaword	.LFB8
	.uaword	.LFE8-.LFB8
	.uaword	.LFB9
	.uaword	.LFE9-.LFB9
	.uaword	.LFB11
	.uaword	.LFE11-.LFB11
	.uaword	.LFB12
	.uaword	.LFE12-.LFB12
	.uaword	.LFB13
	.uaword	.LFE13-.LFB13
	.uaword	.LFB14
	.uaword	.LFE14-.LFB14
	.uaword	.LFB15
	.uaword	.LFE15-.LFB15
	.uaword	.LFB16
	.uaword	.LFE16-.LFB16
	.uaword	.LFB17
	.uaword	.LFE17-.LFB17
	.uaword	.LFB18
	.uaword	.LFE18-.LFB18
	.uaword	0
	.uaword	0
.section .debug_ranges,"",@progbits
.Ldebug_ranges0:
	.uaword	.LBB2
	.uaword	.LBE2
	.uaword	.LBB3
	.uaword	.LBE3
	.uaword	0
	.uaword	0
	.uaword	.LFB0
	.uaword	.LFE0
	.uaword	.LFB1
	.uaword	.LFE1
	.uaword	.LFB6
	.uaword	.LFE6
	.uaword	.LFB10
	.uaword	.LFE10
	.uaword	.LFB4
	.uaword	.LFE4
	.uaword	.LFB5
	.uaword	.LFE5
	.uaword	.LFB3
	.uaword	.LFE3
	.uaword	.LFB2
	.uaword	.LFE2
	.uaword	.LFB7
	.uaword	.LFE7
	.uaword	.LFB8
	.uaword	.LFE8
	.uaword	.LFB9
	.uaword	.LFE9
	.uaword	.LFB11
	.uaword	.LFE11
	.uaword	.LFB12
	.uaword	.LFE12
	.uaword	.LFB13
	.uaword	.LFE13
	.uaword	.LFB14
	.uaword	.LFE14
	.uaword	.LFB15
	.uaword	.LFE15
	.uaword	.LFB16
	.uaword	.LFE16
	.uaword	.LFB17
	.uaword	.LFE17
	.uaword	.LFB18
	.uaword	.LFE18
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
	.file 16 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\stdc-predef.h"
	.byte	0x3
	.uleb128 0xc
	.uleb128 0x10
	.byte	0x7
	.uaword	.Ldebug_macro1
	.byte	0x4
	.byte	0x3
	.uleb128 0xa
	.uleb128 0xc
	.byte	0x1
	.uleb128 0x7
	.string	"DATASET_H "
	.byte	0x3
	.uleb128 0xa
	.uleb128 0x9
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREDB__ "
	.byte	0x3
	.uleb128 0xe
	.uleb128 0x3
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFTYPES__ "
	.file 17 "./src/autoconfig.h"
	.byte	0x3
	.uleb128 0xd
	.uleb128 0x11
	.byte	0x7
	.uaword	.Ldebug_macro2
	.byte	0x4
	.file 18 "./src/appconfig.h"
	.byte	0x3
	.uleb128 0xe
	.uleb128 0x12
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
	.file 19 "./include/basic/ItfBasEleErr.h"
	.byte	0x3
	.uleb128 0xf
	.uleb128 0x13
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBASELEERR__ "
	.byte	0x3
	.uleb128 0xd
	.uleb128 0x4
	.byte	0x7
	.uaword	.Ldebug_macro5
	.byte	0x4
	.byte	0x3
	.uleb128 0xf
	.uleb128 0xf
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCORE__ "
	.file 20 "./include/core/ItfCoreLibTab.h"
	.byte	0x3
	.uleb128 0x10
	.uleb128 0x14
	.byte	0x7
	.uaword	.Ldebug_macro6
	.file 21 "./src/apps/App01/AUTO_CEN_TTC2390/Cfg_LibRegistry.h"
	.byte	0x3
	.uleb128 0x49
	.uleb128 0x15
	.byte	0x1
	.uleb128 0x10
	.string	"__CFGLIBREGISTRY__ "
	.file 22 "./src/apps/App01/AUTO_CEN_TTC2390/Cfg_PtcDmx.h"
	.byte	0x3
	.uleb128 0x12
	.uleb128 0x16
	.byte	0x1
	.uleb128 0x10
	.string	"__CFG_PTCDMX_H__ "
	.byte	0x4
	.file 23 "./src/apps/App01/AUTO_CEN_TTC2390/Cfg_PtcUds.h"
	.byte	0x3
	.uleb128 0x13
	.uleb128 0x17
	.byte	0x1
	.uleb128 0x10
	.string	"__CFG_PTCUDS_H__ "
	.byte	0x4
	.byte	0x4
	.byte	0x4
	.file 24 "./include/core/ItfCoreVer.h"
	.byte	0x3
	.uleb128 0x11
	.uleb128 0x18
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREVER__ "
	.file 25 "./include/core/ItfCoreCan.h"
	.byte	0x3
	.uleb128 0xf
	.uleb128 0x19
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
	.uleb128 0x5
	.byte	0x7
	.uaword	.Ldebug_macro7
	.byte	0x4
	.byte	0x3
	.uleb128 0x12
	.uleb128 0x7
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBOARDCENTTC2XXXALL__ "
	.byte	0x3
	.uleb128 0x19
	.uleb128 0x6
	.byte	0x7
	.uaword	.Ldebug_macro8
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro9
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
	.uaword	.Ldebug_macro10
	.byte	0x4
	.file 27 "./include/core/ItfCoreEcu.h"
	.byte	0x3
	.uleb128 0x12
	.uleb128 0x1b
	.byte	0x7
	.uaword	.Ldebug_macro11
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
	.uaword	.Ldebug_macro12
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
	.uleb128 0xf
	.uleb128 0x8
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
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro15
	.byte	0x4
	.byte	0x3
	.uleb128 0xb
	.uleb128 0xa
	.byte	0x1
	.uleb128 0x69
	.string	"__ITFSIGDELAY__ "
	.file 32 "./include/core/ItfCoreLib.h"
	.byte	0x3
	.uleb128 0x6c
	.uleb128 0x20
	.byte	0x7
	.uaword	.Ldebug_macro16
	.byte	0x4
	.file 33 "./include/basic/ItfBasMath.h"
	.byte	0x3
	.uleb128 0x6d
	.uleb128 0x21
	.byte	0x7
	.uaword	.Ldebug_macro17
	.byte	0x4
	.file 34 "./include/basic/ItfBasOut.h"
	.byte	0x3
	.uleb128 0x6e
	.uleb128 0x22
	.byte	0x7
	.uaword	.Ldebug_macro18
	.byte	0x4
	.byte	0x4
	.byte	0x3
	.uleb128 0xc
	.uleb128 0xb
	.byte	0x7
	.uaword	.Ldebug_macro19
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro20
	.byte	0x4
	.byte	0x3
	.uleb128 0xc
	.uleb128 0xe
	.byte	0x1
	.uleb128 0x3
	.string	"_STRING "
	.byte	0x3
	.uleb128 0x6
	.uleb128 0xd
	.file 35 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\xkeycheck.h"
	.byte	0x3
	.uleb128 0x3
	.uleb128 0x23
	.byte	0x1
	.uleb128 0x3
	.string	"_XKEYCHECK "
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro21
	.file 36 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\stdarg.h"
	.byte	0x3
	.uleb128 0x3a3
	.uleb128 0x24
	.byte	0x7
	.uaword	.Ldebug_macro22
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro23
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro24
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
.section .debug_macro,"G",@progbits,wm4.ItfBasEleErrCfg.h.10.a14eb878e23b198d1f405443aad6b568,comdat
.Ldebug_macro5:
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
.section .debug_macro,"G",@progbits,wm4.ItfCoreLibTab.h.11.b5ab0fa7d3fcd416760eaf8e882a2b9a,comdat
.Ldebug_macro6:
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
.Ldebug_macro7:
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
.Ldebug_macro8:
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
.Ldebug_macro9:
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
.Ldebug_macro10:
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
.Ldebug_macro11:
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
.Ldebug_macro12:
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
.section .debug_macro,"G",@progbits,wm4.ItfCoreDb.h.20.dae9c35114b9de454008ec706db50635,comdat
.Ldebug_macro15:
	.uahalf	0x4
	.byte	0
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
.section .debug_macro,"G",@progbits,wm4.ItfCoreLib.h.11.02a00c9e6dfa236cda5331f9ec2276d3,comdat
.Ldebug_macro16:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCORELIB__ "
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
.section .debug_macro,"G",@progbits,wm4.ItfBasMath.h.11.2daa29159bbf752a90b5796f3cdccea0,comdat
.Ldebug_macro17:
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
.Ldebug_macro18:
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
.section .debug_macro,"G",@progbits,wm4.ReadParametersIntFlash.h.8.38407d9e7e8b91d7759a886000f32761,comdat
.Ldebug_macro19:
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
.Ldebug_macro20:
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
.section .debug_macro,"G",@progbits,wm4.yvals.h.19.b1f5e423a4a48e04899f32c8ec8873fb,comdat
.Ldebug_macro21:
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
.Ldebug_macro22:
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
.Ldebug_macro23:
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
.Ldebug_macro24:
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
.section .debug_line,"",@progbits
.Ldebug_line0:
.section .debug_str,"",@progbits
.LASF2:
	.string	"u16Count"
.LASF5:
	.string	"u16ListIndex"
.LASF9:
	.string	"ptDataset"
.LASF8:
	.string	"pctList"
.LASF7:
	.string	"eResult"
.LASF3:
	.string	"u32Revision"
.LASF10:
	.string	"ptLife"
.LASF1:
	.string	"u8UpdateCount"
.LASF0:
	.string	"u16Stamp"
.LASF6:
	.string	"eRequest"
.LASF4:
	.string	"pctCfg"
	.extern	eSigDelay,STT_FUNC,0
	.extern	u16CoreGetCycleTime,STT_FUNC,0
	.extern	eSigDelayInit,STT_FUNC,0
	.extern	eSigDelayCreate,STT_FUNC,0
	.extern	memcmp,STT_FUNC,0
	.extern	eCoreDbSyncList,STT_FUNC,0
	.extern	eCoreDbSyncListStatusGet,STT_FUNC,0
	.extern	eReadParametersIntFlashDetailed,STT_FUNC,0
	.extern	memcpy,STT_FUNC,0
	.extern	memset,STT_FUNC,0
	.extern	u16CoreNvmServerReqNo,STT_FUNC,0
	.extern	eCoreDbStoreList,STT_FUNC,0
	.extern	eCoreNvmServerStatus,STT_FUNC,0
	.extern	vDatasetWriteConfiguredValue,STT_FUNC,0
	.ident	"GCC: (HighTec Release HDP-v4.9.4.1-11fcedf) 4.9.4 build on 2020-09-01"
