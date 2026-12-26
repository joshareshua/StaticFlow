	.section	__TEXT,__text,regular,pure_instructions
	.build_version macos, 15, 0	sdk_version 15, 5
	.globl	__Z11padded_pushRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERKi ; -- Begin function _Z11padded_pushRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERKi
	.p2align	2
__Z11padded_pushRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERKi: ; @_Z11padded_pushRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERKi
; %bb.0:
	ldr	x8, [x0, #384]
	add	w9, w8, #1
	and	x9, x9, #0x3f
	add	x10, x0, #256
	ldapr	x10, [x10]
	cmp	x9, x10
	b.eq	LBB0_2
; %bb.1:
	ldr	w11, [x1]
	str	w11, [x0, x8, lsl #2]
	add	x8, x0, #384
	stlr	x9, [x8]
LBB0_2:
	cmp	x9, x10
	cset	w0, ne
	ret
                                        ; -- End function
	.globl	__Z10padded_popRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERi ; -- Begin function _Z10padded_popRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERi
	.p2align	2
__Z10padded_popRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERi: ; @_Z10padded_popRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERi
; %bb.0:
	ldr	x8, [x0, #256]
	add	x9, x0, #384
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
                                        ; -- End function
	.globl	__Z11cached_pushRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERKi ; -- Begin function _Z11cached_pushRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERKi
	.p2align	2
__Z11cached_pushRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERKi: ; @_Z11cached_pushRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERKi
; %bb.0:
	ldr	x8, [x0, #384]
	add	w9, w8, #1
	and	x9, x9, #0x3f
	ldr	x10, [x0, #392]
	cmp	x9, x10
	b.ne	LBB2_3
; %bb.1:
	add	x10, x0, #256
	ldapr	x10, [x10]
	str	x10, [x0, #392]
	cmp	x9, x10
	b.ne	LBB2_3
; %bb.2:
	mov	w0, #0                          ; =0x0
	ret
LBB2_3:
	ldr	w10, [x1]
	str	w10, [x0, x8, lsl #2]
	add	x8, x0, #384
	stlr	x9, [x8]
	mov	w0, #1                          ; =0x1
	ret
                                        ; -- End function
	.globl	__Z10cached_popRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERi ; -- Begin function _Z10cached_popRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERi
	.p2align	2
__Z10cached_popRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERi: ; @_Z10cached_popRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERi
; %bb.0:
	ldr	x8, [x0, #256]
	ldr	x9, [x0, #264]
	cmp	x8, x9
	b.ne	LBB3_3
; %bb.1:
	add	x9, x0, #384
	ldapr	x9, [x9]
	str	x9, [x0, #264]
	cmp	x8, x9
	b.ne	LBB3_3
; %bb.2:
	mov	w0, #0                          ; =0x0
	ret
LBB3_3:
	ldr	w9, [x0, x8, lsl #2]
	str	w9, [x1]
	add	w8, w8, #1
	and	x8, x8, #0x3f
	add	x9, x0, #256
	stlr	x8, [x9]
	mov	w0, #1                          ; =0x1
	ret
                                        ; -- End function
.subsections_via_symbols
