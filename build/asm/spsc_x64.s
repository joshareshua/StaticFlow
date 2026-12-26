	.section	__TEXT,__text,regular,pure_instructions
	.build_version macos, 15, 0	sdk_version 15, 5
	.globl	__Z9push_fiveRN10staticflow18spsc_queue_seq_cstIiLm5EEERKi ## -- Begin function _Z9push_fiveRN10staticflow18spsc_queue_seq_cstIiLm5EEERKi
	.p2align	4, 0x90
__Z9push_fiveRN10staticflow18spsc_queue_seq_cstIiLm5EEERKi: ## @_Z9push_fiveRN10staticflow18spsc_queue_seq_cstIiLm5EEERKi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	32(%rdi), %rcx
	leaq	1(%rcx), %rax
	movabsq	$-3689348814741910323, %rdx     ## imm = 0xCCCCCCCCCCCCCCCD
	mulq	%rdx
	shrq	$2, %rdx
	leaq	(%rdx,%rdx,4), %rax
	negq	%rax
	addq	%rcx, %rax
	incq	%rax
	movq	24(%rdi), %rdx
	cmpq	%rdx, %rax
	je	LBB0_2
## %bb.1:
	movl	(%rsi), %esi
	movl	%esi, (%rdi,%rcx,4)
	movq	%rax, %rcx
	xchgq	%rcx, 32(%rdi)
LBB0_2:
	cmpq	%rdx, %rax
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z8pop_fiveRN10staticflow18spsc_queue_seq_cstIiLm5EEERi ## -- Begin function _Z8pop_fiveRN10staticflow18spsc_queue_seq_cstIiLm5EEERi
	.p2align	4, 0x90
__Z8pop_fiveRN10staticflow18spsc_queue_seq_cstIiLm5EEERi: ## @_Z8pop_fiveRN10staticflow18spsc_queue_seq_cstIiLm5EEERi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	24(%rdi), %rcx
	movq	32(%rdi), %r8
	cmpq	%r8, %rcx
	je	LBB1_2
## %bb.1:
	movl	(%rdi,%rcx,4), %eax
	movl	%eax, (%rsi)
	leaq	1(%rcx), %rax
	movabsq	$-3689348814741910323, %rdx     ## imm = 0xCCCCCCCCCCCCCCCD
	mulq	%rdx
	shrq	$2, %rdx
	leaq	(%rdx,%rdx,4), %rax
	negq	%rax
	addq	%rcx, %rax
	incq	%rax
	xchgq	%rax, 24(%rdi)
LBB1_2:
	cmpq	%r8, %rcx
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z9push_pow2RN10staticflow18spsc_queue_seq_cstIiLm64EEERKi ## -- Begin function _Z9push_pow2RN10staticflow18spsc_queue_seq_cstIiLm64EEERKi
	.p2align	4, 0x90
__Z9push_pow2RN10staticflow18spsc_queue_seq_cstIiLm64EEERKi: ## @_Z9push_pow2RN10staticflow18spsc_queue_seq_cstIiLm64EEERKi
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
	je	LBB2_2
## %bb.1:
	movl	(%rsi), %esi
	movl	%esi, (%rdi,%rcx,4)
	movq	%rax, %rcx
	xchgq	%rcx, 264(%rdi)
LBB2_2:
	cmpq	%rdx, %rax
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z8pop_pow2RN10staticflow18spsc_queue_seq_cstIiLm64EEERi ## -- Begin function _Z8pop_pow2RN10staticflow18spsc_queue_seq_cstIiLm64EEERi
	.p2align	4, 0x90
__Z8pop_pow2RN10staticflow18spsc_queue_seq_cstIiLm64EEERi: ## @_Z8pop_pow2RN10staticflow18spsc_queue_seq_cstIiLm64EEERi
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
	je	LBB3_2
## %bb.1:
	movl	(%rdi,%rax,4), %edx
	movl	%edx, (%rsi)
	leal	1(%rax), %edx
	andl	$63, %edx
	xchgq	%rdx, 256(%rdi)
LBB3_2:
	cmpq	%rcx, %rax
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
.subsections_via_symbols
