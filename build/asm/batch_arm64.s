	.section	__TEXT,__text,regular,pure_instructions
	.build_version macos, 15, 0	sdk_version 15, 5
	.globl	__Z11single_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEi ; -- Begin function _Z11single_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEi
	.p2align	2
__Z11single_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEi: ; @_Z11single_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #264]
	add	w9, w8, #1
	and	x9, x9, #0x3f
	add	x10, x0, #256
	ldapr	x10, [x10]
	cmp	x10, x9
	b.eq	LBB0_2
; %bb.1:
	str	w1, [x0, x8, lsl #2]
	add	x8, x0, #264
	stlr	x9, [x8]
LBB0_2:
	cmp	x10, x9
	cset	w0, ne
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z10single_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERi ; -- Begin function _Z10single_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERi
	.p2align	2
__Z10single_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERi: ; @_Z10single_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #256]
	add	x9, x0, #264
	ldapr	x9, [x9]
	cmp	x9, x8
	b.eq	LBB1_2
; %bb.1:
	ldr	w10, [x0, x8, lsl #2]
	str	w10, [x1]
	add	w10, w8, #1
	and	x10, x10, #0x3f
	add	x11, x0, #256
	stlr	x10, [x11]
LBB1_2:
	cmp	x9, x8
	cset	w0, ne
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z11push_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEPKi ; -- Begin function _Z11push_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEPKi
	.p2align	2
__Z11push_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEPKi: ; @_Z11push_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEPKi
	.cfi_startproc
; %bb.0:
	ldr	x9, [x0, #264]
	add	x8, x0, #256
	ldapr	x8, [x8]
	mvn	x10, x9
	add	x8, x8, x10
	ands	x8, x8, #0x3f
	b.eq	LBB2_6
; %bb.1:
	mov	w10, #4                         ; =0x4
	cmp	x8, #4
	csel	x8, x8, x10, lo
	and	x10, x9, #0x3f
	ldr	w11, [x1]
	str	w11, [x0, x10, lsl #2]
	subs	x10, x8, #1
	b.eq	LBB2_5
; %bb.2:
	add	w11, w9, #1
	and	x11, x11, #0x3f
	ldr	w12, [x1, #4]
	str	w12, [x0, x11, lsl #2]
	cmp	x10, #1
	b.eq	LBB2_5
; %bb.3:
	add	w11, w9, #2
	and	x11, x11, #0x3f
	ldr	w12, [x1, #8]
	str	w12, [x0, x11, lsl #2]
	cmp	x10, #2
	b.eq	LBB2_5
; %bb.4:
	add	w10, w9, #3
	and	x10, x10, #0x3f
	ldr	w11, [x1, #12]
	str	w11, [x0, x10, lsl #2]
LBB2_5:
	add	w9, w8, w9
	and	x9, x9, #0x3f
	add	x10, x0, #264
	stlr	x9, [x10]
LBB2_6:
	mov	x0, x8
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z14consume_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEPi ; -- Begin function _Z14consume_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEPi
	.p2align	2
__Z14consume_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEPi: ; @_Z14consume_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEPi
	.cfi_startproc
; %bb.0:
	ldr	x9, [x0, #256]
	add	x8, x0, #264
	ldapr	x8, [x8]
	sub	w8, w8, w9
	tst	x8, #0x3c
	mov	w11, #4                         ; =0x4
	and	x10, x8, #0x3f
	csel	x8, x10, x11, eq
	cbz	x10, LBB3_6
; %bb.1:
	and	x11, x9, #0x3f
	ldr	w11, [x0, x11, lsl #2]
	str	w11, [x1]
	cmp	x10, #1
	b.eq	LBB3_5
; %bb.2:
	add	w11, w9, #1
	and	x11, x11, #0x3f
	ldr	w11, [x0, x11, lsl #2]
	str	w11, [x1, #4]
	cmp	x10, #2
	b.eq	LBB3_5
; %bb.3:
	add	w11, w9, #2
	and	x11, x11, #0x3f
	ldr	w11, [x0, x11, lsl #2]
	str	w11, [x1, #8]
	cmp	x10, #3
	b.eq	LBB3_5
; %bb.4:
	add	w10, w9, #3
	and	x10, x10, #0x3f
	ldr	w10, [x0, x10, lsl #2]
	str	w10, [x1, #12]
LBB3_5:
	add	w9, w8, w9
	and	x9, x9, #0x3f
	add	x10, x0, #256
	stlr	x9, [x10]
	mov	x0, x8
	ret
LBB3_6:
	mov	x0, #0                          ; =0x0
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z18cached_push_batch8RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEPKi ; -- Begin function _Z18cached_push_batch8RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEPKi
	.p2align	2
__Z18cached_push_batch8RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEPKi: ; @_Z18cached_push_batch8RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEPKi
	.cfi_startproc
; %bb.0:
	ldr	x9, [x0, #384]
	ldr	w8, [x0, #392]
	mvn	x10, x9
	add	w8, w8, w10
	and	x8, x8, #0x3f
	cmp	x8, #7
	b.hi	LBB4_2
; %bb.1:
	add	x8, x0, #256
	ldapr	x8, [x8]
	str	x8, [x0, #392]
	add	w8, w8, w10
	and	x8, x8, #0x3f
LBB4_2:
	cbz	x8, LBB4_12
; %bb.3:
	mov	w10, #8                         ; =0x8
	cmp	x8, #8
	csel	x8, x8, x10, lo
	and	x10, x9, #0x3f
	ldr	w11, [x1]
	str	w11, [x0, x10, lsl #2]
	subs	x10, x8, #1
	b.eq	LBB4_11
; %bb.4:
	add	w11, w9, #1
	and	x11, x11, #0x3f
	ldr	w12, [x1, #4]
	str	w12, [x0, x11, lsl #2]
	cmp	x10, #1
	b.eq	LBB4_11
; %bb.5:
	add	w11, w9, #2
	and	x11, x11, #0x3f
	ldr	w12, [x1, #8]
	str	w12, [x0, x11, lsl #2]
	cmp	x10, #2
	b.eq	LBB4_11
; %bb.6:
	add	w11, w9, #3
	and	x11, x11, #0x3f
	ldr	w12, [x1, #12]
	str	w12, [x0, x11, lsl #2]
	cmp	x10, #3
	b.eq	LBB4_11
; %bb.7:
	add	w11, w9, #4
	and	x11, x11, #0x3f
	ldr	w12, [x1, #16]
	str	w12, [x0, x11, lsl #2]
	cmp	x10, #4
	b.eq	LBB4_11
; %bb.8:
	add	w11, w9, #5
	and	x11, x11, #0x3f
	ldr	w12, [x1, #20]
	str	w12, [x0, x11, lsl #2]
	cmp	x10, #5
	b.eq	LBB4_11
; %bb.9:
	add	w11, w9, #6
	and	x11, x11, #0x3f
	ldr	w12, [x1, #24]
	str	w12, [x0, x11, lsl #2]
	cmp	x10, #6
	b.eq	LBB4_11
; %bb.10:
	add	w10, w9, #7
	and	x10, x10, #0x3f
	ldr	w11, [x1, #28]
	str	w11, [x0, x10, lsl #2]
LBB4_11:
	add	w9, w8, w9
	and	x9, x9, #0x3f
	add	x10, x0, #384
	stlr	x9, [x10]
LBB4_12:
	mov	x0, x8
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z21cached_consume_batch8RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEPi ; -- Begin function _Z21cached_consume_batch8RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEPi
	.p2align	2
__Z21cached_consume_batch8RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEPi: ; @_Z21cached_consume_batch8RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEPi
	.cfi_startproc
; %bb.0:
	ldr	x9, [x0, #256]
	ldr	w8, [x0, #264]
	sub	w8, w8, w9
	tst	x8, #0x38
	b.eq	LBB5_2
; %bb.1:
	mov	w8, #8                          ; =0x8
	b	LBB5_3
LBB5_2:
	add	x8, x0, #384
	ldapr	x8, [x8]
	str	x8, [x0, #264]
	sub	w8, w8, w9
	tst	x8, #0x38
	mov	w10, #8                         ; =0x8
	and	x11, x8, #0x3f
	csel	x8, x11, x10, eq
	cbz	x11, LBB5_6
LBB5_3:
	mov	x11, #0                         ; =0x0
	mov	x10, x9
LBB5_4:                                 ; =>This Inner Loop Header: Depth=1
	and	x12, x10, #0x3f
	ldr	w12, [x0, x12, lsl #2]
	str	w12, [x1, x11, lsl #2]
	add	x12, x11, #1
	add	x10, x10, #1
	mov	x11, x12
	cmp	x8, x12
	b.ne	LBB5_4
; %bb.5:
	add	w9, w8, w9
	and	x9, x9, #0x3f
	add	x10, x0, #256
	stlr	x9, [x10]
	mov	x0, x8
	ret
LBB5_6:
	mov	x0, #0                          ; =0x0
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z15seq_push_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEEPKi ; -- Begin function _Z15seq_push_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEEPKi
	.p2align	2
__Z15seq_push_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEEPKi: ; @_Z15seq_push_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEEPKi
	.cfi_startproc
; %bb.0:
	add	x8, x0, #264
	ldar	x9, [x8]
	add	x8, x0, #256
	ldar	x8, [x8]
	mvn	x10, x9
	add	x8, x8, x10
	ands	x8, x8, #0x3f
	b.eq	LBB6_6
; %bb.1:
	mov	w10, #4                         ; =0x4
	cmp	x8, #4
	csel	x8, x8, x10, lo
	and	x10, x9, #0x3f
	ldr	w11, [x1]
	str	w11, [x0, x10, lsl #2]
	subs	x10, x8, #1
	b.eq	LBB6_5
; %bb.2:
	add	w11, w9, #1
	and	x11, x11, #0x3f
	ldr	w12, [x1, #4]
	str	w12, [x0, x11, lsl #2]
	cmp	x10, #1
	b.eq	LBB6_5
; %bb.3:
	add	w11, w9, #2
	and	x11, x11, #0x3f
	ldr	w12, [x1, #8]
	str	w12, [x0, x11, lsl #2]
	cmp	x10, #2
	b.eq	LBB6_5
; %bb.4:
	add	w10, w9, #3
	and	x10, x10, #0x3f
	ldr	w11, [x1, #12]
	str	w11, [x0, x10, lsl #2]
LBB6_5:
	add	w9, w8, w9
	and	x9, x9, #0x3f
	add	x10, x0, #264
	stlr	x9, [x10]
LBB6_6:
	mov	x0, x8
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z18cached_single_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEi ; -- Begin function _Z18cached_single_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEi
	.p2align	2
__Z18cached_single_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEi: ; @_Z18cached_single_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #384]
	add	w9, w8, #1
	and	x9, x9, #0x3f
	ldr	x10, [x0, #392]
	cmp	x10, x9
	b.ne	LBB7_3
; %bb.1:
	add	x10, x0, #256
	ldapr	x10, [x10]
	str	x10, [x0, #392]
	cmp	x10, x9
	b.ne	LBB7_3
; %bb.2:
	mov	w0, #0                          ; =0x0
	ret
LBB7_3:
	str	w1, [x0, x8, lsl #2]
	add	x8, x0, #384
	stlr	x9, [x8]
	mov	w0, #1                          ; =0x1
	ret
	.cfi_endproc
                                        ; -- End function
.subsections_via_symbols
