	.section	__TEXT,__text,regular,pure_instructions
	.build_version macos, 15, 0	sdk_version 15, 5
	.globl	__Z14stage7_emplaceRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEi ; -- Begin function _Z14stage7_emplaceRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEi
	.p2align	2
__Z14stage7_emplaceRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEi: ; @_Z14stage7_emplaceRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEi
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
	.globl	__Z16stage7_push_copyRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERKi ; -- Begin function _Z16stage7_push_copyRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERKi
	.p2align	2
__Z16stage7_push_copyRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERKi: ; @_Z16stage7_push_copyRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERKi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #264]
	add	w9, w8, #1
	and	x9, x9, #0x3f
	add	x10, x0, #256
	ldapr	x10, [x10]
	cmp	x10, x9
	b.eq	LBB1_2
; %bb.1:
	ldr	w11, [x1]
	str	w11, [x0, x8, lsl #2]
	add	x8, x0, #264
	stlr	x9, [x8]
LBB1_2:
	cmp	x10, x9
	cset	w0, ne
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z12stage7_frontRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEE ; -- Begin function _Z12stage7_frontRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEE
	.p2align	2
__Z12stage7_frontRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEE: ; @_Z12stage7_frontRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEE
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #256]
	add	x9, x0, #264
	ldapr	x9, [x9]
	add	x10, x0, x8, lsl #2
	cmp	x9, x8
	csel	x0, xzr, x10, eq
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z10stage7_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEE ; -- Begin function _Z10stage7_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEE
	.p2align	2
__Z10stage7_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEE: ; @_Z10stage7_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEE
Lfunc_begin0:
	.cfi_startproc
	.cfi_personality 155, ___gxx_personality_v0
	.cfi_lsda 16, Lexception0
; %bb.0:
	stp	x29, x30, [sp, #-16]!           ; 16-byte Folded Spill
	mov	x29, sp
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
	ldr	x8, [x0, #256]
	add	x9, x0, #264
	ldapr	x9, [x9]
	cmp	x9, x8
	b.eq	LBB3_2
; %bb.1:
	add	w8, w8, #1
	and	x8, x8, #0x3f
	add	x9, x0, #256
	stlr	x8, [x9]
	ldp	x29, x30, [sp], #16             ; 16-byte Folded Reload
	ret
LBB3_2:
Ltmp0:
Lloh0:
	adrp	x0, l___func__._ZN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEE3popEv@PAGE
Lloh1:
	add	x0, x0, l___func__._ZN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEE3popEv@PAGEOFF
Lloh2:
	adrp	x1, l_.str@PAGE
Lloh3:
	add	x1, x1, l_.str@PAGEOFF
Lloh4:
	adrp	x3, l_.str.1@PAGE
Lloh5:
	add	x3, x3, l_.str.1@PAGEOFF
	mov	w2, #266                        ; =0x10a
	bl	___assert_rtn
Ltmp1:
; %bb.3:
	brk	#0x1
LBB3_4:
Ltmp2:
	bl	___clang_call_terminate
	.loh AdrpAdd	Lloh4, Lloh5
	.loh AdrpAdd	Lloh2, Lloh3
	.loh AdrpAdd	Lloh0, Lloh1
Lfunc_end0:
	.cfi_endproc
	.section	__TEXT,__gcc_except_tab
	.p2align	2, 0x0
GCC_except_table3:
Lexception0:
	.byte	255                             ; @LPStart Encoding = omit
	.byte	155                             ; @TType Encoding = indirect pcrel sdata4
	.uleb128 Lttbase0-Lttbaseref0
Lttbaseref0:
	.byte	1                               ; Call site Encoding = uleb128
	.uleb128 Lcst_end0-Lcst_begin0
Lcst_begin0:
	.uleb128 Ltmp0-Lfunc_begin0             ; >> Call Site 1 <<
	.uleb128 Ltmp1-Ltmp0                    ;   Call between Ltmp0 and Ltmp1
	.uleb128 Ltmp2-Lfunc_begin0             ;     jumps to Ltmp2
	.byte	1                               ;   On action: 1
Lcst_end0:
	.byte	1                               ; >> Action Record 1 <<
                                        ;   Catch TypeInfo 1
	.byte	0                               ;   No further actions
	.p2align	2, 0x0
                                        ; >> Catch TypeInfos <<
	.long	0                               ; TypeInfo 1
Lttbase0:
	.p2align	2, 0x0
                                        ; -- End function
	.section	__TEXT,__text,regular,pure_instructions
	.globl	__Z14stage7_try_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERi ; -- Begin function _Z14stage7_try_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERi
	.p2align	2
__Z14stage7_try_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERi: ; @_Z14stage7_try_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #256]
	add	x9, x0, #264
	ldapr	x9, [x9]
	cmp	x9, x8
	b.eq	LBB4_2
; %bb.1:
	ldr	w10, [x0, x8, lsl #2]
	str	w10, [x1]
	add	w10, w8, #1
	and	x10, x10, #0x3f
	add	x11, x0, #256
	stlr	x10, [x11]
LBB4_2:
	cmp	x9, x8
	cset	w0, ne
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z21stage7_cached_emplaceRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEi ; -- Begin function _Z21stage7_cached_emplaceRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEi
	.p2align	2
__Z21stage7_cached_emplaceRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEi: ; @_Z21stage7_cached_emplaceRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #384]
	add	w9, w8, #1
	and	x9, x9, #0x3f
	ldr	x10, [x0, #392]
	cmp	x10, x9
	b.ne	LBB5_3
; %bb.1:
	add	x10, x0, #256
	ldapr	x10, [x10]
	str	x10, [x0, #392]
	cmp	x10, x9
	b.ne	LBB5_3
; %bb.2:
	mov	w0, #0                          ; =0x0
	ret
LBB5_3:
	str	w1, [x0, x8, lsl #2]
	add	x8, x0, #384
	stlr	x9, [x8]
	mov	w0, #1                          ; =0x1
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z19stage7_cached_frontRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEE ; -- Begin function _Z19stage7_cached_frontRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEE
	.p2align	2
__Z19stage7_cached_frontRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEE: ; @_Z19stage7_cached_frontRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEE
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #256]
	ldr	x9, [x0, #264]
	cmp	x9, x8
	b.ne	LBB6_3
; %bb.1:
	add	x9, x0, #384
	ldapr	x9, [x9]
	str	x9, [x0, #264]
	cmp	x9, x8
	b.ne	LBB6_3
; %bb.2:
	mov	x0, #0                          ; =0x0
	ret
LBB6_3:
	add	x0, x0, x8, lsl #2
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z17stage7_cached_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEE ; -- Begin function _Z17stage7_cached_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEE
	.p2align	2
__Z17stage7_cached_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEE: ; @_Z17stage7_cached_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEE
Lfunc_begin1:
	.cfi_startproc
	.cfi_personality 155, ___gxx_personality_v0
	.cfi_lsda 16, Lexception1
; %bb.0:
	stp	x29, x30, [sp, #-16]!           ; 16-byte Folded Spill
	mov	x29, sp
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
	ldr	x8, [x0, #256]
	ldr	x9, [x0, #264]
	cmp	x9, x8
	b.ne	LBB7_2
; %bb.1:
	add	x9, x0, #384
	ldapr	x9, [x9]
	str	x9, [x0, #264]
	cmp	x9, x8
	b.eq	LBB7_3
LBB7_2:
	add	w8, w8, #1
	and	x8, x8, #0x3f
	add	x9, x0, #256
	stlr	x8, [x9]
	ldp	x29, x30, [sp], #16             ; 16-byte Folded Reload
	ret
LBB7_3:
Ltmp3:
Lloh6:
	adrp	x0, l___func__._ZN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEE3popEv@PAGE
Lloh7:
	add	x0, x0, l___func__._ZN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEE3popEv@PAGEOFF
Lloh8:
	adrp	x1, l_.str@PAGE
Lloh9:
	add	x1, x1, l_.str@PAGEOFF
Lloh10:
	adrp	x3, l_.str.1@PAGE
Lloh11:
	add	x3, x3, l_.str.1@PAGEOFF
	mov	w2, #266                        ; =0x10a
	bl	___assert_rtn
Ltmp4:
; %bb.4:
	brk	#0x1
LBB7_5:
Ltmp5:
	bl	___clang_call_terminate
	.loh AdrpAdd	Lloh10, Lloh11
	.loh AdrpAdd	Lloh8, Lloh9
	.loh AdrpAdd	Lloh6, Lloh7
Lfunc_end1:
	.cfi_endproc
	.section	__TEXT,__gcc_except_tab
	.p2align	2, 0x0
GCC_except_table7:
Lexception1:
	.byte	255                             ; @LPStart Encoding = omit
	.byte	155                             ; @TType Encoding = indirect pcrel sdata4
	.uleb128 Lttbase1-Lttbaseref1
Lttbaseref1:
	.byte	1                               ; Call site Encoding = uleb128
	.uleb128 Lcst_end1-Lcst_begin1
Lcst_begin1:
	.uleb128 Ltmp3-Lfunc_begin1             ; >> Call Site 1 <<
	.uleb128 Ltmp4-Ltmp3                    ;   Call between Ltmp3 and Ltmp4
	.uleb128 Ltmp5-Lfunc_begin1             ;     jumps to Ltmp5
	.byte	1                               ;   On action: 1
Lcst_end1:
	.byte	1                               ; >> Action Record 1 <<
                                        ;   Catch TypeInfo 1
	.byte	0                               ;   No further actions
	.p2align	2, 0x0
                                        ; >> Catch TypeInfos <<
	.long	0                               ; TypeInfo 1
Lttbase1:
	.p2align	2, 0x0
                                        ; -- End function
	.section	__TEXT,__text,regular,pure_instructions
	.globl	__Z11stage6_pushRN10staticflow17spsc_queue_stage6IiJNS_8capacityILm64EEEEEERKi ; -- Begin function _Z11stage6_pushRN10staticflow17spsc_queue_stage6IiJNS_8capacityILm64EEEEEERKi
	.p2align	2
__Z11stage6_pushRN10staticflow17spsc_queue_stage6IiJNS_8capacityILm64EEEEEERKi: ; @_Z11stage6_pushRN10staticflow17spsc_queue_stage6IiJNS_8capacityILm64EEEEEERKi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #264]
	add	w9, w8, #1
	and	x9, x9, #0x3f
	add	x10, x0, #256
	ldapr	x10, [x10]
	cmp	x9, x10
	b.eq	LBB8_2
; %bb.1:
	ldr	w11, [x1]
	str	w11, [x0, x8, lsl #2]
	add	x8, x0, #264
	stlr	x9, [x8]
LBB8_2:
	cmp	x9, x10
	cset	w0, ne
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z10stage6_popRN10staticflow17spsc_queue_stage6IiJNS_8capacityILm64EEEEEERi ; -- Begin function _Z10stage6_popRN10staticflow17spsc_queue_stage6IiJNS_8capacityILm64EEEEEERi
	.p2align	2
__Z10stage6_popRN10staticflow17spsc_queue_stage6IiJNS_8capacityILm64EEEEEERi: ; @_Z10stage6_popRN10staticflow17spsc_queue_stage6IiJNS_8capacityILm64EEEEEERi
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #256]
	add	x9, x0, #264
	ldapr	x9, [x9]
	cmp	x8, x9
	b.eq	LBB9_2
; %bb.1:
	ldr	w10, [x0, x8, lsl #2]
	str	w10, [x1]
	add	w10, w8, #1
	and	x10, x10, #0x3f
	add	x11, x0, #256
	stlr	x10, [x11]
LBB9_2:
	cmp	x8, x9
	cset	w0, ne
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z21stage7_string_emplaceRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEEPKc ; -- Begin function _Z21stage7_string_emplaceRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEEPKc
	.p2align	2
__Z21stage7_string_emplaceRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEEPKc: ; @_Z21stage7_string_emplaceRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEEPKc
	.cfi_startproc
; %bb.0:
	stp	x26, x25, [sp, #-80]!           ; 16-byte Folded Spill
	stp	x24, x23, [sp, #16]             ; 16-byte Folded Spill
	stp	x22, x21, [sp, #32]             ; 16-byte Folded Spill
	stp	x20, x19, [sp, #48]             ; 16-byte Folded Spill
	stp	x29, x30, [sp, #64]             ; 16-byte Folded Spill
	add	x29, sp, #64
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
	.cfi_offset w19, -24
	.cfi_offset w20, -32
	.cfi_offset w21, -40
	.cfi_offset w22, -48
	.cfi_offset w23, -56
	.cfi_offset w24, -64
	.cfi_offset w25, -72
	.cfi_offset w26, -80
	ldr	x8, [x0, #200]
	add	w9, w8, #1
	and	x23, x9, #0x7
	add	x9, x0, #192
	ldapr	x24, [x9]
	cmp	x24, x23
	b.eq	LBB10_7
; %bb.1:
	mov	x19, x0
	mov	w9, #24                         ; =0x18
	madd	x20, x8, x9, x0
	mov	x25, x1
	mov	x0, x1
	bl	_strlen
	mov	x8, #9223372036854775800        ; =0x7ffffffffffffff8
	cmp	x0, x8
	b.hs	LBB10_8
; %bb.2:
	mov	x21, x0
	cmp	x0, #23
	b.hs	LBB10_4
; %bb.3:
	strb	w21, [x20, #23]
	mov	x1, x25
	cbnz	x21, LBB10_5
	b	LBB10_6
LBB10_4:
	orr	x8, x21, #0x7
	cmp	x8, #23
	mov	w9, #25                         ; =0x19
	csinc	x22, x9, x8, eq
	mov	x0, x22
	bl	__Znwm
	orr	x8, x22, #0x8000000000000000
	stp	x21, x8, [x20, #8]
	str	x0, [x20]
	mov	x20, x0
	mov	x1, x25
LBB10_5:
	mov	x0, x20
	mov	x2, x21
	bl	_memmove
LBB10_6:
	strb	wzr, [x20, x21]
	add	x8, x19, #200
	stlr	x23, [x8]
LBB10_7:
	cmp	x24, x23
	cset	w0, ne
	ldp	x29, x30, [sp, #64]             ; 16-byte Folded Reload
	ldp	x20, x19, [sp, #48]             ; 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             ; 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             ; 16-byte Folded Reload
	ldp	x26, x25, [sp], #80             ; 16-byte Folded Reload
	ret
LBB10_8:
	mov	x0, x20
	bl	__ZNKSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE20__throw_length_errorB8ne190102Ev
	.cfi_endproc
                                        ; -- End function
	.globl	__Z19stage7_string_frontRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEE ; -- Begin function _Z19stage7_string_frontRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEE
	.p2align	2
__Z19stage7_string_frontRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEE: ; @_Z19stage7_string_frontRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEE
	.cfi_startproc
; %bb.0:
	ldr	x8, [x0, #192]
	add	x9, x0, #200
	ldapr	x9, [x9]
	mov	w10, #24                        ; =0x18
	madd	x10, x8, x10, x0
	cmp	x9, x8
	csel	x0, xzr, x10, eq
	ret
	.cfi_endproc
                                        ; -- End function
	.globl	__Z17stage7_string_popRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEE ; -- Begin function _Z17stage7_string_popRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEE
	.p2align	2
__Z17stage7_string_popRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEE: ; @_Z17stage7_string_popRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEE
Lfunc_begin2:
	.cfi_startproc
	.cfi_personality 155, ___gxx_personality_v0
	.cfi_lsda 16, Lexception2
; %bb.0:
	stp	x20, x19, [sp, #-32]!           ; 16-byte Folded Spill
	stp	x29, x30, [sp, #16]             ; 16-byte Folded Spill
	add	x29, sp, #16
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
	.cfi_offset w19, -24
	.cfi_offset w20, -32
	ldr	x19, [x0, #192]
	add	x8, x0, #200
	ldapr	x8, [x8]
	cmp	x8, x19
	b.eq	LBB12_4
; %bb.1:
	mov	w8, #24                         ; =0x18
	madd	x8, x19, x8, x0
	ldrsb	w9, [x8, #23]
	tbz	w9, #31, LBB12_3
; %bb.2:
	ldr	x8, [x8]
	mov	x20, x0
	mov	x0, x8
	bl	__ZdlPv
	mov	x0, x20
LBB12_3:
	add	w8, w19, #1
	and	x8, x8, #0x7
	add	x9, x0, #192
	stlr	x8, [x9]
	ldp	x29, x30, [sp, #16]             ; 16-byte Folded Reload
	ldp	x20, x19, [sp], #32             ; 16-byte Folded Reload
	ret
LBB12_4:
Ltmp6:
Lloh12:
	adrp	x0, l___func__._ZN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEE3popEv@PAGE
Lloh13:
	add	x0, x0, l___func__._ZN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEE3popEv@PAGEOFF
Lloh14:
	adrp	x1, l_.str@PAGE
Lloh15:
	add	x1, x1, l_.str@PAGEOFF
Lloh16:
	adrp	x3, l_.str.1@PAGE
Lloh17:
	add	x3, x3, l_.str.1@PAGEOFF
	mov	w2, #266                        ; =0x10a
	bl	___assert_rtn
Ltmp7:
; %bb.5:
	brk	#0x1
LBB12_6:
Ltmp8:
	bl	___clang_call_terminate
	.loh AdrpAdd	Lloh16, Lloh17
	.loh AdrpAdd	Lloh14, Lloh15
	.loh AdrpAdd	Lloh12, Lloh13
Lfunc_end2:
	.cfi_endproc
	.section	__TEXT,__gcc_except_tab
	.p2align	2, 0x0
GCC_except_table12:
Lexception2:
	.byte	255                             ; @LPStart Encoding = omit
	.byte	155                             ; @TType Encoding = indirect pcrel sdata4
	.uleb128 Lttbase2-Lttbaseref2
Lttbaseref2:
	.byte	1                               ; Call site Encoding = uleb128
	.uleb128 Lcst_end2-Lcst_begin2
Lcst_begin2:
	.uleb128 Ltmp6-Lfunc_begin2             ; >> Call Site 1 <<
	.uleb128 Ltmp7-Ltmp6                    ;   Call between Ltmp6 and Ltmp7
	.uleb128 Ltmp8-Lfunc_begin2             ;     jumps to Ltmp8
	.byte	1                               ;   On action: 1
Lcst_end2:
	.byte	1                               ; >> Action Record 1 <<
                                        ;   Catch TypeInfo 1
	.byte	0                               ;   No further actions
	.p2align	2, 0x0
                                        ; >> Catch TypeInfos <<
	.long	0                               ; TypeInfo 1
Lttbase2:
	.p2align	2, 0x0
                                        ; -- End function
	.section	__TEXT,__text,regular,pure_instructions
	.private_extern	___clang_call_terminate ; -- Begin function __clang_call_terminate
	.globl	___clang_call_terminate
	.weak_def_can_be_hidden	___clang_call_terminate
	.p2align	2
___clang_call_terminate:                ; @__clang_call_terminate
	.cfi_startproc
; %bb.0:
	stp	x29, x30, [sp, #-16]!           ; 16-byte Folded Spill
	mov	x29, sp
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
	bl	___cxa_begin_catch
	bl	__ZSt9terminatev
	.cfi_endproc
                                        ; -- End function
	.private_extern	__ZNKSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE20__throw_length_errorB8ne190102Ev ; -- Begin function _ZNKSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE20__throw_length_errorB8ne190102Ev
	.globl	__ZNKSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE20__throw_length_errorB8ne190102Ev
	.weak_def_can_be_hidden	__ZNKSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE20__throw_length_errorB8ne190102Ev
	.p2align	2
__ZNKSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE20__throw_length_errorB8ne190102Ev: ; @_ZNKSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE20__throw_length_errorB8ne190102Ev
	.cfi_startproc
; %bb.0:
	stp	x29, x30, [sp, #-16]!           ; 16-byte Folded Spill
	mov	x29, sp
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
Lloh18:
	adrp	x0, l_.str.2@PAGE
Lloh19:
	add	x0, x0, l_.str.2@PAGEOFF
	bl	__ZNSt3__120__throw_length_errorB8ne190102EPKc
	.loh AdrpAdd	Lloh18, Lloh19
	.cfi_endproc
                                        ; -- End function
	.private_extern	__ZNSt3__120__throw_length_errorB8ne190102EPKc ; -- Begin function _ZNSt3__120__throw_length_errorB8ne190102EPKc
	.globl	__ZNSt3__120__throw_length_errorB8ne190102EPKc
	.weak_def_can_be_hidden	__ZNSt3__120__throw_length_errorB8ne190102EPKc
	.p2align	2
__ZNSt3__120__throw_length_errorB8ne190102EPKc: ; @_ZNSt3__120__throw_length_errorB8ne190102EPKc
Lfunc_begin3:
	.cfi_startproc
	.cfi_personality 155, ___gxx_personality_v0
	.cfi_lsda 16, Lexception3
; %bb.0:
	stp	x20, x19, [sp, #-32]!           ; 16-byte Folded Spill
	stp	x29, x30, [sp, #16]             ; 16-byte Folded Spill
	add	x29, sp, #16
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
	.cfi_offset w19, -24
	.cfi_offset w20, -32
	mov	x20, x0
	mov	w0, #16                         ; =0x10
	bl	___cxa_allocate_exception
	mov	x19, x0
Ltmp9:
	mov	x1, x20
	bl	__ZNSt12length_errorC1B8ne190102EPKc
Ltmp10:
; %bb.1:
Lloh20:
	adrp	x1, __ZTISt12length_error@GOTPAGE
Lloh21:
	ldr	x1, [x1, __ZTISt12length_error@GOTPAGEOFF]
Lloh22:
	adrp	x2, __ZNSt12length_errorD1Ev@GOTPAGE
Lloh23:
	ldr	x2, [x2, __ZNSt12length_errorD1Ev@GOTPAGEOFF]
	mov	x0, x19
	bl	___cxa_throw
LBB15_2:
Ltmp11:
	mov	x20, x0
	mov	x0, x19
	bl	___cxa_free_exception
	mov	x0, x20
	bl	__Unwind_Resume
	.loh AdrpLdrGot	Lloh22, Lloh23
	.loh AdrpLdrGot	Lloh20, Lloh21
Lfunc_end3:
	.cfi_endproc
	.section	__TEXT,__gcc_except_tab
	.p2align	2, 0x0
GCC_except_table15:
Lexception3:
	.byte	255                             ; @LPStart Encoding = omit
	.byte	255                             ; @TType Encoding = omit
	.byte	1                               ; Call site Encoding = uleb128
	.uleb128 Lcst_end3-Lcst_begin3
Lcst_begin3:
	.uleb128 Lfunc_begin3-Lfunc_begin3      ; >> Call Site 1 <<
	.uleb128 Ltmp9-Lfunc_begin3             ;   Call between Lfunc_begin3 and Ltmp9
	.byte	0                               ;     has no landing pad
	.byte	0                               ;   On action: cleanup
	.uleb128 Ltmp9-Lfunc_begin3             ; >> Call Site 2 <<
	.uleb128 Ltmp10-Ltmp9                   ;   Call between Ltmp9 and Ltmp10
	.uleb128 Ltmp11-Lfunc_begin3            ;     jumps to Ltmp11
	.byte	0                               ;   On action: cleanup
	.uleb128 Ltmp10-Lfunc_begin3            ; >> Call Site 3 <<
	.uleb128 Lfunc_end3-Ltmp10              ;   Call between Ltmp10 and Lfunc_end3
	.byte	0                               ;     has no landing pad
	.byte	0                               ;   On action: cleanup
Lcst_end3:
	.p2align	2, 0x0
                                        ; -- End function
	.section	__TEXT,__text,regular,pure_instructions
	.private_extern	__ZNSt12length_errorC1B8ne190102EPKc ; -- Begin function _ZNSt12length_errorC1B8ne190102EPKc
	.globl	__ZNSt12length_errorC1B8ne190102EPKc
	.weak_def_can_be_hidden	__ZNSt12length_errorC1B8ne190102EPKc
	.p2align	2
__ZNSt12length_errorC1B8ne190102EPKc:   ; @_ZNSt12length_errorC1B8ne190102EPKc
	.cfi_startproc
; %bb.0:
	stp	x29, x30, [sp, #-16]!           ; 16-byte Folded Spill
	mov	x29, sp
	.cfi_def_cfa w29, 16
	.cfi_offset w30, -8
	.cfi_offset w29, -16
	bl	__ZNSt11logic_errorC2EPKc
Lloh24:
	adrp	x8, __ZTVSt12length_error@GOTPAGE
Lloh25:
	ldr	x8, [x8, __ZTVSt12length_error@GOTPAGEOFF]
	add	x8, x8, #16
	str	x8, [x0]
	ldp	x29, x30, [sp], #16             ; 16-byte Folded Reload
	ret
	.loh AdrpLdrGot	Lloh24, Lloh25
	.cfi_endproc
                                        ; -- End function
	.section	__TEXT,__cstring,cstring_literals
l___func__._ZN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEE3popEv: ; @__func__._ZN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEE3popEv
	.asciz	"pop"

l_.str:                                 ; @.str
	.asciz	"spsc_queue.hpp"

l_.str.1:                               ; @.str.1
	.asciz	"has_element"

l_.str.2:                               ; @.str.2
	.asciz	"basic_string"

.subsections_via_symbols
