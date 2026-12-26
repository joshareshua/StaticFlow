	.section	__TEXT,__text,regular,pure_instructions
	.build_version macos, 15, 0	sdk_version 15, 5
	.globl	__Z11padded_pushRN10staticflow17spsc_queue_paddedIiLm64ELm64EEERKi ## -- Begin function _Z11padded_pushRN10staticflow17spsc_queue_paddedIiLm64ELm64EEERKi
	.p2align	4, 0x90
__Z11padded_pushRN10staticflow17spsc_queue_paddedIiLm64ELm64EEERKi: ## @_Z11padded_pushRN10staticflow17spsc_queue_paddedIiLm64ELm64EEERKi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	320(%rdi), %rcx
	leal	1(%rcx), %eax
	andl	$63, %eax
	movq	256(%rdi), %rdx
	cmpq	%rdx, %rax
	je	LBB0_2
## %bb.1:
	movl	(%rsi), %esi
	movl	%esi, (%rdi,%rcx,4)
	movq	%rax, 320(%rdi)
LBB0_2:
	cmpq	%rdx, %rax
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z10padded_popRN10staticflow17spsc_queue_paddedIiLm64ELm64EEERi ## -- Begin function _Z10padded_popRN10staticflow17spsc_queue_paddedIiLm64ELm64EEERi
	.p2align	4, 0x90
__Z10padded_popRN10staticflow17spsc_queue_paddedIiLm64ELm64EEERi: ## @_Z10padded_popRN10staticflow17spsc_queue_paddedIiLm64ELm64EEERi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	256(%rdi), %rax
	movq	320(%rdi), %rcx
	cmpq	%rcx, %rax
	je	LBB1_2
## %bb.1:
	movl	(%rdi,%rax,4), %edx
	movl	%edx, (%rsi)
	leal	1(%rax), %edx
	andl	$63, %edx
	movq	%rdx, 256(%rdi)
LBB1_2:
	cmpq	%rcx, %rax
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z11cached_pushRN10staticflow17spsc_queue_cachedIiLm64ELm64EEERKi ## -- Begin function _Z11cached_pushRN10staticflow17spsc_queue_cachedIiLm64ELm64EEERKi
	.p2align	4, 0x90
__Z11cached_pushRN10staticflow17spsc_queue_cachedIiLm64ELm64EEERKi: ## @_Z11cached_pushRN10staticflow17spsc_queue_cachedIiLm64ELm64EEERKi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	320(%rdi), %rax
	leal	1(%rax), %ecx
	andl	$63, %ecx
	cmpq	328(%rdi), %rcx
	jne	LBB2_4
## %bb.1:
	movq	256(%rdi), %rdx
	movq	%rdx, 328(%rdi)
	cmpq	%rdx, %rcx
	jne	LBB2_4
## %bb.2:
	xorl	%eax, %eax
                                        ## kill: def $al killed $al killed $eax
	popq	%rbp
	retq
LBB2_4:
	movl	(%rsi), %edx
	movl	%edx, (%rdi,%rax,4)
	movq	%rcx, 320(%rdi)
	movb	$1, %al
                                        ## kill: def $al killed $al killed $eax
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z10cached_popRN10staticflow17spsc_queue_cachedIiLm64ELm64EEERi ## -- Begin function _Z10cached_popRN10staticflow17spsc_queue_cachedIiLm64ELm64EEERi
	.p2align	4, 0x90
__Z10cached_popRN10staticflow17spsc_queue_cachedIiLm64ELm64EEERi: ## @_Z10cached_popRN10staticflow17spsc_queue_cachedIiLm64ELm64EEERi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	256(%rdi), %rax
	cmpq	264(%rdi), %rax
	jne	LBB3_4
## %bb.1:
	movq	320(%rdi), %rcx
	movq	%rcx, 264(%rdi)
	cmpq	%rcx, %rax
	jne	LBB3_4
## %bb.2:
	xorl	%eax, %eax
                                        ## kill: def $al killed $al killed $eax
	popq	%rbp
	retq
LBB3_4:
	movl	(%rdi,%rax,4), %ecx
	movl	%ecx, (%rsi)
	incl	%eax
	andl	$63, %eax
	movq	%rax, 256(%rdi)
	movb	$1, %al
                                        ## kill: def $al killed $al killed $eax
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
.subsections_via_symbols
