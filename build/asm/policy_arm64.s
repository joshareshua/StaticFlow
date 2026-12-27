	.section	__TEXT,__text,regular,pure_instructions
	.build_version macos, 15, 0	sdk_version 15, 5
	.globl	__Z15policy_acq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_15acquire_releaseENS_14uncached_indexENS_8unpaddedEEEERKi ; -- Begin function _Z15policy_acq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_15acquire_releaseENS_14uncached_indexENS_8unpaddedEEEERKi
	.p2align	2
__Z15policy_acq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_15acquire_releaseENS_14uncached_indexENS_8unpaddedEEEERKi: ; @_Z15policy_acq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_15acquire_releaseENS_14uncached_indexENS_8unpaddedEEEERKi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #264]
	add	w9, w8, #1
	and	x9, x9, #0x3f
	add	x10, x0, #256
	ldapr	x10, [x10]
	cmp	x9, x10
	b.eq	LBB0_2
; %bb.1:
	ldr	w11, [x1]
	str	w11, [x0, x8, lsl #2]
	add	x8, x0, #264
	stlr	x9, [x8]
LBB0_2:
	cmp	x9, x10
	cset	w0, ne
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z14policy_acq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_15acquire_releaseENS_14uncached_indexENS_8unpaddedEEEERi ; -- Begin function _Z14policy_acq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_15acquire_releaseENS_14uncached_indexENS_8unpaddedEEEERi
	.p2align	2
__Z14policy_acq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_15acquire_releaseENS_14uncached_indexENS_8unpaddedEEEERi: ; @_Z14policy_acq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_15acquire_releaseENS_14uncached_indexENS_8unpaddedEEEERi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #256]
	add	x9, x0, #264
	ldapr	x9, [x9]
	cmp	x8, x9
	b.eq	LBB1_2
; %bb.1:
	ldr	w10, [x0, x8, lsl #2]
	str	w10, [x1]
	add	w10, w8, #1
	and	x10, x10, #0x3f
	add	x11, x0, #256
	stlr	x10, [x11]
LBB1_2:
	cmp	x8, x9
	cset	w0, ne
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z15policy_seq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEERKi ; -- Begin function _Z15policy_seq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEERKi
	.p2align	2
__Z15policy_seq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEERKi: ; @_Z15policy_seq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEERKi
	.cfi_startproc
; %bb.0:
	add	x8, x0, #264
	ldar	x9, [x8]
	add	w10, w9, #1
	and	x10, x10, #0x3f
	add	x11, x0, #256
	ldar	x11, [x11]
	cmp	x10, x11
	b.eq	LBB2_2
; %bb.1:
	ldr	w12, [x1]
	str	w12, [x0, x9, lsl #2]
	stlr	x10, [x8]
LBB2_2:
	cmp	x10, x11
	cset	w0, ne
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z14policy_seq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEERi ; -- Begin function _Z14policy_seq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEERi
	.p2align	2
__Z14policy_seq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEERi: ; @_Z14policy_seq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEERi
	.cfi_startproc
; %bb.0:
	add	x9, x0, #256
	ldar	x8, [x9]
	add	x10, x0, #264
	ldar	x10, [x10]
	cmp	x8, x10
	b.eq	LBB3_2
; %bb.1:
	ldr	w11, [x0, x8, lsl #2]
	str	w11, [x1]
	add	w11, w8, #1
	and	x11, x11, #0x3f
	stlr	x11, [x9]
LBB3_2:
	cmp	x8, x10
	cset	w0, ne
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z18policy_padded_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_13cache_alignedILm128EEEEEERKi ; -- Begin function _Z18policy_padded_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_13cache_alignedILm128EEEEEERKi
	.p2align	2
__Z18policy_padded_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_13cache_alignedILm128EEEEEERKi: ; @_Z18policy_padded_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_13cache_alignedILm128EEEEEERKi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #384]
	add	w9, w8, #1
	and	x9, x9, #0x3f
	add	x10, x0, #256
	ldapr	x10, [x10]
	cmp	x9, x10
	b.eq	LBB4_2
; %bb.1:
	ldr	w11, [x1]
	str	w11, [x0, x8, lsl #2]
	add	x8, x0, #384
	stlr	x9, [x8]
LBB4_2:
	cmp	x9, x10
	cset	w0, ne
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z17policy_padded_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_13cache_alignedILm128EEEEEERi ; -- Begin function _Z17policy_padded_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_13cache_alignedILm128EEEEEERi
	.p2align	2
__Z17policy_padded_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_13cache_alignedILm128EEEEEERi: ; @_Z17policy_padded_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_13cache_alignedILm128EEEEEERi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #256]
	add	x9, x0, #384
	ldapr	x9, [x9]
	cmp	x8, x9
	b.eq	LBB5_2
; %bb.1:
	ldr	w10, [x0, x8, lsl #2]
	str	w10, [x1]
	add	w10, w8, #1
	and	x10, x10, #0x3f
	add	x11, x0, #256
	stlr	x10, [x11]
LBB5_2:
	cmp	x8, x9
	cset	w0, ne
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z18policy_cached_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_15acquire_releaseEEEERKi ; -- Begin function _Z18policy_cached_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_15acquire_releaseEEEERKi
	.p2align	2
__Z18policy_cached_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_15acquire_releaseEEEERKi: ; @_Z18policy_cached_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_15acquire_releaseEEEERKi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #384]
	add	w9, w8, #1
	and	x9, x9, #0x3f
	ldr	x10, [x0, #392]
	cmp	x9, x10
	b.ne	LBB6_3
; %bb.1:
	add	x10, x0, #256
	ldapr	x10, [x10]
	str	x10, [x0, #392]
	cmp	x9, x10
	b.ne	LBB6_3
; %bb.2:
	mov	w0, #0                          ; =0x0
	ret
LBB6_3:
	ldr	w10, [x1]
	str	w10, [x0, x8, lsl #2]
	add	x8, x0, #384
	stlr	x9, [x8]
	mov	w0, #1                          ; =0x1
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z17policy_cached_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_15acquire_releaseEEEERi ; -- Begin function _Z17policy_cached_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_15acquire_releaseEEEERi
	.p2align	2
__Z17policy_cached_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_15acquire_releaseEEEERi: ; @_Z17policy_cached_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_15acquire_releaseEEEERi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #256]
	ldr	x9, [x0, #264]
	cmp	x8, x9
	b.ne	LBB7_3
; %bb.1:
	add	x9, x0, #384
	ldapr	x9, [x9]
	str	x9, [x0, #264]
	cmp	x8, x9
	b.ne	LBB7_3
; %bb.2:
	mov	w0, #0                          ; =0x0
	ret
LBB7_3:
	ldr	w9, [x0, x8, lsl #2]
	str	w9, [x1]
	add	w8, w8, #1
	and	x8, x8, #0x3f
	add	x9, x0, #256
	stlr	x8, [x9]
	mov	w0, #1                          ; =0x1
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z22policy_cached_seq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_22sequential_consistencyEEEERKi ; -- Begin function _Z22policy_cached_seq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_22sequential_consistencyEEEERKi
	.p2align	2
__Z22policy_cached_seq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_22sequential_consistencyEEEERKi: ; @_Z22policy_cached_seq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_22sequential_consistencyEEEERKi
	.cfi_startproc
; %bb.0:
	add	x8, x0, #384
	ldar	x9, [x8]
	add	w10, w9, #1
	and	x10, x10, #0x3f
	ldr	x11, [x0, #392]
	cmp	x10, x11
	b.ne	LBB8_3
; %bb.1:
	add	x11, x0, #256
	ldar	x11, [x11]
	str	x11, [x0, #392]
	cmp	x10, x11
	b.ne	LBB8_3
; %bb.2:
	mov	w0, #0                          ; =0x0
	ret
LBB8_3:
	ldr	w11, [x1]
	str	w11, [x0, x9, lsl #2]
	stlr	x10, [x8]
	mov	w0, #1                          ; =0x1
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z21policy_cached_seq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_22sequential_consistencyEEEERi ; -- Begin function _Z21policy_cached_seq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_22sequential_consistencyEEEERi
	.p2align	2
__Z21policy_cached_seq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_22sequential_consistencyEEEERi: ; @_Z21policy_cached_seq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_22sequential_consistencyEEEERi
	.cfi_startproc
; %bb.0:
	add	x8, x0, #256
	ldar	x9, [x8]
	ldr	x10, [x0, #264]
	cmp	x9, x10
	b.ne	LBB9_3
; %bb.1:
	add	x10, x0, #384
	ldar	x10, [x10]
	str	x10, [x0, #264]
	cmp	x9, x10
	b.ne	LBB9_3
; %bb.2:
	mov	w0, #0                          ; =0x0
	ret
LBB9_3:
	ldr	w10, [x0, x9, lsl #2]
	str	w10, [x1]
	add	w9, w9, #1
	and	x9, x9, #0x3f
	stlr	x9, [x8]
	mov	w0, #1                          ; =0x1
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z11stage3_pushRN10staticflow18spsc_queue_seq_cstIiLm64EEERKi ; -- Begin function _Z11stage3_pushRN10staticflow18spsc_queue_seq_cstIiLm64EEERKi
	.p2align	2
__Z11stage3_pushRN10staticflow18spsc_queue_seq_cstIiLm64EEERKi: ; @_Z11stage3_pushRN10staticflow18spsc_queue_seq_cstIiLm64EEERKi
	.cfi_startproc
; %bb.0:
	add	x8, x0, #264
	ldar	x9, [x8]
	add	w10, w9, #1
	and	x10, x10, #0x3f
	add	x11, x0, #256
	ldar	x11, [x11]
	cmp	x10, x11
	b.eq	LBB10_2
; %bb.1:
	ldr	w12, [x1]
	str	w12, [x0, x9, lsl #2]
	stlr	x10, [x8]
LBB10_2:
	cmp	x10, x11
	cset	w0, ne
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z10stage3_popRN10staticflow18spsc_queue_seq_cstIiLm64EEERi ; -- Begin function _Z10stage3_popRN10staticflow18spsc_queue_seq_cstIiLm64EEERi
	.p2align	2
__Z10stage3_popRN10staticflow18spsc_queue_seq_cstIiLm64EEERi: ; @_Z10stage3_popRN10staticflow18spsc_queue_seq_cstIiLm64EEERi
	.cfi_startproc
; %bb.0:
	add	x9, x0, #256
	ldar	x8, [x9]
	add	x10, x0, #264
	ldar	x10, [x10]
	cmp	x8, x10
	b.eq	LBB11_2
; %bb.1:
	ldr	w11, [x0, x8, lsl #2]
	str	w11, [x1]
	add	w11, w8, #1
	and	x11, x11, #0x3f
	stlr	x11, [x9]
LBB11_2:
	cmp	x8, x10
	cset	w0, ne
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z11stage4_pushRN10staticflow18spsc_queue_acq_relIiLm64EEERKi ; -- Begin function _Z11stage4_pushRN10staticflow18spsc_queue_acq_relIiLm64EEERKi
	.p2align	2
__Z11stage4_pushRN10staticflow18spsc_queue_acq_relIiLm64EEERKi: ; @_Z11stage4_pushRN10staticflow18spsc_queue_acq_relIiLm64EEERKi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #264]
	add	w9, w8, #1
	and	x9, x9, #0x3f
	add	x10, x0, #256
	ldapr	x10, [x10]
	cmp	x9, x10
	b.eq	LBB12_2
; %bb.1:
	ldr	w11, [x1]
	str	w11, [x0, x8, lsl #2]
	add	x8, x0, #264
	stlr	x9, [x8]
LBB12_2:
	cmp	x9, x10
	cset	w0, ne
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z10stage4_popRN10staticflow18spsc_queue_acq_relIiLm64EEERi ; -- Begin function _Z10stage4_popRN10staticflow18spsc_queue_acq_relIiLm64EEERi
	.p2align	2
__Z10stage4_popRN10staticflow18spsc_queue_acq_relIiLm64EEERi: ; @_Z10stage4_popRN10staticflow18spsc_queue_acq_relIiLm64EEERi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #256]
	add	x9, x0, #264
	ldapr	x9, [x9]
	cmp	x8, x9
	b.eq	LBB13_2
; %bb.1:
	ldr	w10, [x0, x8, lsl #2]
	str	w10, [x1]
	add	w10, w8, #1
	and	x10, x10, #0x3f
	add	x11, x0, #256
	stlr	x10, [x11]
LBB13_2:
	cmp	x8, x9
	cset	w0, ne
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z18stage5_padded_pushRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERKi ; -- Begin function _Z18stage5_padded_pushRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERKi
	.p2align	2
__Z18stage5_padded_pushRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERKi: ; @_Z18stage5_padded_pushRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERKi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #384]
	add	w9, w8, #1
	and	x9, x9, #0x3f
	add	x10, x0, #256
	ldapr	x10, [x10]
	cmp	x9, x10
	b.eq	LBB14_2
; %bb.1:
	ldr	w11, [x1]
	str	w11, [x0, x8, lsl #2]
	add	x8, x0, #384
	stlr	x9, [x8]
LBB14_2:
	cmp	x9, x10
	cset	w0, ne
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z17stage5_padded_popRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERi ; -- Begin function _Z17stage5_padded_popRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERi
	.p2align	2
__Z17stage5_padded_popRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERi: ; @_Z17stage5_padded_popRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #256]
	add	x9, x0, #384
	ldapr	x9, [x9]
	cmp	x8, x9
	b.eq	LBB15_2
; %bb.1:
	ldr	w10, [x0, x8, lsl #2]
	str	w10, [x1]
	add	w10, w8, #1
	and	x10, x10, #0x3f
	add	x11, x0, #256
	stlr	x10, [x11]
LBB15_2:
	cmp	x8, x9
	cset	w0, ne
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z18stage5_cached_pushRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERKi ; -- Begin function _Z18stage5_cached_pushRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERKi
	.p2align	2
__Z18stage5_cached_pushRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERKi: ; @_Z18stage5_cached_pushRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERKi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #384]
	add	w9, w8, #1
	and	x9, x9, #0x3f
	ldr	x10, [x0, #392]
	cmp	x9, x10
	b.ne	LBB16_3
; %bb.1:
	add	x10, x0, #256
	ldapr	x10, [x10]
	str	x10, [x0, #392]
	cmp	x9, x10
	b.ne	LBB16_3
; %bb.2:
	mov	w0, #0                          ; =0x0
	ret
LBB16_3:
	ldr	w10, [x1]
	str	w10, [x0, x8, lsl #2]
	add	x8, x0, #384
	stlr	x9, [x8]
	mov	w0, #1                          ; =0x1
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z17stage5_cached_popRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERi ; -- Begin function _Z17stage5_cached_popRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERi
	.p2align	2
__Z17stage5_cached_popRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERi: ; @_Z17stage5_cached_popRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #256]
	ldr	x9, [x0, #264]
	cmp	x8, x9
	b.ne	LBB17_3
; %bb.1:
	add	x9, x0, #384
	ldapr	x9, [x9]
	str	x9, [x0, #264]
	cmp	x8, x9
	b.ne	LBB17_3
; %bb.2:
	mov	w0, #0                          ; =0x0
	ret
LBB17_3:
	ldr	w9, [x0, x8, lsl #2]
	str	w9, [x1]
	add	w8, w8, #1
	and	x8, x8, #0x3f
	add	x9, x0, #256
	stlr	x8, [x9]
	mov	w0, #1                          ; =0x1
	ret
	.cfi_endproc
                                        ; -- End function
.subsections_via_symbols
