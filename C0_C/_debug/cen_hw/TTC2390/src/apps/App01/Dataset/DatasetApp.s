	.file	"DatasetApp.c"
.section .text,"ax",@progbits
.Ltext0:
.section .text.vDatasetAppTrapApply,"ax",@progbits
	.align 1
	.type	vDatasetAppTrapApply, @function
vDatasetAppTrapApply:
.LFB0:
	.file 1 "src/apps/App01/Dataset/DatasetApp.c"
	.loc 1 72 0
.LVL0:
	mov.aa	%a14, %SP
.LCFI0:
	.loc 1 74 0
	ne	%d15, %d4, -11
	jnz	%d15, .L2
	.loc 1 76 0
	mov	%d15, 1
	movh.a	%a15, hi:m_eTrapRead
	st.b	[%a15] lo:m_eTrapRead, %d15
	.loc 1 77 0
	ret
.L2:
	.loc 1 80 0
	mov.d	%d2, %a4
	ne	%d15, %d4, 0
	or.eq	%d15, %d2, 0
	jz	%d15, .L4
.LVL1:
	.loc 1 82 0
	mov	%d15, 3
	movh.a	%a15, hi:m_eTrapRead
	st.b	[%a15] lo:m_eTrapRead, %d15
	.loc 1 83 0
	ret
.L4:
	.loc 1 86 0
	mov	%d15, 2
	movh.a	%a15, hi:m_eTrapRead
	st.b	[%a15] lo:m_eTrapRead, %d15
	.loc 1 87 0
	movh	%d2, hi:m_tTrapRecord
.LVL2:
	mov.a	%a2, %d2
	lea	%a15, [%a2] lo:m_tTrapRecord
	mov.aa	%a3, %a4
		# #chunks=2, chunksize=8, remains=4
	ld.d	%e2, [%a3+]8
	st.d	[%a15+]8, %e2
	ld.d	%e2, [%a3+]8
	st.d	[%a15+]8, %e2
	ld.w	%d2, [%a3+]4
	st.w	[%a15+]4, %d2
	.loc 1 89 0
	ld.bu	%d15, [%a4] 12
	eq	%d2, %d15, 0
	or.eq	%d2, %d15, 13
	jnz	%d2, .L1
	.loc 1 90 0
	ld.bu	%d15, [%a4] 17
	ne	%d15, %d15, 27
	jnz	%d15, .L1
	.loc 1 95 0
	ld.bu	%d15, [%a4] 14
	movh.a	%a15, hi:gApp_tCfg
	lea	%a15, [%a15] lo:gApp_tCfg
	ld.bu	%d2, [%a15] 40
	jne	%d15, %d2, .L5
	.loc 1 97 0
	movh.a	%a15, hi:m_u8TrapLock
	ld.bu	%d15, [%a15] lo:m_u8TrapLock
	or	%d15, %d15, 1
	st.b	[%a15] lo:m_u8TrapLock, %d15
	ret
.L5:
	.loc 1 99 0
	movh.a	%a15, hi:g_ctDatasetCfg
	lea	%a15, [%a15] lo:g_ctDatasetCfg
	ld.bu	%d2, [%a15] 38
	jne	%d15, %d2, .L1
	.loc 1 101 0
	movh.a	%a15, hi:m_u8TrapLock
	ld.bu	%d15, [%a15] lo:m_u8TrapLock
	or	%d15, %d15, 2
	st.b	[%a15] lo:m_u8TrapLock, %d15
.L1:
	ret
.LFE0:
	.size	vDatasetAppTrapApply, .-vDatasetAppTrapApply
.section .text.vDatasetTrapPutU32,"ax",@progbits
	.align 1
	.type	vDatasetTrapPutU32, @function
vDatasetTrapPutU32:
.LFB2:
	.loc 1 161 0
.LVL3:
	mov.aa	%a14, %SP
.LCFI1:
	.loc 1 162 0
	sh	%d15, %d4, -24
	st.b	[%a4]0, %d15
	.loc 1 163 0
	extr.u	%d15, %d4, 16, 8
	st.b	[%a4] 1, %d15
	.loc 1 164 0
	extr.u	%d15, %d4, 8, 8
	st.b	[%a4] 2, %d15
	.loc 1 165 0
	st.b	[%a4] 3, %d4
	ret
.LFE2:
	.size	vDatasetTrapPutU32, .-vDatasetTrapPutU32
.section .text.vDatasetTrapPublish,"ax",@progbits
	.align 1
	.type	vDatasetTrapPublish, @function
vDatasetTrapPublish:
.LFB3:
	.loc 1 175 0
	mov.aa	%a14, %SP
.LCFI2:
.LVL4:
	.loc 1 182 0
	movh.a	%a15, hi:gDb_tRamEcuDiagnostic
	lea	%a15, [%a15] lo:gDb_tRamEcuDiagnostic
	movh.a	%a2, hi:m_u8TrapLock
	ld.bu	%d15, [%a2] lo:m_u8TrapLock
	st.b	[%a15] 60, %d15
	.loc 1 183 0
	movh.a	%a2, hi:m_eTrapRead
	ld.bu	%d15, [%a2] lo:m_eTrapRead
	st.b	[%a15] 61, %d15
	.loc 1 185 0
	movh.a	%a2, hi:m_tTrapRecord
	lea	%a12, [%a2] lo:m_tTrapRecord
	ld.bu	%d15, [%a12] 12
	st.b	[%a15] 62, %d15
	.loc 1 186 0
	ld.bu	%d15, [%a12] 13
	st.b	[%a15] 63, %d15
	.loc 1 187 0
	ld.bu	%d15, [%a12] 14
	st.b	[%a15] 64, %d15
	.loc 1 188 0
	ld.bu	%d15, [%a12] 15
	st.b	[%a15] 65, %d15
	.loc 1 189 0
	ld.bu	%d15, [%a12] 16
	st.b	[%a15] 66, %d15
	.loc 1 190 0
	ld.bu	%d15, [%a12] 17
	st.b	[%a15] 67, %d15
	.loc 1 192 0
	lea	%a4, [%a15] 68
	ld.w	%d4, [%a2] lo:m_tTrapRecord
	call	vDatasetTrapPutU32
.LVL5:
	.loc 1 193 0
	lea	%a4, [%a15] 72
	ld.w	%d4, [%a12] 4
	call	vDatasetTrapPutU32
.LVL6:
	.loc 1 194 0
	lea	%a4, [%a15] 76
	ld.w	%d4, [%a12] 8
	call	vDatasetTrapPutU32
.LVL7:
	ret
.LFE3:
	.size	vDatasetTrapPublish, .-vDatasetTrapPublish
.section .text.vDatasetPublishLifecycle,"ax",@progbits
	.align 1
	.type	vDatasetPublishLifecycle, @function
vDatasetPublishLifecycle:
.LFB4:
	.loc 1 204 0
	mov.aa	%a14, %SP
.LCFI3:
	.loc 1 205 0
	movh.a	%a12, hi:m_tLife
	lea	%a12, [%a12] lo:m_tLife
	mov.aa	%a4, %a12
	call	eDatasetLifecyclePublished
.LVL8:
	movh.a	%a15, hi:gDb_tRamSharedParameters
	lea	%a15, [%a15] lo:gDb_tRamSharedParameters
	st.b	[%a15] 100, %d2
	.loc 1 206 0
	ld.bu	%d15, [%a12] 14
	st.b	[%a15] 101, %d15
	ret
.LFE4:
	.size	vDatasetPublishLifecycle, .-vDatasetPublishLifecycle
.section .text.vDatasetPublish,"ax",@progbits
	.align 1
	.type	vDatasetPublish, @function
vDatasetPublish:
.LFB5:
	.loc 1 218 0
.LVL9:
	mov.aa	%a14, %SP
.LCFI4:
	mov	%d15, %d4
	mov	%d9, %d5
	.loc 1 219 0
	jne	%d4, 1, .L15
	.loc 1 219 0 is_stmt 0 discriminator 1
	movh.a	%a15, hi:m_tDataset
	lea	%a15, [%a15] lo:m_tDataset
	ld.w	%d8, [%a15] 8
	j	.L10
.L15:
	.loc 1 219 0
	mov	%d8, 0
.L10:
.LVL10:
	.loc 1 222 0 is_stmt 1 discriminator 4
	call	vDatasetPublishLifecycle
.LVL11:
	.loc 1 223 0 discriminator 4
	movh.a	%a15, hi:gDb_tRamSharedParameters
	lea	%a15, [%a15] lo:gDb_tRamSharedParameters
	ld.w	%d2, [%a15] 64
	jne	%d8, %d2, .L11
	.loc 1 224 0
	ld.bu	%d2, [%a15] 60
	jeq	%d2, %d9, .L9
.L11:
	.loc 1 230 0
	mov	%d2, 0
	st.b	[%a15] 60, %d2
	.loc 1 231 0
	mov	%d2, 0
	st.w	[%a15] 64, %d2
	.loc 1 232 0
	jne	%d15, 1, .L13
	.loc 1 235 0
	movh.a	%a13, hi:gDb_tRamSharedParameters+68
	lea	%a13, [%a13] lo:gDb_tRamSharedParameters+68
	movh.a	%a12, hi:m_tDataset+12
	lea	%a12, [%a12] lo:m_tDataset+12
	mov.aa	%a4, %a13
	mov.aa	%a5, %a12
	mov	%d4, 16
	call	memcpy
.LVL12:
	.loc 1 236 0
	lea	%a4, [%a13] 16
	lea	%a5, [%a12] 16
	mov	%d4, 16
	call	memcpy
.LVL13:
	.loc 1 237 0
	st.w	[%a15] 64, %d8
	j	.L14
.L13:
	.loc 1 242 0
	movh.a	%a12, hi:gDb_tRamSharedParameters+68
	lea	%a12, [%a12] lo:gDb_tRamSharedParameters+68
	mov.aa	%a4, %a12
	mov	%d4, 0
	mov	%d5, 16
	call	memset
.LVL14:
	.loc 1 243 0
	lea	%a4, [%a12] 16
	mov	%d4, 0
	mov	%d5, 16
	call	memset
.LVL15:
.L14:
	.loc 1 245 0
	st.b	[%a15] 60, %d9
.L9:
	ret
.LFE5:
	.size	vDatasetPublish, .-vDatasetPublish
.section .text.vDatasetReceive,"ax",@progbits
	.align 1
	.type	vDatasetReceive, @function
vDatasetReceive:
.LFB9:
	.loc 1 326 0
.LVL16:
	mov.aa	%a14, %SP
.LCFI5:
	mov	%d9, %d4
	.loc 1 327 0
	movh.a	%a15, hi:m_boSyncConfigured
	ld.bu	%d15, [%a15] lo:m_boSyncConfigured
	jne	%d15, 1, .L26
	.loc 1 327 0 is_stmt 0 discriminator 1
	movh.a	%a4, hi:m_tSync
	lea	%a4, [%a4] lo:m_tSync
	call	eDatasetSync
.LVL17:
	mov	%d8, %d2
	j	.L17
.LVL18:
.L26:
	.loc 1 327 0
	mov	%d8, -8
.LVL19:
.L17:
	.loc 1 329 0 is_stmt 1 discriminator 4
	mov	%d4, 2000
	call	u16DatasetCallsForMs
.LVL20:
	mov	%d15, %d2
.LVL21:
	.loc 1 332 0 discriminator 4
	movh.a	%a15, hi:m_u16Age
	ld.hu	%d3, [%a15] lo:m_u16Age
	jge.u	%d3, %d2, .L18
	.loc 1 334 0
	add	%d3, 1
	st.h	[%a15] lo:m_u16Age, %d3
.L18:
	.loc 1 336 0
	addi	%d2, %d8, 1
.LVL22:
	extr.u	%d2, %d2, 0, 16
	jlt.u	%d2, 2, .L19
	.loc 1 338 0
	mov	%d2, 1
	movh.a	%a2, hi:m_boReturnInvalid
	st.b	[%a2] lo:m_boReturnInvalid, %d2
	.loc 1 339 0
	st.h	[%a15] lo:m_u16Age, %d15
.L19:
	.loc 1 341 0
	jnz	%d8, .L20
	.loc 1 344 0
	mov	%d2, 0
	st.h	[%a15] lo:m_u16Age, %d2
	.loc 1 345 0
	movh.a	%a2, hi:m_boReturnTimeout
	st.b	[%a2] lo:m_boReturnTimeout, %d2
	.loc 1 346 0
	movh.a	%a2, hi:m_boReturnInvalid
	st.b	[%a2] lo:m_boReturnInvalid, %d2
	.loc 1 347 0
	movh.a	%a13, hi:m_tLife
	lea	%a13, [%a13] lo:m_tLife
	ld.bu	%d8, [%a13] 12
.LVL23:
	.loc 1 348 0
	movh.a	%a12, hi:gDbSync_tRamDatasetStatusApp02
	lea	%a12, [%a12] lo:gDbSync_tRamDatasetStatusApp02
	mov.aa	%a4, %a13
	ld.bu	%d4, [%a12] 102
	ld.bu	%d5, [%a12] 103
	mov	%d6, %d9
	call	boDatasetLifecycleTrack
.LVL24:
	.loc 1 350 0
	jne	%d8, 3, .L21
	.loc 1 351 0
	ld.hu	%d2, [%a13] 12
	mov	%d3, 512
	jne	%d2, %d3, .L21
	.loc 1 354 0
	mov	%d2, 0
	movh.a	%a2, hi:m_boRevoked
	st.b	[%a2] lo:m_boRevoked, %d2
.L21:
	.loc 1 356 0
	ld.bu	%d2, [%a12] 100
	movh.a	%a2, hi:m_u8PeerStatus
	st.b	[%a2] lo:m_u8PeerStatus, %d2
	.loc 1 357 0
	ld.bu	%d3, [%a12] 101
	jlt.u	%d3, 5, .L22
	mov	%d3, 3
.L22:
	.loc 1 357 0 is_stmt 0 discriminator 4
	movh.a	%a2, hi:m_ePeerSync
	st.b	[%a2] lo:m_ePeerSync, %d3
	.loc 1 360 0 is_stmt 1 discriminator 4
	ld.bu	%d4, [%a13] 14
	.loc 1 365 0 discriminator 4
	jnz	%d4, .L28
	.loc 1 361 0
	jne	%d2, 1, .L29
	.loc 1 362 0
	jne	%d3, 1, .L30
	.loc 1 363 0 discriminator 3
	movh.a	%a4, hi:m_tDataset+4
	lea	%a4, [%a4] lo:m_tDataset+4
	ld.w	%d4, [%a12] 64
	lea	%a5, [%a12] 68
	lea	%a6, [%a12] 84
	call	boDatasetMatches
.LVL25:
	.loc 1 365 0 discriminator 3
	jne	%d2, 1, .L31
	j	.L23
.L28:
	.loc 1 365 0 is_stmt 0
	mov	%d2, 0
	j	.L23
.L29:
	mov	%d2, 0
	j	.L23
.L30:
	mov	%d2, 0
	j	.L23
.L31:
	mov	%d2, 0
.L23:
	.loc 1 360 0 is_stmt 1
	and	%d2, %d2, 255
	movh.a	%a2, hi:m_boPeerMatched
	st.b	[%a2] lo:m_boPeerMatched, %d2
	.loc 1 368 0
	jne	%d2, 1, .L32
	.loc 1 368 0 is_stmt 0 discriminator 1
	ld.bu	%d2, [%a12] 60
	jeq	%d2, 1, .L33
	.loc 1 368 0
	mov	%d2, 0
	j	.L24
.L32:
	mov	%d2, 0
	j	.L24
.L33:
	mov	%d2, 1
.L24:
	.loc 1 367 0 is_stmt 1
	movh.a	%a2, hi:m_boPeerReady
	st.b	[%a2] lo:m_boPeerReady, %d2
.LVL26:
.L20:
	.loc 1 370 0
	ld.hu	%d2, [%a15] lo:m_u16Age
	jlt.u	%d2, %d15, .L16
	.loc 1 372 0
	movh.a	%a15, hi:m_boReturnInvalid
	ld.bu	%d15, [%a15] lo:m_boReturnInvalid
.LVL27:
	eq	%d15, %d15, 0
	movh.a	%a15, hi:m_boReturnTimeout
	st.b	[%a15] lo:m_boReturnTimeout, %d15
	.loc 1 373 0
	mov	%d15, 0
	movh.a	%a15, hi:m_boPeerMatched
	st.b	[%a15] lo:m_boPeerMatched, %d15
	.loc 1 374 0
	movh.a	%a15, hi:m_boPeerReady
	st.b	[%a15] lo:m_boPeerReady, %d15
.L16:
	ret
.LFE9:
	.size	vDatasetReceive, .-vDatasetReceive
.section .text.vDatasetReport,"ax",@progbits
	.align 1
	.type	vDatasetReport, @function
vDatasetReport:
.LFB10:
	.loc 1 385 0
	mov.aa	%a14, %SP
.LCFI6:
	.loc 1 386 0
	movh.a	%a15, hi:m_tDataset
	lea	%a15, [%a15] lo:m_tDataset
	ld.bu	%d8, [%a15] 4044
.LVL28:
	.loc 1 387 0
	movh.a	%a15, hi:m_u8TrapLock
	ld.bu	%d15, [%a15] lo:m_u8TrapLock
	jnz.t	%d15, 1, .L38
	.loc 1 387 0 is_stmt 0 discriminator 1
	movh.a	%a2, hi:m_u8PeerStatus
	ld.bu	%d15, [%a2] lo:m_u8PeerStatus
	j	.L35
.L38:
	.loc 1 387 0
	mov	%d15, 3
.L35:
.LVL29:
	.loc 1 399 0 is_stmt 1 discriminator 4
	movh.a	%a4, hi:gErr_tDST_InvalidApp01Err
	lea	%a4, [%a4] lo:gErr_tDST_InvalidApp01Err
	mov	%d4, 0
	eq	%d5, %d8, 2
	call	vBloErrSetInpBit
.LVL30:
	.loc 1 401 0 discriminator 4
	movh.a	%a4, hi:gErr_tDST_InvalidApp01Err
	lea	%a4, [%a4] lo:gErr_tDST_InvalidApp01Err
	mov	%d4, 1
	eq	%d5, %d8, 3
	call	vBloErrSetInpBit
.LVL31:
	.loc 1 403 0 discriminator 4
	movh.a	%a4, hi:gErr_tDST_InvalidApp01Err
	lea	%a4, [%a4] lo:gErr_tDST_InvalidApp01Err
	mov	%d4, 2
	eq	%d5, %d8, 4
	call	vBloErrSetInpBit
.LVL32:
	.loc 1 405 0 discriminator 4
	movh.a	%a4, hi:gErr_tDST_InvalidApp01Err
	lea	%a4, [%a4] lo:gErr_tDST_InvalidApp01Err
	mov	%d4, 3
	eq	%d5, %d8, 5
	call	vBloErrSetInpBit
.LVL33:
	.loc 1 407 0 discriminator 4
	movh.a	%a4, hi:gErr_tDST_InvalidApp01Err
	lea	%a4, [%a4] lo:gErr_tDST_InvalidApp01Err
	mov	%d4, 4
	eq	%d5, %d8, 6
	call	vBloErrSetInpBit
.LVL34:
	.loc 1 409 0 discriminator 4
	movh.a	%a4, hi:gErr_tDST_InvalidApp01Err
	lea	%a4, [%a4] lo:gErr_tDST_InvalidApp01Err
	mov	%d4, 5
	eq	%d5, %d8, 7
	call	vBloErrSetInpBit
.LVL35:
	.loc 1 411 0 discriminator 4
	movh.a	%a13, hi:gErr_tDST_Bank1_InvalidApp02Err
	lea	%a13, [%a13] lo:gErr_tDST_Bank1_InvalidApp02Err
	mov.aa	%a4, %a13
	mov	%d4, 0
	eq	%d5, %d15, 2
	call	vBloErrSetInpBit
.LVL36:
	.loc 1 413 0 discriminator 4
	mov.aa	%a4, %a13
	mov	%d4, 1
	eq	%d5, %d15, 3
	call	vBloErrSetInpBit
.LVL37:
	.loc 1 415 0 discriminator 4
	mov.aa	%a4, %a13
	mov	%d4, 2
	eq	%d5, %d15, 4
	call	vBloErrSetInpBit
.LVL38:
	.loc 1 417 0 discriminator 4
	mov.aa	%a4, %a13
	mov	%d4, 3
	eq	%d5, %d15, 5
	call	vBloErrSetInpBit
.LVL39:
	.loc 1 419 0 discriminator 4
	mov.aa	%a4, %a13
	mov	%d4, 4
	eq	%d5, %d15, 6
	call	vBloErrSetInpBit
.LVL40:
	.loc 1 421 0 discriminator 4
	mov.aa	%a4, %a13
	mov	%d4, 5
	eq	%d5, %d15, 7
	call	vBloErrSetInpBit
.LVL41:
	.loc 1 424 0 discriminator 4
	movh.a	%a2, hi:m_boReturnTimeout
	ld.bu	%d15, [%a2] lo:m_boReturnTimeout
.LVL42:
	jeq	%d15, 1, .L39
	.loc 1 424 0 is_stmt 0 discriminator 2
	movh.a	%a12, hi:m_ePeerSync
	ld.bu	%d15, [%a12] lo:m_ePeerSync
	jne	%d15, 2, .L40
	.loc 1 424 0
	mov	%d5, 1
	j	.L36
.L39:
	mov	%d5, 1
	movh.a	%a12, hi:m_ePeerSync
	j	.L36
.L40:
	mov	%d5, 0
.L36:
	.loc 1 423 0 is_stmt 1
	movh.a	%a4, hi:gErr_tDST_Bank2_InvalidApp02Err
	lea	%a4, [%a4] lo:gErr_tDST_Bank2_InvalidApp02Err
	mov	%d4, 0
	call	vBloErrSetInpBit
.LVL43:
	.loc 1 426 0
	movh.a	%a2, hi:m_boReturnInvalid
	ld.bu	%d15, [%a2] lo:m_boReturnInvalid
	jeq	%d15, 1, .L41
	.loc 1 426 0 is_stmt 0 discriminator 2
	ld.bu	%d15, [%a12] lo:m_ePeerSync
	jeq	%d15, 3, .L42
	.loc 1 426 0 discriminator 4
	movh.a	%a2, hi:m_boRevoked
	ld.bu	%d15, [%a2] lo:m_boRevoked
	jne	%d15, 1, .L43
	.loc 1 426 0
	mov	%d5, 1
	j	.L37
.L41:
	mov	%d5, 1
	j	.L37
.L42:
	mov	%d5, 1
	j	.L37
.L43:
	mov	%d5, 0
.L37:
	.loc 1 425 0 is_stmt 1
	movh.a	%a4, hi:gErr_tDST_Bank2_InvalidApp02Err
	lea	%a4, [%a4] lo:gErr_tDST_Bank2_InvalidApp02Err
	mov	%d4, 1
	call	vBloErrSetInpBit
.LVL44:
	.loc 1 427 0
	ld.bu	%d5, [%a12] lo:m_ePeerSync
	movh.a	%a4, hi:gErr_tDST_Bank2_InvalidApp02Err
	lea	%a4, [%a4] lo:gErr_tDST_Bank2_InvalidApp02Err
	mov	%d4, 2
	eq	%d5, %d5, 4
	call	vBloErrSetInpBit
.LVL45:
	.loc 1 430 0
	ld.bu	%d5, [%a15] lo:m_u8TrapLock
	.loc 1 429 0
	movh.a	%a12, hi:gErr_tSYS_TrapApp01Err
	lea	%a12, [%a12] lo:gErr_tSYS_TrapApp01Err
	mov.aa	%a4, %a12
	mov	%d4, 0
	and	%d5, %d5, 1
	call	vBloErrSetInpBit
.LVL46:
	.loc 1 432 0
	ld.bu	%d5, [%a15] lo:m_u8TrapLock
	and	%d5, %d5, 2
	and	%d5, %d5, 255
	.loc 1 431 0
	mov.aa	%a4, %a12
	mov	%d4, 1
	ne	%d5, %d5, 0
	call	vBloErrSetInpBit
.LVL47:
	.loc 1 433 0
	movh.a	%a4, hi:gErr_tDST_InvalidApp01Err
	lea	%a4, [%a4] lo:gErr_tDST_InvalidApp01Err
	call	eBloErr
.LVL48:
	.loc 1 434 0
	mov.aa	%a4, %a13
	call	eBloErr
.LVL49:
	.loc 1 435 0
	movh.a	%a4, hi:gErr_tDST_Bank2_InvalidApp02Err
	lea	%a4, [%a4] lo:gErr_tDST_Bank2_InvalidApp02Err
	call	eBloErr
.LVL50:
	.loc 1 436 0
	mov.aa	%a4, %a12
	call	eBloErr
.LVL51:
	.loc 1 437 0
	call	vDatasetTrapPublish
.LVL52:
	ret
.LFE10:
	.size	vDatasetReport, .-vDatasetReport
.section .text.vDatasetAppTrapCheck,"ax",@progbits
	.align 1
	.global	vDatasetAppTrapCheck
	.type	vDatasetAppTrapCheck, @function
vDatasetAppTrapCheck:
.LFB1:
	.loc 1 114 0
	mov.aa	%a14, %SP
.LCFI7:
	sub.a	%SP, 40
	.loc 1 122 0
	movh.a	%a15, hi:m_eTrapRead
	ld.bu	%d15, [%a15] lo:m_eTrapRead
	jnz	%d15, .L44
	.loc 1 130 0
	lea	%a4, [%a14] -4
	mov	%d4, 0
	mov	%d5, 4
	call	memset
.LVL53:
	.loc 1 131 0
	lea	%a4, [%a14] -20
	mov	%d4, 0
	mov	%d5, 16
	call	memset
.LVL54:
	.loc 1 132 0
	lea	%a4, [%a14] -4
	lea	%a5, [%a14] -20
	call	eCoreGetEcuTrapInfo
.LVL55:
	.loc 1 136 0
	ld.w	%d15, [%a14] -20
	st.w	[%a14] -40, %d15
	.loc 1 137 0
	ld.w	%d15, [%a14] -16
	st.w	[%a14] -36, %d15
	.loc 1 138 0
	ld.w	%d15, [%a14] -12
	st.w	[%a14] -32, %d15
	.loc 1 141 0
	ld.bu	%d15, [%a14] -4
	st.b	[%a14] -28, %d15
	.loc 1 142 0
	ld.bu	%d15, [%a14] -3
	st.b	[%a14] -27, %d15
	.loc 1 143 0
	ld.bu	%d15, [%a14] -2
	st.b	[%a14] -26, %d15
	.loc 1 144 0
	ld.bu	%d15, [%a14] -8
	st.b	[%a14] -25, %d15
	.loc 1 145 0
	ld.bu	%d15, [%a14] -7
	st.b	[%a14] -24, %d15
	.loc 1 146 0
	ld.bu	%d15, [%a14] -6
	st.b	[%a14] -23, %d15
	.loc 1 148 0
	mov	%d4, %d2
	lea	%a4, [%a14] -40
	call	vDatasetAppTrapApply
.LVL56:
.L44:
	ret
.LFE1:
	.size	vDatasetAppTrapCheck, .-vDatasetAppTrapCheck
.section .text.vDatasetAppInvalidate,"ax",@progbits
	.align 1
	.global	vDatasetAppInvalidate
	.type	vDatasetAppInvalidate, @function
vDatasetAppInvalidate:
.LFB6:
	.loc 1 250 0
	mov.aa	%a14, %SP
.LCFI8:
	.loc 1 251 0
	mov	%d15, 1
	movh.a	%a15, hi:m_boIntegrityLost
	st.b	[%a15] lo:m_boIntegrityLost, %d15
	.loc 1 252 0
	mov	%d15, 0
	movh.a	%a15, hi:m_boReady
	st.b	[%a15] lo:m_boReady, %d15
	.loc 1 253 0
	movh.a	%a15, hi:m_tDataset
	lea	%a15, [%a15] lo:m_tDataset
	st.b	[%a15] 4058, %d15
	.loc 1 254 0
	movh.a	%a15, hi:gDb_tRamReturnValues
	lea	%a15, [%a15] lo:gDb_tRamReturnValues
	st.b	[%a15] 64, %d15
	.loc 1 255 0
	mov	%d4, 0
	mov	%d5, 0
	call	vDatasetPublish
.LVL57:
	ret
.LFE6:
	.size	vDatasetAppInvalidate, .-vDatasetAppInvalidate
.section .rodata.a1,"a",@progbits
.LC0:
	.string	"DstLifeApp01"
.section .text.eDatasetAppStartUp,"ax",@progbits
	.align 1
	.global	eDatasetAppStartUp
	.type	eDatasetAppStartUp, @function
eDatasetAppStartUp:
.LFB7:
	.loc 1 263 0
	mov.aa	%a14, %SP
.LCFI9:
	.loc 1 265 0
	movh.a	%a4, hi:m_tLife
	lea	%a4, [%a4] lo:m_tLife
	movh.a	%a5, hi:.LC0
	lea	%a5, [%a5] lo:.LC0
	call	eDatasetLifecycleCreate
.LVL58:
	.loc 1 266 0
	ret
.LFE7:
	.size	eDatasetAppStartUp, .-eDatasetAppStartUp
.section .text.vDatasetAppInit,"ax",@progbits
	.align 1
	.global	vDatasetAppInit
	.type	vDatasetAppInit, @function
vDatasetAppInit:
.LFB8:
	.loc 1 272 0
	mov.aa	%a14, %SP
.LCFI10:
	.loc 1 275 0
	movh.a	%a4, hi:m_tLife
	lea	%a4, [%a4] lo:m_tLife
	call	vDatasetLifecycleInit
.LVL59:
	.loc 1 276 0
	mov	%d4, 0
	mov	%d5, 0
	call	vDatasetPublish
.LVL60:
	.loc 1 277 0
	movh.a	%a12, hi:m_tDataset
	lea	%a15, [%a12] lo:m_tDataset
	mov.aa	%a4, %a15
	mov	%d4, 0
	mov	%d5, 4060
	call	memset
.LVL61:
	.loc 1 278 0
	movh.a	%a3, hi:m_tSync
	lea	%a2, [%a3] lo:m_tSync
	movh.a	%a4, hi:gDbSync_tRamDatasetStatusApp02
	lea	%a4, [%a4] lo:gDbSync_tRamDatasetStatusApp02
	st.a	[%a3] lo:m_tSync, %a4
	.loc 1 279 0
	mov	%d15, 0
	st.b	[%a2] 5, %d15
	.loc 1 280 0
	mov	%d4, 0
	call	eCoreDbSyncModeSet
.LVL62:
	eq	%d2, %d2, 0
	movh.a	%a2, hi:m_boSyncConfigured
	st.b	[%a2] lo:m_boSyncConfigured, %d2
	.loc 1 283 0
	mov	%d15, 0
	movh.a	%a2, hi:m_u16Age
	st.h	[%a2] lo:m_u16Age, %d15
	.loc 1 284 0
	movh.a	%a2, hi:m_u8PeerStatus
	st.b	[%a2] lo:m_u8PeerStatus, %d15
	.loc 1 285 0
	movh.a	%a2, hi:m_ePeerSync
	st.b	[%a2] lo:m_ePeerSync, %d15
	.loc 1 286 0
	movh.a	%a2, hi:m_boPeerMatched
	st.b	[%a2] lo:m_boPeerMatched, %d15
	.loc 1 287 0
	movh.a	%a2, hi:m_boPeerReady
	st.b	[%a2] lo:m_boPeerReady, %d15
	.loc 1 288 0
	movh.a	%a2, hi:m_boReturnTimeout
	st.b	[%a2] lo:m_boReturnTimeout, %d15
	.loc 1 289 0
	movh.a	%a2, hi:m_boReturnInvalid
	st.b	[%a2] lo:m_boReturnInvalid, %d15
	.loc 1 290 0
	movh.a	%a2, hi:m_boReady
	st.b	[%a2] lo:m_boReady, %d15
	.loc 1 291 0
	movh.a	%a2, hi:m_u8TrapLock
	ld.bu	%d15, [%a2] lo:m_u8TrapLock
	jz.t	%d15, 0, .L50
	.loc 1 295 0
	movh	%d15, hi:g_ctDatasetCfg
	addi	%d15, %d15, lo:g_ctDatasetCfg
	st.w	[%a12] lo:m_tDataset, %d15
	.loc 1 296 0
	mov	%d15, 3
	st.b	[%a15] 4044, %d15
	.loc 1 297 0
	mov	%d15, -17
	st.h	[%a15] 4046, %d15
	j	.L51
.L50:
	.loc 1 308 0
	mov.aa	%a4, %a15
	movh.a	%a5, hi:g_ctDatasetCfg
	lea	%a5, [%a5] lo:g_ctDatasetCfg
	call	vDatasetInit
.LVL63:
.L51:
	.loc 1 310 0
	ld.h	%d15, [%a15] 4046
	movh.a	%a2, hi:gDb_tRamReturnValues
	lea	%a2, [%a2] lo:gDb_tRamReturnValues
	st.h	[%a2] 60, %d15
	.loc 1 311 0
	ld.hu	%d15, [%a15] 4048
	st.h	[%a2] 62, %d15
	.loc 1 312 0
	mov	%d15, 0
	st.b	[%a2] 64, %d15
	ret
.LFE8:
	.size	vDatasetAppInit, .-vDatasetAppInit
.section .text.vDatasetAppRun,"ax",@progbits
	.align 1
	.global	vDatasetAppRun
	.type	vDatasetAppRun, @function
vDatasetAppRun:
.LFB11:
	.loc 1 442 0
	mov.aa	%a14, %SP
.LCFI11:
	.loc 1 443 0
	movh.a	%a13, hi:m_boReady
	ld.bu	%d8, [%a13] lo:m_boReady
.LVL64:
	.loc 1 447 0
	mov	%d4, 0
	call	vDatasetReceive
.LVL65:
	.loc 1 450 0
	movh.a	%a15, hi:m_tDataset
	lea	%a15, [%a15] lo:m_tDataset
	ld.bu	%d15, [%a15] 4044
	.loc 1 456 0
	jne	%d15, 1, .L58
	.loc 1 454 0
	movh.a	%a2, hi:m_boRevoked
	ld.bu	%d15, [%a2] lo:m_boRevoked
	jeq	%d15, 1, .L59
	.loc 1 454 0 is_stmt 0 discriminator 1
	movh.a	%a2, hi:m_boIntegrityLost
	ld.bu	%d15, [%a2] lo:m_boIntegrityLost
	jeq	%d15, 1, .L60
	.loc 1 454 0 discriminator 2
	movh.a	%a2, hi:m_boSyncConfigured
	ld.bu	%d15, [%a2] lo:m_boSyncConfigured
	jne	%d15, 1, .L61
	.loc 1 455 0 is_stmt 1
	movh.a	%a2, hi:m_u8TrapLock
	ld.bu	%d15, [%a2] lo:m_u8TrapLock
	jnz.t	%d15, 1, .L62
	.loc 1 456 0 discriminator 3
	movh.a	%a12, hi:m_tLife
	lea	%a12, [%a12] lo:m_tLife
	ld.bu	%d15, [%a12] 12
	jz	%d15, .L63
	mov	%d15, 0
	j	.L64
.L58:
	mov	%d15, 0
	movh.a	%a12, hi:m_tLife
	lea	%a12, [%a12] lo:m_tLife
	j	.L64
.L59:
	mov	%d15, 0
	movh.a	%a12, hi:m_tLife
	lea	%a12, [%a12] lo:m_tLife
	j	.L64
.L60:
	mov	%d15, 0
	movh.a	%a12, hi:m_tLife
	lea	%a12, [%a12] lo:m_tLife
	j	.L64
.L61:
	mov	%d15, 0
	movh.a	%a12, hi:m_tLife
	lea	%a12, [%a12] lo:m_tLife
	j	.L64
.L62:
	mov	%d15, 0
	movh.a	%a12, hi:m_tLife
	lea	%a12, [%a12] lo:m_tLife
	j	.L64
.L63:
	mov	%d15, 1
	.loc 1 457 0
	movh.a	%a2, hi:m_boPeerMatched
	ld.bu	%d2, [%a2] lo:m_boPeerMatched
	jne	%d2, 1, .L69
	.loc 1 460 0
	mov.aa	%a4, %a15
	call	eDatasetLoadParameters
.LVL66:
	.loc 1 461 0
	ld.bu	%d15, [%a15] 4044
	eq	%d15, %d15, 1
.LVL67:
	.loc 1 466 0
	jne	%d15, 1, .L64
.LVL68:
.L69:
	.loc 1 465 0
	movh.a	%a2, hi:m_boPeerReady
	ld.bu	%d2, [%a2] lo:m_boPeerReady
	jne	%d2, 1, .L65
	.loc 1 466 0 discriminator 3
	ld.bu	%d2, [%a15] 4058
	jeq	%d2, 1, .L66
	.loc 1 466 0 is_stmt 0
	mov	%d5, 0
	j	.L55
.L64:
	mov	%d5, 0
	j	.L55
.L65:
	mov	%d5, 0
	j	.L55
.L66:
	mov	%d5, 1
.L55:
	.loc 1 465 0 is_stmt 1
	and	%d5, %d5, 255
	st.b	[%a13] lo:m_boReady, %d5
	.loc 1 469 0
	ld.bu	%d6, [%a12] 14
	.loc 1 468 0
	mov	%d4, %d8
	ne	%d6, %d6, 0
	call	boDatasetLossLatched
.LVL69:
	jne	%d2, 1, .L56
	.loc 1 471 0
	mov	%d15, 1
	movh.a	%a2, hi:m_boRevoked
	st.b	[%a2] lo:m_boRevoked, %d15
.LVL70:
	.loc 1 472 0
	mov	%d15, 0
	j	.L67
.LVL71:
.L56:
	.loc 1 476 0
	jne	%d15, 1, .L67
	.loc 1 476 0 is_stmt 0 discriminator 1
	ld.bu	%d2, [%a15] 4058
	jeq	%d2, 1, .L68
	.loc 1 476 0
	mov	%d5, 0
	j	.L57
.LVL72:
.L67:
	mov	%d5, 0
	j	.L57
.LVL73:
.L68:
	mov	%d5, 1
.LVL74:
.L57:
	.loc 1 475 0 is_stmt 1
	mov	%d4, %d15
	call	vDatasetPublish
.LVL75:
	.loc 1 477 0
	ld.bu	%d15, [%a15] 4058
	movh.a	%a15, hi:gDb_tRamReturnValues
	lea	%a15, [%a15] lo:gDb_tRamReturnValues
	st.b	[%a15] 64, %d15
	.loc 1 478 0
	call	vDatasetReport
.LVL76:
	ret
.LFE11:
	.size	vDatasetAppRun, .-vDatasetAppRun
.section .text.eDatasetAppShutDown,"ax",@progbits
	.align 1
	.global	eDatasetAppShutDown
	.type	eDatasetAppShutDown, @function
eDatasetAppShutDown:
.LFB12:
	.loc 1 490 0
	mov.aa	%a14, %SP
.LCFI12:
	.loc 1 492 0
	call	boUdsMngtWarmResetRequested
.LVL77:
	jne	%d2, 1, .L74
	mov	%d4, 2
	j	.L71
.L74:
	mov	%d4, 1
.L71:
.LVL78:
	.loc 1 496 0 discriminator 4
	mov	%d15, 0
	movh.a	%a15, hi:m_boReady
	st.b	[%a15] lo:m_boReady, %d15
	.loc 1 497 0 discriminator 4
	movh.a	%a12, hi:m_tLife
	lea	%a12, [%a12] lo:m_tLife
	mov.aa	%a4, %a12
	movh.a	%a15, hi:gDb_tRamSharedParameters
	lea	%a15, [%a15] lo:gDb_tRamSharedParameters
	ld.bu	%d5, [%a15] 60
	call	boDatasetLifecycleOpen
.LVL79:
	jne	%d2, 1, .L72
	.loc 1 501 0
	call	vDatasetPublishLifecycle
.LVL80:
	.loc 1 502 0
	mov	%d4, 1
	call	vDatasetReceive
.LVL81:
	.loc 1 504 0
	call	vDatasetPublishLifecycle
.LVL82:
	.loc 1 505 0
	mov.aa	%a4, %a12
	call	eDatasetLifecycleWait
.LVL83:
	jeq	%d2, -1, .L73
.L72:
	.loc 1 511 0
	mov	%d4, 0
	mov	%d5, 0
	call	vDatasetPublish
.LVL84:
	.loc 1 512 0
	mov	%d2, 0
.L73:
	.loc 1 513 0
	ret
.LFE12:
	.size	eDatasetAppShutDown, .-eDatasetAppShutDown
.section .text.boDatasetAppReady,"ax",@progbits
	.align 1
	.global	boDatasetAppReady
	.type	boDatasetAppReady, @function
boDatasetAppReady:
.LFB13:
	.loc 1 518 0
	mov.aa	%a14, %SP
.LCFI13:
	.loc 1 520 0
	movh.a	%a15, hi:m_boReady
	ld.bu	%d2, [%a15] lo:m_boReady
	ret
.LFE13:
	.size	boDatasetAppReady, .-boDatasetAppReady
.section .text.boDatasetAppWarmResetAllowed,"ax",@progbits
	.align 1
	.global	boDatasetAppWarmResetAllowed
	.type	boDatasetAppWarmResetAllowed, @function
boDatasetAppWarmResetAllowed:
.LFB14:
	.loc 1 524 0
	mov.aa	%a14, %SP
.LCFI14:
	.loc 1 525 0
	movh.a	%a15, hi:m_tLife
	lea	%a15, [%a15] lo:m_tLife
	ld.bu	%d2, [%a15] 12
	.loc 1 526 0
	eq	%d2, %d2, 0
	ret
.LFE14:
	.size	boDatasetAppWarmResetAllowed, .-boDatasetAppWarmResetAllowed
	.local	m_tTrapRecord
.section .bss.a4,"aw",@nobits
	.align 2
	.type		 m_tTrapRecord,@object
	.size		 m_tTrapRecord,20
m_tTrapRecord:
	.space	20
	.local	m_eTrapRead
.section .bss.a1,"aw",@nobits
	.align 0
	.type		 m_eTrapRead,@object
	.size		 m_eTrapRead,1
m_eTrapRead:
	.space	1
	.local	m_u8TrapLock
	.align 0
	.type		 m_u8TrapLock,@object
	.size		 m_u8TrapLock,1
m_u8TrapLock:
	.space	1
	.local	m_tLife
.section .bss.a4,"aw",@nobits
	.align 2
	.type		 m_tLife,@object
	.size		 m_tLife,20
m_tLife:
	.space	20
	.local	m_boIntegrityLost
.section .bss.a1,"aw",@nobits
	.align 0
	.type		 m_boIntegrityLost,@object
	.size		 m_boIntegrityLost,1
m_boIntegrityLost:
	.space	1
	.local	m_boRevoked
	.align 0
	.type		 m_boRevoked,@object
	.size		 m_boRevoked,1
m_boRevoked:
	.space	1
	.local	m_boReady
	.align 0
	.type		 m_boReady,@object
	.size		 m_boReady,1
m_boReady:
	.space	1
	.local	m_boReturnInvalid
	.align 0
	.type		 m_boReturnInvalid,@object
	.size		 m_boReturnInvalid,1
m_boReturnInvalid:
	.space	1
	.local	m_boReturnTimeout
	.align 0
	.type		 m_boReturnTimeout,@object
	.size		 m_boReturnTimeout,1
m_boReturnTimeout:
	.space	1
	.local	m_boPeerReady
	.align 0
	.type		 m_boPeerReady,@object
	.size		 m_boPeerReady,1
m_boPeerReady:
	.space	1
	.local	m_boPeerMatched
	.align 0
	.type		 m_boPeerMatched,@object
	.size		 m_boPeerMatched,1
m_boPeerMatched:
	.space	1
	.local	m_boSyncConfigured
	.align 0
	.type		 m_boSyncConfigured,@object
	.size		 m_boSyncConfigured,1
m_boSyncConfigured:
	.space	1
	.local	m_ePeerSync
	.align 0
	.type		 m_ePeerSync,@object
	.size		 m_ePeerSync,1
m_ePeerSync:
	.space	1
	.local	m_u8PeerStatus
	.align 0
	.type		 m_u8PeerStatus,@object
	.size		 m_u8PeerStatus,1
m_u8PeerStatus:
	.space	1
	.local	m_u16Age
.section .bss.a2,"aw",@nobits
	.align 1
	.type		 m_u16Age,@object
	.size		 m_u16Age,2
m_u16Age:
	.space	2
	.local	m_tSync
.section .bss.a4,"aw",@nobits
	.align 2
	.type		 m_tSync,@object
	.size		 m_tSync,8
m_tSync:
	.space	8
	.local	m_tDataset
	.align 2
	.type		 m_tDataset,@object
	.size		 m_tDataset,4060
m_tDataset:
	.space	4060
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
	.uaword	.LFB2
	.uaword	.LFE2-.LFB2
	.byte	0x4
	.uaword	.LCFI1-.LFB2
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE2:
.LSFDE4:
	.uaword	.LEFDE4-.LASFDE4
.LASFDE4:
	.uaword	.Lframe0
	.uaword	.LFB3
	.uaword	.LFE3-.LFB3
	.byte	0x4
	.uaword	.LCFI2-.LFB3
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE4:
.LSFDE6:
	.uaword	.LEFDE6-.LASFDE6
.LASFDE6:
	.uaword	.Lframe0
	.uaword	.LFB4
	.uaword	.LFE4-.LFB4
	.byte	0x4
	.uaword	.LCFI3-.LFB4
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE6:
.LSFDE8:
	.uaword	.LEFDE8-.LASFDE8
.LASFDE8:
	.uaword	.Lframe0
	.uaword	.LFB5
	.uaword	.LFE5-.LFB5
	.byte	0x4
	.uaword	.LCFI4-.LFB5
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE8:
.LSFDE10:
	.uaword	.LEFDE10-.LASFDE10
.LASFDE10:
	.uaword	.Lframe0
	.uaword	.LFB9
	.uaword	.LFE9-.LFB9
	.byte	0x4
	.uaword	.LCFI5-.LFB9
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE10:
.LSFDE12:
	.uaword	.LEFDE12-.LASFDE12
.LASFDE12:
	.uaword	.Lframe0
	.uaword	.LFB10
	.uaword	.LFE10-.LFB10
	.byte	0x4
	.uaword	.LCFI6-.LFB10
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE12:
.LSFDE14:
	.uaword	.LEFDE14-.LASFDE14
.LASFDE14:
	.uaword	.Lframe0
	.uaword	.LFB1
	.uaword	.LFE1-.LFB1
	.byte	0x4
	.uaword	.LCFI7-.LFB1
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE14:
.LSFDE16:
	.uaword	.LEFDE16-.LASFDE16
.LASFDE16:
	.uaword	.Lframe0
	.uaword	.LFB6
	.uaword	.LFE6-.LFB6
	.byte	0x4
	.uaword	.LCFI8-.LFB6
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE16:
.LSFDE18:
	.uaword	.LEFDE18-.LASFDE18
.LASFDE18:
	.uaword	.Lframe0
	.uaword	.LFB7
	.uaword	.LFE7-.LFB7
	.byte	0x4
	.uaword	.LCFI9-.LFB7
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE18:
.LSFDE20:
	.uaword	.LEFDE20-.LASFDE20
.LASFDE20:
	.uaword	.Lframe0
	.uaword	.LFB8
	.uaword	.LFE8-.LFB8
	.byte	0x4
	.uaword	.LCFI10-.LFB8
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
.section .text,"ax",@progbits
.Letext0:
	.file 2 "./include/ItfGlobal.h"
	.file 3 "./include/ItfTypes.h"
	.file 4 "./include/basic/ItfBasEleErrCfg.h"
	.file 5 "./include/core/board/ItfCoreBoardBasic.h"
	.file 6 "./include/core/board/ItfBoardCenTtc23xx.h"
	.file 7 "./include/core/board/ItfBoardCenTtc2xxxAll.h"
	.file 8 "./include/core/ItfCoreTypes.h"
	.file 9 "./include/core/ItfCoreApp.h"
	.file 10 "./include/core/ItfCoreDb.h"
	.file 11 "./include/library/signal/SigDelay/ItfSigDelay.h"
	.file 12 "src/apps/App01/Dataset/ReadParametersIntFlash.h"
	.file 13 "src/apps/App01/Dataset/Dataset.h"
	.file 14 "./src/apps/App01/AUTO_CEN_TTC2390/App_Db.h"
	.file 15 "./src/apps/App01/AUTO_CEN_TTC2390/App_Db_Acc.h"
	.file 16 "./include/library/standard/ItfBloErr.h"
	.file 17 "./include/library/standard/ItfBloCBus.h"
	.file 18 "./include/library/standard/ItfBloCBuf.h"
	.file 19 "./include/library/standard/ItfBloCSnd.h"
	.file 20 "./include/library/standard/ItfBloCRcv.h"
	.file 21 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\yvals.h"
	.file 22 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\string.h"
	.file 23 "./src/apps/App01/AUTO_CEN_TTC2390/App_LibTab.h"
	.file 24 "src/apps/App01/Dataset/../UDS/UdsMngt.h"
.section .debug_info,"",@progbits
.Ldebug_info0:
	.uaword	0x4f84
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
	.string	"src/apps/App01/Dataset/DatasetApp.c"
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
	.uaword	0x59a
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
	.uaword	0x27f
	.uleb128 0x4
	.string	"TChar"
	.byte	0x3
	.byte	0x9e
	.uaword	0x5b6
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
	.uaword	0x5be
	.uleb128 0x4
	.string	"TUint8"
	.byte	0x3
	.byte	0xa7
	.uaword	0x5be
	.uleb128 0x4
	.string	"TInt8"
	.byte	0x3
	.byte	0xa8
	.uaword	0x5fa
	.uleb128 0x5
	.byte	0x1
	.byte	0x6
	.string	"signed char"
	.uleb128 0x4
	.string	"TUint16"
	.byte	0x3
	.byte	0xa9
	.uaword	0x618
	.uleb128 0x5
	.byte	0x2
	.byte	0x7
	.string	"short unsigned int"
	.uleb128 0x4
	.string	"TInt16"
	.byte	0x3
	.byte	0xaa
	.uaword	0x63c
	.uleb128 0x5
	.byte	0x2
	.byte	0x5
	.string	"short int"
	.uleb128 0x4
	.string	"TUint32"
	.byte	0x3
	.byte	0xab
	.uaword	0x658
	.uleb128 0x5
	.byte	0x4
	.byte	0x7
	.string	"unsigned int"
	.uleb128 0x5
	.byte	0x4
	.byte	0x5
	.string	"int"
	.uleb128 0x4
	.string	"TUint64"
	.byte	0x3
	.byte	0xad
	.uaword	0x67e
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
	.byte	0x15
	.uaword	0x731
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
	.byte	0x4
	.byte	0x1a
	.uaword	0x6e9
	.uleb128 0x2
	.byte	0x1
	.byte	0x4
	.byte	0x33
	.uaword	0x7b1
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
	.byte	0x4
	.byte	0x3b
	.uaword	0x740
	.uleb128 0x2
	.byte	0x1
	.byte	0x4
	.byte	0x3f
	.uaword	0x809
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
	.byte	0x4
	.byte	0x44
	.uaword	0x7c0
	.uleb128 0x6
	.byte	0x24
	.byte	0x4
	.byte	0x5a
	.uaword	0x999
	.uleb128 0x7
	.string	"u32ErrNum"
	.byte	0x4
	.byte	0x5d
	.uaword	0x649
	.byte	0
	.uleb128 0x7
	.string	"u8ErrMode"
	.byte	0x4
	.byte	0x5e
	.uaword	0x5df
	.byte	0x4
	.uleb128 0x7
	.string	"u8ErrModeExt"
	.byte	0x4
	.byte	0x5f
	.uaword	0x5df
	.byte	0x5
	.uleb128 0x7
	.string	"u16ErrAccLevel"
	.byte	0x4
	.byte	0x60
	.uaword	0x609
	.byte	0x6
	.uleb128 0x7
	.string	"eErrTyp"
	.byte	0x4
	.byte	0x61
	.uaword	0x731
	.byte	0x8
	.uleb128 0x7
	.string	"eErrCat"
	.byte	0x4
	.byte	0x62
	.uaword	0x7b1
	.byte	0x9
	.uleb128 0x7
	.string	"eErrStore"
	.byte	0x4
	.byte	0x63
	.uaword	0x809
	.byte	0xa
	.uleb128 0x7
	.string	"u8ExcludeGroup"
	.byte	0x4
	.byte	0x64
	.uaword	0x5df
	.byte	0xb
	.uleb128 0x7
	.string	"u8SetCond"
	.byte	0x4
	.byte	0x66
	.uaword	0x5df
	.byte	0xc
	.uleb128 0x7
	.string	"u32TimeDetect"
	.byte	0x4
	.byte	0x67
	.uaword	0x649
	.byte	0x10
	.uleb128 0x7
	.string	"boDetectDboAfterSc"
	.byte	0x4
	.byte	0x68
	.uaword	0x5cf
	.byte	0x14
	.uleb128 0x7
	.string	"u8ReleaCond"
	.byte	0x4
	.byte	0x6a
	.uaword	0x5df
	.byte	0x15
	.uleb128 0x7
	.string	"u32TimeReset"
	.byte	0x4
	.byte	0x6b
	.uaword	0x649
	.byte	0x18
	.uleb128 0x7
	.string	"boResetDboAfterRc"
	.byte	0x4
	.byte	0x6c
	.uaword	0x5cf
	.byte	0x1c
	.uleb128 0x7
	.string	"u8RestrictMode"
	.byte	0x4
	.byte	0x6e
	.uaword	0x5df
	.byte	0x1d
	.uleb128 0x7
	.string	"u8InfoVarIdx"
	.byte	0x4
	.byte	0x6f
	.uaword	0x5df
	.byte	0x1e
	.uleb128 0x7
	.string	"boCustList"
	.byte	0x4
	.byte	0x70
	.uaword	0x5cf
	.byte	0x1f
	.uleb128 0x7
	.string	"u8DisplayOutput"
	.byte	0x4
	.byte	0x71
	.uaword	0x5df
	.byte	0x20
	.byte	0
	.uleb128 0x4
	.string	"TErrCfgFea"
	.byte	0x4
	.byte	0x72
	.uaword	0x81a
	.uleb128 0x6
	.byte	0x8
	.byte	0x4
	.byte	0x75
	.uaword	0x9ce
	.uleb128 0x7
	.string	"pvObj"
	.byte	0x4
	.byte	0x77
	.uaword	0x9ce
	.byte	0
	.uleb128 0x8
	.uaword	.LASF0
	.byte	0x4
	.byte	0x78
	.uaword	0x609
	.byte	0x4
	.byte	0
	.uleb128 0x9
	.byte	0x4
	.uleb128 0x4
	.string	"TEleErrAdr"
	.byte	0x4
	.byte	0x79
	.uaword	0x9ab
	.uleb128 0x2
	.byte	0x1
	.byte	0x5
	.byte	0x12
	.uaword	0xb6f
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
	.uaword	0x135a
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
	.uaword	0x1570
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
	.uaword	0x182d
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
	.uaword	0x195a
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
	.uaword	0x199d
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
	.uaword	0x1bf1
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
	.uaword	0x1c37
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
	.uaword	0x1cdb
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
	.uleb128 0x2
	.byte	0x1
	.byte	0x7
	.byte	0xba
	.uaword	0x1e0f
	.uleb128 0x3
	.string	"TRAP_TYPE_NONE"
	.sleb128 0
	.uleb128 0x3
	.string	"TRAP_TYPE_MMU"
	.sleb128 1
	.uleb128 0x3
	.string	"TRAP_TYPE_PROTECTION"
	.sleb128 2
	.uleb128 0x3
	.string	"TRAP_TYPE_NULLPOINTER"
	.sleb128 3
	.uleb128 0x3
	.string	"TRAP_TYPE_BUS_ERROR"
	.sleb128 4
	.uleb128 0x3
	.string	"TRAP_TYPE_ILLEGAL_CODE"
	.sleb128 5
	.uleb128 0x3
	.string	"TRAP_TYPE_ADDR_ALIGNMENT"
	.sleb128 6
	.uleb128 0x3
	.string	"TRAP_TYPE_CONTEXT"
	.sleb128 7
	.uleb128 0x3
	.string	"TRAP_TYPE_FPU"
	.sleb128 8
	.uleb128 0x3
	.string	"TRAP_TYPE_COPROCESSOR"
	.sleb128 9
	.uleb128 0x3
	.string	"TRAP_TYPE_ARITHMETIC"
	.sleb128 10
	.uleb128 0x3
	.string	"TRAP_TYPE_SYSCALL"
	.sleb128 11
	.uleb128 0x3
	.string	"TRAP_TYPE_INTERRUPT"
	.sleb128 12
	.uleb128 0x3
	.string	"TRAP_TYPE_UNKNOWN"
	.sleb128 13
	.byte	0
	.uleb128 0x4
	.string	"EMatchTrapType"
	.byte	0x7
	.byte	0xc9
	.uaword	0x1cdb
	.uleb128 0x2
	.byte	0x1
	.byte	0x7
	.byte	0xcd
	.uaword	0x2127
	.uleb128 0x3
	.string	"E_TTC_TRAP_UNKNOWN"
	.sleb128 0
	.uleb128 0x3
	.string	"E_TTC_TRAP_C0_T0_VAF"
	.sleb128 1
	.uleb128 0x3
	.string	"E_TTC_TRAP_C0_T1_VAP"
	.sleb128 2
	.uleb128 0x3
	.string	"E_TTC_TRAP_C1_T1_PRIV"
	.sleb128 3
	.uleb128 0x3
	.string	"E_TTC_TRAP_C1_T2_MPR"
	.sleb128 4
	.uleb128 0x3
	.string	"E_TTC_TRAP_C1_T3_MPW"
	.sleb128 5
	.uleb128 0x3
	.string	"E_TTC_TRAP_C1_T4_MPX"
	.sleb128 6
	.uleb128 0x3
	.string	"E_TTC_TRAP_C1_T5_MPP"
	.sleb128 7
	.uleb128 0x3
	.string	"E_TTC_TRAP_C1_T6_MPN"
	.sleb128 8
	.uleb128 0x3
	.string	"E_TTC_TRAP_C1_T7_GRWP"
	.sleb128 9
	.uleb128 0x3
	.string	"E_TTC_TRAP_C2_T1_IOPC"
	.sleb128 10
	.uleb128 0x3
	.string	"E_TTC_TRAP_C2_T2_UOPC"
	.sleb128 11
	.uleb128 0x3
	.string	"E_TTC_TRAP_C2_T3_OPD"
	.sleb128 12
	.uleb128 0x3
	.string	"E_TTC_TRAP_C2_T4_ALN"
	.sleb128 13
	.uleb128 0x3
	.string	"E_TTC_TRAP_C2_T5_MEM"
	.sleb128 14
	.uleb128 0x3
	.string	"E_TTC_TRAP_C3_T1_FCD"
	.sleb128 15
	.uleb128 0x3
	.string	"E_TTC_TRAP_C3_T2_CDO"
	.sleb128 16
	.uleb128 0x3
	.string	"E_TTC_TRAP_C3_T3_CDU"
	.sleb128 17
	.uleb128 0x3
	.string	"E_TTC_TRAP_C3_T4_FCU"
	.sleb128 18
	.uleb128 0x3
	.string	"E_TTC_TRAP_C3_T5_CSU"
	.sleb128 19
	.uleb128 0x3
	.string	"E_TTC_TRAP_C3_T6_CTYP"
	.sleb128 20
	.uleb128 0x3
	.string	"E_TTC_TRAP_C3_T7_NEST"
	.sleb128 21
	.uleb128 0x3
	.string	"E_TTC_TRAP_C4_T1_PSE"
	.sleb128 22
	.uleb128 0x3
	.string	"E_TTC_TRAP_C4_T2_DSE"
	.sleb128 23
	.uleb128 0x3
	.string	"E_TTC_TRAP_C4_T3_DAE"
	.sleb128 24
	.uleb128 0x3
	.string	"E_TTC_TRAP_C4_T4_CAE"
	.sleb128 25
	.uleb128 0x3
	.string	"E_TTC_TRAP_C4_T5_PIE"
	.sleb128 26
	.uleb128 0x3
	.string	"E_TTC_TRAP_C4_T6_DIE"
	.sleb128 27
	.uleb128 0x3
	.string	"E_TTC_TRAP_C4_T7_TAE"
	.sleb128 28
	.uleb128 0x3
	.string	"E_TTC_TRAP_C5_T1_OVF"
	.sleb128 29
	.uleb128 0x3
	.string	"E_TTC_TRAP_C5_T2_SOVF"
	.sleb128 30
	.uleb128 0x3
	.string	"E_TTC_TRAP_C6_SYS"
	.sleb128 31
	.uleb128 0x3
	.string	"E_TTC_TRAP_C7_T0_NMI"
	.sleb128 32
	.byte	0
	.uleb128 0x4
	.string	"ETtcTrapType"
	.byte	0x7
	.byte	0xf7
	.uaword	0x1e25
	.uleb128 0x2
	.byte	0x1
	.byte	0x7
	.byte	0xfb
	.uaword	0x2175
	.uleb128 0x3
	.string	"TRAP_ORG_APP"
	.sleb128 0
	.uleb128 0x3
	.string	"TRAP_ORG_SYS"
	.sleb128 1
	.uleb128 0x3
	.string	"TRAP_ORG_UNKNOWN"
	.sleb128 2
	.byte	0
	.uleb128 0x4
	.string	"EMatchTrapOrigin"
	.byte	0x7
	.byte	0xff
	.uaword	0x213b
	.uleb128 0xb
	.byte	0x4
	.byte	0x7
	.uahalf	0x102
	.uaword	0x21cf
	.uleb128 0xc
	.string	"eTrapType"
	.byte	0x7
	.uahalf	0x104
	.uaword	0x1e0f
	.byte	0
	.uleb128 0xc
	.string	"eTrapOrigin"
	.byte	0x7
	.uahalf	0x105
	.uaword	0x2175
	.byte	0x1
	.uleb128 0xc
	.string	"u8Core"
	.byte	0x7
	.uahalf	0x106
	.uaword	0x5df
	.byte	0x2
	.byte	0
	.uleb128 0xd
	.string	"TTrapStatus"
	.byte	0x7
	.uahalf	0x107
	.uaword	0x218d
	.uleb128 0xb
	.byte	0x4
	.byte	0x7
	.uahalf	0x10c
	.uaword	0x2335
	.uleb128 0xe
	.string	"u32Sre"
	.byte	0x7
	.uahalf	0x10e
	.uaword	0x649
	.byte	0x4
	.byte	0x1
	.byte	0x1f
	.byte	0
	.uleb128 0xe
	.string	"u32Gae"
	.byte	0x7
	.uahalf	0x10f
	.uaword	0x649
	.byte	0x4
	.byte	0x1
	.byte	0x1e
	.byte	0
	.uleb128 0xe
	.string	"u32Lbe"
	.byte	0x7
	.uahalf	0x110
	.uaword	0x649
	.byte	0x4
	.byte	0x1
	.byte	0x1d
	.byte	0
	.uleb128 0xe
	.string	"u32Dre"
	.byte	0x7
	.uahalf	0x111
	.uaword	0x649
	.byte	0x4
	.byte	0x1
	.byte	0x1c
	.byte	0
	.uleb128 0xe
	.string	"u32Res0"
	.byte	0x7
	.uahalf	0x112
	.uaword	0x649
	.byte	0x4
	.byte	0x2
	.byte	0x1a
	.byte	0
	.uleb128 0xe
	.string	"u32Cre"
	.byte	0x7
	.uahalf	0x113
	.uaword	0x649
	.byte	0x4
	.byte	0x1
	.byte	0x19
	.byte	0
	.uleb128 0xe
	.string	"u32Res1"
	.byte	0x7
	.uahalf	0x114
	.uaword	0x649
	.byte	0x4
	.byte	0x7
	.byte	0x12
	.byte	0
	.uleb128 0xe
	.string	"u32Dtme"
	.byte	0x7
	.uahalf	0x115
	.uaword	0x649
	.byte	0x4
	.byte	0x1
	.byte	0x11
	.byte	0
	.uleb128 0xe
	.string	"u32Loe"
	.byte	0x7
	.uahalf	0x116
	.uaword	0x649
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0
	.uleb128 0xe
	.string	"u32Sde"
	.byte	0x7
	.uahalf	0x117
	.uaword	0x649
	.byte	0x4
	.byte	0x1
	.byte	0xf
	.byte	0
	.uleb128 0xe
	.string	"u32Sce"
	.byte	0x7
	.uahalf	0x118
	.uaword	0x649
	.byte	0x4
	.byte	0x1
	.byte	0xe
	.byte	0
	.uleb128 0xe
	.string	"u32Cac"
	.byte	0x7
	.uahalf	0x119
	.uaword	0x649
	.byte	0x4
	.byte	0x1
	.byte	0xd
	.byte	0
	.uleb128 0xe
	.string	"u32Mpe"
	.byte	0x7
	.uahalf	0x11a
	.uaword	0x649
	.byte	0x4
	.byte	0x1
	.byte	0xc
	.byte	0
	.uleb128 0xe
	.string	"u32Cle"
	.byte	0x7
	.uahalf	0x11b
	.uaword	0x649
	.byte	0x4
	.byte	0x1
	.byte	0xb
	.byte	0
	.uleb128 0xe
	.string	"u32Res2"
	.byte	0x7
	.uahalf	0x11c
	.uaword	0x649
	.byte	0x4
	.byte	0x3
	.byte	0x8
	.byte	0
	.uleb128 0xe
	.string	"u32Aln"
	.byte	0x7
	.uahalf	0x11d
	.uaword	0x649
	.byte	0x4
	.byte	0x1
	.byte	0x7
	.byte	0
	.uleb128 0xe
	.string	"u32Res3"
	.byte	0x7
	.uahalf	0x11e
	.uaword	0x649
	.byte	0x4
	.byte	0x7
	.byte	0
	.byte	0
	.byte	0
	.uleb128 0xf
	.byte	0x4
	.byte	0x7
	.uahalf	0x109
	.uaword	0x236a
	.uleb128 0x10
	.string	"tBitwise"
	.byte	0x7
	.uahalf	0x11f
	.uaword	0x21e3
	.uleb128 0x10
	.string	"u32UnsignedAccess"
	.byte	0x7
	.uahalf	0x120
	.uaword	0x649
	.byte	0
	.uleb128 0xd
	.string	"UTrapDstrType"
	.byte	0x7
	.uahalf	0x121
	.uaword	0x2335
	.uleb128 0xb
	.byte	0x10
	.byte	0x7
	.uahalf	0x123
	.uaword	0x23f1
	.uleb128 0xc
	.string	"u32AddrOfAccess"
	.byte	0x7
	.uahalf	0x125
	.uaword	0x649
	.byte	0
	.uleb128 0xc
	.string	"uDstr"
	.byte	0x7
	.uahalf	0x127
	.uaword	0x236a
	.byte	0x4
	.uleb128 0xc
	.string	"uDatr"
	.byte	0x7
	.uahalf	0x12a
	.uaword	0x236a
	.byte	0x8
	.uleb128 0xc
	.string	"u8Tcn"
	.byte	0x7
	.uahalf	0x12c
	.uaword	0x5df
	.byte	0xc
	.uleb128 0xc
	.string	"u8Tin"
	.byte	0x7
	.uahalf	0x12d
	.uaword	0x5df
	.byte	0xd
	.uleb128 0xc
	.string	"eTtcTrap"
	.byte	0x7
	.uahalf	0x12e
	.uaword	0x2127
	.byte	0xe
	.byte	0
	.uleb128 0xd
	.string	"TTrapInfoType"
	.byte	0x7
	.uahalf	0x12f
	.uaword	0x2380
	.uleb128 0x11
	.uaword	0x5df
	.uleb128 0x12
	.uaword	0x5a9
	.uaword	0x241c
	.uleb128 0x13
	.uaword	0x6dd
	.byte	0x20
	.byte	0
	.uleb128 0x2
	.byte	0x1
	.byte	0x8
	.byte	0x43
	.uaword	0x247b
	.uleb128 0x3
	.string	"BLO_RELEASE"
	.sleb128 0
	.uleb128 0x3
	.string	"BLO_LOCKED"
	.sleb128 1
	.uleb128 0x3
	.string	"BLO_FREEZE_INP"
	.sleb128 2
	.uleb128 0x3
	.string	"BLO_FREEZE_OUT"
	.sleb128 3
	.uleb128 0x3
	.string	"BLO_NOT_INIT"
	.sleb128 4
	.uleb128 0x3
	.string	"BLO_NA"
	.sleb128 255
	.byte	0
	.uleb128 0x4
	.string	"EBloStatus"
	.byte	0x8
	.byte	0x4a
	.uaword	0x241c
	.uleb128 0x6
	.byte	0x4
	.byte	0x8
	.byte	0xb3
	.uaword	0x24c5
	.uleb128 0x7
	.string	"u16SetErrBitOn"
	.byte	0x8
	.byte	0xb5
	.uaword	0x609
	.byte	0
	.uleb128 0x7
	.string	"u16SetErrBitOff"
	.byte	0x8
	.byte	0xb6
	.uaword	0x609
	.byte	0x2
	.byte	0
	.uleb128 0x4
	.string	"TBehErrCntl"
	.byte	0x8
	.byte	0xb7
	.uaword	0x248d
	.uleb128 0x6
	.byte	0xc
	.byte	0x8
	.byte	0xba
	.uaword	0x256f
	.uleb128 0x7
	.string	"u16ErrSta"
	.byte	0x8
	.byte	0xbc
	.uaword	0x609
	.byte	0
	.uleb128 0x7
	.string	"u16ErrEveDetect"
	.byte	0x8
	.byte	0xbf
	.uaword	0x609
	.byte	0x2
	.uleb128 0x7
	.string	"u16ErrEveDelete"
	.byte	0x8
	.byte	0xc0
	.uaword	0x609
	.byte	0x4
	.uleb128 0x7
	.string	"u16ErrReqSta"
	.byte	0x8
	.byte	0xc1
	.uaword	0x609
	.byte	0x6
	.uleb128 0x7
	.string	"u16ErrBypassRestore"
	.byte	0x8
	.byte	0xc4
	.uaword	0x609
	.byte	0x8
	.uleb128 0x7
	.string	"u16ErrBypassChange"
	.byte	0x8
	.byte	0xc7
	.uaword	0x609
	.byte	0xa
	.byte	0
	.uleb128 0x4
	.string	"TBehErrSta"
	.byte	0x8
	.byte	0xcb
	.uaword	0x24d8
	.uleb128 0x6
	.byte	0x10
	.byte	0x8
	.byte	0xce
	.uaword	0x25ab
	.uleb128 0x7
	.string	"tErrSta"
	.byte	0x8
	.byte	0xd0
	.uaword	0x256f
	.byte	0
	.uleb128 0x7
	.string	"tErrCntl"
	.byte	0x8
	.byte	0xd1
	.uaword	0x24c5
	.byte	0xc
	.byte	0
	.uleb128 0x4
	.string	"TBehErr"
	.byte	0x8
	.byte	0xd2
	.uaword	0x2581
	.uleb128 0x2
	.byte	0x1
	.byte	0x9
	.byte	0x39
	.uaword	0x261d
	.uleb128 0x3
	.string	"WDT_REACTION_SAFESTATE"
	.sleb128 0
	.uleb128 0x3
	.string	"WDT_REACTION_RESET"
	.sleb128 1
	.uleb128 0x3
	.string	"WDT_REACTION_NONE"
	.sleb128 2
	.uleb128 0x3
	.string	"WDT_REACTION_INACTIVE"
	.sleb128 3
	.byte	0
	.uleb128 0x4
	.string	"EAppWdtReaction"
	.byte	0x9
	.byte	0x3e
	.uaword	0x25ba
	.uleb128 0x2
	.byte	0x1
	.byte	0x9
	.byte	0x58
	.uaword	0x2662
	.uleb128 0x3
	.string	"FAULT_MODE_ECU"
	.sleb128 0
	.uleb128 0x3
	.string	"FAULT_MODE_SINGLE"
	.sleb128 1
	.byte	0
	.uleb128 0x4
	.string	"EFaultMode"
	.byte	0x9
	.byte	0x5b
	.uaword	0x2634
	.uleb128 0x6
	.byte	0xe
	.byte	0x9
	.byte	0x5e
	.uaword	0x271e
	.uleb128 0x7
	.string	"u8Partition"
	.byte	0x9
	.byte	0x60
	.uaword	0x5df
	.byte	0
	.uleb128 0x7
	.string	"u16CycleTime"
	.byte	0x9
	.byte	0x61
	.uaword	0x609
	.byte	0x2
	.uleb128 0x7
	.string	"u16ExeMaxTime"
	.byte	0x9
	.byte	0x62
	.uaword	0x609
	.byte	0x4
	.uleb128 0x7
	.string	"u16Offset"
	.byte	0x9
	.byte	0x68
	.uaword	0x609
	.byte	0x6
	.uleb128 0x7
	.string	"u16WdtMaxTime"
	.byte	0x9
	.byte	0x69
	.uaword	0x609
	.byte	0x8
	.uleb128 0x7
	.string	"eWdtReaction"
	.byte	0x9
	.byte	0x6a
	.uaword	0x261d
	.byte	0xa
	.uleb128 0x7
	.string	"u8Prio"
	.byte	0x9
	.byte	0x6b
	.uaword	0x5df
	.byte	0xb
	.uleb128 0x7
	.string	"u8SafetyLevel"
	.byte	0x9
	.byte	0x6c
	.uaword	0x5df
	.byte	0xc
	.byte	0
	.uleb128 0x4
	.string	"TAppSetting"
	.byte	0x9
	.byte	0x6d
	.uaword	0x2674
	.uleb128 0x6
	.byte	0x18
	.byte	0x9
	.byte	0x70
	.uaword	0x2793
	.uleb128 0x7
	.string	"u64DisplayOutput"
	.byte	0x9
	.byte	0x72
	.uaword	0x66f
	.byte	0
	.uleb128 0x7
	.string	"u32ReleaCond"
	.byte	0x9
	.byte	0x73
	.uaword	0x649
	.byte	0x8
	.uleb128 0x7
	.string	"u32SetCond"
	.byte	0x9
	.byte	0x74
	.uaword	0x649
	.byte	0xc
	.uleb128 0x7
	.string	"u64RestrictMode"
	.byte	0x9
	.byte	0x75
	.uaword	0x66f
	.byte	0x10
	.byte	0
	.uleb128 0x4
	.string	"TAppErrReg"
	.byte	0x9
	.byte	0x76
	.uaword	0x2731
	.uleb128 0x6
	.byte	0xc
	.byte	0x9
	.byte	0x86
	.uaword	0x285f
	.uleb128 0x7
	.string	"u8ParmIdx"
	.byte	0x9
	.byte	0x88
	.uaword	0x5df
	.byte	0
	.uleb128 0x7
	.string	"eFaultMode"
	.byte	0x9
	.byte	0x89
	.uaword	0x2662
	.byte	0x1
	.uleb128 0x7
	.string	"boFaultDoubleMode"
	.byte	0x9
	.byte	0x8a
	.uaword	0x5cf
	.byte	0x2
	.uleb128 0x7
	.string	"boEventStore"
	.byte	0x9
	.byte	0x8b
	.uaword	0x5cf
	.byte	0x3
	.uleb128 0x7
	.string	"u16StoreTime"
	.byte	0x9
	.byte	0x8c
	.uaword	0x609
	.byte	0x4
	.uleb128 0x7
	.string	"boRestartDeactive"
	.byte	0x9
	.byte	0x8d
	.uaword	0x5cf
	.byte	0x6
	.uleb128 0x7
	.string	"u16DelCustomer"
	.byte	0x9
	.byte	0x8e
	.uaword	0x609
	.byte	0x8
	.uleb128 0x7
	.string	"u16DelEngineer"
	.byte	0x9
	.byte	0x8f
	.uaword	0x609
	.byte	0xa
	.byte	0
	.uleb128 0x4
	.string	"TAppFault"
	.byte	0x9
	.byte	0x90
	.uaword	0x27a5
	.uleb128 0x14
	.uahalf	0x170
	.byte	0x9
	.byte	0x93
	.uaword	0x29cf
	.uleb128 0x7
	.string	"achName"
	.byte	0x9
	.byte	0x95
	.uaword	0x240c
	.byte	0
	.uleb128 0x7
	.string	"i8MasterId"
	.byte	0x9
	.byte	0x96
	.uaword	0x5ed
	.byte	0x21
	.uleb128 0x7
	.string	"u32AccessId"
	.byte	0x9
	.byte	0x97
	.uaword	0x649
	.byte	0x24
	.uleb128 0x7
	.string	"tSetting"
	.byte	0x9
	.byte	0x98
	.uaword	0x271e
	.byte	0x28
	.uleb128 0x7
	.string	"tErrReg"
	.byte	0x9
	.byte	0x99
	.uaword	0x2793
	.byte	0x38
	.uleb128 0x7
	.string	"boSupervisor"
	.byte	0x9
	.byte	0x9a
	.uaword	0x5cf
	.byte	0x50
	.uleb128 0x7
	.string	"boPartitionApp"
	.byte	0x9
	.byte	0x9b
	.uaword	0x5cf
	.byte	0x51
	.uleb128 0x7
	.string	"boDiagnoseApp"
	.byte	0x9
	.byte	0x9c
	.uaword	0x5cf
	.byte	0x52
	.uleb128 0x7
	.string	"u8AppNetworkNumber"
	.byte	0x9
	.byte	0x9d
	.uaword	0x5df
	.byte	0x53
	.uleb128 0x7
	.string	"u32NvmAddressStart"
	.byte	0x9
	.byte	0xa0
	.uaword	0x649
	.byte	0x54
	.uleb128 0x7
	.string	"u32NvmSize"
	.byte	0x9
	.byte	0xa1
	.uaword	0x649
	.byte	0x58
	.uleb128 0x7
	.string	"u32FlaAddressStart"
	.byte	0x9
	.byte	0xa4
	.uaword	0x649
	.byte	0x5c
	.uleb128 0x7
	.string	"u32FlaSize"
	.byte	0x9
	.byte	0xa5
	.uaword	0x649
	.byte	0x60
	.uleb128 0x7
	.string	"u8PinSetMode"
	.byte	0x9
	.byte	0xa8
	.uaword	0x5df
	.byte	0x64
	.uleb128 0x7
	.string	"u16DiagTime"
	.byte	0x9
	.byte	0xaa
	.uaword	0x609
	.byte	0x66
	.uleb128 0x7
	.string	"tFault"
	.byte	0x9
	.byte	0xab
	.uaword	0x285f
	.byte	0x68
	.uleb128 0x8
	.uaword	.LASF1
	.byte	0x9
	.byte	0xad
	.uaword	0x29cf
	.byte	0x74
	.byte	0
	.uleb128 0x12
	.uaword	0x999
	.uaword	0x29df
	.uleb128 0x13
	.uaword	0x6dd
	.byte	0x6
	.byte	0
	.uleb128 0x4
	.string	"TAppCfg"
	.byte	0x9
	.byte	0xae
	.uaword	0x2870
	.uleb128 0x2
	.byte	0x1
	.byte	0xa
	.byte	0x1e
	.uaword	0x2abf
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
	.byte	0xa
	.byte	0x35
	.uaword	0x29ee
	.uleb128 0x2
	.byte	0x1
	.byte	0xa
	.byte	0x55
	.uaword	0x2b08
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
	.byte	0xa
	.byte	0x59
	.uaword	0x2ace
	.uleb128 0x6
	.byte	0xc
	.byte	0xa
	.byte	0x9e
	.uaword	0x2b9b
	.uleb128 0x7
	.string	"u16DfltParamIdx"
	.byte	0xa
	.byte	0xa0
	.uaword	0x609
	.byte	0
	.uleb128 0x7
	.string	"u16FlaParamIdx"
	.byte	0xa
	.byte	0xa1
	.uaword	0x609
	.byte	0x2
	.uleb128 0x7
	.string	"u16Crc"
	.byte	0xa
	.byte	0xa2
	.uaword	0x609
	.byte	0x4
	.uleb128 0x7
	.string	"u16VarMax"
	.byte	0xa
	.byte	0xa3
	.uaword	0x609
	.byte	0x6
	.uleb128 0x7
	.string	"u16ShadowBytes"
	.byte	0xa
	.byte	0xa4
	.uaword	0x609
	.byte	0x8
	.uleb128 0x7
	.string	"u16User"
	.byte	0xa
	.byte	0xa5
	.uaword	0x609
	.byte	0xa
	.byte	0
	.uleb128 0x4
	.string	"TDbHeadNvm"
	.byte	0xa
	.byte	0xa6
	.uaword	0x2b1b
	.uleb128 0x6
	.byte	0x8
	.byte	0xa
	.byte	0xab
	.uaword	0x2c70
	.uleb128 0x7
	.string	"u8ComandDfltSet"
	.byte	0xa
	.byte	0xae
	.uaword	0x5df
	.byte	0
	.uleb128 0x7
	.string	"boComandFlashSetUpdate"
	.byte	0xa
	.byte	0xaf
	.uaword	0x5cf
	.byte	0x1
	.uleb128 0x7
	.string	"cu8DfltSetParamIdx"
	.byte	0xa
	.byte	0xb2
	.uaword	0x2407
	.byte	0x2
	.uleb128 0x7
	.string	"cu8DfltSetFoundErr"
	.byte	0xa
	.byte	0xb3
	.uaword	0x2407
	.byte	0x3
	.uleb128 0x7
	.string	"cboFlashChaParIdx"
	.byte	0xa
	.byte	0xb4
	.uaword	0x2c70
	.byte	0x4
	.uleb128 0x7
	.string	"cboFlashFoundErr"
	.byte	0xa
	.byte	0xb5
	.uaword	0x2c70
	.byte	0x5
	.uleb128 0x7
	.string	"cboFlashChaFlaSet"
	.byte	0xa
	.byte	0xb6
	.uaword	0x2c70
	.byte	0x6
	.byte	0
	.uleb128 0x11
	.uaword	0x5cf
	.uleb128 0x4
	.string	"TDbChaOpt"
	.byte	0xa
	.byte	0xb7
	.uaword	0x2bad
	.uleb128 0x6
	.byte	0x24
	.byte	0xa
	.byte	0xba
	.uaword	0x2cbc
	.uleb128 0x7
	.string	"tBehErr"
	.byte	0xa
	.byte	0xbd
	.uaword	0x25ab
	.byte	0
	.uleb128 0x7
	.string	"tChaOpt"
	.byte	0xa
	.byte	0xbe
	.uaword	0x2c75
	.byte	0x10
	.uleb128 0x7
	.string	"tNvm"
	.byte	0xa
	.byte	0xbf
	.uaword	0x2b9b
	.byte	0x18
	.byte	0
	.uleb128 0x4
	.string	"TDbHead"
	.byte	0xa
	.byte	0xc0
	.uaword	0x2c86
	.uleb128 0x6
	.byte	0x14
	.byte	0xa
	.byte	0xc3
	.uaword	0x2d17
	.uleb128 0x7
	.string	"u8ListIdx"
	.byte	0xa
	.byte	0xc5
	.uaword	0x5df
	.byte	0
	.uleb128 0x7
	.string	"pvListPoi"
	.byte	0xa
	.byte	0xc6
	.uaword	0x9ce
	.byte	0x4
	.uleb128 0x7
	.string	"tEleErrAdr"
	.byte	0xa
	.byte	0xc7
	.uaword	0x9d0
	.byte	0x8
	.uleb128 0x8
	.uaword	.LASF0
	.byte	0xa
	.byte	0xc8
	.uaword	0x609
	.byte	0x10
	.byte	0
	.uleb128 0x4
	.string	"TDbListRef"
	.byte	0xa
	.byte	0xc9
	.uaword	0x2ccb
	.uleb128 0x6
	.byte	0x3c
	.byte	0xa
	.byte	0xcc
	.uaword	0x2d64
	.uleb128 0x7
	.string	"eStatus"
	.byte	0xa
	.byte	0xce
	.uaword	0x2b08
	.byte	0
	.uleb128 0x7
	.string	"tHead"
	.byte	0xa
	.byte	0xcf
	.uaword	0x2cbc
	.byte	0x2
	.uleb128 0x7
	.string	"tPrivateRef"
	.byte	0xa
	.byte	0xd0
	.uaword	0x2d17
	.byte	0x28
	.byte	0
	.uleb128 0x4
	.string	"TDbListRoot"
	.byte	0xa
	.byte	0xd1
	.uaword	0x2d29
	.uleb128 0x15
	.byte	0x4
	.uaword	0x2d7d
	.uleb128 0x16
	.uleb128 0x11
	.uaword	0x609
	.uleb128 0x15
	.byte	0x4
	.uaword	0x2d64
	.uleb128 0xa
	.byte	0x1
	.byte	0xa
	.uahalf	0x1a1
	.uaword	0x2dc2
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
	.uleb128 0xd
	.string	"EDbSyncMode"
	.byte	0xa
	.uahalf	0x1a5
	.uaword	0x2d89
	.uleb128 0x11
	.uaword	0x9ce
	.uleb128 0x15
	.byte	0x4
	.uaword	0x2de1
	.uleb128 0x11
	.uaword	0x5a9
	.uleb128 0x6
	.byte	0x8
	.byte	0xb
	.byte	0x93
	.uaword	0x2e09
	.uleb128 0x7
	.string	"pvObj"
	.byte	0xb
	.byte	0x95
	.uaword	0x9ce
	.byte	0
	.uleb128 0x8
	.uaword	.LASF0
	.byte	0xb
	.byte	0x96
	.uaword	0x609
	.byte	0x4
	.byte	0
	.uleb128 0x4
	.string	"TSigDelayAdr"
	.byte	0xb
	.byte	0x97
	.uaword	0x2de6
	.uleb128 0x2
	.byte	0x2
	.byte	0xc
	.byte	0xf
	.uaword	0x2e97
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
	.byte	0xc
	.byte	0x1b
	.uaword	0x2eb2
	.uleb128 0x15
	.byte	0x4
	.uaword	0x2eb8
	.uleb128 0x17
	.byte	0x1
	.uaword	0x2ec9
	.uleb128 0x18
	.uaword	0x9ce
	.uleb128 0x18
	.uaword	0x649
	.byte	0
	.uleb128 0x6
	.byte	0x1c
	.byte	0xc
	.byte	0x1d
	.uaword	0x2f59
	.uleb128 0x7
	.string	"eType"
	.byte	0xc
	.byte	0x1f
	.uaword	0x2abf
	.byte	0
	.uleb128 0x7
	.string	"u32Minimum"
	.byte	0xc
	.byte	0x20
	.uaword	0x649
	.byte	0x4
	.uleb128 0x7
	.string	"u32Maximum"
	.byte	0xc
	.byte	0x21
	.uaword	0x649
	.byte	0x8
	.uleb128 0x7
	.string	"pcu32Allowed"
	.byte	0xc
	.byte	0x22
	.uaword	0x2f59
	.byte	0xc
	.uleb128 0x7
	.string	"u16AllowedCount"
	.byte	0xc
	.byte	0x23
	.uaword	0x609
	.byte	0x10
	.uleb128 0x7
	.string	"u32NativeSize"
	.byte	0xc
	.byte	0x24
	.uaword	0x649
	.byte	0x14
	.uleb128 0x7
	.string	"pfWrite"
	.byte	0xc
	.byte	0x25
	.uaword	0x2e97
	.byte	0x18
	.byte	0
	.uleb128 0x15
	.byte	0x4
	.uaword	0x2f5f
	.uleb128 0x11
	.uaword	0x649
	.uleb128 0x4
	.string	"TDatasetValueCfg"
	.byte	0xc
	.byte	0x26
	.uaword	0x2ec9
	.uleb128 0x6
	.byte	0x10
	.byte	0xc
	.byte	0x28
	.uaword	0x2fdf
	.uleb128 0x7
	.string	"u32Compatibility"
	.byte	0xc
	.byte	0x2a
	.uaword	0x649
	.byte	0
	.uleb128 0x7
	.string	"u8Owner"
	.byte	0xc
	.byte	0x2b
	.uaword	0x5df
	.byte	0x4
	.uleb128 0x8
	.uaword	.LASF2
	.byte	0xc
	.byte	0x2c
	.uaword	0x609
	.byte	0x6
	.uleb128 0x7
	.string	"pcu8Schema"
	.byte	0xc
	.byte	0x2d
	.uaword	0x2fdf
	.byte	0x8
	.uleb128 0x7
	.string	"pctValues"
	.byte	0xc
	.byte	0x2e
	.uaword	0x2fe5
	.byte	0xc
	.byte	0
	.uleb128 0x15
	.byte	0x4
	.uaword	0x2407
	.uleb128 0x15
	.byte	0x4
	.uaword	0x2feb
	.uleb128 0x11
	.uaword	0x2f64
	.uleb128 0x4
	.string	"TDatasetBlockCfg"
	.byte	0xc
	.byte	0x2f
	.uaword	0x2f7c
	.uleb128 0x6
	.byte	0x28
	.byte	0xc
	.byte	0x31
	.uaword	0x303c
	.uleb128 0x7
	.string	"u32Crc"
	.byte	0xc
	.byte	0x33
	.uaword	0x649
	.byte	0
	.uleb128 0x8
	.uaword	.LASF3
	.byte	0xc
	.byte	0x34
	.uaword	0x649
	.byte	0x4
	.uleb128 0x7
	.string	"au8Pair"
	.byte	0xc
	.byte	0x35
	.uaword	0x303c
	.byte	0x8
	.byte	0
	.uleb128 0x12
	.uaword	0x5df
	.uaword	0x304c
	.uleb128 0x13
	.uaword	0x6dd
	.byte	0x1f
	.byte	0
	.uleb128 0x4
	.string	"TDatasetBlockInfo"
	.byte	0xc
	.byte	0x36
	.uaword	0x3008
	.uleb128 0x2
	.byte	0x1
	.byte	0xd
	.byte	0x2d
	.uaword	0x3110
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
	.byte	0xd
	.byte	0x36
	.uaword	0x3065
	.uleb128 0x2
	.byte	0x1
	.byte	0xd
	.byte	0x3a
	.uaword	0x319a
	.uleb128 0x3
	.string	"DATASET_SYNC_WAIT"
	.sleb128 0
	.uleb128 0x3
	.string	"DATASET_SYNC_OK"
	.sleb128 1
	.uleb128 0x3
	.string	"DATASET_SYNC_TIMEOUT"
	.sleb128 2
	.uleb128 0x3
	.string	"DATASET_SYNC_INVALID"
	.sleb128 3
	.uleb128 0x3
	.string	"DATASET_SYNC_VERSION"
	.sleb128 4
	.byte	0
	.uleb128 0x4
	.string	"EDatasetSyncState"
	.byte	0xd
	.byte	0x40
	.uaword	0x3126
	.uleb128 0x2
	.byte	0x1
	.byte	0xd
	.byte	0x44
	.uaword	0x3211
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
	.byte	0xd
	.byte	0x48
	.uaword	0x31b3
	.uleb128 0x2
	.byte	0x1
	.byte	0xd
	.byte	0x4c
	.uaword	0x329a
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
	.byte	0xd
	.byte	0x51
	.uaword	0x322a
	.uleb128 0x2
	.byte	0x1
	.byte	0xd
	.byte	0x55
	.uaword	0x331d
	.uleb128 0x3
	.string	"DATASET_TRAP_NOT_READ"
	.sleb128 0
	.uleb128 0x3
	.string	"DATASET_TRAP_EMPTY"
	.sleb128 1
	.uleb128 0x3
	.string	"DATASET_TRAP_RECORD"
	.sleb128 2
	.uleb128 0x3
	.string	"DATASET_TRAP_READ_FAILED"
	.sleb128 3
	.byte	0
	.uleb128 0x4
	.string	"EDatasetTrapRead"
	.byte	0xd
	.byte	0x5a
	.uaword	0x32b6
	.uleb128 0x6
	.byte	0x10
	.byte	0xd
	.byte	0x5d
	.uaword	0x338a
	.uleb128 0x7
	.string	"ptList"
	.byte	0xd
	.byte	0x5f
	.uaword	0x2d83
	.byte	0
	.uleb128 0x7
	.string	"pu32StoredCrc"
	.byte	0xd
	.byte	0x60
	.uaword	0x338a
	.byte	0x4
	.uleb128 0x7
	.string	"pu32StoredRevision"
	.byte	0xd
	.byte	0x61
	.uaword	0x338a
	.byte	0x8
	.uleb128 0x8
	.uaword	.LASF2
	.byte	0xd
	.byte	0x62
	.uaword	0x609
	.byte	0xc
	.byte	0
	.uleb128 0x15
	.byte	0x4
	.uaword	0x649
	.uleb128 0x4
	.string	"TDatasetListCfg"
	.byte	0xd
	.byte	0x63
	.uaword	0x3335
	.uleb128 0x6
	.byte	0x28
	.byte	0xd
	.byte	0x65
	.uaword	0x345e
	.uleb128 0x7
	.string	"tFormat"
	.byte	0xd
	.byte	0x67
	.uaword	0x2ff0
	.byte	0
	.uleb128 0x7
	.string	"u32FlashAddress"
	.byte	0xd
	.byte	0x68
	.uaword	0x649
	.byte	0x10
	.uleb128 0x7
	.string	"pctLists"
	.byte	0xd
	.byte	0x69
	.uaword	0x345e
	.byte	0x14
	.uleb128 0x7
	.string	"u16ListCount"
	.byte	0xd
	.byte	0x6a
	.uaword	0x609
	.byte	0x18
	.uleb128 0x7
	.string	"cppvParameters"
	.byte	0xd
	.byte	0x6b
	.uaword	0x3469
	.byte	0x1c
	.uleb128 0x7
	.string	"pcu8PartNumber"
	.byte	0xd
	.byte	0x6c
	.uaword	0x2fdf
	.byte	0x20
	.uleb128 0x7
	.string	"u16PartNumberSize"
	.byte	0xd
	.byte	0x6d
	.uaword	0x609
	.byte	0x24
	.uleb128 0x7
	.string	"u8PeerPartition"
	.byte	0xd
	.byte	0x6e
	.uaword	0x5df
	.byte	0x26
	.byte	0
	.uleb128 0x15
	.byte	0x4
	.uaword	0x3464
	.uleb128 0x11
	.uaword	0x3390
	.uleb128 0x15
	.byte	0x4
	.uaword	0x2dd6
	.uleb128 0x4
	.string	"TDatasetCfg"
	.byte	0xd
	.byte	0x6f
	.uaword	0x33a7
	.uleb128 0x14
	.uahalf	0xfdc
	.byte	0xd
	.byte	0x71
	.uaword	0x357b
	.uleb128 0x7
	.string	"pctCfg"
	.byte	0xd
	.byte	0x73
	.uaword	0x357b
	.byte	0
	.uleb128 0x7
	.string	"tBlock"
	.byte	0xd
	.byte	0x74
	.uaword	0x304c
	.byte	0x4
	.uleb128 0x7
	.string	"au32Values"
	.byte	0xd
	.byte	0x75
	.uaword	0x3586
	.byte	0x2c
	.uleb128 0x19
	.string	"eStatus"
	.byte	0xd
	.byte	0x76
	.uaword	0x3110
	.uahalf	0xfcc
	.uleb128 0x19
	.string	"eReadResult"
	.byte	0xd
	.byte	0x77
	.uaword	0x59a
	.uahalf	0xfce
	.uleb128 0x19
	.string	"u16InvalidRow"
	.byte	0xd
	.byte	0x78
	.uaword	0x609
	.uahalf	0xfd0
	.uleb128 0x19
	.string	"u16StoreRequest"
	.byte	0xd
	.byte	0x79
	.uaword	0x609
	.uahalf	0xfd2
	.uleb128 0x19
	.string	"u16ListIndex"
	.byte	0xd
	.byte	0x7a
	.uaword	0x609
	.uahalf	0xfd4
	.uleb128 0x19
	.string	"u16FirstValue"
	.byte	0xd
	.byte	0x7b
	.uaword	0x609
	.uahalf	0xfd6
	.uleb128 0x19
	.string	"boMapped"
	.byte	0xd
	.byte	0x7c
	.uaword	0x5cf
	.uahalf	0xfd8
	.uleb128 0x19
	.string	"boStorePending"
	.byte	0xd
	.byte	0x7d
	.uaword	0x5cf
	.uahalf	0xfd9
	.uleb128 0x19
	.string	"boReady"
	.byte	0xd
	.byte	0x7e
	.uaword	0x5cf
	.uahalf	0xfda
	.byte	0
	.uleb128 0x15
	.byte	0x4
	.uaword	0x3581
	.uleb128 0x11
	.uaword	0x346f
	.uleb128 0x12
	.uaword	0x649
	.uaword	0x3597
	.uleb128 0x1a
	.uaword	0x6dd
	.uahalf	0x3e7
	.byte	0
	.uleb128 0x4
	.string	"TDataset"
	.byte	0xd
	.byte	0x7f
	.uaword	0x3482
	.uleb128 0x6
	.byte	0x8
	.byte	0xd
	.byte	0x81
	.uaword	0x35e9
	.uleb128 0x7
	.string	"pvList"
	.byte	0xd
	.byte	0x83
	.uaword	0x9ce
	.byte	0
	.uleb128 0x7
	.string	"u8UpdateCount"
	.byte	0xd
	.byte	0x84
	.uaword	0x5df
	.byte	0x4
	.uleb128 0x7
	.string	"boRequested"
	.byte	0xd
	.byte	0x85
	.uaword	0x5cf
	.byte	0x5
	.byte	0
	.uleb128 0x4
	.string	"TDatasetSync"
	.byte	0xd
	.byte	0x86
	.uaword	0x35a7
	.uleb128 0x6
	.byte	0x14
	.byte	0xd
	.byte	0x8a
	.uaword	0x36ad
	.uleb128 0x7
	.string	"tTimer"
	.byte	0xd
	.byte	0x8c
	.uaword	0x2e09
	.byte	0
	.uleb128 0x7
	.string	"eCreateResult"
	.byte	0xd
	.byte	0x8d
	.uaword	0x59a
	.byte	0x8
	.uleb128 0x7
	.string	"eTimerResult"
	.byte	0xd
	.byte	0x8e
	.uaword	0x59a
	.byte	0xa
	.uleb128 0x7
	.string	"eStep"
	.byte	0xd
	.byte	0x8f
	.uaword	0x329a
	.byte	0xc
	.uleb128 0x8
	.uaword	.LASF4
	.byte	0xd
	.byte	0x90
	.uaword	0x3211
	.byte	0xd
	.uleb128 0x7
	.string	"ePeerHandled"
	.byte	0xd
	.byte	0x91
	.uaword	0x3211
	.byte	0xe
	.uleb128 0x7
	.string	"u16Calls"
	.byte	0xd
	.byte	0x92
	.uaword	0x609
	.byte	0x10
	.uleb128 0x7
	.string	"boCreateAttempted"
	.byte	0xd
	.byte	0x93
	.uaword	0x5cf
	.byte	0x12
	.uleb128 0x7
	.string	"boWaitDone"
	.byte	0xd
	.byte	0x94
	.uaword	0x5cf
	.byte	0x13
	.byte	0
	.uleb128 0x4
	.string	"TDatasetLifecycle"
	.byte	0xd
	.byte	0x95
	.uaword	0x35fd
	.uleb128 0x6
	.byte	0x14
	.byte	0xd
	.byte	0x99
	.uaword	0x375d
	.uleb128 0x7
	.string	"u32Deadd"
	.byte	0xd
	.byte	0x9b
	.uaword	0x649
	.byte	0
	.uleb128 0x7
	.string	"u32Dstr"
	.byte	0xd
	.byte	0x9c
	.uaword	0x649
	.byte	0x4
	.uleb128 0x7
	.string	"u32Datr"
	.byte	0xd
	.byte	0x9d
	.uaword	0x649
	.byte	0x8
	.uleb128 0x7
	.string	"u8Type"
	.byte	0xd
	.byte	0x9e
	.uaword	0x5df
	.byte	0xc
	.uleb128 0x7
	.string	"u8Origin"
	.byte	0xd
	.byte	0x9f
	.uaword	0x5df
	.byte	0xd
	.uleb128 0x7
	.string	"u8Core"
	.byte	0xd
	.byte	0xa0
	.uaword	0x5df
	.byte	0xe
	.uleb128 0x7
	.string	"u8Tcn"
	.byte	0xd
	.byte	0xa1
	.uaword	0x5df
	.byte	0xf
	.uleb128 0x7
	.string	"u8Tin"
	.byte	0xd
	.byte	0xa2
	.uaword	0x5df
	.byte	0x10
	.uleb128 0x7
	.string	"u8TtcTrap"
	.byte	0xd
	.byte	0xa3
	.uaword	0x5df
	.byte	0x11
	.byte	0
	.uleb128 0x4
	.string	"TDatasetTrapRecord"
	.byte	0xd
	.byte	0xa4
	.uaword	0x36c6
	.uleb128 0x12
	.uaword	0x5df
	.uaword	0x3787
	.uleb128 0x13
	.uaword	0x6dd
	.byte	0xf
	.byte	0
	.uleb128 0x6
	.byte	0x68
	.byte	0xe
	.byte	0x2f
	.uaword	0x37e4
	.uleb128 0x8
	.uaword	.LASF5
	.byte	0xe
	.byte	0x31
	.uaword	0x2d64
	.byte	0
	.uleb128 0x8
	.uaword	.LASF6
	.byte	0xe
	.byte	0x32
	.uaword	0x5cf
	.byte	0x3c
	.uleb128 0x8
	.uaword	.LASF7
	.byte	0xe
	.byte	0x33
	.uaword	0x649
	.byte	0x40
	.uleb128 0x8
	.uaword	.LASF8
	.byte	0xe
	.byte	0x34
	.uaword	0x3777
	.byte	0x44
	.uleb128 0x8
	.uaword	.LASF9
	.byte	0xe
	.byte	0x35
	.uaword	0x3777
	.byte	0x54
	.uleb128 0x8
	.uaword	.LASF10
	.byte	0xe
	.byte	0x36
	.uaword	0x5df
	.byte	0x64
	.uleb128 0x8
	.uaword	.LASF11
	.byte	0xe
	.byte	0x37
	.uaword	0x5df
	.byte	0x65
	.byte	0
	.uleb128 0x4
	.string	"TDbRamSharedParameters"
	.byte	0xe
	.byte	0x38
	.uaword	0x3787
	.uleb128 0x6
	.byte	0x54
	.byte	0xe
	.byte	0x3a
	.uaword	0x3990
	.uleb128 0x8
	.uaword	.LASF5
	.byte	0xe
	.byte	0x3c
	.uaword	0x2d64
	.byte	0
	.uleb128 0x7
	.string	"i16RetValReadParameters"
	.byte	0xe
	.byte	0x3d
	.uaword	0x62e
	.byte	0x3c
	.uleb128 0x7
	.string	"u16IndexParamValueInvalid"
	.byte	0xe
	.byte	0x3e
	.uaword	0x609
	.byte	0x3e
	.uleb128 0x7
	.string	"boIntFlashParamCopied"
	.byte	0xe
	.byte	0x3f
	.uaword	0x5cf
	.byte	0x40
	.uleb128 0x7
	.string	"boIoDdiBrblExists"
	.byte	0xe
	.byte	0x40
	.uaword	0x5cf
	.byte	0x41
	.uleb128 0x7
	.string	"i16RetValSwitchToBootloader"
	.byte	0xe
	.byte	0x41
	.uaword	0x62e
	.byte	0x42
	.uleb128 0x7
	.string	"boUdsBrblReady"
	.byte	0xe
	.byte	0x42
	.uaword	0x5cf
	.byte	0x44
	.uleb128 0x7
	.string	"i16RetValBrblValidate"
	.byte	0xe
	.byte	0x43
	.uaword	0x62e
	.byte	0x46
	.uleb128 0x7
	.string	"i16RetValBrblKeyRead"
	.byte	0xe
	.byte	0x44
	.uaword	0x62e
	.byte	0x48
	.uleb128 0x7
	.string	"i16RetValUdsCallbacks"
	.byte	0xe
	.byte	0x45
	.uaword	0x62e
	.byte	0x4a
	.uleb128 0x7
	.string	"u8CurrentLevelAccess"
	.byte	0xe
	.byte	0x46
	.uaword	0x5df
	.byte	0x4c
	.uleb128 0x7
	.string	"i16RetValPtcUdsConfigureBootloaderSwitch"
	.byte	0xe
	.byte	0x47
	.uaword	0x62e
	.byte	0x4e
	.uleb128 0x7
	.string	"u8CurrentDiagSession"
	.byte	0xe
	.byte	0x48
	.uaword	0x5df
	.byte	0x50
	.byte	0
	.uleb128 0x4
	.string	"TDbRamReturnValues"
	.byte	0xe
	.byte	0x49
	.uaword	0x3802
	.uleb128 0x6
	.byte	0x50
	.byte	0xe
	.byte	0x5f
	.uaword	0x39d6
	.uleb128 0x8
	.uaword	.LASF5
	.byte	0xe
	.byte	0x61
	.uaword	0x2d64
	.byte	0
	.uleb128 0x7
	.string	"au8EcuTrapInfo"
	.byte	0xe
	.byte	0x62
	.uaword	0x39d6
	.byte	0x3c
	.byte	0
	.uleb128 0x12
	.uaword	0x5df
	.uaword	0x39e6
	.uleb128 0x13
	.uaword	0x6dd
	.byte	0x13
	.byte	0
	.uleb128 0x4
	.string	"TDbRamEcuDiagnostic"
	.byte	0xe
	.byte	0x63
	.uaword	0x39aa
	.uleb128 0x6
	.byte	0x68
	.byte	0xf
	.byte	0x34
	.uaword	0x3a91
	.uleb128 0x8
	.uaword	.LASF5
	.byte	0xf
	.byte	0x36
	.uaword	0x2d64
	.byte	0
	.uleb128 0x8
	.uaword	.LASF6
	.byte	0xf
	.byte	0x37
	.uaword	0x5cf
	.byte	0x3c
	.uleb128 0x8
	.uaword	.LASF7
	.byte	0xf
	.byte	0x38
	.uaword	0x649
	.byte	0x40
	.uleb128 0x8
	.uaword	.LASF8
	.byte	0xf
	.byte	0x39
	.uaword	0x3777
	.byte	0x44
	.uleb128 0x8
	.uaword	.LASF9
	.byte	0xf
	.byte	0x3a
	.uaword	0x3777
	.byte	0x54
	.uleb128 0x7
	.string	"u8DatasetStatus"
	.byte	0xf
	.byte	0x3b
	.uaword	0x5df
	.byte	0x64
	.uleb128 0x7
	.string	"u8DatasetSyncState"
	.byte	0xf
	.byte	0x3c
	.uaword	0x5df
	.byte	0x65
	.uleb128 0x8
	.uaword	.LASF10
	.byte	0xf
	.byte	0x3d
	.uaword	0x5df
	.byte	0x66
	.uleb128 0x8
	.uaword	.LASF11
	.byte	0xf
	.byte	0x3e
	.uaword	0x5df
	.byte	0x67
	.byte	0
	.uleb128 0x4
	.string	"TDbRamDatasetStatusApp02"
	.byte	0xf
	.byte	0x3f
	.uaword	0x3a01
	.uleb128 0x14
	.uahalf	0x144
	.byte	0x10
	.byte	0x19
	.uaword	0x3af9
	.uleb128 0x7
	.string	"achName"
	.byte	0x10
	.byte	0x1b
	.uaword	0x240c
	.byte	0
	.uleb128 0x7
	.string	"eBloProc"
	.byte	0x10
	.byte	0x1c
	.uaword	0x247b
	.byte	0x21
	.uleb128 0x7
	.string	"u8ErrCnt"
	.byte	0x10
	.byte	0x1e
	.uaword	0x5df
	.byte	0x22
	.uleb128 0x8
	.uaword	.LASF1
	.byte	0x10
	.byte	0x20
	.uaword	0x3af9
	.byte	0x24
	.byte	0
	.uleb128 0x12
	.uaword	0x999
	.uaword	0x3b09
	.uleb128 0x13
	.uaword	0x6dd
	.byte	0x7
	.byte	0
	.uleb128 0x4
	.string	"TErrCfg"
	.byte	0x10
	.byte	0x21
	.uaword	0x3ab1
	.uleb128 0x6
	.byte	0x8
	.byte	0x10
	.byte	0x24
	.uaword	0x3b70
	.uleb128 0x7
	.string	"eBehProc"
	.byte	0x10
	.byte	0x26
	.uaword	0x247b
	.byte	0
	.uleb128 0x7
	.string	"boIgnoreDiagTime"
	.byte	0x10
	.byte	0x27
	.uaword	0x5cf
	.byte	0x1
	.uleb128 0x7
	.string	"tBehErrCntl"
	.byte	0x10
	.byte	0x28
	.uaword	0x24c5
	.byte	0x2
	.uleb128 0x7
	.string	"u8SetErr"
	.byte	0x10
	.byte	0x29
	.uaword	0x5df
	.byte	0x6
	.byte	0
	.uleb128 0x4
	.string	"TErrInp"
	.byte	0x10
	.byte	0x2a
	.uaword	0x3b18
	.uleb128 0x6
	.byte	0xe
	.byte	0x10
	.byte	0x2d
	.uaword	0x3baf
	.uleb128 0x7
	.string	"eBehProcSta"
	.byte	0x10
	.byte	0x2f
	.uaword	0x247b
	.byte	0
	.uleb128 0x7
	.string	"tBehErrSta"
	.byte	0x10
	.byte	0x30
	.uaword	0x256f
	.byte	0x2
	.byte	0
	.uleb128 0x4
	.string	"TErrOut"
	.byte	0x10
	.byte	0x31
	.uaword	0x3b7f
	.uleb128 0x6
	.byte	0xc
	.byte	0x10
	.byte	0x34
	.uaword	0x3bf0
	.uleb128 0x7
	.string	"cptCfg"
	.byte	0x10
	.byte	0x36
	.uaword	0x3bf0
	.byte	0
	.uleb128 0x7
	.string	"pvObj"
	.byte	0x10
	.byte	0x37
	.uaword	0x9ce
	.byte	0x4
	.uleb128 0x8
	.uaword	.LASF0
	.byte	0x10
	.byte	0x38
	.uaword	0x609
	.byte	0x8
	.byte	0
	.uleb128 0x15
	.byte	0x4
	.uaword	0x3bf6
	.uleb128 0x11
	.uaword	0x3b09
	.uleb128 0x4
	.string	"TErrAdr"
	.byte	0x10
	.byte	0x39
	.uaword	0x3bbe
	.uleb128 0x6
	.byte	0x24
	.byte	0x10
	.byte	0x3c
	.uaword	0x3c3b
	.uleb128 0x7
	.string	"tInp"
	.byte	0x10
	.byte	0x3e
	.uaword	0x3b70
	.byte	0
	.uleb128 0x7
	.string	"tOut"
	.byte	0x10
	.byte	0x3f
	.uaword	0x3baf
	.byte	0x8
	.uleb128 0x7
	.string	"tXAdr"
	.byte	0x10
	.byte	0x40
	.uaword	0x3bfb
	.byte	0x18
	.byte	0
	.uleb128 0x4
	.string	"TBloErr"
	.byte	0x10
	.byte	0x41
	.uaword	0x3c0a
	.uleb128 0x2
	.byte	0x1
	.byte	0x11
	.byte	0x2b
	.uaword	0x3db6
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
	.byte	0x12
	.byte	0x29
	.uaword	0x3e35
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
	.uleb128 0x2
	.byte	0x1
	.byte	0x13
	.byte	0x18
	.uaword	0x3ebb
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
	.byte	0x14
	.byte	0x18
	.uaword	0x3f94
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
	.uleb128 0x15
	.byte	0x4
	.uaword	0x5df
	.uleb128 0xd
	.string	"_Sizet"
	.byte	0x15
	.uahalf	0x1df
	.uaword	0x6bc
	.uleb128 0x4
	.string	"size_t"
	.byte	0x16
	.byte	0x18
	.uaword	0x3f9a
	.uleb128 0x2
	.byte	0x2
	.byte	0x1
	.byte	0x22
	.uaword	0x3fdd
	.uleb128 0x3
	.string	"DATASET_RETURN_TIMEOUT_MS"
	.sleb128 2000
	.byte	0
	.uleb128 0x1b
	.string	"vDatasetAppTrapApply"
	.byte	0x1
	.byte	0x47
	.byte	0x1
	.uaword	.LFB0
	.uaword	.LFE0
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x4028
	.uleb128 0x1c
	.uaword	.LASF12
	.byte	0x1
	.byte	0x47
	.uaword	0x59a
	.byte	0x1
	.byte	0x54
	.uleb128 0x1d
	.string	"pctRecord"
	.byte	0x1
	.byte	0x47
	.uaword	0x4028
	.uaword	.LLST0
	.byte	0
	.uleb128 0x15
	.byte	0x4
	.uaword	0x402e
	.uleb128 0x11
	.uaword	0x375d
	.uleb128 0x1b
	.string	"vDatasetTrapPutU32"
	.byte	0x1
	.byte	0xa0
	.byte	0x1
	.uaword	.LFB2
	.uaword	.LFE2
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x407f
	.uleb128 0x1e
	.string	"pu8Target"
	.byte	0x1
	.byte	0xa0
	.uaword	0x3f94
	.byte	0x1
	.byte	0x64
	.uleb128 0x1e
	.string	"u32Value"
	.byte	0x1
	.byte	0xa0
	.uaword	0x649
	.byte	0x1
	.byte	0x54
	.byte	0
	.uleb128 0x1b
	.string	"vDatasetTrapPublish"
	.byte	0x1
	.byte	0xae
	.byte	0x1
	.uaword	.LFB3
	.uaword	.LFE3
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x40ff
	.uleb128 0x1f
	.string	"pau8Did"
	.byte	0x1
	.byte	0xb1
	.uaword	0x40ff
	.uleb128 0x1f
	.string	"pu8Did"
	.byte	0x1
	.byte	0xb2
	.uaword	0x410a
	.uleb128 0x20
	.uaword	.LVL5
	.uaword	0x4033
	.uaword	0x40d8
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x3
	.byte	0x8f
	.sleb128 68
	.byte	0
	.uleb128 0x20
	.uaword	.LVL6
	.uaword	0x4033
	.uaword	0x40ed
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x3
	.byte	0x8f
	.sleb128 72
	.byte	0
	.uleb128 0x22
	.uaword	.LVL7
	.uaword	0x4033
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x3
	.byte	0x8f
	.sleb128 76
	.byte	0
	.byte	0
	.uleb128 0x11
	.uaword	0x4104
	.uleb128 0x15
	.byte	0x4
	.uaword	0x39d6
	.uleb128 0x11
	.uaword	0x3f94
	.uleb128 0x1b
	.string	"vDatasetPublishLifecycle"
	.byte	0x1
	.byte	0xcb
	.byte	0x1
	.uaword	.LFB4
	.uaword	.LFE4
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x414c
	.uleb128 0x22
	.uaword	.LVL8
	.uaword	0x4c1e
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8c
	.sleb128 0
	.byte	0
	.byte	0
	.uleb128 0x1b
	.string	"vDatasetPublish"
	.byte	0x1
	.byte	0xd9
	.byte	0x1
	.uaword	.LFB5
	.uaword	.LFE5
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x4230
	.uleb128 0x23
	.uaword	.LASF13
	.byte	0x1
	.byte	0xd9
	.uaword	0x5cf
	.uaword	.LLST1
	.uleb128 0x1d
	.string	"boApplied"
	.byte	0x1
	.byte	0xd9
	.uaword	0x5cf
	.uaword	.LLST2
	.uleb128 0x24
	.uaword	.LASF3
	.byte	0x1
	.byte	0xdb
	.uaword	0x2f5f
	.byte	0x1
	.byte	0x58
	.uleb128 0x25
	.string	"u32Half"
	.byte	0x1
	.byte	0xdc
	.uaword	0x2f5f
	.byte	0x10
	.uleb128 0x26
	.uaword	.LVL11
	.uaword	0x410f
	.uleb128 0x20
	.uaword	.LVL12
	.uaword	0x4c58
	.uaword	0x41d8
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x40
	.uleb128 0x21
	.byte	0x1
	.byte	0x65
	.byte	0x2
	.byte	0x8c
	.sleb128 0
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0
	.uleb128 0x20
	.uaword	.LVL13
	.uaword	0x4c58
	.uaword	0x41f7
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x40
	.uleb128 0x21
	.byte	0x1
	.byte	0x65
	.byte	0x2
	.byte	0x8c
	.sleb128 16
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8d
	.sleb128 16
	.byte	0
	.uleb128 0x20
	.uaword	.LVL14
	.uaword	0x4c7d
	.uaword	0x4215
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x1
	.byte	0x40
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8c
	.sleb128 0
	.byte	0
	.uleb128 0x22
	.uaword	.LVL15
	.uaword	0x4c7d
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x1
	.byte	0x40
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8c
	.sleb128 16
	.byte	0
	.byte	0
	.uleb128 0x27
	.string	"vDatasetReceive"
	.byte	0x1
	.uahalf	0x145
	.byte	0x1
	.uaword	.LFB9
	.uaword	.LFE9
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x4313
	.uleb128 0x28
	.string	"boShutdown"
	.byte	0x1
	.uahalf	0x145
	.uaword	0x5cf
	.uaword	.LLST3
	.uleb128 0x29
	.uaword	.LASF12
	.byte	0x1
	.uahalf	0x147
	.uaword	0x4313
	.uaword	.LLST4
	.uleb128 0x2a
	.string	"eStepBefore"
	.byte	0x1
	.uahalf	0x148
	.uaword	0x329a
	.uaword	.LLST5
	.uleb128 0x2a
	.string	"u16MaxCalls"
	.byte	0x1
	.uahalf	0x149
	.uaword	0x2d7e
	.uaword	.LLST6
	.uleb128 0x20
	.uaword	.LVL17
	.uaword	0x4ca2
	.uaword	0x42c2
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	m_tSync
	.byte	0
	.uleb128 0x20
	.uaword	.LVL20
	.uaword	0x4cc9
	.uaword	0x42d7
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x3
	.byte	0xa
	.uahalf	0x7d0
	.byte	0
	.uleb128 0x20
	.uaword	.LVL24
	.uaword	0x4cf3
	.uaword	0x42f1
	.uleb128 0x21
	.byte	0x1
	.byte	0x56
	.byte	0x2
	.byte	0x79
	.sleb128 0
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0
	.uleb128 0x22
	.uaword	.LVL25
	.uaword	0x4d35
	.uleb128 0x21
	.byte	0x1
	.byte	0x66
	.byte	0x3
	.byte	0x8c
	.sleb128 84
	.uleb128 0x21
	.byte	0x1
	.byte	0x65
	.byte	0x3
	.byte	0x8c
	.sleb128 68
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	m_tDataset+4
	.byte	0
	.byte	0
	.uleb128 0x11
	.uaword	0x59a
	.uleb128 0x27
	.string	"vDatasetReport"
	.byte	0x1
	.uahalf	0x180
	.byte	0x1
	.uaword	.LFB10
	.uaword	.LFE10
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x4577
	.uleb128 0x2a
	.string	"eLocal"
	.byte	0x1
	.uahalf	0x182
	.uaword	0x3110
	.uaword	.LLST7
	.uleb128 0x2a
	.string	"ePeer"
	.byte	0x1
	.uahalf	0x183
	.uaword	0x2407
	.uaword	.LLST8
	.uleb128 0x20
	.uaword	.LVL30
	.uaword	0x4d74
	.uaword	0x437b
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x4
	.byte	0x78
	.sleb128 0
	.byte	0x32
	.byte	0x29
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.byte	0
	.uleb128 0x20
	.uaword	.LVL31
	.uaword	0x4d74
	.uaword	0x4396
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x4
	.byte	0x78
	.sleb128 0
	.byte	0x33
	.byte	0x29
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x31
	.byte	0
	.uleb128 0x20
	.uaword	.LVL32
	.uaword	0x4d74
	.uaword	0x43b1
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x4
	.byte	0x78
	.sleb128 0
	.byte	0x34
	.byte	0x29
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x32
	.byte	0
	.uleb128 0x20
	.uaword	.LVL33
	.uaword	0x4d74
	.uaword	0x43cc
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x4
	.byte	0x78
	.sleb128 0
	.byte	0x35
	.byte	0x29
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x33
	.byte	0
	.uleb128 0x20
	.uaword	.LVL34
	.uaword	0x4d74
	.uaword	0x43e7
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x4
	.byte	0x78
	.sleb128 0
	.byte	0x36
	.byte	0x29
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x34
	.byte	0
	.uleb128 0x20
	.uaword	.LVL35
	.uaword	0x4d74
	.uaword	0x4402
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x4
	.byte	0x78
	.sleb128 0
	.byte	0x37
	.byte	0x29
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x35
	.byte	0
	.uleb128 0x20
	.uaword	.LVL36
	.uaword	0x4d74
	.uaword	0x4423
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x4
	.byte	0x7f
	.sleb128 0
	.byte	0x32
	.byte	0x29
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0
	.uleb128 0x20
	.uaword	.LVL37
	.uaword	0x4d74
	.uaword	0x4444
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x4
	.byte	0x7f
	.sleb128 0
	.byte	0x33
	.byte	0x29
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x31
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0
	.uleb128 0x20
	.uaword	.LVL38
	.uaword	0x4d74
	.uaword	0x4465
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x4
	.byte	0x7f
	.sleb128 0
	.byte	0x34
	.byte	0x29
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x32
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0
	.uleb128 0x20
	.uaword	.LVL39
	.uaword	0x4d74
	.uaword	0x4486
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x4
	.byte	0x7f
	.sleb128 0
	.byte	0x35
	.byte	0x29
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x33
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0
	.uleb128 0x20
	.uaword	.LVL40
	.uaword	0x4d74
	.uaword	0x44a7
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x4
	.byte	0x7f
	.sleb128 0
	.byte	0x36
	.byte	0x29
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x34
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0
	.uleb128 0x20
	.uaword	.LVL41
	.uaword	0x4d74
	.uaword	0x44c8
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x4
	.byte	0x7f
	.sleb128 0
	.byte	0x37
	.byte	0x29
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x35
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0
	.uleb128 0x20
	.uaword	.LVL43
	.uaword	0x4d74
	.uaword	0x44db
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.byte	0
	.uleb128 0x20
	.uaword	.LVL44
	.uaword	0x4d74
	.uaword	0x44ee
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x31
	.byte	0
	.uleb128 0x20
	.uaword	.LVL45
	.uaword	0x4d74
	.uaword	0x4501
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x32
	.byte	0
	.uleb128 0x20
	.uaword	.LVL46
	.uaword	0x4d74
	.uaword	0x451a
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8c
	.sleb128 0
	.byte	0
	.uleb128 0x20
	.uaword	.LVL47
	.uaword	0x4d74
	.uaword	0x4533
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x31
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8c
	.sleb128 0
	.byte	0
	.uleb128 0x26
	.uaword	.LVL48
	.uaword	0x4da5
	.uleb128 0x20
	.uaword	.LVL49
	.uaword	0x4da5
	.uaword	0x4550
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0
	.uleb128 0x26
	.uaword	.LVL50
	.uaword	0x4da5
	.uleb128 0x20
	.uaword	.LVL51
	.uaword	0x4da5
	.uaword	0x456d
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8c
	.sleb128 0
	.byte	0
	.uleb128 0x26
	.uaword	.LVL52
	.uaword	0x407f
	.byte	0
	.uleb128 0x2b
	.byte	0x1
	.string	"vDatasetAppTrapCheck"
	.byte	0x1
	.byte	0x71
	.byte	0x1
	.uaword	.LFB1
	.uaword	.LFE1
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x464a
	.uleb128 0x2c
	.string	"tStatus"
	.byte	0x1
	.byte	0x74
	.uaword	0x21cf
	.byte	0x2
	.byte	0x8e
	.sleb128 -4
	.uleb128 0x2c
	.string	"tInfo"
	.byte	0x1
	.byte	0x75
	.uaword	0x23f1
	.byte	0x2
	.byte	0x8e
	.sleb128 -20
	.uleb128 0x2c
	.string	"tRecord"
	.byte	0x1
	.byte	0x76
	.uaword	0x375d
	.byte	0x2
	.byte	0x8e
	.sleb128 -40
	.uleb128 0x2d
	.uaword	.LASF12
	.byte	0x1
	.byte	0x77
	.uaword	0x59a
	.uaword	.LLST9
	.uleb128 0x20
	.uaword	.LVL53
	.uaword	0x4c7d
	.uaword	0x4601
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x1
	.byte	0x34
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8e
	.sleb128 -4
	.byte	0
	.uleb128 0x20
	.uaword	.LVL54
	.uaword	0x4c7d
	.uaword	0x461f
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x1
	.byte	0x40
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8e
	.sleb128 -20
	.byte	0
	.uleb128 0x20
	.uaword	.LVL55
	.uaword	0x4dc1
	.uaword	0x4639
	.uleb128 0x21
	.byte	0x1
	.byte	0x65
	.byte	0x2
	.byte	0x8e
	.sleb128 -20
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8e
	.sleb128 -4
	.byte	0
	.uleb128 0x22
	.uaword	.LVL56
	.uaword	0x3fdd
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8e
	.sleb128 -40
	.byte	0
	.byte	0
	.uleb128 0x2b
	.byte	0x1
	.string	"vDatasetAppInvalidate"
	.byte	0x1
	.byte	0xf9
	.byte	0x1
	.uaword	.LFB6
	.uaword	.LFE6
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x4689
	.uleb128 0x22
	.uaword	.LVL57
	.uaword	0x414c
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x1
	.byte	0x30
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.byte	0
	.byte	0
	.uleb128 0x2e
	.byte	0x1
	.string	"eDatasetAppStartUp"
	.byte	0x1
	.uahalf	0x106
	.byte	0x1
	.uaword	0x59a
	.uaword	.LFB7
	.uaword	.LFE7
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x46d2
	.uleb128 0x22
	.uaword	.LVL58
	.uaword	0x4dfb
	.uleb128 0x21
	.byte	0x1
	.byte	0x65
	.byte	0x5
	.byte	0x3
	.uaword	.LC0
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	m_tLife
	.byte	0
	.byte	0
	.uleb128 0x2f
	.byte	0x1
	.string	"vDatasetAppInit"
	.byte	0x1
	.uahalf	0x10f
	.byte	0x1
	.uaword	.LFB8
	.uaword	.LFE8
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x476a
	.uleb128 0x20
	.uaword	.LVL59
	.uaword	0x4e2c
	.uaword	0x470e
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	m_tLife
	.byte	0
	.uleb128 0x20
	.uaword	.LVL60
	.uaword	0x414c
	.uaword	0x4726
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x1
	.byte	0x30
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.byte	0
	.uleb128 0x20
	.uaword	.LVL61
	.uaword	0x4c7d
	.uaword	0x4746
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x3
	.byte	0xa
	.uahalf	0xfdc
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8f
	.sleb128 0
	.byte	0
	.uleb128 0x20
	.uaword	.LVL62
	.uaword	0x4e52
	.uaword	0x4759
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.byte	0
	.uleb128 0x22
	.uaword	.LVL63
	.uaword	0x4e7f
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8f
	.sleb128 0
	.byte	0
	.byte	0
	.uleb128 0x2f
	.byte	0x1
	.string	"vDatasetAppRun"
	.byte	0x1
	.uahalf	0x1b9
	.byte	0x1
	.uaword	.LFB11
	.uaword	.LFE11
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x480e
	.uleb128 0x2a
	.string	"boWasReady"
	.byte	0x1
	.uahalf	0x1bb
	.uaword	0x2c70
	.uaword	.LLST10
	.uleb128 0x29
	.uaword	.LASF13
	.byte	0x1
	.uahalf	0x1bc
	.uaword	0x5cf
	.uaword	.LLST11
	.uleb128 0x20
	.uaword	.LVL65
	.uaword	0x4230
	.uaword	0x47c8
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.byte	0
	.uleb128 0x20
	.uaword	.LVL66
	.uaword	0x4ea7
	.uaword	0x47dc
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8f
	.sleb128 0
	.byte	0
	.uleb128 0x20
	.uaword	.LVL69
	.uaword	0x4ed2
	.uaword	0x47f0
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x2
	.byte	0x78
	.sleb128 0
	.byte	0
	.uleb128 0x20
	.uaword	.LVL75
	.uaword	0x414c
	.uaword	0x4804
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x2
	.byte	0x7f
	.sleb128 0
	.byte	0
	.uleb128 0x26
	.uaword	.LVL76
	.uaword	0x4318
	.byte	0
	.uleb128 0x2e
	.byte	0x1
	.string	"eDatasetAppShutDown"
	.byte	0x1
	.uahalf	0x1e9
	.byte	0x1
	.uaword	0x59a
	.uaword	.LFB12
	.uaword	.LFE12
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x48b6
	.uleb128 0x29
	.uaword	.LASF4
	.byte	0x1
	.uahalf	0x1ec
	.uaword	0x48b6
	.uaword	.LLST12
	.uleb128 0x26
	.uaword	.LVL77
	.uaword	0x4f05
	.uleb128 0x20
	.uaword	.LVL79
	.uaword	0x4f2b
	.uaword	0x4868
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8c
	.sleb128 0
	.byte	0
	.uleb128 0x26
	.uaword	.LVL80
	.uaword	0x410f
	.uleb128 0x20
	.uaword	.LVL81
	.uaword	0x4230
	.uaword	0x4884
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x31
	.byte	0
	.uleb128 0x26
	.uaword	.LVL82
	.uaword	0x410f
	.uleb128 0x20
	.uaword	.LVL83
	.uaword	0x4f60
	.uaword	0x48a1
	.uleb128 0x21
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8c
	.sleb128 0
	.byte	0
	.uleb128 0x22
	.uaword	.LVL84
	.uaword	0x414c
	.uleb128 0x21
	.byte	0x1
	.byte	0x55
	.byte	0x1
	.byte	0x30
	.uleb128 0x21
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.byte	0
	.byte	0
	.uleb128 0x11
	.uaword	0x3211
	.uleb128 0x30
	.byte	0x1
	.string	"boDatasetAppReady"
	.byte	0x1
	.uahalf	0x205
	.byte	0x1
	.uaword	0x5cf
	.uaword	.LFB13
	.uaword	.LFE13
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uleb128 0x30
	.byte	0x1
	.string	"boDatasetAppWarmResetAllowed"
	.byte	0x1
	.uahalf	0x20b
	.byte	0x1
	.uaword	0x5cf
	.uaword	.LFB14
	.uaword	.LFE14
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uleb128 0x2c
	.string	"m_tDataset"
	.byte	0x1
	.byte	0x26
	.uaword	0x3597
	.byte	0x5
	.byte	0x3
	.uaword	m_tDataset
	.uleb128 0x2c
	.string	"m_tSync"
	.byte	0x1
	.byte	0x27
	.uaword	0x35e9
	.byte	0x5
	.byte	0x3
	.uaword	m_tSync
	.uleb128 0x2c
	.string	"m_u16Age"
	.byte	0x1
	.byte	0x28
	.uaword	0x609
	.byte	0x5
	.byte	0x3
	.uaword	m_u16Age
	.uleb128 0x2c
	.string	"m_u8PeerStatus"
	.byte	0x1
	.byte	0x29
	.uaword	0x5df
	.byte	0x5
	.byte	0x3
	.uaword	m_u8PeerStatus
	.uleb128 0x2c
	.string	"m_ePeerSync"
	.byte	0x1
	.byte	0x2a
	.uaword	0x319a
	.byte	0x5
	.byte	0x3
	.uaword	m_ePeerSync
	.uleb128 0x2c
	.string	"m_boSyncConfigured"
	.byte	0x1
	.byte	0x2b
	.uaword	0x5cf
	.byte	0x5
	.byte	0x3
	.uaword	m_boSyncConfigured
	.uleb128 0x2c
	.string	"m_boPeerMatched"
	.byte	0x1
	.byte	0x2c
	.uaword	0x5cf
	.byte	0x5
	.byte	0x3
	.uaword	m_boPeerMatched
	.uleb128 0x2c
	.string	"m_boPeerReady"
	.byte	0x1
	.byte	0x2d
	.uaword	0x5cf
	.byte	0x5
	.byte	0x3
	.uaword	m_boPeerReady
	.uleb128 0x2c
	.string	"m_boReturnTimeout"
	.byte	0x1
	.byte	0x2e
	.uaword	0x5cf
	.byte	0x5
	.byte	0x3
	.uaword	m_boReturnTimeout
	.uleb128 0x2c
	.string	"m_boReturnInvalid"
	.byte	0x1
	.byte	0x2f
	.uaword	0x5cf
	.byte	0x5
	.byte	0x3
	.uaword	m_boReturnInvalid
	.uleb128 0x2c
	.string	"m_boReady"
	.byte	0x1
	.byte	0x30
	.uaword	0x5cf
	.byte	0x5
	.byte	0x3
	.uaword	m_boReady
	.uleb128 0x2c
	.string	"m_boRevoked"
	.byte	0x1
	.byte	0x32
	.uaword	0x5cf
	.byte	0x5
	.byte	0x3
	.uaword	m_boRevoked
	.uleb128 0x2c
	.string	"m_boIntegrityLost"
	.byte	0x1
	.byte	0x33
	.uaword	0x5cf
	.byte	0x5
	.byte	0x3
	.uaword	m_boIntegrityLost
	.uleb128 0x2c
	.string	"m_tLife"
	.byte	0x1
	.byte	0x34
	.uaword	0x36ad
	.byte	0x5
	.byte	0x3
	.uaword	m_tLife
	.uleb128 0x2c
	.string	"m_u8TrapLock"
	.byte	0x1
	.byte	0x36
	.uaword	0x5df
	.byte	0x5
	.byte	0x3
	.uaword	m_u8TrapLock
	.uleb128 0x2c
	.string	"m_eTrapRead"
	.byte	0x1
	.byte	0x37
	.uaword	0x331d
	.byte	0x5
	.byte	0x3
	.uaword	m_eTrapRead
	.uleb128 0x2c
	.string	"m_tTrapRecord"
	.byte	0x1
	.byte	0x38
	.uaword	0x375d
	.byte	0x5
	.byte	0x3
	.uaword	m_tTrapRecord
	.uleb128 0x31
	.string	"gApp_tCfg"
	.byte	0x9
	.byte	0xe6
	.uaword	0x29df
	.byte	0x1
	.byte	0x1
	.uleb128 0x31
	.string	"g_ctDatasetCfg"
	.byte	0xd
	.byte	0xa7
	.uaword	0x3581
	.byte	0x1
	.byte	0x1
	.uleb128 0x32
	.string	"gDb_tRamSharedParameters"
	.byte	0xe
	.uahalf	0x161
	.uaword	0x37e4
	.byte	0x1
	.byte	0x1
	.uleb128 0x32
	.string	"gDb_tRamReturnValues"
	.byte	0xe
	.uahalf	0x162
	.uaword	0x3990
	.byte	0x1
	.byte	0x1
	.uleb128 0x32
	.string	"gDb_tRamEcuDiagnostic"
	.byte	0xe
	.uahalf	0x164
	.uaword	0x39e6
	.byte	0x1
	.byte	0x1
	.uleb128 0x31
	.string	"gDbSync_tRamDatasetStatusApp02"
	.byte	0xf
	.byte	0x45
	.uaword	0x3a91
	.byte	0x1
	.byte	0x1
	.uleb128 0x31
	.string	"gErr_tDST_InvalidApp01Err"
	.byte	0x17
	.byte	0x1f
	.uaword	0x3c3b
	.byte	0x1
	.byte	0x1
	.uleb128 0x31
	.string	"gErr_tDST_Bank1_InvalidApp02Err"
	.byte	0x17
	.byte	0x21
	.uaword	0x3c3b
	.byte	0x1
	.byte	0x1
	.uleb128 0x31
	.string	"gErr_tDST_Bank2_InvalidApp02Err"
	.byte	0x17
	.byte	0x23
	.uaword	0x3c3b
	.byte	0x1
	.byte	0x1
	.uleb128 0x31
	.string	"gErr_tSYS_TrapApp01Err"
	.byte	0x17
	.byte	0x25
	.uaword	0x3c3b
	.byte	0x1
	.byte	0x1
	.uleb128 0x33
	.byte	0x1
	.string	"eDatasetLifecyclePublished"
	.byte	0xd
	.byte	0xee
	.byte	0x1
	.uaword	0x3211
	.byte	0x1
	.uaword	0x4c4d
	.uleb128 0x18
	.uaword	0x4c4d
	.byte	0
	.uleb128 0x15
	.byte	0x4
	.uaword	0x4c53
	.uleb128 0x11
	.uaword	0x36ad
	.uleb128 0x33
	.byte	0x1
	.string	"memcpy"
	.byte	0x16
	.byte	0x1e
	.byte	0x1
	.uaword	0x9ce
	.byte	0x1
	.uaword	0x4c7d
	.uleb128 0x18
	.uaword	0x9ce
	.uleb128 0x18
	.uaword	0x2d77
	.uleb128 0x18
	.uaword	0x3fa9
	.byte	0
	.uleb128 0x33
	.byte	0x1
	.string	"memset"
	.byte	0x16
	.byte	0x1f
	.byte	0x1
	.uaword	0x9ce
	.byte	0x1
	.uaword	0x4ca2
	.uleb128 0x18
	.uaword	0x9ce
	.uleb128 0x18
	.uaword	0x668
	.uleb128 0x18
	.uaword	0x3fa9
	.byte	0
	.uleb128 0x33
	.byte	0x1
	.string	"eDatasetSync"
	.byte	0xd
	.byte	0xc0
	.byte	0x1
	.uaword	0x59a
	.byte	0x1
	.uaword	0x4cc3
	.uleb128 0x18
	.uaword	0x4cc3
	.byte	0
	.uleb128 0x15
	.byte	0x4
	.uaword	0x35e9
	.uleb128 0x34
	.byte	0x1
	.string	"u16DatasetCallsForMs"
	.byte	0xd
	.uahalf	0x10f
	.byte	0x1
	.uaword	0x609
	.byte	0x1
	.uaword	0x4cf3
	.uleb128 0x18
	.uaword	0x649
	.byte	0
	.uleb128 0x34
	.byte	0x1
	.string	"boDatasetLifecycleTrack"
	.byte	0xd
	.uahalf	0x105
	.byte	0x1
	.uaword	0x5cf
	.byte	0x1
	.uaword	0x4d2f
	.uleb128 0x18
	.uaword	0x4d2f
	.uleb128 0x18
	.uaword	0x5df
	.uleb128 0x18
	.uaword	0x5df
	.uleb128 0x18
	.uaword	0x5cf
	.byte	0
	.uleb128 0x15
	.byte	0x4
	.uaword	0x36ad
	.uleb128 0x33
	.byte	0x1
	.string	"boDatasetMatches"
	.byte	0xd
	.byte	0xc9
	.byte	0x1
	.uaword	0x5cf
	.byte	0x1
	.uaword	0x4d69
	.uleb128 0x18
	.uaword	0x4d69
	.uleb128 0x18
	.uaword	0x649
	.uleb128 0x18
	.uaword	0x2fdf
	.uleb128 0x18
	.uaword	0x2fdf
	.byte	0
	.uleb128 0x15
	.byte	0x4
	.uaword	0x4d6f
	.uleb128 0x11
	.uaword	0x304c
	.uleb128 0x35
	.byte	0x1
	.string	"vBloErrSetInpBit"
	.byte	0x10
	.byte	0x76
	.byte	0x1
	.byte	0x1
	.uaword	0x4d9f
	.uleb128 0x18
	.uaword	0x4d9f
	.uleb128 0x18
	.uaword	0x5df
	.uleb128 0x18
	.uaword	0x5cf
	.byte	0
	.uleb128 0x15
	.byte	0x4
	.uaword	0x3c3b
	.uleb128 0x33
	.byte	0x1
	.string	"eBloErr"
	.byte	0x10
	.byte	0x6e
	.byte	0x1
	.uaword	0x59a
	.byte	0x1
	.uaword	0x4dc1
	.uleb128 0x18
	.uaword	0x4d9f
	.byte	0
	.uleb128 0x34
	.byte	0x1
	.string	"eCoreGetEcuTrapInfo"
	.byte	0x7
	.uahalf	0x141
	.byte	0x1
	.uaword	0x59a
	.byte	0x1
	.uaword	0x4def
	.uleb128 0x18
	.uaword	0x4def
	.uleb128 0x18
	.uaword	0x4df5
	.byte	0
	.uleb128 0x15
	.byte	0x4
	.uaword	0x21cf
	.uleb128 0x15
	.byte	0x4
	.uaword	0x23f1
	.uleb128 0x33
	.byte	0x1
	.string	"eDatasetLifecycleCreate"
	.byte	0xd
	.byte	0xe3
	.byte	0x1
	.uaword	0x59a
	.byte	0x1
	.uaword	0x4e2c
	.uleb128 0x18
	.uaword	0x4d2f
	.uleb128 0x18
	.uaword	0x2ddb
	.byte	0
	.uleb128 0x35
	.byte	0x1
	.string	"vDatasetLifecycleInit"
	.byte	0xd
	.byte	0xe9
	.byte	0x1
	.byte	0x1
	.uaword	0x4e52
	.uleb128 0x18
	.uaword	0x4d2f
	.byte	0
	.uleb128 0x34
	.byte	0x1
	.string	"eCoreDbSyncModeSet"
	.byte	0xa
	.uahalf	0x513
	.byte	0x1
	.uaword	0x59a
	.byte	0x1
	.uaword	0x4e7f
	.uleb128 0x18
	.uaword	0x9ce
	.uleb128 0x18
	.uaword	0x2dc2
	.byte	0
	.uleb128 0x35
	.byte	0x1
	.string	"vDatasetInit"
	.byte	0xd
	.byte	0xaf
	.byte	0x1
	.byte	0x1
	.uaword	0x4ea1
	.uleb128 0x18
	.uaword	0x4ea1
	.uleb128 0x18
	.uaword	0x357b
	.byte	0
	.uleb128 0x15
	.byte	0x4
	.uaword	0x3597
	.uleb128 0x33
	.byte	0x1
	.string	"eDatasetLoadParameters"
	.byte	0xd
	.byte	0xb8
	.byte	0x1
	.uaword	0x59a
	.byte	0x1
	.uaword	0x4ed2
	.uleb128 0x18
	.uaword	0x4ea1
	.byte	0
	.uleb128 0x33
	.byte	0x1
	.string	"boDatasetLossLatched"
	.byte	0xd
	.byte	0xdd
	.byte	0x1
	.uaword	0x5cf
	.byte	0x1
	.uaword	0x4f05
	.uleb128 0x18
	.uaword	0x5cf
	.uleb128 0x18
	.uaword	0x5cf
	.uleb128 0x18
	.uaword	0x5cf
	.byte	0
	.uleb128 0x36
	.byte	0x1
	.string	"boUdsMngtWarmResetRequested"
	.byte	0x18
	.byte	0x19
	.byte	0x1
	.uaword	0x5cf
	.byte	0x1
	.uleb128 0x33
	.byte	0x1
	.string	"boDatasetLifecycleOpen"
	.byte	0xd
	.byte	0xf8
	.byte	0x1
	.uaword	0x5cf
	.byte	0x1
	.uaword	0x4f60
	.uleb128 0x18
	.uaword	0x4d2f
	.uleb128 0x18
	.uaword	0x3211
	.uleb128 0x18
	.uaword	0x5cf
	.byte	0
	.uleb128 0x37
	.byte	0x1
	.string	"eDatasetLifecycleWait"
	.byte	0xd
	.uahalf	0x10d
	.byte	0x1
	.uaword	0x59a
	.byte	0x1
	.uleb128 0x18
	.uaword	0x4d2f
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
	.uleb128 0xc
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
	.uleb128 0xd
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
	.uleb128 0xe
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
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0xd
	.uleb128 0xb
	.uleb128 0xc
	.uleb128 0xb
	.uleb128 0x38
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0xf
	.uleb128 0x17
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
	.byte	0
	.byte	0
	.uleb128 0x11
	.uleb128 0x26
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x12
	.uleb128 0x1
	.byte	0x1
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x13
	.uleb128 0x21
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x2f
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0x14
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
	.uleb128 0x15
	.uleb128 0xf
	.byte	0
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x16
	.uleb128 0x26
	.byte	0
	.byte	0
	.byte	0
	.uleb128 0x17
	.uleb128 0x15
	.byte	0x1
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x18
	.uleb128 0x5
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x19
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
	.uleb128 0x1a
	.uleb128 0x21
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x2f
	.uleb128 0x5
	.byte	0
	.byte	0
	.uleb128 0x1b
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
	.uleb128 0x1e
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
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x1f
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
	.byte	0
	.byte	0
	.uleb128 0x20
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
	.uleb128 0x21
	.uleb128 0x410a
	.byte	0
	.uleb128 0x2
	.uleb128 0xa
	.uleb128 0x2111
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x22
	.uleb128 0x4109
	.byte	0x1
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x31
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x23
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
	.uleb128 0x24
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
	.uleb128 0x25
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
	.uleb128 0x1c
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0x26
	.uleb128 0x4109
	.byte	0
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x31
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x27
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
	.uleb128 0x28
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
	.uleb128 0x29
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
	.uleb128 0x2a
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
	.uleb128 0x2d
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
	.uleb128 0x2e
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
	.uleb128 0x2f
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
	.uleb128 0x30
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
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x12
	.uleb128 0x1
	.uleb128 0x40
	.uleb128 0xa
	.uleb128 0x2117
	.uleb128 0xc
	.byte	0
	.byte	0
	.uleb128 0x31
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
	.uleb128 0x3f
	.uleb128 0xc
	.uleb128 0x3c
	.uleb128 0xc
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
	.uleb128 0x34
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
	.uleb128 0x35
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
	.uleb128 0x36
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
	.byte	0
	.byte	0
	.byte	0
.section .debug_loc,"",@progbits
.Ldebug_loc0:
.LLST0:
	.uaword	.LVL0
	.uaword	.LVL1
	.uahalf	0x1
	.byte	0x64
	.uaword	.LVL1
	.uaword	.LVL2
	.uahalf	0x1
	.byte	0x52
	.uaword	.LVL2
	.uaword	.LFE0
	.uahalf	0x1
	.byte	0x64
	.uaword	0
	.uaword	0
.LLST1:
	.uaword	.LVL9
	.uaword	.LVL11-1
	.uahalf	0x1
	.byte	0x54
	.uaword	.LVL11-1
	.uaword	.LFE5
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x54
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST2:
	.uaword	.LVL9
	.uaword	.LVL11-1
	.uahalf	0x1
	.byte	0x55
	.uaword	.LVL11-1
	.uaword	.LFE5
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x55
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST3:
	.uaword	.LVL16
	.uaword	.LVL17-1
	.uahalf	0x1
	.byte	0x54
	.uaword	.LVL17-1
	.uaword	.LVL18
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x54
	.byte	0x9f
	.uaword	.LVL18
	.uaword	.LVL19
	.uahalf	0x1
	.byte	0x54
	.uaword	.LVL19
	.uaword	.LFE9
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x54
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST4:
	.uaword	.LVL19
	.uaword	.LVL23
	.uahalf	0x1
	.byte	0x58
	.uaword	0
	.uaword	0
.LLST5:
	.uaword	.LVL23
	.uaword	.LVL24-1
	.uahalf	0x5
	.byte	0x3
	.uaword	m_tLife+12
	.uaword	.LVL24-1
	.uaword	.LVL26
	.uahalf	0x1
	.byte	0x58
	.uaword	0
	.uaword	0
.LLST6:
	.uaword	.LVL21
	.uaword	.LVL22
	.uahalf	0x1
	.byte	0x52
	.uaword	.LVL22
	.uaword	.LVL27
	.uahalf	0x1
	.byte	0x5f
	.uaword	0
	.uaword	0
.LLST7:
	.uaword	.LVL28
	.uaword	.LVL30-1
	.uahalf	0x5
	.byte	0x3
	.uaword	m_tDataset+4044
	.uaword	.LVL30-1
	.uaword	.LFE10
	.uahalf	0x1
	.byte	0x58
	.uaword	0
	.uaword	0
.LLST8:
	.uaword	.LVL29
	.uaword	.LVL42
	.uahalf	0x1
	.byte	0x5f
	.uaword	0
	.uaword	0
.LLST9:
	.uaword	.LVL55
	.uaword	.LVL56-1
	.uahalf	0x1
	.byte	0x52
	.uaword	0
	.uaword	0
.LLST10:
	.uaword	.LVL64
	.uaword	.LVL65-1
	.uahalf	0x5
	.byte	0x3
	.uaword	m_boReady
	.uaword	.LVL65-1
	.uaword	.LFE11
	.uahalf	0x1
	.byte	0x58
	.uaword	0
	.uaword	0
.LLST11:
	.uaword	.LVL67
	.uaword	.LVL68
	.uahalf	0x1
	.byte	0x5f
	.uaword	.LVL70
	.uaword	.LVL71
	.uahalf	0x2
	.byte	0x30
	.byte	0x9f
	.uaword	.LVL71
	.uaword	.LVL72
	.uahalf	0x1
	.byte	0x5f
	.uaword	.LVL73
	.uaword	.LVL74
	.uahalf	0x1
	.byte	0x5f
	.uaword	0
	.uaword	0
.LLST12:
	.uaword	.LVL78
	.uaword	.LVL79-1
	.uahalf	0x1
	.byte	0x54
	.uaword	0
	.uaword	0
.section .debug_aranges,"",@progbits
	.uaword	0x8c
	.uahalf	0x2
	.uaword	.Ldebug_info0
	.byte	0x4
	.byte	0
	.uahalf	0
	.uahalf	0
	.uaword	.LFB0
	.uaword	.LFE0-.LFB0
	.uaword	.LFB2
	.uaword	.LFE2-.LFB2
	.uaword	.LFB3
	.uaword	.LFE3-.LFB3
	.uaword	.LFB4
	.uaword	.LFE4-.LFB4
	.uaword	.LFB5
	.uaword	.LFE5-.LFB5
	.uaword	.LFB9
	.uaword	.LFE9-.LFB9
	.uaword	.LFB10
	.uaword	.LFE10-.LFB10
	.uaword	.LFB1
	.uaword	.LFE1-.LFB1
	.uaword	.LFB6
	.uaword	.LFE6-.LFB6
	.uaword	.LFB7
	.uaword	.LFE7-.LFB7
	.uaword	.LFB8
	.uaword	.LFE8-.LFB8
	.uaword	.LFB11
	.uaword	.LFE11-.LFB11
	.uaword	.LFB12
	.uaword	.LFE12-.LFB12
	.uaword	.LFB13
	.uaword	.LFE13-.LFB13
	.uaword	.LFB14
	.uaword	.LFE14-.LFB14
	.uaword	0
	.uaword	0
.section .debug_ranges,"",@progbits
.Ldebug_ranges0:
	.uaword	.LFB0
	.uaword	.LFE0
	.uaword	.LFB2
	.uaword	.LFE2
	.uaword	.LFB3
	.uaword	.LFE3
	.uaword	.LFB4
	.uaword	.LFE4
	.uaword	.LFB5
	.uaword	.LFE5
	.uaword	.LFB9
	.uaword	.LFE9
	.uaword	.LFB10
	.uaword	.LFE10
	.uaword	.LFB1
	.uaword	.LFE1
	.uaword	.LFB6
	.uaword	.LFE6
	.uaword	.LFB7
	.uaword	.LFE7
	.uaword	.LFB8
	.uaword	.LFE8
	.uaword	.LFB11
	.uaword	.LFE11
	.uaword	.LFB12
	.uaword	.LFE12
	.uaword	.LFB13
	.uaword	.LFE13
	.uaword	.LFB14
	.uaword	.LFE14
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
	.file 25 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\stdc-predef.h"
	.byte	0x3
	.uleb128 0xc
	.uleb128 0x19
	.byte	0x7
	.uaword	.Ldebug_macro1
	.byte	0x4
	.byte	0x3
	.uleb128 0x15
	.uleb128 0xd
	.byte	0x1
	.uleb128 0x7
	.string	"DATASET_H "
	.byte	0x3
	.uleb128 0xa
	.uleb128 0xa
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREDB__ "
	.byte	0x3
	.uleb128 0xe
	.uleb128 0x3
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFTYPES__ "
	.file 26 "./src/autoconfig.h"
	.byte	0x3
	.uleb128 0xd
	.uleb128 0x1a
	.byte	0x7
	.uaword	.Ldebug_macro2
	.byte	0x4
	.file 27 "./src/appconfig.h"
	.byte	0x3
	.uleb128 0xe
	.uleb128 0x1b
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
	.file 28 "./include/basic/ItfBasEleErr.h"
	.byte	0x3
	.uleb128 0xf
	.uleb128 0x1c
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBASELEERR__ "
	.byte	0x3
	.uleb128 0xd
	.uleb128 0x4
	.byte	0x7
	.uaword	.Ldebug_macro5
	.byte	0x4
	.file 29 "./include/core/ItfCore.h"
	.byte	0x3
	.uleb128 0xf
	.uleb128 0x1d
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCORE__ "
	.file 30 "./include/core/ItfCoreLibTab.h"
	.byte	0x3
	.uleb128 0x10
	.uleb128 0x1e
	.byte	0x7
	.uaword	.Ldebug_macro6
	.file 31 "./src/apps/App01/AUTO_CEN_TTC2390/Cfg_LibRegistry.h"
	.byte	0x3
	.uleb128 0x49
	.uleb128 0x1f
	.byte	0x1
	.uleb128 0x10
	.string	"__CFGLIBREGISTRY__ "
	.file 32 "./src/apps/App01/AUTO_CEN_TTC2390/Cfg_PtcDmx.h"
	.byte	0x3
	.uleb128 0x12
	.uleb128 0x20
	.byte	0x1
	.uleb128 0x10
	.string	"__CFG_PTCDMX_H__ "
	.byte	0x4
	.file 33 "./src/apps/App01/AUTO_CEN_TTC2390/Cfg_PtcUds.h"
	.byte	0x3
	.uleb128 0x13
	.uleb128 0x21
	.byte	0x1
	.uleb128 0x10
	.string	"__CFG_PTCUDS_H__ "
	.byte	0x4
	.byte	0x4
	.byte	0x4
	.file 34 "./include/core/ItfCoreVer.h"
	.byte	0x3
	.uleb128 0x11
	.uleb128 0x22
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREVER__ "
	.file 35 "./include/core/ItfCoreCan.h"
	.byte	0x3
	.uleb128 0xf
	.uleb128 0x23
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCORECAN__ "
	.file 36 "./include/core/ItfCoreBoard.h"
	.byte	0x3
	.uleb128 0xf
	.uleb128 0x24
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
	.file 37 "./include/core/ItfCoreEcu.h"
	.byte	0x3
	.uleb128 0x12
	.uleb128 0x25
	.byte	0x7
	.uaword	.Ldebug_macro11
	.byte	0x4
	.file 38 "./include/core/ItfCorePin.h"
	.byte	0x3
	.uleb128 0x14
	.uleb128 0x26
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREPIN__ "
	.file 39 "./include/core/pin/ItfCorePinTtc2xxx.h"
	.byte	0x3
	.uleb128 0x20
	.uleb128 0x27
	.byte	0x7
	.uaword	.Ldebug_macro12
	.byte	0x4
	.byte	0x4
	.byte	0x3
	.uleb128 0x15
	.uleb128 0x9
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
	.file 40 "./src/apps/App01/AUTO_CEN_TTC2390/App_ErrDefine.h"
	.byte	0x3
	.uleb128 0x18
	.uleb128 0x28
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
	.uleb128 0xb
	.byte	0x1
	.uleb128 0x69
	.string	"__ITFSIGDELAY__ "
	.file 41 "./include/core/ItfCoreLib.h"
	.byte	0x3
	.uleb128 0x6c
	.uleb128 0x29
	.byte	0x7
	.uaword	.Ldebug_macro16
	.byte	0x4
	.file 42 "./include/basic/ItfBasMath.h"
	.byte	0x3
	.uleb128 0x6d
	.uleb128 0x2a
	.byte	0x7
	.uaword	.Ldebug_macro17
	.byte	0x4
	.file 43 "./include/basic/ItfBasOut.h"
	.byte	0x3
	.uleb128 0x6e
	.uleb128 0x2b
	.byte	0x7
	.uaword	.Ldebug_macro18
	.byte	0x4
	.byte	0x4
	.byte	0x3
	.uleb128 0xc
	.uleb128 0xc
	.byte	0x7
	.uaword	.Ldebug_macro19
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro20
	.byte	0x4
	.file 44 "src/apps/App01/Dataset/DatasetProject.h"
	.byte	0x3
	.uleb128 0x16
	.uleb128 0x2c
	.byte	0x7
	.uaword	.Ldebug_macro21
	.byte	0x4
	.byte	0x3
	.uleb128 0x17
	.uleb128 0x18
	.byte	0x1
	.uleb128 0x7
	.string	"BMS_MULTIC_UDS_MNGT_H "
	.byte	0x4
	.byte	0x3
	.uleb128 0x18
	.uleb128 0xe
	.byte	0x1
	.uleb128 0x10
	.string	"__APP_DB_H__ "
	.file 45 "./src/apps/App01/AUTO_CEN_TTC2390/App_DefEnu.h"
	.byte	0x3
	.uleb128 0x15
	.uleb128 0x2d
	.byte	0x7
	.uaword	.Ldebug_macro22
	.byte	0x4
	.byte	0x4
	.byte	0x3
	.uleb128 0x19
	.uleb128 0xf
	.byte	0x1
	.uleb128 0x10
	.string	"__APP_DB_ACC_H__ "
	.byte	0x4
	.file 46 "./src/apps/App01/AUTO_CEN_TTC2390/App_ErrBitPos.h"
	.byte	0x3
	.uleb128 0x1a
	.uleb128 0x2e
	.byte	0x7
	.uaword	.Ldebug_macro23
	.byte	0x4
	.byte	0x3
	.uleb128 0x1b
	.uleb128 0x17
	.byte	0x1
	.uleb128 0x10
	.string	"__APP_LIBTAB_H__ "
	.file 47 "./include/core/ItfCoreAllObj.h"
	.byte	0x3
	.uleb128 0x13
	.uleb128 0x2f
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREALLOBJ__ "
	.file 48 "./include/core/ItfCoreExc.h"
	.byte	0x3
	.uleb128 0x11
	.uleb128 0x30
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREEXC__ "
	.byte	0x4
	.file 49 "./include/core/ItfCoreCanSigRec.h"
	.byte	0x3
	.uleb128 0x13
	.uleb128 0x31
	.byte	0x1
	.uleb128 0x3c
	.string	"__ITFCORECANSIGREC__ "
	.file 50 "./include/basic/ItfBasConv.h"
	.byte	0x3
	.uleb128 0x41
	.uleb128 0x32
	.byte	0x1
	.uleb128 0x6e
	.string	"__ITFBASCONV__ "
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro24
	.byte	0x4
	.file 51 "./include/library/standard/ItfBloFla.h"
	.byte	0x3
	.uleb128 0x18
	.uleb128 0x33
	.byte	0x7
	.uaword	.Ldebug_macro25
	.byte	0x4
	.file 52 "./include/library/standard/ItfBloSil.h"
	.byte	0x3
	.uleb128 0x19
	.uleb128 0x34
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCORESIL__ "
	.byte	0x3
	.uleb128 0x10
	.uleb128 0x10
	.byte	0x7
	.uaword	.Ldebug_macro26
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro27
	.byte	0x4
	.file 53 "./include/library/standard/ItfBloAdc.h"
	.byte	0x3
	.uleb128 0x1b
	.uleb128 0x35
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBLOADC__ "
	.byte	0x4
	.file 54 "./include/library/standard/ItfBloDac.h"
	.byte	0x3
	.uleb128 0x1c
	.uleb128 0x36
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBLODAC__ "
	.byte	0x4
	.byte	0x3
	.uleb128 0x1d
	.uleb128 0x11
	.byte	0x7
	.uaword	.Ldebug_macro28
	.byte	0x4
	.byte	0x3
	.uleb128 0x1e
	.uleb128 0x12
	.byte	0x7
	.uaword	.Ldebug_macro29
	.byte	0x4
	.byte	0x3
	.uleb128 0x1f
	.uleb128 0x13
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBLOCSND__ "
	.byte	0x4
	.byte	0x3
	.uleb128 0x20
	.uleb128 0x14
	.byte	0x7
	.uaword	.Ldebug_macro30
	.byte	0x4
	.file 55 "./include/library/standard/ItfBloLBus.h"
	.byte	0x3
	.uleb128 0x21
	.uleb128 0x37
	.byte	0x1
	.uleb128 0x9
	.string	"__ITFBLOLBUS__ "
	.file 56 "./include/core/ItfCoreLin.h"
	.byte	0x3
	.uleb128 0xc
	.uleb128 0x38
	.byte	0x7
	.uaword	.Ldebug_macro31
	.byte	0x4
	.byte	0x4
	.file 57 "./src/apps/App01/AUTO_CEN_TTC2390/Cfg_LibCustomer.h"
	.byte	0x3
	.uleb128 0x24
	.uleb128 0x39
	.byte	0x1
	.uleb128 0x10
	.string	"__CFGLIBCUSTOMER__ "
	.file 58 "./include/library/signal/SigDbo/ItfSigDbo.h"
	.byte	0x3
	.uleb128 0x16
	.uleb128 0x3a
	.byte	0x1
	.uleb128 0x52
	.string	"__ITFSIGDBO__ "
	.byte	0x4
	.file 59 "./include/library/signal/SigDeadTim/ItfSigDeadTim.h"
	.byte	0x3
	.uleb128 0x17
	.uleb128 0x3b
	.byte	0x1
	.uleb128 0x5e
	.string	"__ITFSIGDEADTIM__ "
	.byte	0x4
	.file 60 "./include/library/signal/SigFloatMath/ItfSigFloatMath.h"
	.byte	0x3
	.uleb128 0x19
	.uleb128 0x3c
	.byte	0x7
	.uaword	.Ldebug_macro32
	.byte	0x4
	.file 61 "./include/library/signal/SigI/ItfSigI.h"
	.byte	0x3
	.uleb128 0x1a
	.uleb128 0x3d
	.byte	0x1
	.uleb128 0x73
	.string	"__ITFSIGI__ "
	.file 62 "./include/basic/ItfBasStruc.h"
	.byte	0x3
	.uleb128 0x77
	.uleb128 0x3e
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBASSTRUC__ "
	.byte	0x4
	.byte	0x4
	.file 63 "./include/library/signal/SigInAnaDbl/ItfSigInAnaDbl.h"
	.byte	0x3
	.uleb128 0x1b
	.uleb128 0x3f
	.byte	0x7
	.uaword	.Ldebug_macro33
	.byte	0x4
	.file 64 "./include/library/signal/SigLut/ItfSigLut.h"
	.byte	0x3
	.uleb128 0x1c
	.uleb128 0x40
	.byte	0x1
	.uleb128 0xb0
	.string	"__ITFSIGLUT__ "
	.file 65 "./include/basic/ItfBasEleTimer.h"
	.byte	0x3
	.uleb128 0xb6
	.uleb128 0x41
	.byte	0x7
	.uaword	.Ldebug_macro34
	.byte	0x4
	.byte	0x4
	.file 66 "./include/library/signal/SigLutd/ItfSigLutd.h"
	.byte	0x3
	.uleb128 0x1d
	.uleb128 0x42
	.byte	0x1
	.uleb128 0xc6
	.string	"__ITFSIGLUTD__ "
	.byte	0x4
	.file 67 "./include/library/signal/SigPdt1/ItfSigPdt1.h"
	.byte	0x3
	.uleb128 0x1e
	.uleb128 0x43
	.byte	0x1
	.uleb128 0xa2
	.string	"__ItfSIGPDT1__ "
	.byte	0x4
	.file 68 "./include/library/signal/SigPid/ItfSigPid.h"
	.byte	0x3
	.uleb128 0x1f
	.uleb128 0x44
	.byte	0x1
	.uleb128 0xe0
	.string	"__ITFSIGPWMPID__ "
	.byte	0x4
	.file 69 "./include/library/signal/SigPt1/ItfSigPt1.h"
	.byte	0x3
	.uleb128 0x20
	.uleb128 0x45
	.byte	0x1
	.uleb128 0x85
	.string	"__ITFSIGPT1__ "
	.byte	0x4
	.file 70 "./include/library/signal/SigRamp/ItfSigRamp.h"
	.byte	0x3
	.uleb128 0x21
	.uleb128 0x46
	.byte	0x1
	.uleb128 0xc1
	.string	"__ITFSIGRAMP__ "
	.byte	0x4
	.file 71 "./include/library/signal/SigSwd/ItfSigSwd.h"
	.byte	0x3
	.uleb128 0x22
	.uleb128 0x47
	.byte	0x1
	.uleb128 0x3b
	.string	"__ITFSIGSWD__ "
	.byte	0x4
	.file 72 "./include/library/signal/SigSwiDbl/ItfSigSwiDbl.h"
	.byte	0x3
	.uleb128 0x23
	.uleb128 0x48
	.byte	0x1
	.uleb128 0x69
	.string	"ITFSIGSWIDBL_H_ "
	.byte	0x4
	.file 73 "./include/library/signal/SigTrigger/ItfSigTrigger.h"
	.byte	0x3
	.uleb128 0x24
	.uleb128 0x49
	.byte	0x1
	.uleb128 0x5a
	.string	"ITFSIGTRIGGER_H_ "
	.byte	0x4
	.file 74 "./include/protocol/PtcDmx/ItfPtcDmx.h"
	.byte	0x3
	.uleb128 0x28
	.uleb128 0x4a
	.byte	0x7
	.uaword	.Ldebug_macro35
	.byte	0x4
	.file 75 "./include/protocol/PtcUds/ItfPtcUds.h"
	.byte	0x3
	.uleb128 0x29
	.uleb128 0x4b
	.byte	0x7
	.uaword	.Ldebug_macro36
	.byte	0x4
	.byte	0x4
	.byte	0x4
	.byte	0x4
	.byte	0x3
	.uleb128 0x1e
	.uleb128 0x16
	.byte	0x1
	.uleb128 0x3
	.string	"_STRING "
	.byte	0x3
	.uleb128 0x6
	.uleb128 0x15
	.file 76 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\xkeycheck.h"
	.byte	0x3
	.uleb128 0x3
	.uleb128 0x4c
	.byte	0x1
	.uleb128 0x3
	.string	"_XKEYCHECK "
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro37
	.file 77 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\stdarg.h"
	.byte	0x3
	.uleb128 0x3a3
	.uleb128 0x4d
	.byte	0x7
	.uaword	.Ldebug_macro38
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro39
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro40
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
.section .debug_macro,"G",@progbits,wm4.DatasetProject.h.6.20629214c39174a0a31f07f9226847e3,comdat
.Ldebug_macro21:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x6
	.string	"DATASET_PROJECT_H "
	.byte	0x1
	.uleb128 0x9
	.string	"DATASET_REQUIRES_BRBL 0"
	.byte	0x1
	.uleb128 0xb
	.string	"DATASET_REPORT_PEER_LOSS_AS_COMPAT 0"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.App_DefEnu.h.16.47fedda58011f2f0b49d2f956bc13d8e,comdat
.Ldebug_macro22:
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
.Ldebug_macro23:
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
.section .debug_macro,"G",@progbits,wm4.ItfCoreCanSigRec.h.72.231884eea86759f878bc3b64af8cfd85,comdat
.Ldebug_macro24:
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
.section .debug_macro,"G",@progbits,wm4.ItfBloFla.h.11.6d6f52be66a0dbd325d647f8585664f7,comdat
.Ldebug_macro25:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCOREFLASET__ "
	.byte	0x1
	.uleb128 0x15
	.string	"FLA_SET_MAX_REC 126"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfBloErr.h.11.a5563bbccc20c99b7c32e53c52c43b41,comdat
.Ldebug_macro26:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFBLOERR__ "
	.byte	0x1
	.uleb128 0x15
	.string	"DM_ERR_CNT_MAX 8"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.ItfBloSil.h.20.a331f57c333bbaa5530b6b4850450099,comdat
.Ldebug_macro27:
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
.Ldebug_macro28:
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
.Ldebug_macro29:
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
.Ldebug_macro30:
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
.Ldebug_macro31:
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
.Ldebug_macro32:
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
.Ldebug_macro33:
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
.Ldebug_macro34:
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
.Ldebug_macro35:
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
.Ldebug_macro36:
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
.section .debug_macro,"G",@progbits,wm4.yvals.h.19.b1f5e423a4a48e04899f32c8ec8873fb,comdat
.Ldebug_macro37:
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
.Ldebug_macro38:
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
.Ldebug_macro39:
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
.Ldebug_macro40:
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
.LASF13:
	.string	"boCandidate"
.LASF6:
	.string	"boDatasetValid"
.LASF10:
	.string	"u8DatasetLifecycleRequest"
.LASF11:
	.string	"u8DatasetLifecycleAck"
.LASF4:
	.string	"eRequest"
.LASF1:
	.string	"atErrFea"
.LASF7:
	.string	"u32DatasetVersion"
.LASF3:
	.string	"u32Revision"
.LASF0:
	.string	"u16Stamp"
.LASF8:
	.string	"au8DatasetPairSHA256_1"
.LASF9:
	.string	"au8DatasetPairSHA256_2"
.LASF12:
	.string	"eResult"
.LASF5:
	.string	"tListRoot"
	.extern	eDatasetLifecycleWait,STT_FUNC,0
	.extern	boDatasetLifecycleOpen,STT_FUNC,0
	.extern	boUdsMngtWarmResetRequested,STT_FUNC,0
	.extern	boDatasetLossLatched,STT_FUNC,0
	.extern	eDatasetLoadParameters,STT_FUNC,0
	.extern	vDatasetInit,STT_FUNC,0
	.extern	eCoreDbSyncModeSet,STT_FUNC,0
	.extern	vDatasetLifecycleInit,STT_FUNC,0
	.extern	eDatasetLifecycleCreate,STT_FUNC,0
	.extern	gDb_tRamReturnValues,STT_OBJECT,84
	.extern	eCoreGetEcuTrapInfo,STT_FUNC,0
	.extern	eBloErr,STT_FUNC,0
	.extern	gErr_tSYS_TrapApp01Err,STT_OBJECT,36
	.extern	gErr_tDST_Bank2_InvalidApp02Err,STT_OBJECT,36
	.extern	gErr_tDST_Bank1_InvalidApp02Err,STT_OBJECT,36
	.extern	vBloErrSetInpBit,STT_FUNC,0
	.extern	gErr_tDST_InvalidApp01Err,STT_OBJECT,36
	.extern	boDatasetMatches,STT_FUNC,0
	.extern	boDatasetLifecycleTrack,STT_FUNC,0
	.extern	gDbSync_tRamDatasetStatusApp02,STT_OBJECT,104
	.extern	u16DatasetCallsForMs,STT_FUNC,0
	.extern	eDatasetSync,STT_FUNC,0
	.extern	memset,STT_FUNC,0
	.extern	memcpy,STT_FUNC,0
	.extern	gDb_tRamSharedParameters,STT_OBJECT,104
	.extern	eDatasetLifecyclePublished,STT_FUNC,0
	.extern	gDb_tRamEcuDiagnostic,STT_OBJECT,80
	.extern	g_ctDatasetCfg,STT_OBJECT,40
	.extern	gApp_tCfg,STT_OBJECT,368
	.ident	"GCC: (HighTec Release HDP-v4.9.4.1-11fcedf) 4.9.4 build on 2020-09-01"
