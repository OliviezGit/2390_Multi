	.file	"DatasetApp.c"
.section .text,"ax",@progbits
.Ltext0:
.section .text.vDatasetPublishLifecycle,"ax",@progbits
	.align 1
	.type	vDatasetPublishLifecycle, @function
vDatasetPublishLifecycle:
.LFB0:
	.file 1 "src/apps/App02/Dataset/DatasetApp.c"
	.loc 1 46 0
	mov.aa	%a14, %SP
.LCFI0:
	.loc 1 47 0
	movh.a	%a12, hi:m_tLife
	lea	%a12, [%a12] lo:m_tLife
	mov.aa	%a4, %a12
	call	eDatasetLifecyclePublished
.LVL0:
	movh.a	%a15, hi:gDb_tRamDatasetStatusApp02
	lea	%a15, [%a15] lo:gDb_tRamDatasetStatusApp02
	st.b	[%a15] 102, %d2
	.loc 1 48 0
	ld.bu	%d15, [%a12] 14
	st.b	[%a15] 103, %d15
	ret
.LFE0:
	.size	vDatasetPublishLifecycle, .-vDatasetPublishLifecycle
.section .text.vDatasetPublish,"ax",@progbits
	.align 1
	.type	vDatasetPublish, @function
vDatasetPublish:
.LFB1:
	.loc 1 58 0
	mov.aa	%a14, %SP
.LCFI1:
.LVL1:
	.loc 1 60 0
	movh.a	%a12, hi:m_eSyncState
	ld.bu	%d15, [%a12] lo:m_eSyncState
	.loc 1 61 0
	jne	%d15, 1, .L8
	.loc 1 61 0 is_stmt 0 discriminator 1
	movh.a	%a15, hi:m_tDataset
	lea	%a15, [%a15] lo:m_tDataset
	ld.bu	%d15, [%a15] 4044
	jne	%d15, 1, .L9
	.loc 1 61 0 discriminator 3
	ld.w	%d15, [%a15] 8
	j	.L3
.L8:
	.loc 1 61 0
	mov	%d15, 0
	movh.a	%a15, hi:m_tDataset
	lea	%a15, [%a15] lo:m_tDataset
	j	.L3
.L9:
	mov	%d15, 0
.L3:
.LVL2:
	.loc 1 63 0 is_stmt 1
	call	vDatasetPublishLifecycle
.LVL3:
	.loc 1 65 0
	ld.bu	%d2, [%a15] 4044
	movh.a	%a15, hi:gDb_tRamDatasetStatusApp02
	lea	%a15, [%a15] lo:gDb_tRamDatasetStatusApp02
	st.b	[%a15] 100, %d2
	.loc 1 66 0
	ld.bu	%d2, [%a12] lo:m_eSyncState
	st.b	[%a15] 101, %d2
	.loc 1 67 0
	ld.w	%d2, [%a15] 64
	jeq	%d15, %d2, .L11
	movh.a	%a12, hi:m_boReady
	j	.L4
.L11:
	.loc 1 68 0
	ld.bu	%d3, [%a15] 60
	movh.a	%a12, hi:m_boReady
	ld.bu	%d2, [%a12] lo:m_boReady
	jeq	%d3, %d2, .L2
.L4:
	.loc 1 72 0
	mov	%d2, 0
	st.b	[%a15] 60, %d2
	.loc 1 73 0
	mov	%d2, 0
	st.w	[%a15] 64, %d2
	.loc 1 74 0
	jz	%d15, .L6
	.loc 1 77 0
	movh	%d8, hi:gDb_tRamDatasetStatusApp02+68
	addi	%d8, %d8, lo:gDb_tRamDatasetStatusApp02+68
	movh.a	%a13, hi:m_tDataset+12
	lea	%a13, [%a13] lo:m_tDataset+12
	mov.a	%a4, %d8
	mov.aa	%a5, %a13
	mov	%d4, 16
	call	memcpy
.LVL4:
	.loc 1 78 0
	mov.a	%a2, %d8
	lea	%a4, [%a2] 16
	lea	%a5, [%a13] 16
	mov	%d4, 16
	call	memcpy
.LVL5:
	.loc 1 79 0
	st.w	[%a15] 64, %d15
	j	.L7
.L6:
	.loc 1 83 0
	movh.a	%a13, hi:gDb_tRamDatasetStatusApp02+68
	lea	%a13, [%a13] lo:gDb_tRamDatasetStatusApp02+68
	mov.aa	%a4, %a13
	mov	%d4, 0
	mov	%d5, 16
	call	memset
.LVL6:
	.loc 1 84 0
	lea	%a4, [%a13] 16
	mov	%d4, 0
	mov	%d5, 16
	call	memset
.LVL7:
.L7:
	.loc 1 86 0
	ld.bu	%d15, [%a12] lo:m_boReady
.LVL8:
	st.b	[%a15] 60, %d15
.L2:
	ret
.LFE1:
	.size	vDatasetPublish, .-vDatasetPublish
.section .text.vDatasetReceive,"ax",@progbits
	.align 1
	.type	vDatasetReceive, @function
vDatasetReceive:
.LFB5:
	.loc 1 138 0
.LVL9:
	mov.aa	%a14, %SP
.LCFI2:
	mov	%d8, %d4
	.loc 1 142 0
	mov	%d4, 1000
.LVL10:
	call	u16DatasetCallsForMs
.LVL11:
	mov	%d9, %d2
.LVL12:
	.loc 1 144 0
	movh.a	%a15, hi:m_boRestartRequested
	mov	%d15, 0
	st.b	[%a15] lo:m_boRestartRequested, %d15
	.loc 1 145 0
	movh.a	%a2, hi:m_boSyncConfigured
	ld.bu	%d15, [%a2] lo:m_boSyncConfigured
	jeq	%d15, 1, .L13
	.loc 1 147 0
	mov	%d15, 3
	movh.a	%a15, hi:m_eSyncState
	st.b	[%a15] lo:m_eSyncState, %d15
	.loc 1 148 0
	ret
.L13:
	.loc 1 151 0
	movh.a	%a4, hi:m_tSync
	lea	%a4, [%a4] lo:m_tSync
	call	eDatasetSync
.LVL13:
	mov	%d15, %d2
.LVL14:
	.loc 1 152 0
	jnz	%d2, .L15
	.loc 1 155 0
	mov	%d2, 0
.LVL15:
	movh.a	%a2, hi:m_u16Age
	st.h	[%a2] lo:m_u16Age, %d2
	.loc 1 156 0
	movh.a	%a12, hi:m_tLife
	lea	%a12, [%a12] lo:m_tLife
	ld.bu	%d10, [%a12] 14
.LVL16:
	.loc 1 157 0
	movh.a	%a2, hi:gDbSync_tRamSharedParameters
	lea	%a2, [%a2] lo:gDbSync_tRamSharedParameters
	mov.aa	%a4, %a12
	ld.bu	%d4, [%a2] 100
	ld.bu	%d5, [%a2] 101
	mov	%d6, %d8
	call	boDatasetLifecycleTrack
.LVL17:
	.loc 1 159 0
	jne	%d10, 2, .L16
	.loc 1 160 0
	ld.bu	%d3, [%a12] 14
	jnz	%d3, .L16
	.loc 1 163 0
	movh.a	%a2, hi:m_boRevoked
	st.b	[%a2] lo:m_boRevoked, %d3
.L16:
	.loc 1 166 0
	ne	%d3, %d8, 1
	and.eq	%d3, %d2, 1
	.loc 1 167 0
	jz	%d3, .L29
	.loc 1 167 0 is_stmt 0 discriminator 1
	ld.bu	%d2, [%a12] 14
.LVL18:
	jeq	%d2, 2, .L30
	.loc 1 167 0
	mov	%d2, 0
	j	.L17
.LVL19:
.L29:
	mov	%d2, 0
.LVL20:
	j	.L17
.L30:
	mov	%d2, 1
.L17:
	.loc 1 166 0 is_stmt 1
	st.b	[%a15] lo:m_boRestartRequested, %d2
.LVL21:
.L15:
	.loc 1 169 0
	jeq	%d8, 1, .L12
	.loc 1 173 0
	movh.a	%a15, hi:m_boIntegrityLost
	ld.bu	%d3, [%a15] lo:m_boIntegrityLost
	jne	%d3, 1, .L18
	.loc 1 176 0
	mov	%d15, 3
.LVL22:
	movh.a	%a15, hi:m_eSyncState
	st.b	[%a15] lo:m_eSyncState, %d15
	.loc 1 177 0
	ret
.LVL23:
.L18:
	.loc 1 179 0
	movh.a	%a15, hi:m_boRevoked
	ld.bu	%d3, [%a15] lo:m_boRevoked
	jne	%d3, 1, .L19
	.loc 1 183 0
	movh.a	%a15, hi:m_eSyncState
	ld.bu	%d15, [%a15] lo:m_eSyncState
.LVL24:
	ne	%d2, %d15, 4
	and.ne	%d2, %d15, 2
	jz	%d2, .L12
	.loc 1 186 0
	mov	%d15, 3
	st.b	[%a15] lo:m_eSyncState, %d15
	ret
.LVL25:
.L19:
	.loc 1 190 0
	jz	%d15, .L20
	.loc 1 193 0
	movh.a	%a15, hi:m_u16Age
	ld.hu	%d2, [%a15] lo:m_u16Age
	jge.u	%d2, %d9, .L21
	.loc 1 195 0
	add	%d2, 1
	st.h	[%a15] lo:m_u16Age, %d2
.L21:
	.loc 1 197 0
	jeq	%d15, -1, .L22
	.loc 1 199 0
	mov	%d15, 3
.LVL26:
	movh.a	%a15, hi:m_eSyncState
	st.b	[%a15] lo:m_eSyncState, %d15
	ret
.LVL27:
.L22:
	.loc 1 201 0
	ld.hu	%d15, [%a15] lo:m_u16Age
.LVL28:
	jlt.u	%d15, %d9, .L12
	.loc 1 203 0
	mov	%d15, 2
	movh.a	%a15, hi:m_eSyncState
	st.b	[%a15] lo:m_eSyncState, %d15
	ret
.LVL29:
.L20:
	.loc 1 207 0
	movh.a	%a15, hi:m_tLife
	lea	%a15, [%a15] lo:m_tLife
	ld.bu	%d15, [%a15] 14
.LVL30:
	jz	%d15, .L23
	.loc 1 210 0
	mov	%d15, 0
	movh.a	%a15, hi:m_eSyncState
	st.b	[%a15] lo:m_eSyncState, %d15
	.loc 1 211 0
	movh.a	%a15, hi:m_boOwnerApplied
	st.b	[%a15] lo:m_boOwnerApplied, %d15
	.loc 1 212 0
	ret
.L23:
	.loc 1 214 0
	movh.a	%a15, hi:gDbSync_tRamSharedParameters
	lea	%a15, [%a15] lo:gDbSync_tRamSharedParameters
	ld.w	%d15, [%a15] 64
	jnz	%d15, .L24
	.loc 1 217 0
	movh.a	%a15, hi:m_boReady
	ld.bu	%d15, [%a15] lo:m_boReady
	jne	%d15, 1, .L31
	mov	%d15, 3
	j	.L25
.L31:
	mov	%d15, 0
.L25:
	.loc 1 217 0 is_stmt 0 discriminator 4
	movh.a	%a15, hi:m_eSyncState
	st.b	[%a15] lo:m_eSyncState, %d15
	.loc 1 218 0 is_stmt 1 discriminator 4
	mov	%d15, 0
	movh.a	%a15, hi:m_boOwnerApplied
	st.b	[%a15] lo:m_boOwnerApplied, %d15
	.loc 1 219 0 discriminator 4
	ret
.L24:
	.loc 1 221 0
	movh.a	%a12, hi:m_tDataset
	lea	%a12, [%a12] lo:m_tDataset
	ld.bu	%d15, [%a12] 4044
	jnz	%d15, .L26
	.loc 1 224 0
	mov.aa	%a4, %a12
	movh.a	%a5, hi:g_ctDatasetCfg
	lea	%a5, [%a5] lo:g_ctDatasetCfg
	call	vDatasetInit
.LVL31:
.L26:
	.loc 1 226 0
	ld.bu	%d15, [%a12] 4044
	jeq	%d15, 1, .L27
	.loc 1 228 0
	mov	%d15, 0
	movh.a	%a15, hi:m_eSyncState
	st.b	[%a15] lo:m_eSyncState, %d15
	.loc 1 229 0
	movh.a	%a15, hi:m_boOwnerApplied
	st.b	[%a15] lo:m_boOwnerApplied, %d15
	.loc 1 230 0
	ret
.L27:
	.loc 1 234 0
	movh.a	%a4, hi:m_tDataset+4
	lea	%a4, [%a4] lo:m_tDataset+4
	ld.w	%d4, [%a15] 64
	lea	%a5, [%a15] 68
	lea	%a6, [%a15] 84
	call	boDatasetMatches
.LVL32:
	jne	%d2, 1, .L32
	mov	%d15, 1
	j	.L28
.L32:
	mov	%d15, 4
.L28:
	.loc 1 234 0 is_stmt 0 discriminator 4
	movh.a	%a2, hi:m_eSyncState
	st.b	[%a2] lo:m_eSyncState, %d15
	.loc 1 238 0 is_stmt 1 discriminator 4
	ld.bu	%d15, [%a15] 60
	movh.a	%a15, hi:m_boOwnerApplied
	st.b	[%a15] lo:m_boOwnerApplied, %d15
.L12:
	ret
.LFE5:
	.size	vDatasetReceive, .-vDatasetReceive
.section .text.vDatasetAppInvalidate,"ax",@progbits
	.align 1
	.global	vDatasetAppInvalidate
	.type	vDatasetAppInvalidate, @function
vDatasetAppInvalidate:
.LFB2:
	.loc 1 91 0
	mov.aa	%a14, %SP
.LCFI3:
	.loc 1 92 0
	mov	%d15, 1
	movh.a	%a15, hi:m_boIntegrityLost
	st.b	[%a15] lo:m_boIntegrityLost, %d15
	.loc 1 93 0
	mov	%d15, 0
	movh.a	%a15, hi:m_boReady
	st.b	[%a15] lo:m_boReady, %d15
	.loc 1 94 0
	mov	%d15, 3
	movh.a	%a15, hi:m_eSyncState
	st.b	[%a15] lo:m_eSyncState, %d15
	.loc 1 95 0
	call	vDatasetPublish
.LVL33:
	ret
.LFE2:
	.size	vDatasetAppInvalidate, .-vDatasetAppInvalidate
.section .rodata.a1,"a",@progbits
.LC0:
	.string	"DstLifeApp02"
.section .text.eDatasetAppStartUp,"ax",@progbits
	.align 1
	.global	eDatasetAppStartUp
	.type	eDatasetAppStartUp, @function
eDatasetAppStartUp:
.LFB3:
	.loc 1 103 0
	mov.aa	%a14, %SP
.LCFI4:
	.loc 1 105 0
	movh.a	%a4, hi:m_tLife
	lea	%a4, [%a4] lo:m_tLife
	movh.a	%a5, hi:.LC0
	lea	%a5, [%a5] lo:.LC0
	call	eDatasetLifecycleCreate
.LVL34:
	.loc 1 106 0
	ret
.LFE3:
	.size	eDatasetAppStartUp, .-eDatasetAppStartUp
.section .text.vDatasetAppInit,"ax",@progbits
	.align 1
	.global	vDatasetAppInit
	.type	vDatasetAppInit, @function
vDatasetAppInit:
.LFB4:
	.loc 1 110 0
	mov.aa	%a14, %SP
.LCFI5:
	.loc 1 112 0
	movh.a	%a4, hi:m_tLife
	lea	%a4, [%a4] lo:m_tLife
	call	vDatasetLifecycleInit
.LVL35:
	.loc 1 113 0
	movh.a	%a4, hi:m_tDataset
	lea	%a4, [%a4] lo:m_tDataset
	mov	%d4, 0
	mov	%d5, 4060
	call	memset
.LVL36:
	.loc 1 114 0
	movh.a	%a2, hi:m_tSync
	lea	%a15, [%a2] lo:m_tSync
	movh.a	%a4, hi:gDbSync_tRamSharedParameters
	lea	%a4, [%a4] lo:gDbSync_tRamSharedParameters
	st.a	[%a2] lo:m_tSync, %a4
	.loc 1 115 0
	mov	%d15, 0
	st.b	[%a15] 5, %d15
	.loc 1 116 0
	mov	%d4, 0
	call	eCoreDbSyncModeSet
.LVL37:
	eq	%d2, %d2, 0
	movh.a	%a15, hi:m_boSyncConfigured
	st.b	[%a15] lo:m_boSyncConfigured, %d2
	.loc 1 118 0
	movh.a	%a15, hi:m_boRevoked
	ld.bu	%d15, [%a15] lo:m_boRevoked
	jeq	%d15, 1, .L43
	.loc 1 118 0 is_stmt 0 discriminator 2
	movh.a	%a15, hi:m_boIntegrityLost
	ld.bu	%d15, [%a15] lo:m_boIntegrityLost
	jne	%d15, 1, .L44
	.loc 1 118 0
	mov	%d15, 3
	j	.L42
.L43:
	mov	%d15, 3
	j	.L42
.L44:
	mov	%d15, 0
.L42:
	.loc 1 118 0 discriminator 6
	movh.a	%a15, hi:m_eSyncState
	st.b	[%a15] lo:m_eSyncState, %d15
	.loc 1 120 0 is_stmt 1 discriminator 6
	mov	%d2, 0
	movh.a	%a15, hi:m_u16Age
	st.h	[%a15] lo:m_u16Age, %d2
	.loc 1 121 0 discriminator 6
	mov	%d15, 0
	movh.a	%a15, hi:m_boOwnerApplied
	st.b	[%a15] lo:m_boOwnerApplied, %d2
	.loc 1 122 0 discriminator 6
	movh.a	%a15, hi:m_boReady
	st.b	[%a15] lo:m_boReady, %d15
	.loc 1 124 0 discriminator 6
	movh.a	%a15, hi:m_boRestartRequested
	st.b	[%a15] lo:m_boRestartRequested, %d15
	.loc 1 125 0 discriminator 6
	call	vDatasetPublish
.LVL38:
	ret
.LFE4:
	.size	vDatasetAppInit, .-vDatasetAppInit
.section .text.vDatasetAppRun,"ax",@progbits
	.align 1
	.global	vDatasetAppRun
	.type	vDatasetAppRun, @function
vDatasetAppRun:
.LFB6:
	.loc 1 248 0
	mov.aa	%a14, %SP
.LCFI6:
	.loc 1 249 0
	movh.a	%a12, hi:m_boReady
	ld.bu	%d8, [%a12] lo:m_boReady
.LVL39:
	.loc 1 252 0
	mov	%d4, 0
	call	vDatasetReceive
.LVL40:
	.loc 1 253 0
	movh.a	%a15, hi:m_eSyncState
	ld.bu	%d15, [%a15] lo:m_eSyncState
	jne	%d15, 1, .L49
	.loc 1 253 0 is_stmt 0 discriminator 1
	movh.a	%a2, hi:m_boOwnerApplied
	ld.bu	%d15, [%a2] lo:m_boOwnerApplied
	jne	%d15, 1, .L50
	.loc 1 254 0 is_stmt 1
	movh.a	%a13, hi:m_tLife
	lea	%a13, [%a13] lo:m_tLife
	ld.bu	%d15, [%a13] 12
	jnz	%d15, .L51
	.loc 1 257 0
	movh.a	%a4, hi:m_tDataset
	lea	%a4, [%a4] lo:m_tDataset
	call	eDatasetLoadParameters
.LVL41:
	j	.L46
.LVL42:
.L49:
	.loc 1 250 0
	mov	%d2, -1
	movh.a	%a13, hi:m_tLife
	lea	%a13, [%a13] lo:m_tLife
	j	.L46
.L50:
	mov	%d2, -1
	movh.a	%a13, hi:m_tLife
	lea	%a13, [%a13] lo:m_tLife
	j	.L46
.L51:
	mov	%d2, -1
.LVL43:
.L46:
	.loc 1 259 0
	eq	%d5, %d2, 0
	st.b	[%a12] lo:m_boReady, %d5
	.loc 1 262 0
	ld.bu	%d6, [%a13] 14
	.loc 1 261 0
	mov	%d4, %d8
	ne	%d6, %d6, 0
	call	boDatasetLossLatched
.LVL44:
	jne	%d2, 1, .L47
	.loc 1 265 0
	mov	%d15, 1
	movh.a	%a2, hi:m_boRevoked
	st.b	[%a2] lo:m_boRevoked, %d15
	.loc 1 268 0
	ld.bu	%d15, [%a15] lo:m_eSyncState
	ne	%d2, %d15, 4
	and.ne	%d2, %d15, 2
	jz	%d2, .L47
	.loc 1 271 0
	mov	%d15, 3
	st.b	[%a15] lo:m_eSyncState, %d15
.L47:
	.loc 1 274 0
	call	vDatasetPublish
.LVL45:
	.loc 1 275 0
	movh.a	%a15, hi:m_boRestartRequested
	ld.bu	%d15, [%a15] lo:m_boRestartRequested
	jne	%d15, 1, .L45
	.loc 1 280 0
	call	vCoreShutDownByCommand
.LVL46:
.L45:
	ret
.LFE6:
	.size	vDatasetAppRun, .-vDatasetAppRun
.section .text.eDatasetAppShutDown,"ax",@progbits
	.align 1
	.global	eDatasetAppShutDown
	.type	eDatasetAppShutDown, @function
eDatasetAppShutDown:
.LFB7:
	.loc 1 291 0
	mov.aa	%a14, %SP
.LCFI7:
	.loc 1 293 0
	mov	%d15, 0
	movh.a	%a15, hi:m_boReady
	st.b	[%a15] lo:m_boReady, %d15
	.loc 1 294 0
	movh.a	%a12, hi:m_tLife
	lea	%a12, [%a12] lo:m_tLife
	mov.aa	%a4, %a12
	mov	%d4, 1
	movh.a	%a15, hi:gDb_tRamDatasetStatusApp02
	lea	%a15, [%a15] lo:gDb_tRamDatasetStatusApp02
	ld.bu	%d5, [%a15] 60
	call	boDatasetLifecycleOpen
.LVL47:
	jne	%d2, 1, .L56
	.loc 1 298 0
	call	vDatasetPublishLifecycle
.LVL48:
	.loc 1 299 0
	mov	%d4, 1
	call	vDatasetReceive
.LVL49:
	.loc 1 300 0
	call	vDatasetPublishLifecycle
.LVL50:
	.loc 1 301 0
	mov.aa	%a4, %a12
	call	eDatasetLifecycleWait
.LVL51:
	jeq	%d2, -1, .L57
.L56:
	.loc 1 307 0
	movh.a	%a15, hi:m_boIntegrityLost
	ld.bu	%d15, [%a15] lo:m_boIntegrityLost
	jne	%d15, 1, .L59
	mov	%d15, 3
	j	.L58
.L59:
	mov	%d15, 0
.L58:
	.loc 1 307 0 is_stmt 0 discriminator 4
	movh.a	%a15, hi:m_eSyncState
	st.b	[%a15] lo:m_eSyncState, %d15
	.loc 1 308 0 is_stmt 1 discriminator 4
	call	vDatasetPublish
.LVL52:
	.loc 1 309 0 discriminator 4
	mov	%d2, 0
.L57:
	.loc 1 310 0
	ret
.LFE7:
	.size	eDatasetAppShutDown, .-eDatasetAppShutDown
.section .text.boDatasetAppReady,"ax",@progbits
	.align 1
	.global	boDatasetAppReady
	.type	boDatasetAppReady, @function
boDatasetAppReady:
.LFB8:
	.loc 1 314 0
	mov.aa	%a14, %SP
.LCFI8:
	.loc 1 316 0
	movh.a	%a15, hi:m_boReady
	ld.bu	%d2, [%a15] lo:m_boReady
	ret
.LFE8:
	.size	boDatasetAppReady, .-boDatasetAppReady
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
	.local	m_boRestartRequested
	.align 0
	.type		 m_boRestartRequested,@object
	.size		 m_boRestartRequested,1
m_boRestartRequested:
	.space	1
	.local	m_boReady
	.align 0
	.type		 m_boReady,@object
	.size		 m_boReady,1
m_boReady:
	.space	1
	.local	m_boOwnerApplied
	.align 0
	.type		 m_boOwnerApplied,@object
	.size		 m_boOwnerApplied,1
m_boOwnerApplied:
	.space	1
	.local	m_boSyncConfigured
	.align 0
	.type		 m_boSyncConfigured,@object
	.size		 m_boSyncConfigured,1
m_boSyncConfigured:
	.space	1
	.local	m_u16Age
.section .bss.a2,"aw",@nobits
	.align 1
	.type		 m_u16Age,@object
	.size		 m_u16Age,2
m_u16Age:
	.space	2
	.local	m_eSyncState
.section .bss.a1,"aw",@nobits
	.align 0
	.type		 m_eSyncState,@object
	.size		 m_eSyncState,1
m_eSyncState:
	.space	1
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
	.uaword	.LFB5
	.uaword	.LFE5-.LFB5
	.byte	0x4
	.uaword	.LCFI2-.LFB5
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE4:
.LSFDE6:
	.uaword	.LEFDE6-.LASFDE6
.LASFDE6:
	.uaword	.Lframe0
	.uaword	.LFB2
	.uaword	.LFE2-.LFB2
	.byte	0x4
	.uaword	.LCFI3-.LFB2
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE6:
.LSFDE8:
	.uaword	.LEFDE8-.LASFDE8
.LASFDE8:
	.uaword	.Lframe0
	.uaword	.LFB3
	.uaword	.LFE3-.LFB3
	.byte	0x4
	.uaword	.LCFI4-.LFB3
	.byte	0xd
	.uleb128 0x1e
	.align 2
.LEFDE8:
.LSFDE10:
	.uaword	.LEFDE10-.LASFDE10
.LASFDE10:
	.uaword	.Lframe0
	.uaword	.LFB4
	.uaword	.LFE4-.LFB4
	.byte	0x4
	.uaword	.LCFI5-.LFB4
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
	.file 11 "src/apps/App02/Dataset/ReadParametersIntFlash.h"
	.file 12 "src/apps/App02/Dataset/Dataset.h"
	.file 13 "./src/apps/App02/AUTO_CEN_TTC2390/App_Db.h"
	.file 14 "./src/apps/App02/AUTO_CEN_TTC2390/App_Db_Acc.h"
	.file 15 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\yvals.h"
	.file 16 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\string.h"
	.file 17 "./include/core/ItfCore.h"
.section .debug_info,"",@progbits
.Ldebug_info0:
	.uaword	0x31d3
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
	.string	"src/apps/App02/Dataset/DatasetApp.c"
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
	.uleb128 0x5
	.byte	0x1
	.byte	0x6
	.string	"signed char"
	.uleb128 0x4
	.string	"TUint16"
	.byte	0x3
	.byte	0xa9
	.uaword	0x60b
	.uleb128 0x5
	.byte	0x2
	.byte	0x7
	.string	"short unsigned int"
	.uleb128 0x4
	.string	"TInt16"
	.byte	0x3
	.byte	0xaa
	.uaword	0x62f
	.uleb128 0x5
	.byte	0x2
	.byte	0x5
	.string	"short int"
	.uleb128 0x4
	.string	"TUint32"
	.byte	0x3
	.byte	0xab
	.uaword	0x64b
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
	.uaword	0x73e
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
	.uaword	0x761
	.uleb128 0x7
	.string	"pvObj"
	.byte	0x4
	.byte	0x77
	.uaword	0x761
	.byte	0
	.uleb128 0x8
	.uaword	.LASF0
	.byte	0x4
	.byte	0x78
	.uaword	0x5fc
	.byte	0x4
	.byte	0
	.uleb128 0x9
	.byte	0x4
	.uleb128 0x4
	.string	"TEleErrAdr"
	.byte	0x4
	.byte	0x79
	.uaword	0x73e
	.uleb128 0x2
	.byte	0x1
	.byte	0x5
	.byte	0x12
	.uaword	0x902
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
	.uaword	0x10ed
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
	.uaword	0x1303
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
	.uaword	0x15c0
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
	.uaword	0x16ed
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
	.uaword	0x1730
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
	.uaword	0x1984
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
	.uaword	0x19ca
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
	.uaword	0x1a6e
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
	.uaword	0x5df
	.uleb128 0x6
	.byte	0x4
	.byte	0x8
	.byte	0xb3
	.uaword	0x1aab
	.uleb128 0x7
	.string	"u16SetErrBitOn"
	.byte	0x8
	.byte	0xb5
	.uaword	0x5fc
	.byte	0
	.uleb128 0x7
	.string	"u16SetErrBitOff"
	.byte	0x8
	.byte	0xb6
	.uaword	0x5fc
	.byte	0x2
	.byte	0
	.uleb128 0x4
	.string	"TBehErrCntl"
	.byte	0x8
	.byte	0xb7
	.uaword	0x1a73
	.uleb128 0x6
	.byte	0xc
	.byte	0x8
	.byte	0xba
	.uaword	0x1b55
	.uleb128 0x7
	.string	"u16ErrSta"
	.byte	0x8
	.byte	0xbc
	.uaword	0x5fc
	.byte	0
	.uleb128 0x7
	.string	"u16ErrEveDetect"
	.byte	0x8
	.byte	0xbf
	.uaword	0x5fc
	.byte	0x2
	.uleb128 0x7
	.string	"u16ErrEveDelete"
	.byte	0x8
	.byte	0xc0
	.uaword	0x5fc
	.byte	0x4
	.uleb128 0x7
	.string	"u16ErrReqSta"
	.byte	0x8
	.byte	0xc1
	.uaword	0x5fc
	.byte	0x6
	.uleb128 0x7
	.string	"u16ErrBypassRestore"
	.byte	0x8
	.byte	0xc4
	.uaword	0x5fc
	.byte	0x8
	.uleb128 0x7
	.string	"u16ErrBypassChange"
	.byte	0x8
	.byte	0xc7
	.uaword	0x5fc
	.byte	0xa
	.byte	0
	.uleb128 0x4
	.string	"TBehErrSta"
	.byte	0x8
	.byte	0xcb
	.uaword	0x1abe
	.uleb128 0x6
	.byte	0x10
	.byte	0x8
	.byte	0xce
	.uaword	0x1b91
	.uleb128 0x7
	.string	"tErrSta"
	.byte	0x8
	.byte	0xd0
	.uaword	0x1b55
	.byte	0
	.uleb128 0x7
	.string	"tErrCntl"
	.byte	0x8
	.byte	0xd1
	.uaword	0x1aab
	.byte	0xc
	.byte	0
	.uleb128 0x4
	.string	"TBehErr"
	.byte	0x8
	.byte	0xd2
	.uaword	0x1b67
	.uleb128 0x2
	.byte	0x1
	.byte	0x9
	.byte	0x1e
	.uaword	0x1c71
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
	.uaword	0x1ba0
	.uleb128 0x2
	.byte	0x1
	.byte	0x9
	.byte	0x55
	.uaword	0x1cba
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
	.uaword	0x1c80
	.uleb128 0x6
	.byte	0xc
	.byte	0x9
	.byte	0x9e
	.uaword	0x1d4d
	.uleb128 0x7
	.string	"u16DfltParamIdx"
	.byte	0x9
	.byte	0xa0
	.uaword	0x5fc
	.byte	0
	.uleb128 0x7
	.string	"u16FlaParamIdx"
	.byte	0x9
	.byte	0xa1
	.uaword	0x5fc
	.byte	0x2
	.uleb128 0x7
	.string	"u16Crc"
	.byte	0x9
	.byte	0xa2
	.uaword	0x5fc
	.byte	0x4
	.uleb128 0x7
	.string	"u16VarMax"
	.byte	0x9
	.byte	0xa3
	.uaword	0x5fc
	.byte	0x6
	.uleb128 0x7
	.string	"u16ShadowBytes"
	.byte	0x9
	.byte	0xa4
	.uaword	0x5fc
	.byte	0x8
	.uleb128 0x7
	.string	"u16User"
	.byte	0x9
	.byte	0xa5
	.uaword	0x5fc
	.byte	0xa
	.byte	0
	.uleb128 0x4
	.string	"TDbHeadNvm"
	.byte	0x9
	.byte	0xa6
	.uaword	0x1ccd
	.uleb128 0x6
	.byte	0x8
	.byte	0x9
	.byte	0xab
	.uaword	0x1e22
	.uleb128 0x7
	.string	"u8ComandDfltSet"
	.byte	0x9
	.byte	0xae
	.uaword	0x5df
	.byte	0
	.uleb128 0x7
	.string	"boComandFlashSetUpdate"
	.byte	0x9
	.byte	0xaf
	.uaword	0x5cf
	.byte	0x1
	.uleb128 0x7
	.string	"cu8DfltSetParamIdx"
	.byte	0x9
	.byte	0xb2
	.uaword	0x1a6e
	.byte	0x2
	.uleb128 0x7
	.string	"cu8DfltSetFoundErr"
	.byte	0x9
	.byte	0xb3
	.uaword	0x1a6e
	.byte	0x3
	.uleb128 0x7
	.string	"cboFlashChaParIdx"
	.byte	0x9
	.byte	0xb4
	.uaword	0x1e22
	.byte	0x4
	.uleb128 0x7
	.string	"cboFlashFoundErr"
	.byte	0x9
	.byte	0xb5
	.uaword	0x1e22
	.byte	0x5
	.uleb128 0x7
	.string	"cboFlashChaFlaSet"
	.byte	0x9
	.byte	0xb6
	.uaword	0x1e22
	.byte	0x6
	.byte	0
	.uleb128 0xb
	.uaword	0x5cf
	.uleb128 0x4
	.string	"TDbChaOpt"
	.byte	0x9
	.byte	0xb7
	.uaword	0x1d5f
	.uleb128 0x6
	.byte	0x24
	.byte	0x9
	.byte	0xba
	.uaword	0x1e6e
	.uleb128 0x7
	.string	"tBehErr"
	.byte	0x9
	.byte	0xbd
	.uaword	0x1b91
	.byte	0
	.uleb128 0x7
	.string	"tChaOpt"
	.byte	0x9
	.byte	0xbe
	.uaword	0x1e27
	.byte	0x10
	.uleb128 0x7
	.string	"tNvm"
	.byte	0x9
	.byte	0xbf
	.uaword	0x1d4d
	.byte	0x18
	.byte	0
	.uleb128 0x4
	.string	"TDbHead"
	.byte	0x9
	.byte	0xc0
	.uaword	0x1e38
	.uleb128 0x6
	.byte	0x14
	.byte	0x9
	.byte	0xc3
	.uaword	0x1ec9
	.uleb128 0x7
	.string	"u8ListIdx"
	.byte	0x9
	.byte	0xc5
	.uaword	0x5df
	.byte	0
	.uleb128 0x7
	.string	"pvListPoi"
	.byte	0x9
	.byte	0xc6
	.uaword	0x761
	.byte	0x4
	.uleb128 0x7
	.string	"tEleErrAdr"
	.byte	0x9
	.byte	0xc7
	.uaword	0x763
	.byte	0x8
	.uleb128 0x8
	.uaword	.LASF0
	.byte	0x9
	.byte	0xc8
	.uaword	0x5fc
	.byte	0x10
	.byte	0
	.uleb128 0x4
	.string	"TDbListRef"
	.byte	0x9
	.byte	0xc9
	.uaword	0x1e7d
	.uleb128 0x6
	.byte	0x3c
	.byte	0x9
	.byte	0xcc
	.uaword	0x1f16
	.uleb128 0x7
	.string	"eStatus"
	.byte	0x9
	.byte	0xce
	.uaword	0x1cba
	.byte	0
	.uleb128 0x7
	.string	"tHead"
	.byte	0x9
	.byte	0xcf
	.uaword	0x1e6e
	.byte	0x2
	.uleb128 0x7
	.string	"tPrivateRef"
	.byte	0x9
	.byte	0xd0
	.uaword	0x1ec9
	.byte	0x28
	.byte	0
	.uleb128 0x4
	.string	"TDbListRoot"
	.byte	0x9
	.byte	0xd1
	.uaword	0x1edb
	.uleb128 0xc
	.byte	0x4
	.uaword	0x1f2f
	.uleb128 0xd
	.uleb128 0xb
	.uaword	0x5fc
	.uleb128 0xc
	.byte	0x4
	.uaword	0x1f16
	.uleb128 0xa
	.byte	0x1
	.byte	0x9
	.uahalf	0x1a1
	.uaword	0x1f74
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
	.uaword	0x1f3b
	.uleb128 0xb
	.uaword	0x761
	.uleb128 0xc
	.byte	0x4
	.uaword	0x1f93
	.uleb128 0xb
	.uaword	0x5a9
	.uleb128 0x6
	.byte	0x8
	.byte	0xa
	.byte	0x93
	.uaword	0x1fbb
	.uleb128 0x7
	.string	"pvObj"
	.byte	0xa
	.byte	0x95
	.uaword	0x761
	.byte	0
	.uleb128 0x8
	.uaword	.LASF0
	.byte	0xa
	.byte	0x96
	.uaword	0x5fc
	.byte	0x4
	.byte	0
	.uleb128 0x4
	.string	"TSigDelayAdr"
	.byte	0xa
	.byte	0x97
	.uaword	0x1f98
	.uleb128 0x2
	.byte	0x2
	.byte	0xb
	.byte	0xf
	.uaword	0x2049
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
	.uaword	0x2064
	.uleb128 0xc
	.byte	0x4
	.uaword	0x206a
	.uleb128 0xf
	.byte	0x1
	.uaword	0x207b
	.uleb128 0x10
	.uaword	0x761
	.uleb128 0x10
	.uaword	0x63c
	.byte	0
	.uleb128 0x6
	.byte	0x1c
	.byte	0xb
	.byte	0x1d
	.uaword	0x210b
	.uleb128 0x7
	.string	"eType"
	.byte	0xb
	.byte	0x1f
	.uaword	0x1c71
	.byte	0
	.uleb128 0x7
	.string	"u32Minimum"
	.byte	0xb
	.byte	0x20
	.uaword	0x63c
	.byte	0x4
	.uleb128 0x7
	.string	"u32Maximum"
	.byte	0xb
	.byte	0x21
	.uaword	0x63c
	.byte	0x8
	.uleb128 0x7
	.string	"pcu32Allowed"
	.byte	0xb
	.byte	0x22
	.uaword	0x210b
	.byte	0xc
	.uleb128 0x7
	.string	"u16AllowedCount"
	.byte	0xb
	.byte	0x23
	.uaword	0x5fc
	.byte	0x10
	.uleb128 0x7
	.string	"u32NativeSize"
	.byte	0xb
	.byte	0x24
	.uaword	0x63c
	.byte	0x14
	.uleb128 0x7
	.string	"pfWrite"
	.byte	0xb
	.byte	0x25
	.uaword	0x2049
	.byte	0x18
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x2111
	.uleb128 0xb
	.uaword	0x63c
	.uleb128 0x4
	.string	"TDatasetValueCfg"
	.byte	0xb
	.byte	0x26
	.uaword	0x207b
	.uleb128 0x6
	.byte	0x10
	.byte	0xb
	.byte	0x28
	.uaword	0x2191
	.uleb128 0x7
	.string	"u32Compatibility"
	.byte	0xb
	.byte	0x2a
	.uaword	0x63c
	.byte	0
	.uleb128 0x7
	.string	"u8Owner"
	.byte	0xb
	.byte	0x2b
	.uaword	0x5df
	.byte	0x4
	.uleb128 0x8
	.uaword	.LASF1
	.byte	0xb
	.byte	0x2c
	.uaword	0x5fc
	.byte	0x6
	.uleb128 0x7
	.string	"pcu8Schema"
	.byte	0xb
	.byte	0x2d
	.uaword	0x2191
	.byte	0x8
	.uleb128 0x7
	.string	"pctValues"
	.byte	0xb
	.byte	0x2e
	.uaword	0x2197
	.byte	0xc
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x1a6e
	.uleb128 0xc
	.byte	0x4
	.uaword	0x219d
	.uleb128 0xb
	.uaword	0x2116
	.uleb128 0x4
	.string	"TDatasetBlockCfg"
	.byte	0xb
	.byte	0x2f
	.uaword	0x212e
	.uleb128 0x6
	.byte	0x28
	.byte	0xb
	.byte	0x31
	.uaword	0x21ee
	.uleb128 0x7
	.string	"u32Crc"
	.byte	0xb
	.byte	0x33
	.uaword	0x63c
	.byte	0
	.uleb128 0x8
	.uaword	.LASF2
	.byte	0xb
	.byte	0x34
	.uaword	0x63c
	.byte	0x4
	.uleb128 0x7
	.string	"au8Pair"
	.byte	0xb
	.byte	0x35
	.uaword	0x21ee
	.byte	0x8
	.byte	0
	.uleb128 0x11
	.uaword	0x5df
	.uaword	0x21fe
	.uleb128 0x12
	.uaword	0x6c1
	.byte	0x1f
	.byte	0
	.uleb128 0x4
	.string	"TDatasetBlockInfo"
	.byte	0xb
	.byte	0x36
	.uaword	0x21ba
	.uleb128 0x2
	.byte	0x1
	.byte	0xc
	.byte	0x18
	.uaword	0x22c2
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
	.byte	0x21
	.uaword	0x2217
	.uleb128 0x2
	.byte	0x1
	.byte	0xc
	.byte	0x25
	.uaword	0x234c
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
	.byte	0xc
	.byte	0x2b
	.uaword	0x22d8
	.uleb128 0x2
	.byte	0x1
	.byte	0xc
	.byte	0x2f
	.uaword	0x23c3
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
	.byte	0x33
	.uaword	0x2365
	.uleb128 0x2
	.byte	0x1
	.byte	0xc
	.byte	0x37
	.uaword	0x244c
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
	.byte	0x3c
	.uaword	0x23dc
	.uleb128 0x6
	.byte	0x10
	.byte	0xc
	.byte	0x3f
	.uaword	0x24bd
	.uleb128 0x7
	.string	"ptList"
	.byte	0xc
	.byte	0x41
	.uaword	0x1f35
	.byte	0
	.uleb128 0x7
	.string	"pu32StoredCrc"
	.byte	0xc
	.byte	0x42
	.uaword	0x24bd
	.byte	0x4
	.uleb128 0x7
	.string	"pu32StoredRevision"
	.byte	0xc
	.byte	0x43
	.uaword	0x24bd
	.byte	0x8
	.uleb128 0x8
	.uaword	.LASF1
	.byte	0xc
	.byte	0x44
	.uaword	0x5fc
	.byte	0xc
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x63c
	.uleb128 0x4
	.string	"TDatasetListCfg"
	.byte	0xc
	.byte	0x45
	.uaword	0x2468
	.uleb128 0x6
	.byte	0x20
	.byte	0xc
	.byte	0x47
	.uaword	0x2548
	.uleb128 0x7
	.string	"tFormat"
	.byte	0xc
	.byte	0x49
	.uaword	0x21a2
	.byte	0
	.uleb128 0x7
	.string	"u32FlashAddress"
	.byte	0xc
	.byte	0x4a
	.uaword	0x63c
	.byte	0x10
	.uleb128 0x7
	.string	"pctLists"
	.byte	0xc
	.byte	0x4b
	.uaword	0x2548
	.byte	0x14
	.uleb128 0x7
	.string	"u16ListCount"
	.byte	0xc
	.byte	0x4c
	.uaword	0x5fc
	.byte	0x18
	.uleb128 0x7
	.string	"cppvParameters"
	.byte	0xc
	.byte	0x4d
	.uaword	0x2553
	.byte	0x1c
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x254e
	.uleb128 0xb
	.uaword	0x24c3
	.uleb128 0xc
	.byte	0x4
	.uaword	0x1f88
	.uleb128 0x4
	.string	"TDatasetCfg"
	.byte	0xc
	.byte	0x4e
	.uaword	0x24da
	.uleb128 0x13
	.uahalf	0xfdc
	.byte	0xc
	.byte	0x50
	.uaword	0x2665
	.uleb128 0x7
	.string	"pctCfg"
	.byte	0xc
	.byte	0x52
	.uaword	0x2665
	.byte	0
	.uleb128 0x7
	.string	"tBlock"
	.byte	0xc
	.byte	0x53
	.uaword	0x21fe
	.byte	0x4
	.uleb128 0x7
	.string	"au32Values"
	.byte	0xc
	.byte	0x54
	.uaword	0x2670
	.byte	0x2c
	.uleb128 0x14
	.string	"eStatus"
	.byte	0xc
	.byte	0x55
	.uaword	0x22c2
	.uahalf	0xfcc
	.uleb128 0x14
	.string	"eReadResult"
	.byte	0xc
	.byte	0x56
	.uaword	0x59a
	.uahalf	0xfce
	.uleb128 0x14
	.string	"u16InvalidRow"
	.byte	0xc
	.byte	0x57
	.uaword	0x5fc
	.uahalf	0xfd0
	.uleb128 0x14
	.string	"u16StoreRequest"
	.byte	0xc
	.byte	0x58
	.uaword	0x5fc
	.uahalf	0xfd2
	.uleb128 0x14
	.string	"u16ListIndex"
	.byte	0xc
	.byte	0x59
	.uaword	0x5fc
	.uahalf	0xfd4
	.uleb128 0x14
	.string	"u16FirstValue"
	.byte	0xc
	.byte	0x5a
	.uaword	0x5fc
	.uahalf	0xfd6
	.uleb128 0x14
	.string	"boMapped"
	.byte	0xc
	.byte	0x5b
	.uaword	0x5cf
	.uahalf	0xfd8
	.uleb128 0x14
	.string	"boStorePending"
	.byte	0xc
	.byte	0x5c
	.uaword	0x5cf
	.uahalf	0xfd9
	.uleb128 0x14
	.string	"boReady"
	.byte	0xc
	.byte	0x5d
	.uaword	0x5cf
	.uahalf	0xfda
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x266b
	.uleb128 0xb
	.uaword	0x2559
	.uleb128 0x11
	.uaword	0x63c
	.uaword	0x2681
	.uleb128 0x15
	.uaword	0x6c1
	.uahalf	0x3e7
	.byte	0
	.uleb128 0x4
	.string	"TDataset"
	.byte	0xc
	.byte	0x5e
	.uaword	0x256c
	.uleb128 0x6
	.byte	0x8
	.byte	0xc
	.byte	0x60
	.uaword	0x26d3
	.uleb128 0x7
	.string	"pvList"
	.byte	0xc
	.byte	0x62
	.uaword	0x761
	.byte	0
	.uleb128 0x7
	.string	"u8UpdateCount"
	.byte	0xc
	.byte	0x63
	.uaword	0x5df
	.byte	0x4
	.uleb128 0x7
	.string	"boRequested"
	.byte	0xc
	.byte	0x64
	.uaword	0x5cf
	.byte	0x5
	.byte	0
	.uleb128 0x4
	.string	"TDatasetSync"
	.byte	0xc
	.byte	0x65
	.uaword	0x2691
	.uleb128 0x6
	.byte	0x14
	.byte	0xc
	.byte	0x69
	.uaword	0x279c
	.uleb128 0x7
	.string	"tTimer"
	.byte	0xc
	.byte	0x6b
	.uaword	0x1fbb
	.byte	0
	.uleb128 0x7
	.string	"eCreateResult"
	.byte	0xc
	.byte	0x6c
	.uaword	0x59a
	.byte	0x8
	.uleb128 0x7
	.string	"eTimerResult"
	.byte	0xc
	.byte	0x6d
	.uaword	0x59a
	.byte	0xa
	.uleb128 0x7
	.string	"eStep"
	.byte	0xc
	.byte	0x6e
	.uaword	0x244c
	.byte	0xc
	.uleb128 0x7
	.string	"eRequest"
	.byte	0xc
	.byte	0x6f
	.uaword	0x23c3
	.byte	0xd
	.uleb128 0x7
	.string	"ePeerHandled"
	.byte	0xc
	.byte	0x70
	.uaword	0x23c3
	.byte	0xe
	.uleb128 0x7
	.string	"u16Calls"
	.byte	0xc
	.byte	0x71
	.uaword	0x5fc
	.byte	0x10
	.uleb128 0x7
	.string	"boCreateAttempted"
	.byte	0xc
	.byte	0x72
	.uaword	0x5cf
	.byte	0x12
	.uleb128 0x7
	.string	"boWaitDone"
	.byte	0xc
	.byte	0x73
	.uaword	0x5cf
	.byte	0x13
	.byte	0
	.uleb128 0x4
	.string	"TDatasetLifecycle"
	.byte	0xc
	.byte	0x74
	.uaword	0x26e7
	.uleb128 0x6
	.byte	0x68
	.byte	0xd
	.byte	0x33
	.uaword	0x2845
	.uleb128 0x8
	.uaword	.LASF3
	.byte	0xd
	.byte	0x35
	.uaword	0x1f16
	.byte	0
	.uleb128 0x8
	.uaword	.LASF4
	.byte	0xd
	.byte	0x36
	.uaword	0x5cf
	.byte	0x3c
	.uleb128 0x8
	.uaword	.LASF5
	.byte	0xd
	.byte	0x37
	.uaword	0x63c
	.byte	0x40
	.uleb128 0x8
	.uaword	.LASF6
	.byte	0xd
	.byte	0x38
	.uaword	0x2845
	.byte	0x44
	.uleb128 0x8
	.uaword	.LASF7
	.byte	0xd
	.byte	0x39
	.uaword	0x2845
	.byte	0x54
	.uleb128 0x7
	.string	"u8DatasetStatus"
	.byte	0xd
	.byte	0x3a
	.uaword	0x5df
	.byte	0x64
	.uleb128 0x7
	.string	"u8DatasetSyncState"
	.byte	0xd
	.byte	0x3b
	.uaword	0x5df
	.byte	0x65
	.uleb128 0x8
	.uaword	.LASF8
	.byte	0xd
	.byte	0x3c
	.uaword	0x5df
	.byte	0x66
	.uleb128 0x8
	.uaword	.LASF9
	.byte	0xd
	.byte	0x3d
	.uaword	0x5df
	.byte	0x67
	.byte	0
	.uleb128 0x11
	.uaword	0x5df
	.uaword	0x2855
	.uleb128 0x12
	.uaword	0x6c1
	.byte	0xf
	.byte	0
	.uleb128 0x4
	.string	"TDbRamDatasetStatusApp02"
	.byte	0xd
	.byte	0x3e
	.uaword	0x27b5
	.uleb128 0x6
	.byte	0x68
	.byte	0xe
	.byte	0x26
	.uaword	0x28d2
	.uleb128 0x8
	.uaword	.LASF3
	.byte	0xe
	.byte	0x28
	.uaword	0x1f16
	.byte	0
	.uleb128 0x8
	.uaword	.LASF4
	.byte	0xe
	.byte	0x29
	.uaword	0x5cf
	.byte	0x3c
	.uleb128 0x8
	.uaword	.LASF5
	.byte	0xe
	.byte	0x2a
	.uaword	0x63c
	.byte	0x40
	.uleb128 0x8
	.uaword	.LASF6
	.byte	0xe
	.byte	0x2b
	.uaword	0x2845
	.byte	0x44
	.uleb128 0x8
	.uaword	.LASF7
	.byte	0xe
	.byte	0x2c
	.uaword	0x2845
	.byte	0x54
	.uleb128 0x8
	.uaword	.LASF8
	.byte	0xe
	.byte	0x2d
	.uaword	0x5df
	.byte	0x64
	.uleb128 0x8
	.uaword	.LASF9
	.byte	0xe
	.byte	0x2e
	.uaword	0x5df
	.byte	0x65
	.byte	0
	.uleb128 0x4
	.string	"TDbRamSharedParameters"
	.byte	0xe
	.byte	0x2f
	.uaword	0x2875
	.uleb128 0xe
	.string	"_Sizet"
	.byte	0xf
	.uahalf	0x1df
	.uaword	0x6a0
	.uleb128 0x4
	.string	"size_t"
	.byte	0x10
	.byte	0x18
	.uaword	0x28f0
	.uleb128 0x2
	.byte	0x2
	.byte	0x1
	.byte	0x16
	.uaword	0x2934
	.uleb128 0x3
	.string	"DATASET_FORWARD_TIMEOUT_MS"
	.sleb128 1000
	.byte	0
	.uleb128 0x16
	.string	"vDatasetPublishLifecycle"
	.byte	0x1
	.byte	0x2d
	.byte	0x1
	.uaword	.LFB0
	.uaword	.LFE0
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2971
	.uleb128 0x17
	.uaword	.LVL0
	.uaword	0x2eff
	.uleb128 0x18
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8c
	.sleb128 0
	.byte	0
	.byte	0
	.uleb128 0x16
	.string	"vDatasetPublish"
	.byte	0x1
	.byte	0x39
	.byte	0x1
	.uaword	.LFB1
	.uaword	.LFE1
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2a33
	.uleb128 0x19
	.string	"u32Half"
	.byte	0x1
	.byte	0x3b
	.uaword	0x2111
	.byte	0x10
	.uleb128 0x1a
	.uaword	.LASF2
	.byte	0x1
	.byte	0x3c
	.uaword	0x2111
	.uaword	.LLST0
	.uleb128 0x1b
	.uaword	.LVL3
	.uaword	0x2934
	.uleb128 0x1c
	.uaword	.LVL4
	.uaword	0x2f39
	.uaword	0x29db
	.uleb128 0x18
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x40
	.uleb128 0x18
	.byte	0x1
	.byte	0x65
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.uleb128 0x18
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x78
	.sleb128 0
	.byte	0
	.uleb128 0x1c
	.uaword	.LVL5
	.uaword	0x2f39
	.uaword	0x29fa
	.uleb128 0x18
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x40
	.uleb128 0x18
	.byte	0x1
	.byte	0x65
	.byte	0x2
	.byte	0x8d
	.sleb128 16
	.uleb128 0x18
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x78
	.sleb128 16
	.byte	0
	.uleb128 0x1c
	.uaword	.LVL6
	.uaword	0x2f5e
	.uaword	0x2a18
	.uleb128 0x18
	.byte	0x1
	.byte	0x55
	.byte	0x1
	.byte	0x40
	.uleb128 0x18
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.uleb128 0x18
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0
	.uleb128 0x17
	.uaword	.LVL7
	.uaword	0x2f5e
	.uleb128 0x18
	.byte	0x1
	.byte	0x55
	.byte	0x1
	.byte	0x40
	.uleb128 0x18
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.uleb128 0x18
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8d
	.sleb128 16
	.byte	0
	.byte	0
	.uleb128 0x16
	.string	"vDatasetReceive"
	.byte	0x1
	.byte	0x89
	.byte	0x1
	.uaword	.LFB5
	.uaword	.LFE5
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2b3a
	.uleb128 0x1d
	.string	"boShutdown"
	.byte	0x1
	.byte	0x89
	.uaword	0x5cf
	.uaword	.LLST1
	.uleb128 0x1e
	.string	"eResult"
	.byte	0x1
	.byte	0x8b
	.uaword	0x59a
	.uaword	.LLST2
	.uleb128 0x1e
	.string	"ePeerBefore"
	.byte	0x1
	.byte	0x8c
	.uaword	0x23c3
	.uaword	.LLST3
	.uleb128 0x1e
	.string	"boNew"
	.byte	0x1
	.byte	0x8d
	.uaword	0x5cf
	.uaword	.LLST4
	.uleb128 0x1e
	.string	"u16MaxCalls"
	.byte	0x1
	.byte	0x8e
	.uaword	0x1f30
	.uaword	.LLST5
	.uleb128 0x1c
	.uaword	.LVL11
	.uaword	0x2f83
	.uaword	0x2ad3
	.uleb128 0x18
	.byte	0x1
	.byte	0x54
	.byte	0x3
	.byte	0xa
	.uahalf	0x3e8
	.byte	0
	.uleb128 0x1c
	.uaword	.LVL13
	.uaword	0x2fac
	.uaword	0x2aea
	.uleb128 0x18
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	m_tSync
	.byte	0
	.uleb128 0x1c
	.uaword	.LVL17
	.uaword	0x2fd3
	.uaword	0x2b04
	.uleb128 0x18
	.byte	0x1
	.byte	0x56
	.byte	0x2
	.byte	0x78
	.sleb128 0
	.uleb128 0x18
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8c
	.sleb128 0
	.byte	0
	.uleb128 0x1c
	.uaword	.LVL31
	.uaword	0x3014
	.uaword	0x2b18
	.uleb128 0x18
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8c
	.sleb128 0
	.byte	0
	.uleb128 0x17
	.uaword	.LVL32
	.uaword	0x303c
	.uleb128 0x18
	.byte	0x1
	.byte	0x66
	.byte	0x3
	.byte	0x8f
	.sleb128 84
	.uleb128 0x18
	.byte	0x1
	.byte	0x65
	.byte	0x3
	.byte	0x8f
	.sleb128 68
	.uleb128 0x18
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	m_tDataset+4
	.byte	0
	.byte	0
	.uleb128 0x1f
	.byte	0x1
	.string	"vDatasetAppInvalidate"
	.byte	0x1
	.byte	0x5a
	.byte	0x1
	.uaword	.LFB2
	.uaword	.LFE2
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2b6e
	.uleb128 0x1b
	.uaword	.LVL33
	.uaword	0x2971
	.byte	0
	.uleb128 0x20
	.byte	0x1
	.string	"eDatasetAppStartUp"
	.byte	0x1
	.byte	0x66
	.byte	0x1
	.uaword	0x59a
	.uaword	.LFB3
	.uaword	.LFE3
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2bb6
	.uleb128 0x17
	.uaword	.LVL34
	.uaword	0x307b
	.uleb128 0x18
	.byte	0x1
	.byte	0x65
	.byte	0x5
	.byte	0x3
	.uaword	.LC0
	.uleb128 0x18
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	m_tLife
	.byte	0
	.byte	0
	.uleb128 0x1f
	.byte	0x1
	.string	"vDatasetAppInit"
	.byte	0x1
	.byte	0x6d
	.byte	0x1
	.uaword	.LFB4
	.uaword	.LFE4
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2c31
	.uleb128 0x1c
	.uaword	.LVL35
	.uaword	0x30ac
	.uaword	0x2bf1
	.uleb128 0x18
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	m_tLife
	.byte	0
	.uleb128 0x1c
	.uaword	.LVL36
	.uaword	0x2f5e
	.uaword	0x2c14
	.uleb128 0x18
	.byte	0x1
	.byte	0x55
	.byte	0x3
	.byte	0xa
	.uahalf	0xfdc
	.uleb128 0x18
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.uleb128 0x18
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	m_tDataset
	.byte	0
	.uleb128 0x1c
	.uaword	.LVL37
	.uaword	0x30d2
	.uaword	0x2c27
	.uleb128 0x18
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.byte	0
	.uleb128 0x1b
	.uaword	.LVL38
	.uaword	0x2971
	.byte	0
	.uleb128 0x1f
	.byte	0x1
	.string	"vDatasetAppRun"
	.byte	0x1
	.byte	0xf7
	.byte	0x1
	.uaword	.LFB6
	.uaword	.LFE6
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2ccc
	.uleb128 0x1e
	.string	"boWasReady"
	.byte	0x1
	.byte	0xf9
	.uaword	0x1e22
	.uaword	.LLST6
	.uleb128 0x1e
	.string	"eLoad"
	.byte	0x1
	.byte	0xfa
	.uaword	0x59a
	.uaword	.LLST7
	.uleb128 0x1c
	.uaword	.LVL40
	.uaword	0x2a33
	.uaword	0x2c8e
	.uleb128 0x18
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x30
	.byte	0
	.uleb128 0x1c
	.uaword	.LVL41
	.uaword	0x30ff
	.uaword	0x2ca5
	.uleb128 0x18
	.byte	0x1
	.byte	0x64
	.byte	0x5
	.byte	0x3
	.uaword	m_tDataset
	.byte	0
	.uleb128 0x1c
	.uaword	.LVL44
	.uaword	0x312a
	.uaword	0x2cb9
	.uleb128 0x18
	.byte	0x1
	.byte	0x54
	.byte	0x2
	.byte	0x78
	.sleb128 0
	.byte	0
	.uleb128 0x1b
	.uaword	.LVL45
	.uaword	0x2971
	.uleb128 0x1b
	.uaword	.LVL46
	.uaword	0x315d
	.byte	0
	.uleb128 0x21
	.byte	0x1
	.string	"eDatasetAppShutDown"
	.byte	0x1
	.uahalf	0x122
	.byte	0x1
	.uaword	0x59a
	.uaword	.LFB7
	.uaword	.LFE7
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uaword	0x2d55
	.uleb128 0x1c
	.uaword	.LVL47
	.uaword	0x317b
	.uaword	0x2d12
	.uleb128 0x18
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x31
	.uleb128 0x18
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8c
	.sleb128 0
	.byte	0
	.uleb128 0x1b
	.uaword	.LVL48
	.uaword	0x2934
	.uleb128 0x1c
	.uaword	.LVL49
	.uaword	0x2a33
	.uaword	0x2d2e
	.uleb128 0x18
	.byte	0x1
	.byte	0x54
	.byte	0x1
	.byte	0x31
	.byte	0
	.uleb128 0x1b
	.uaword	.LVL50
	.uaword	0x2934
	.uleb128 0x1c
	.uaword	.LVL51
	.uaword	0x31b0
	.uaword	0x2d4b
	.uleb128 0x18
	.byte	0x1
	.byte	0x64
	.byte	0x2
	.byte	0x8c
	.sleb128 0
	.byte	0
	.uleb128 0x1b
	.uaword	.LVL52
	.uaword	0x2971
	.byte	0
	.uleb128 0x22
	.byte	0x1
	.string	"boDatasetAppReady"
	.byte	0x1
	.uahalf	0x139
	.byte	0x1
	.uaword	0x5cf
	.uaword	.LFB8
	.uaword	.LFE8
	.byte	0x1
	.byte	0x9c
	.byte	0x1
	.uleb128 0x23
	.string	"m_tDataset"
	.byte	0x1
	.byte	0x19
	.uaword	0x2681
	.byte	0x5
	.byte	0x3
	.uaword	m_tDataset
	.uleb128 0x23
	.string	"m_tSync"
	.byte	0x1
	.byte	0x1a
	.uaword	0x26d3
	.byte	0x5
	.byte	0x3
	.uaword	m_tSync
	.uleb128 0x23
	.string	"m_eSyncState"
	.byte	0x1
	.byte	0x1b
	.uaword	0x234c
	.byte	0x5
	.byte	0x3
	.uaword	m_eSyncState
	.uleb128 0x23
	.string	"m_u16Age"
	.byte	0x1
	.byte	0x1c
	.uaword	0x5fc
	.byte	0x5
	.byte	0x3
	.uaword	m_u16Age
	.uleb128 0x23
	.string	"m_boSyncConfigured"
	.byte	0x1
	.byte	0x1d
	.uaword	0x5cf
	.byte	0x5
	.byte	0x3
	.uaword	m_boSyncConfigured
	.uleb128 0x23
	.string	"m_boOwnerApplied"
	.byte	0x1
	.byte	0x1e
	.uaword	0x5cf
	.byte	0x5
	.byte	0x3
	.uaword	m_boOwnerApplied
	.uleb128 0x23
	.string	"m_boReady"
	.byte	0x1
	.byte	0x1f
	.uaword	0x5cf
	.byte	0x5
	.byte	0x3
	.uaword	m_boReady
	.uleb128 0x23
	.string	"m_boRestartRequested"
	.byte	0x1
	.byte	0x20
	.uaword	0x5cf
	.byte	0x5
	.byte	0x3
	.uaword	m_boRestartRequested
	.uleb128 0x23
	.string	"m_boRevoked"
	.byte	0x1
	.byte	0x22
	.uaword	0x5cf
	.byte	0x5
	.byte	0x3
	.uaword	m_boRevoked
	.uleb128 0x23
	.string	"m_boIntegrityLost"
	.byte	0x1
	.byte	0x23
	.uaword	0x5cf
	.byte	0x5
	.byte	0x3
	.uaword	m_boIntegrityLost
	.uleb128 0x23
	.string	"m_tLife"
	.byte	0x1
	.byte	0x24
	.uaword	0x279c
	.byte	0x5
	.byte	0x3
	.uaword	m_tLife
	.uleb128 0x24
	.string	"g_ctDatasetCfg"
	.byte	0xc
	.byte	0x77
	.uaword	0x266b
	.byte	0x1
	.byte	0x1
	.uleb128 0x24
	.string	"gDb_tRamDatasetStatusApp02"
	.byte	0xd
	.byte	0xe6
	.uaword	0x2855
	.byte	0x1
	.byte	0x1
	.uleb128 0x24
	.string	"gDbSync_tRamSharedParameters"
	.byte	0xe
	.byte	0x34
	.uaword	0x28d2
	.byte	0x1
	.byte	0x1
	.uleb128 0x25
	.byte	0x1
	.string	"eDatasetLifecyclePublished"
	.byte	0xc
	.byte	0xbe
	.byte	0x1
	.uaword	0x23c3
	.byte	0x1
	.uaword	0x2f2e
	.uleb128 0x10
	.uaword	0x2f2e
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x2f34
	.uleb128 0xb
	.uaword	0x279c
	.uleb128 0x25
	.byte	0x1
	.string	"memcpy"
	.byte	0x10
	.byte	0x1e
	.byte	0x1
	.uaword	0x761
	.byte	0x1
	.uaword	0x2f5e
	.uleb128 0x10
	.uaword	0x761
	.uleb128 0x10
	.uaword	0x1f29
	.uleb128 0x10
	.uaword	0x28ff
	.byte	0
	.uleb128 0x25
	.byte	0x1
	.string	"memset"
	.byte	0x10
	.byte	0x1f
	.byte	0x1
	.uaword	0x761
	.byte	0x1
	.uaword	0x2f83
	.uleb128 0x10
	.uaword	0x761
	.uleb128 0x10
	.uaword	0x65b
	.uleb128 0x10
	.uaword	0x28ff
	.byte	0
	.uleb128 0x25
	.byte	0x1
	.string	"u16DatasetCallsForMs"
	.byte	0xc
	.byte	0xdf
	.byte	0x1
	.uaword	0x5fc
	.byte	0x1
	.uaword	0x2fac
	.uleb128 0x10
	.uaword	0x63c
	.byte	0
	.uleb128 0x25
	.byte	0x1
	.string	"eDatasetSync"
	.byte	0xc
	.byte	0x90
	.byte	0x1
	.uaword	0x59a
	.byte	0x1
	.uaword	0x2fcd
	.uleb128 0x10
	.uaword	0x2fcd
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x26d3
	.uleb128 0x25
	.byte	0x1
	.string	"boDatasetLifecycleTrack"
	.byte	0xc
	.byte	0xd5
	.byte	0x1
	.uaword	0x5cf
	.byte	0x1
	.uaword	0x300e
	.uleb128 0x10
	.uaword	0x300e
	.uleb128 0x10
	.uaword	0x5df
	.uleb128 0x10
	.uaword	0x5df
	.uleb128 0x10
	.uaword	0x5cf
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x279c
	.uleb128 0x26
	.byte	0x1
	.string	"vDatasetInit"
	.byte	0xc
	.byte	0x7f
	.byte	0x1
	.byte	0x1
	.uaword	0x3036
	.uleb128 0x10
	.uaword	0x3036
	.uleb128 0x10
	.uaword	0x2665
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x2681
	.uleb128 0x25
	.byte	0x1
	.string	"boDatasetMatches"
	.byte	0xc
	.byte	0x99
	.byte	0x1
	.uaword	0x5cf
	.byte	0x1
	.uaword	0x3070
	.uleb128 0x10
	.uaword	0x3070
	.uleb128 0x10
	.uaword	0x63c
	.uleb128 0x10
	.uaword	0x2191
	.uleb128 0x10
	.uaword	0x2191
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.uaword	0x3076
	.uleb128 0xb
	.uaword	0x21fe
	.uleb128 0x25
	.byte	0x1
	.string	"eDatasetLifecycleCreate"
	.byte	0xc
	.byte	0xb3
	.byte	0x1
	.uaword	0x59a
	.byte	0x1
	.uaword	0x30ac
	.uleb128 0x10
	.uaword	0x300e
	.uleb128 0x10
	.uaword	0x1f8d
	.byte	0
	.uleb128 0x26
	.byte	0x1
	.string	"vDatasetLifecycleInit"
	.byte	0xc
	.byte	0xb9
	.byte	0x1
	.byte	0x1
	.uaword	0x30d2
	.uleb128 0x10
	.uaword	0x300e
	.byte	0
	.uleb128 0x27
	.byte	0x1
	.string	"eCoreDbSyncModeSet"
	.byte	0x9
	.uahalf	0x513
	.byte	0x1
	.uaword	0x59a
	.byte	0x1
	.uaword	0x30ff
	.uleb128 0x10
	.uaword	0x761
	.uleb128 0x10
	.uaword	0x1f74
	.byte	0
	.uleb128 0x25
	.byte	0x1
	.string	"eDatasetLoadParameters"
	.byte	0xc
	.byte	0x88
	.byte	0x1
	.uaword	0x59a
	.byte	0x1
	.uaword	0x312a
	.uleb128 0x10
	.uaword	0x3036
	.byte	0
	.uleb128 0x25
	.byte	0x1
	.string	"boDatasetLossLatched"
	.byte	0xc
	.byte	0xad
	.byte	0x1
	.uaword	0x5cf
	.byte	0x1
	.uaword	0x315d
	.uleb128 0x10
	.uaword	0x5cf
	.uleb128 0x10
	.uaword	0x5cf
	.uleb128 0x10
	.uaword	0x5cf
	.byte	0
	.uleb128 0x28
	.byte	0x1
	.string	"vCoreShutDownByCommand"
	.byte	0x11
	.uahalf	0x165
	.byte	0x1
	.byte	0x1
	.uleb128 0x25
	.byte	0x1
	.string	"boDatasetLifecycleOpen"
	.byte	0xc
	.byte	0xc8
	.byte	0x1
	.uaword	0x5cf
	.byte	0x1
	.uaword	0x31b0
	.uleb128 0x10
	.uaword	0x300e
	.uleb128 0x10
	.uaword	0x23c3
	.uleb128 0x10
	.uaword	0x5cf
	.byte	0
	.uleb128 0x29
	.byte	0x1
	.string	"eDatasetLifecycleWait"
	.byte	0xc
	.byte	0xdd
	.byte	0x1
	.uaword	0x59a
	.byte	0x1
	.uleb128 0x10
	.uaword	0x300e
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
	.uleb128 0x1
	.byte	0x1
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x12
	.uleb128 0x21
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x2f
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0x13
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
	.uleb128 0x14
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
	.uleb128 0x15
	.uleb128 0x21
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x2f
	.uleb128 0x5
	.byte	0
	.byte	0
	.uleb128 0x16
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
	.uleb128 0x17
	.uleb128 0x4109
	.byte	0x1
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x31
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x18
	.uleb128 0x410a
	.byte	0
	.uleb128 0x2
	.uleb128 0xa
	.uleb128 0x2111
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x19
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
	.uleb128 0x1a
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
	.uleb128 0x1b
	.uleb128 0x4109
	.byte	0
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x31
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x1c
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
	.uleb128 0x20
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
	.uleb128 0x21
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
	.uleb128 0x25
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
	.uleb128 0x26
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
	.uleb128 0x27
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
	.uleb128 0x28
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
	.uleb128 0x29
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
	.byte	0
	.byte	0
	.byte	0
.section .debug_loc,"",@progbits
.Ldebug_loc0:
.LLST0:
	.uaword	.LVL2
	.uaword	.LVL8
	.uahalf	0x1
	.byte	0x5f
	.uaword	0
	.uaword	0
.LLST1:
	.uaword	.LVL9
	.uaword	.LVL10
	.uahalf	0x1
	.byte	0x54
	.uaword	.LVL10
	.uaword	.LFE5
	.uahalf	0x4
	.byte	0xf3
	.uleb128 0x1
	.byte	0x54
	.byte	0x9f
	.uaword	0
	.uaword	0
.LLST2:
	.uaword	.LVL14
	.uaword	.LVL15
	.uahalf	0x1
	.byte	0x52
	.uaword	.LVL15
	.uaword	.LVL22
	.uahalf	0x1
	.byte	0x5f
	.uaword	.LVL23
	.uaword	.LVL24
	.uahalf	0x1
	.byte	0x5f
	.uaword	.LVL25
	.uaword	.LVL26
	.uahalf	0x1
	.byte	0x5f
	.uaword	.LVL27
	.uaword	.LVL28
	.uahalf	0x1
	.byte	0x5f
	.uaword	.LVL29
	.uaword	.LVL30
	.uahalf	0x1
	.byte	0x5f
	.uaword	0
	.uaword	0
.LLST3:
	.uaword	.LVL16
	.uaword	.LVL17-1
	.uahalf	0x5
	.byte	0x3
	.uaword	m_tLife+14
	.uaword	.LVL17-1
	.uaword	.LVL21
	.uahalf	0x1
	.byte	0x5a
	.uaword	0
	.uaword	0
.LLST4:
	.uaword	.LVL17
	.uaword	.LVL18
	.uahalf	0x1
	.byte	0x52
	.uaword	.LVL19
	.uaword	.LVL20
	.uahalf	0x1
	.byte	0x52
	.uaword	0
	.uaword	0
.LLST5:
	.uaword	.LVL12
	.uaword	.LVL13-1
	.uahalf	0x1
	.byte	0x52
	.uaword	.LVL13-1
	.uaword	.LFE5
	.uahalf	0x1
	.byte	0x59
	.uaword	0
	.uaword	0
.LLST6:
	.uaword	.LVL39
	.uaword	.LVL40-1
	.uahalf	0x5
	.byte	0x3
	.uaword	m_boReady
	.uaword	.LVL40-1
	.uaword	.LFE6
	.uahalf	0x1
	.byte	0x58
	.uaword	0
	.uaword	0
.LLST7:
	.uaword	.LVL39
	.uaword	.LVL41
	.uahalf	0x3
	.byte	0x9
	.byte	0xff
	.byte	0x9f
	.uaword	.LVL41
	.uaword	.LVL42
	.uahalf	0x1
	.byte	0x52
	.uaword	.LVL42
	.uaword	.LVL43
	.uahalf	0x3
	.byte	0x9
	.byte	0xff
	.byte	0x9f
	.uaword	.LVL43
	.uaword	.LVL44-1
	.uahalf	0x1
	.byte	0x52
	.uaword	0
	.uaword	0
.section .debug_aranges,"",@progbits
	.uaword	0x5c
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
	.uaword	.LFB5
	.uaword	.LFE5-.LFB5
	.uaword	.LFB2
	.uaword	.LFE2-.LFB2
	.uaword	.LFB3
	.uaword	.LFE3-.LFB3
	.uaword	.LFB4
	.uaword	.LFE4-.LFB4
	.uaword	.LFB6
	.uaword	.LFE6-.LFB6
	.uaword	.LFB7
	.uaword	.LFE7-.LFB7
	.uaword	.LFB8
	.uaword	.LFE8-.LFB8
	.uaword	0
	.uaword	0
.section .debug_ranges,"",@progbits
.Ldebug_ranges0:
	.uaword	.LFB0
	.uaword	.LFE0
	.uaword	.LFB1
	.uaword	.LFE1
	.uaword	.LFB5
	.uaword	.LFE5
	.uaword	.LFB2
	.uaword	.LFE2
	.uaword	.LFB3
	.uaword	.LFE3
	.uaword	.LFB4
	.uaword	.LFE4
	.uaword	.LFB6
	.uaword	.LFE6
	.uaword	.LFB7
	.uaword	.LFE7
	.uaword	.LFB8
	.uaword	.LFE8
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
	.file 18 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\stdc-predef.h"
	.byte	0x3
	.uleb128 0xc
	.uleb128 0x12
	.byte	0x7
	.uaword	.Ldebug_macro1
	.byte	0x4
	.byte	0x3
	.uleb128 0xe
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
	.file 19 "./src/autoconfig.h"
	.byte	0x3
	.uleb128 0xd
	.uleb128 0x13
	.byte	0x7
	.uaword	.Ldebug_macro2
	.byte	0x4
	.file 20 "./src/appconfig.h"
	.byte	0x3
	.uleb128 0xe
	.uleb128 0x14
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
	.file 21 "./include/basic/ItfBasEleErr.h"
	.byte	0x3
	.uleb128 0xf
	.uleb128 0x15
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
	.uleb128 0x11
	.byte	0x1
	.uleb128 0xb
	.string	"__ITFCORE__ "
	.file 22 "./include/core/ItfCoreLibTab.h"
	.byte	0x3
	.uleb128 0x10
	.uleb128 0x16
	.byte	0x7
	.uaword	.Ldebug_macro6
	.file 23 "./src/apps/App02/AUTO_CEN_TTC2390/Cfg_LibRegistry.h"
	.byte	0x3
	.uleb128 0x49
	.uleb128 0x17
	.byte	0x1
	.uleb128 0x10
	.string	"__CFGLIBREGISTRY__ "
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
	.file 31 "./src/apps/App02/AUTO_CEN_TTC2390/App_ErrDefine.h"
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
	.file 35 "src/apps/App02/Dataset/DatasetProject.h"
	.byte	0x3
	.uleb128 0xf
	.uleb128 0x23
	.byte	0x7
	.uaword	.Ldebug_macro21
	.byte	0x4
	.byte	0x3
	.uleb128 0x10
	.uleb128 0xd
	.byte	0x1
	.uleb128 0x10
	.string	"__APP_DB_H__ "
	.file 36 "./src/apps/App02/AUTO_CEN_TTC2390/App_DefEnu.h"
	.byte	0x3
	.uleb128 0x15
	.uleb128 0x24
	.byte	0x7
	.uaword	.Ldebug_macro22
	.byte	0x4
	.byte	0x4
	.byte	0x3
	.uleb128 0x11
	.uleb128 0xe
	.byte	0x1
	.uleb128 0x10
	.string	"__APP_DB_ACC_H__ "
	.byte	0x4
	.byte	0x3
	.uleb128 0x13
	.uleb128 0x10
	.byte	0x1
	.uleb128 0x3
	.string	"_STRING "
	.byte	0x3
	.uleb128 0x6
	.uleb128 0xf
	.file 37 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\xkeycheck.h"
	.byte	0x3
	.uleb128 0x3
	.uleb128 0x25
	.byte	0x1
	.uleb128 0x3
	.string	"_XKEYCHECK "
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro23
	.file 38 "c:\\hightec\\toolchains\\tricore\\v4.9.4.1\\tricore\\include\\stdarg.h"
	.byte	0x3
	.uleb128 0x3a3
	.uleb128 0x26
	.byte	0x7
	.uaword	.Ldebug_macro24
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro25
	.byte	0x4
	.byte	0x7
	.uaword	.Ldebug_macro26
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
.section .debug_macro,"G",@progbits,wm4.Dataset.h.17.180d70eaa91da6cb73c57393819d1d2e,comdat
.Ldebug_macro20:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x11
	.string	"DATASET_LIFECYCLE_TIMEOUT_MS (1000UL)"
	.byte	0x1
	.uleb128 0x14
	.string	"DATASET_LIFECYCLE_FALLBACK_MS (2000UL)"
	.byte	0
.section .debug_macro,"G",@progbits,wm4.DatasetProject.h.6.c8a8b7cd7ec4ff2b39e1be74654aa07f,comdat
.Ldebug_macro21:
	.uahalf	0x4
	.byte	0
	.byte	0x1
	.uleb128 0x6
	.string	"DATASET_PROJECT_H "
	.byte	0x1
	.uleb128 0x9
	.string	"DATASET_RETAIN_PEER_SYNC_CAUSE 1"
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
.section .debug_macro,"G",@progbits,wm4.yvals.h.19.b1f5e423a4a48e04899f32c8ec8873fb,comdat
.Ldebug_macro23:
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
.Ldebug_macro24:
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
.Ldebug_macro25:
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
.Ldebug_macro26:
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
.LASF3:
	.string	"tListRoot"
.LASF2:
	.string	"u32Revision"
.LASF4:
	.string	"boDatasetValid"
.LASF1:
	.string	"u16Count"
.LASF5:
	.string	"u32DatasetVersion"
.LASF0:
	.string	"u16Stamp"
.LASF6:
	.string	"au8DatasetPairSHA256_1"
.LASF7:
	.string	"au8DatasetPairSHA256_2"
.LASF9:
	.string	"u8DatasetLifecycleAck"
.LASF8:
	.string	"u8DatasetLifecycleRequest"
	.extern	eDatasetLifecycleWait,STT_FUNC,0
	.extern	boDatasetLifecycleOpen,STT_FUNC,0
	.extern	vCoreShutDownByCommand,STT_FUNC,0
	.extern	boDatasetLossLatched,STT_FUNC,0
	.extern	eDatasetLoadParameters,STT_FUNC,0
	.extern	eCoreDbSyncModeSet,STT_FUNC,0
	.extern	vDatasetLifecycleInit,STT_FUNC,0
	.extern	eDatasetLifecycleCreate,STT_FUNC,0
	.extern	boDatasetMatches,STT_FUNC,0
	.extern	vDatasetInit,STT_FUNC,0
	.extern	g_ctDatasetCfg,STT_OBJECT,32
	.extern	boDatasetLifecycleTrack,STT_FUNC,0
	.extern	gDbSync_tRamSharedParameters,STT_OBJECT,104
	.extern	eDatasetSync,STT_FUNC,0
	.extern	u16DatasetCallsForMs,STT_FUNC,0
	.extern	memset,STT_FUNC,0
	.extern	memcpy,STT_FUNC,0
	.extern	gDb_tRamDatasetStatusApp02,STT_OBJECT,104
	.extern	eDatasetLifecyclePublished,STT_FUNC,0
	.ident	"GCC: (HighTec Release HDP-v4.9.4.1-11fcedf) 4.9.4 build on 2020-09-01"
