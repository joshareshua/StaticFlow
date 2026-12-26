	.section	__TEXT,__text,regular,pure_instructions
	.build_version macos, 15, 0	sdk_version 15, 5
	.globl	__Z9push_fiveRN10staticflow18spsc_queue_seq_cstIiLm5EEERKi ; -- Begin function _Z9push_fiveRN10staticflow18spsc_queue_seq_cstIiLm5EEERKi
	.p2align	2
__Z9push_fiveRN10staticflow18spsc_queue_seq_cstIiLm5EEERKi: ; @_Z9push_fiveRN10staticflow18spsc_queue_seq_cstIiLm5EEERKi
; %bb.0:
	add	x8, x0, #32
	ldar	x9, [x8]
	add	x11, x9, #1
	mov	x10, #-3689348814741910324      ; =0xcccccccccccccccc
	movk	x10, #52429
	umulh	x10, x11, x10
	lsr	x10, x10, #2
	add	x12, x10, x10, lsl #2
	add	x10, x0, #24
	ldar	x10, [x10]
	sub	x11, x11, x12
	cmp	x11, x10
	b.eq	LBB0_2
; %bb.1:
	ldr	w12, [x1]
	str	w12, [x0, x9, lsl #2]
	stlr	x11, [x8]
LBB0_2:
	cmp	x11, x10
	cset	w0, ne
	ret
                                        ; -- End function
	.globl	__Z8pop_fiveRN10staticflow18spsc_queue_seq_cstIiLm5EEERi ; -- Begin function _Z8pop_fiveRN10staticflow18spsc_queue_seq_cstIiLm5EEERi
	.p2align	2
__Z8pop_fiveRN10staticflow18spsc_queue_seq_cstIiLm5EEERi: ; @_Z8pop_fiveRN10staticflow18spsc_queue_seq_cstIiLm5EEERi
; %bb.0:
	add	x9, x0, #24
	ldar	x8, [x9]
	add	x10, x0, #32
	ldar	x10, [x10]
	cmp	x8, x10
	b.eq	LBB1_2
; %bb.1:
	ldr	w11, [x0, x8, lsl #2]
	str	w11, [x1]
	add	x11, x8, #1
	mov	x12, #-3689348814741910324      ; =0xcccccccccccccccc
	movk	x12, #52429
	umulh	x12, x11, x12
	lsr	x12, x12, #2
	add	x12, x12, x12, lsl #2
	sub	x11, x11, x12
	stlr	x11, [x9]
LBB1_2:
	cmp	x8, x10
	cset	w0, ne
	ret
                                        ; -- End function
	.globl	__Z9push_pow2RN10staticflow18spsc_queue_seq_cstIiLm64EEERKi ; -- Begin function _Z9push_pow2RN10staticflow18spsc_queue_seq_cstIiLm64EEERKi
	.p2align	2
__Z9push_pow2RN10staticflow18spsc_queue_seq_cstIiLm64EEERKi: ; @_Z9push_pow2RN10staticflow18spsc_queue_seq_cstIiLm64EEERKi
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
                                        ; -- End function
	.globl	__Z8pop_pow2RN10staticflow18spsc_queue_seq_cstIiLm64EEERi ; -- Begin function _Z8pop_pow2RN10staticflow18spsc_queue_seq_cstIiLm64EEERi
	.p2align	2
__Z8pop_pow2RN10staticflow18spsc_queue_seq_cstIiLm64EEERi: ; @_Z8pop_pow2RN10staticflow18spsc_queue_seq_cstIiLm64EEERi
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
                                        ; -- End function
.subsections_via_symbols
