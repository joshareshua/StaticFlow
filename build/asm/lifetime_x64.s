	.section	__TEXT,__text,regular,pure_instructions
	.build_version macos, 15, 0	sdk_version 15, 5
	.globl	__Z14stage7_emplaceRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEi ## -- Begin function _Z14stage7_emplaceRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEi
	.p2align	4, 0x90
__Z14stage7_emplaceRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEi: ## @_Z14stage7_emplaceRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	264(%rdi), %rcx
	leal	1(%rcx), %eax
	andl	$63, %eax
	movq	256(%rdi), %rdx
	cmpq	%rax, %rdx
	je	LBB0_2
## %bb.1:
	movl	%esi, (%rdi,%rcx,4)
	movq	%rax, 264(%rdi)
LBB0_2:
	cmpq	%rax, %rdx
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z16stage7_push_copyRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERKi ## -- Begin function _Z16stage7_push_copyRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERKi
	.p2align	4, 0x90
__Z16stage7_push_copyRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERKi: ## @_Z16stage7_push_copyRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERKi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	264(%rdi), %rcx
	leal	1(%rcx), %eax
	andl	$63, %eax
	movq	256(%rdi), %rdx
	cmpq	%rax, %rdx
	je	LBB1_2
## %bb.1:
	movl	(%rsi), %esi
	movl	%esi, (%rdi,%rcx,4)
	movq	%rax, 264(%rdi)
LBB1_2:
	cmpq	%rax, %rdx
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z12stage7_frontRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEE ## -- Begin function _Z12stage7_frontRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEE
	.p2align	4, 0x90
__Z12stage7_frontRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEE: ## @_Z12stage7_frontRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEE
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	256(%rdi), %rcx
	movq	264(%rdi), %rdx
	xorl	%eax, %eax
	cmpq	%rcx, %rdx
	leaq	(%rdi,%rcx,4), %rcx
	cmovneq	%rcx, %rax
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z10stage7_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEE ## -- Begin function _Z10stage7_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEE
	.p2align	4, 0x90
__Z10stage7_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEE: ## @_Z10stage7_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEE
Lfunc_begin0:
	.cfi_startproc
	.cfi_personality 155, ___gxx_personality_v0
	.cfi_lsda 16, Lexception0
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	256(%rdi), %rax
	movq	264(%rdi), %rcx
	cmpq	%rax, %rcx
	je	LBB3_1
## %bb.4:
	incl	%eax
	andl	$63, %eax
	movq	%rax, 256(%rdi)
	popq	%rbp
	retq
LBB3_1:
Ltmp0:
	leaq	L___func__._ZN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEE3popEv(%rip), %rdi
	leaq	L_.str(%rip), %rsi
	leaq	L_.str.1(%rip), %rcx
	movl	$266, %edx                      ## imm = 0x10A
	callq	___assert_rtn
Ltmp1:
## %bb.2:
	ud2
LBB3_3:
Ltmp2:
	movq	%rax, %rdi
	callq	___clang_call_terminate
Lfunc_end0:
	.cfi_endproc
	.section	__TEXT,__gcc_except_tab
	.p2align	2, 0x0
GCC_except_table3:
Lexception0:
	.byte	255                             ## @LPStart Encoding = omit
	.byte	155                             ## @TType Encoding = indirect pcrel sdata4
	.uleb128 Lttbase0-Lttbaseref0
Lttbaseref0:
	.byte	1                               ## Call site Encoding = uleb128
	.uleb128 Lcst_end0-Lcst_begin0
Lcst_begin0:
	.uleb128 Ltmp0-Lfunc_begin0             ## >> Call Site 1 <<
	.uleb128 Ltmp1-Ltmp0                    ##   Call between Ltmp0 and Ltmp1
	.uleb128 Ltmp2-Lfunc_begin0             ##     jumps to Ltmp2
	.byte	1                               ##   On action: 1
Lcst_end0:
	.byte	1                               ## >> Action Record 1 <<
                                        ##   Catch TypeInfo 1
	.byte	0                               ##   No further actions
	.p2align	2, 0x0
                                        ## >> Catch TypeInfos <<
	.long	0                               ## TypeInfo 1
Lttbase0:
	.p2align	2, 0x0
                                        ## -- End function
	.section	__TEXT,__text,regular,pure_instructions
	.globl	__Z14stage7_try_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERi ## -- Begin function _Z14stage7_try_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERi
	.p2align	4, 0x90
__Z14stage7_try_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERi: ## @_Z14stage7_try_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	256(%rdi), %rax
	movq	264(%rdi), %rcx
	cmpq	%rax, %rcx
	je	LBB4_2
## %bb.1:
	movl	(%rdi,%rax,4), %edx
	movl	%edx, (%rsi)
	leal	1(%rax), %edx
	andl	$63, %edx
	movq	%rdx, 256(%rdi)
LBB4_2:
	cmpq	%rax, %rcx
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z21stage7_cached_emplaceRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEi ## -- Begin function _Z21stage7_cached_emplaceRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEi
	.p2align	4, 0x90
__Z21stage7_cached_emplaceRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEi: ## @_Z21stage7_cached_emplaceRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	384(%rdi), %rax
	leal	1(%rax), %ecx
	andl	$63, %ecx
	cmpq	%rcx, 392(%rdi)
	jne	LBB5_4
## %bb.1:
	movq	256(%rdi), %rdx
	movq	%rdx, 392(%rdi)
	cmpq	%rcx, %rdx
	jne	LBB5_4
## %bb.2:
	xorl	%eax, %eax
                                        ## kill: def $al killed $al killed $eax
	popq	%rbp
	retq
LBB5_4:
	movl	%esi, (%rdi,%rax,4)
	movq	%rcx, 384(%rdi)
	movb	$1, %al
                                        ## kill: def $al killed $al killed $eax
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z19stage7_cached_frontRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEE ## -- Begin function _Z19stage7_cached_frontRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEE
	.p2align	4, 0x90
__Z19stage7_cached_frontRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEE: ## @_Z19stage7_cached_frontRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEE
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	256(%rdi), %rax
	cmpq	%rax, 264(%rdi)
	jne	LBB6_3
## %bb.1:
	movq	384(%rdi), %rcx
	movq	%rcx, 264(%rdi)
	cmpq	%rax, %rcx
	jne	LBB6_3
## %bb.2:
	xorl	%eax, %eax
	popq	%rbp
	retq
LBB6_3:
	leaq	(%rdi,%rax,4), %rax
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z17stage7_cached_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEE ## -- Begin function _Z17stage7_cached_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEE
	.p2align	4, 0x90
__Z17stage7_cached_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEE: ## @_Z17stage7_cached_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEE
Lfunc_begin1:
	.cfi_startproc
	.cfi_personality 155, ___gxx_personality_v0
	.cfi_lsda 16, Lexception1
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	256(%rdi), %rax
	cmpq	%rax, 264(%rdi)
	jne	LBB7_5
## %bb.1:
	movq	384(%rdi), %rcx
	movq	%rcx, 264(%rdi)
	cmpq	%rax, %rcx
	je	LBB7_2
LBB7_5:
	incl	%eax
	andl	$63, %eax
	movq	%rax, 256(%rdi)
	popq	%rbp
	retq
LBB7_2:
Ltmp3:
	leaq	L___func__._ZN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEE3popEv(%rip), %rdi
	leaq	L_.str(%rip), %rsi
	leaq	L_.str.1(%rip), %rcx
	movl	$266, %edx                      ## imm = 0x10A
	callq	___assert_rtn
Ltmp4:
## %bb.3:
	ud2
LBB7_4:
Ltmp5:
	movq	%rax, %rdi
	callq	___clang_call_terminate
Lfunc_end1:
	.cfi_endproc
	.section	__TEXT,__gcc_except_tab
	.p2align	2, 0x0
GCC_except_table7:
Lexception1:
	.byte	255                             ## @LPStart Encoding = omit
	.byte	155                             ## @TType Encoding = indirect pcrel sdata4
	.uleb128 Lttbase1-Lttbaseref1
Lttbaseref1:
	.byte	1                               ## Call site Encoding = uleb128
	.uleb128 Lcst_end1-Lcst_begin1
Lcst_begin1:
	.uleb128 Ltmp3-Lfunc_begin1             ## >> Call Site 1 <<
	.uleb128 Ltmp4-Ltmp3                    ##   Call between Ltmp3 and Ltmp4
	.uleb128 Ltmp5-Lfunc_begin1             ##     jumps to Ltmp5
	.byte	1                               ##   On action: 1
Lcst_end1:
	.byte	1                               ## >> Action Record 1 <<
                                        ##   Catch TypeInfo 1
	.byte	0                               ##   No further actions
	.p2align	2, 0x0
                                        ## >> Catch TypeInfos <<
	.long	0                               ## TypeInfo 1
Lttbase1:
	.p2align	2, 0x0
                                        ## -- End function
	.section	__TEXT,__text,regular,pure_instructions
	.globl	__Z11stage6_pushRN10staticflow17spsc_queue_stage6IiJNS_8capacityILm64EEEEEERKi ## -- Begin function _Z11stage6_pushRN10staticflow17spsc_queue_stage6IiJNS_8capacityILm64EEEEEERKi
	.p2align	4, 0x90
__Z11stage6_pushRN10staticflow17spsc_queue_stage6IiJNS_8capacityILm64EEEEEERKi: ## @_Z11stage6_pushRN10staticflow17spsc_queue_stage6IiJNS_8capacityILm64EEEEEERKi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	264(%rdi), %rcx
	leal	1(%rcx), %eax
	andl	$63, %eax
	movq	256(%rdi), %rdx
	cmpq	%rdx, %rax
	je	LBB8_2
## %bb.1:
	movl	(%rsi), %esi
	movl	%esi, (%rdi,%rcx,4)
	movq	%rax, 264(%rdi)
LBB8_2:
	cmpq	%rdx, %rax
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z10stage6_popRN10staticflow17spsc_queue_stage6IiJNS_8capacityILm64EEEEEERi ## -- Begin function _Z10stage6_popRN10staticflow17spsc_queue_stage6IiJNS_8capacityILm64EEEEEERi
	.p2align	4, 0x90
__Z10stage6_popRN10staticflow17spsc_queue_stage6IiJNS_8capacityILm64EEEEEERi: ## @_Z10stage6_popRN10staticflow17spsc_queue_stage6IiJNS_8capacityILm64EEEEEERi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	256(%rdi), %rax
	movq	264(%rdi), %rcx
	cmpq	%rcx, %rax
	je	LBB9_2
## %bb.1:
	movl	(%rdi,%rax,4), %edx
	movl	%edx, (%rsi)
	leal	1(%rax), %edx
	andl	$63, %edx
	movq	%rdx, 256(%rdi)
LBB9_2:
	cmpq	%rcx, %rax
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z21stage7_string_emplaceRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEEPKc ## -- Begin function _Z21stage7_string_emplaceRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEEPKc
	.p2align	4, 0x90
__Z21stage7_string_emplaceRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEEPKc: ## @_Z21stage7_string_emplaceRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEEPKc
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	pushq	%r15
	pushq	%r14
	pushq	%r13
	pushq	%r12
	pushq	%rbx
	subq	$24, %rsp
	.cfi_offset %rbx, -56
	.cfi_offset %r12, -48
	.cfi_offset %r13, -40
	.cfi_offset %r14, -32
	.cfi_offset %r15, -24
	movq	200(%rdi), %rax
	leal	1(%rax), %r13d
	andl	$7, %r13d
	movq	192(%rdi), %r12
	cmpq	%r13, %r12
	je	LBB10_7
## %bb.1:
	movq	%rdi, %rbx
	leaq	(%rax,%rax,2), %rax
	leaq	(%rdi,%rax,8), %r14
	movq	%rsi, -48(%rbp)                 ## 8-byte Spill
	movq	%rsi, %rdi
	callq	_strlen
	cmpq	$-8, %rax
	jae	LBB10_8
## %bb.2:
	movq	%rax, %r15
	cmpq	$23, %rax
	jae	LBB10_3
## %bb.4:
	leal	(%r15,%r15), %eax
	movb	%al, (%r14)
	incq	%r14
	testq	%r15, %r15
	movq	-48(%rbp), %rsi                 ## 8-byte Reload
	jne	LBB10_5
	jmp	LBB10_6
LBB10_3:
	movq	%r15, %rax
	orq	$7, %rax
	leaq	1(%rax), %rcx
	cmpq	$23, %rax
	movq	%r12, -56(%rbp)                 ## 8-byte Spill
	movl	$26, %r12d
	cmovneq	%rcx, %r12
	movq	%r12, %rdi
	callq	__Znwm
	movq	%rax, 16(%r14)
	incq	%r12
	movq	%r12, (%r14)
	movq	-56(%rbp), %r12                 ## 8-byte Reload
	movq	%r15, 8(%r14)
	movq	%rax, %r14
	movq	-48(%rbp), %rsi                 ## 8-byte Reload
LBB10_5:
	movq	%r14, %rdi
	movq	%r15, %rdx
	callq	_memmove
LBB10_6:
	movb	$0, (%r14,%r15)
	movq	%r13, 200(%rbx)
LBB10_7:
	cmpq	%r13, %r12
	setne	%al
	addq	$24, %rsp
	popq	%rbx
	popq	%r12
	popq	%r13
	popq	%r14
	popq	%r15
	popq	%rbp
	retq
LBB10_8:
	movq	%r14, %rdi
	callq	__ZNKSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE20__throw_length_errorB8ne190102Ev
	.cfi_endproc
                                        ## -- End function
	.globl	__Z19stage7_string_frontRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEE ## -- Begin function _Z19stage7_string_frontRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEE
	.p2align	4, 0x90
__Z19stage7_string_frontRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEE: ## @_Z19stage7_string_frontRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEE
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	192(%rdi), %rcx
	movq	200(%rdi), %rdx
	xorl	%eax, %eax
	cmpq	%rcx, %rdx
	leaq	(%rcx,%rcx,2), %rcx
	leaq	(%rdi,%rcx,8), %rcx
	cmovneq	%rcx, %rax
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z17stage7_string_popRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEE ## -- Begin function _Z17stage7_string_popRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEE
	.p2align	4, 0x90
__Z17stage7_string_popRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEE: ## @_Z17stage7_string_popRN10staticflow10spsc_queueINSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEJNS_8capacityILm8EEEEEE
Lfunc_begin2:
	.cfi_startproc
	.cfi_personality 155, ___gxx_personality_v0
	.cfi_lsda 16, Lexception2
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	pushq	%r14
	pushq	%rbx
	.cfi_offset %rbx, -32
	.cfi_offset %r14, -24
	movq	192(%rdi), %r14
	movq	200(%rdi), %rax
	cmpq	%r14, %rax
	je	LBB12_1
## %bb.3:
	movq	%rdi, %rbx
	leaq	(%r14,%r14,2), %rax
	testb	$1, (%rdi,%rax,8)
	je	LBB12_5
## %bb.4:
	leaq	(%rbx,%rax,8), %rax
	movq	16(%rax), %rdi
	callq	__ZdlPv
LBB12_5:
	incl	%r14d
	andl	$7, %r14d
	movq	%r14, 192(%rbx)
	popq	%rbx
	popq	%r14
	popq	%rbp
	retq
LBB12_1:
Ltmp6:
	leaq	L___func__._ZN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEE3popEv(%rip), %rdi
	leaq	L_.str(%rip), %rsi
	leaq	L_.str.1(%rip), %rcx
	movl	$266, %edx                      ## imm = 0x10A
	callq	___assert_rtn
Ltmp7:
## %bb.2:
	ud2
LBB12_6:
Ltmp8:
	movq	%rax, %rdi
	callq	___clang_call_terminate
Lfunc_end2:
	.cfi_endproc
	.section	__TEXT,__gcc_except_tab
	.p2align	2, 0x0
GCC_except_table12:
Lexception2:
	.byte	255                             ## @LPStart Encoding = omit
	.byte	155                             ## @TType Encoding = indirect pcrel sdata4
	.uleb128 Lttbase2-Lttbaseref2
Lttbaseref2:
	.byte	1                               ## Call site Encoding = uleb128
	.uleb128 Lcst_end2-Lcst_begin2
Lcst_begin2:
	.uleb128 Ltmp6-Lfunc_begin2             ## >> Call Site 1 <<
	.uleb128 Ltmp7-Ltmp6                    ##   Call between Ltmp6 and Ltmp7
	.uleb128 Ltmp8-Lfunc_begin2             ##     jumps to Ltmp8
	.byte	1                               ##   On action: 1
Lcst_end2:
	.byte	1                               ## >> Action Record 1 <<
                                        ##   Catch TypeInfo 1
	.byte	0                               ##   No further actions
	.p2align	2, 0x0
                                        ## >> Catch TypeInfos <<
	.long	0                               ## TypeInfo 1
Lttbase2:
	.p2align	2, 0x0
                                        ## -- End function
	.section	__TEXT,__text,regular,pure_instructions
	.private_extern	___clang_call_terminate ## -- Begin function __clang_call_terminate
	.globl	___clang_call_terminate
	.weak_def_can_be_hidden	___clang_call_terminate
	.p2align	4, 0x90
___clang_call_terminate:                ## @__clang_call_terminate
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	callq	___cxa_begin_catch
	callq	__ZSt9terminatev
	.cfi_endproc
                                        ## -- End function
	.private_extern	__ZNKSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE20__throw_length_errorB8ne190102Ev ## -- Begin function _ZNKSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE20__throw_length_errorB8ne190102Ev
	.globl	__ZNKSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE20__throw_length_errorB8ne190102Ev
	.weak_def_can_be_hidden	__ZNKSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE20__throw_length_errorB8ne190102Ev
	.p2align	4, 0x90
__ZNKSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE20__throw_length_errorB8ne190102Ev: ## @_ZNKSt3__112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE20__throw_length_errorB8ne190102Ev
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	leaq	L_.str.2(%rip), %rdi
	callq	__ZNSt3__120__throw_length_errorB8ne190102EPKc
	.cfi_endproc
                                        ## -- End function
	.private_extern	__ZNSt3__120__throw_length_errorB8ne190102EPKc ## -- Begin function _ZNSt3__120__throw_length_errorB8ne190102EPKc
	.globl	__ZNSt3__120__throw_length_errorB8ne190102EPKc
	.weak_def_can_be_hidden	__ZNSt3__120__throw_length_errorB8ne190102EPKc
	.p2align	4, 0x90
__ZNSt3__120__throw_length_errorB8ne190102EPKc: ## @_ZNSt3__120__throw_length_errorB8ne190102EPKc
Lfunc_begin3:
	.cfi_startproc
	.cfi_personality 155, ___gxx_personality_v0
	.cfi_lsda 16, Lexception3
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	pushq	%r14
	pushq	%rbx
	.cfi_offset %rbx, -32
	.cfi_offset %r14, -24
	movq	%rdi, %r14
	movl	$16, %edi
	callq	___cxa_allocate_exception
	movq	%rax, %rbx
Ltmp9:
	movq	%rax, %rdi
	movq	%r14, %rsi
	callq	__ZNSt12length_errorC1B8ne190102EPKc
Ltmp10:
## %bb.1:
	movq	__ZTISt12length_error@GOTPCREL(%rip), %rsi
	movq	__ZNSt12length_errorD1Ev@GOTPCREL(%rip), %rdx
	movq	%rbx, %rdi
	callq	___cxa_throw
LBB15_2:
Ltmp11:
	movq	%rax, %r14
	movq	%rbx, %rdi
	callq	___cxa_free_exception
	movq	%r14, %rdi
	callq	__Unwind_Resume
Lfunc_end3:
	.cfi_endproc
	.section	__TEXT,__gcc_except_tab
	.p2align	2, 0x0
GCC_except_table15:
Lexception3:
	.byte	255                             ## @LPStart Encoding = omit
	.byte	255                             ## @TType Encoding = omit
	.byte	1                               ## Call site Encoding = uleb128
	.uleb128 Lcst_end3-Lcst_begin3
Lcst_begin3:
	.uleb128 Lfunc_begin3-Lfunc_begin3      ## >> Call Site 1 <<
	.uleb128 Ltmp9-Lfunc_begin3             ##   Call between Lfunc_begin3 and Ltmp9
	.byte	0                               ##     has no landing pad
	.byte	0                               ##   On action: cleanup
	.uleb128 Ltmp9-Lfunc_begin3             ## >> Call Site 2 <<
	.uleb128 Ltmp10-Ltmp9                   ##   Call between Ltmp9 and Ltmp10
	.uleb128 Ltmp11-Lfunc_begin3            ##     jumps to Ltmp11
	.byte	0                               ##   On action: cleanup
	.uleb128 Ltmp10-Lfunc_begin3            ## >> Call Site 3 <<
	.uleb128 Lfunc_end3-Ltmp10              ##   Call between Ltmp10 and Lfunc_end3
	.byte	0                               ##     has no landing pad
	.byte	0                               ##   On action: cleanup
Lcst_end3:
	.p2align	2, 0x0
                                        ## -- End function
	.section	__TEXT,__text,regular,pure_instructions
	.private_extern	__ZNSt12length_errorC1B8ne190102EPKc ## -- Begin function _ZNSt12length_errorC1B8ne190102EPKc
	.globl	__ZNSt12length_errorC1B8ne190102EPKc
	.weak_def_can_be_hidden	__ZNSt12length_errorC1B8ne190102EPKc
	.p2align	4, 0x90
__ZNSt12length_errorC1B8ne190102EPKc:   ## @_ZNSt12length_errorC1B8ne190102EPKc
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	pushq	%rbx
	pushq	%rax
	.cfi_offset %rbx, -24
	movq	%rdi, %rbx
	callq	__ZNSt11logic_errorC2EPKc
	movq	__ZTVSt12length_error@GOTPCREL(%rip), %rax
	addq	$16, %rax
	movq	%rax, (%rbx)
	addq	$8, %rsp
	popq	%rbx
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.section	__TEXT,__cstring,cstring_literals
L___func__._ZN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEE3popEv: ## @__func__._ZN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEE3popEv
	.asciz	"pop"

L_.str:                                 ## @.str
	.asciz	"spsc_queue.hpp"

L_.str.1:                               ## @.str.1
	.asciz	"has_element"

L_.str.2:                               ## @.str.2
	.asciz	"basic_string"

.subsections_via_symbols
