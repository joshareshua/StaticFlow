	.section	__TEXT,__text,regular,pure_instructions
	.build_version macos, 15, 0	sdk_version 15, 5
	.globl	__Z11single_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEi ## -- Begin function _Z11single_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEi
	.p2align	4, 0x90
__Z11single_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEi: ## @_Z11single_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEi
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
	.globl	__Z10single_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERi ## -- Begin function _Z10single_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERi
	.p2align	4, 0x90
__Z10single_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERi: ## @_Z10single_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEERi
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
	je	LBB1_2
## %bb.1:
	movl	(%rdi,%rax,4), %edx
	movl	%edx, (%rsi)
	leal	1(%rax), %edx
	andl	$63, %edx
	movq	%rdx, 256(%rdi)
LBB1_2:
	cmpq	%rax, %rcx
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z11push_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEPKi ## -- Begin function _Z11push_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEPKi
	.p2align	4, 0x90
__Z11push_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEPKi: ## @_Z11push_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEPKi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	264(%rdi), %rcx
	movq	256(%rdi), %rax
	movq	%rcx, %rdx
	notq	%rdx
	addq	%rax, %rdx
	andq	$63, %rdx
	je	LBB2_1
## %bb.2:
	cmpq	$4, %rdx
	movl	$4, %eax
	cmovbq	%rdx, %rax
	movl	%ecx, %r8d
	andl	$63, %r8d
	movq	%rax, %rdx
	movl	(%rsi), %r9d
	movl	%r9d, (%rdi,%r8,4)
	decq	%rdx
	je	LBB2_6
## %bb.3:
	leal	1(%rcx), %r8d
	andl	$63, %r8d
	movl	4(%rsi), %r9d
	movl	%r9d, (%rdi,%r8,4)
	cmpq	$1, %rdx
	je	LBB2_6
## %bb.4:
	leal	2(%rcx), %r8d
	andl	$63, %r8d
	movl	8(%rsi), %r9d
	movl	%r9d, (%rdi,%r8,4)
	cmpq	$2, %rdx
	je	LBB2_6
## %bb.5:
	leal	3(%rcx), %edx
	andl	$63, %edx
	movl	12(%rsi), %esi
	movl	%esi, (%rdi,%rdx,4)
LBB2_6:
	addl	%eax, %ecx
	andl	$63, %ecx
	movq	%rcx, 264(%rdi)
	popq	%rbp
	retq
LBB2_1:
	xorl	%eax, %eax
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z14consume_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEPi ## -- Begin function _Z14consume_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEPi
	.p2align	4, 0x90
__Z14consume_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEPi: ## @_Z14consume_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEEEEEPi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	256(%rdi), %rcx
	movq	264(%rdi), %rdx
	subl	%ecx, %edx
	andl	$63, %edx
	cmpq	$4, %rdx
	movl	$4, %eax
	cmovbq	%rdx, %rax
	testl	%edx, %edx
	je	LBB3_1
## %bb.2:
	movl	%ecx, %r8d
	andl	$63, %r8d
	movl	(%rdi,%r8,4), %r8d
	movl	%r8d, (%rsi)
	cmpl	$1, %edx
	je	LBB3_6
## %bb.3:
	leal	1(%rcx), %r8d
	andl	$63, %r8d
	movl	(%rdi,%r8,4), %r8d
	movl	%r8d, 4(%rsi)
	cmpl	$2, %edx
	je	LBB3_6
## %bb.4:
	leal	2(%rcx), %r8d
	andl	$63, %r8d
	movl	(%rdi,%r8,4), %r8d
	movl	%r8d, 8(%rsi)
	cmpl	$3, %edx
	je	LBB3_6
## %bb.5:
	leal	3(%rcx), %edx
	andl	$63, %edx
	movl	(%rdi,%rdx,4), %edx
	movl	%edx, 12(%rsi)
LBB3_6:
	addl	%eax, %ecx
	andl	$63, %ecx
	movq	%rcx, 256(%rdi)
	popq	%rbp
	retq
LBB3_1:
	xorl	%eax, %eax
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z18cached_push_batch8RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEPKi ## -- Begin function _Z18cached_push_batch8RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEPKi
	.p2align	4, 0x90
__Z18cached_push_batch8RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEPKi: ## @_Z18cached_push_batch8RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEPKi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	384(%rdi), %rcx
	movq	%rcx, %rax
	notq	%rax
	movl	392(%rdi), %edx
	addl	%eax, %edx
	andl	$63, %edx
	cmpl	$7, %edx
	ja	LBB4_2
## %bb.1:
	movq	256(%rdi), %rdx
	movq	%rdx, 392(%rdi)
	addl	%eax, %edx
	andl	$63, %edx
LBB4_2:
	testq	%rdx, %rdx
	je	LBB4_3
## %bb.4:
	cmpq	$8, %rdx
	movl	$8, %eax
	cmovbq	%rdx, %rax
	movl	%ecx, %r8d
	andl	$63, %r8d
	movq	%rax, %rdx
	movl	(%rsi), %r9d
	movl	%r9d, (%rdi,%r8,4)
	decq	%rdx
	je	LBB4_12
## %bb.5:
	leal	1(%rcx), %r8d
	andl	$63, %r8d
	movl	4(%rsi), %r9d
	movl	%r9d, (%rdi,%r8,4)
	cmpq	$1, %rdx
	je	LBB4_12
## %bb.6:
	leal	2(%rcx), %r8d
	andl	$63, %r8d
	movl	8(%rsi), %r9d
	movl	%r9d, (%rdi,%r8,4)
	cmpq	$2, %rdx
	je	LBB4_12
## %bb.7:
	leal	3(%rcx), %r8d
	andl	$63, %r8d
	movl	12(%rsi), %r9d
	movl	%r9d, (%rdi,%r8,4)
	cmpq	$3, %rdx
	je	LBB4_12
## %bb.8:
	leal	4(%rcx), %r8d
	andl	$63, %r8d
	movl	16(%rsi), %r9d
	movl	%r9d, (%rdi,%r8,4)
	cmpq	$4, %rdx
	je	LBB4_12
## %bb.9:
	leal	5(%rcx), %r8d
	andl	$63, %r8d
	movl	20(%rsi), %r9d
	movl	%r9d, (%rdi,%r8,4)
	cmpq	$5, %rdx
	je	LBB4_12
## %bb.10:
	leal	6(%rcx), %r8d
	andl	$63, %r8d
	movl	24(%rsi), %r9d
	movl	%r9d, (%rdi,%r8,4)
	cmpq	$6, %rdx
	je	LBB4_12
## %bb.11:
	leal	7(%rcx), %edx
	andl	$63, %edx
	movl	28(%rsi), %esi
	movl	%esi, (%rdi,%rdx,4)
LBB4_12:
	addl	%eax, %ecx
	andl	$63, %ecx
	movq	%rcx, 384(%rdi)
	popq	%rbp
	retq
LBB4_3:
	xorl	%eax, %eax
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z21cached_consume_batch8RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEPi ## -- Begin function _Z21cached_consume_batch8RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEPi
	.p2align	4, 0x90
__Z21cached_consume_batch8RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEPi: ## @_Z21cached_consume_batch8RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEPi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	256(%rdi), %rcx
	movl	264(%rdi), %edx
	subl	%ecx, %edx
	movl	$8, %eax
	testb	$56, %dl
	jne	LBB5_3
## %bb.1:
	movq	384(%rdi), %rdx
	movq	%rdx, 264(%rdi)
	subl	%ecx, %edx
	andl	$63, %edx
	cmpq	$8, %rdx
	cmovbq	%rdx, %rax
	testl	%edx, %edx
	je	LBB5_2
LBB5_3:
	leaq	-1(%rax), %r8
	movl	%eax, %edx
	andl	$3, %edx
	cmpq	$3, %r8
	jae	LBB5_5
## %bb.4:
	xorl	%r8d, %r8d
	jmp	LBB5_7
LBB5_5:
	movl	%eax, %r9d
	andl	$12, %r9d
	xorl	%r8d, %r8d
	.p2align	4, 0x90
LBB5_6:                                 ## =>This Inner Loop Header: Depth=1
	leal	(%rcx,%r8), %r10d
	andl	$63, %r10d
	movl	(%rdi,%r10,4), %r10d
	movl	%r10d, (%rsi,%r8,4)
	leal	(%rcx,%r8), %r10d
	incl	%r10d
	andl	$63, %r10d
	movl	(%rdi,%r10,4), %r10d
	movl	%r10d, 4(%rsi,%r8,4)
	leal	(%rcx,%r8), %r10d
	addl	$2, %r10d
	andl	$63, %r10d
	movl	(%rdi,%r10,4), %r10d
	movl	%r10d, 8(%rsi,%r8,4)
	leal	(%rcx,%r8), %r10d
	addl	$3, %r10d
	andl	$63, %r10d
	movl	(%rdi,%r10,4), %r10d
	movl	%r10d, 12(%rsi,%r8,4)
	addq	$4, %r8
	cmpq	%r8, %r9
	jne	LBB5_6
LBB5_7:
	testq	%rdx, %rdx
	je	LBB5_10
## %bb.8:
	leaq	(%rsi,%r8,4), %rsi
	addq	%rcx, %r8
	xorl	%r9d, %r9d
	.p2align	4, 0x90
LBB5_9:                                 ## =>This Inner Loop Header: Depth=1
	leal	(%r8,%r9), %r10d
	andl	$63, %r10d
	movl	(%rdi,%r10,4), %r10d
	movl	%r10d, (%rsi,%r9,4)
	incq	%r9
	cmpq	%r9, %rdx
	jne	LBB5_9
LBB5_10:
	addl	%eax, %ecx
	andl	$63, %ecx
	movq	%rcx, 256(%rdi)
	popq	%rbp
	retq
LBB5_2:
	xorl	%eax, %eax
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z15seq_push_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEEPKi ## -- Begin function _Z15seq_push_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEEPKi
	.p2align	4, 0x90
__Z15seq_push_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEEPKi: ## @_Z15seq_push_batch4RN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEEPKi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	264(%rdi), %rcx
	movq	256(%rdi), %rax
	movq	%rcx, %rdx
	notq	%rdx
	addq	%rax, %rdx
	andq	$63, %rdx
	je	LBB6_1
## %bb.2:
	cmpq	$4, %rdx
	movl	$4, %eax
	cmovbq	%rdx, %rax
	movl	%ecx, %r8d
	andl	$63, %r8d
	movq	%rax, %rdx
	movl	(%rsi), %r9d
	movl	%r9d, (%rdi,%r8,4)
	decq	%rdx
	je	LBB6_6
## %bb.3:
	leal	1(%rcx), %r8d
	andl	$63, %r8d
	movl	4(%rsi), %r9d
	movl	%r9d, (%rdi,%r8,4)
	cmpq	$1, %rdx
	je	LBB6_6
## %bb.4:
	leal	2(%rcx), %r8d
	andl	$63, %r8d
	movl	8(%rsi), %r9d
	movl	%r9d, (%rdi,%r8,4)
	cmpq	$2, %rdx
	je	LBB6_6
## %bb.5:
	leal	3(%rcx), %edx
	andl	$63, %edx
	movl	12(%rsi), %esi
	movl	%esi, (%rdi,%rdx,4)
LBB6_6:
	addl	%eax, %ecx
	andl	$63, %ecx
	xchgq	%rcx, 264(%rdi)
	popq	%rbp
	retq
LBB6_1:
	xorl	%eax, %eax
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z18cached_single_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEi ## -- Begin function _Z18cached_single_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEi
	.p2align	4, 0x90
__Z18cached_single_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEi: ## @_Z18cached_single_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEEEEEi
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
	jne	LBB7_4
## %bb.1:
	movq	256(%rdi), %rdx
	movq	%rdx, 392(%rdi)
	cmpq	%rcx, %rdx
	jne	LBB7_4
## %bb.2:
	xorl	%eax, %eax
                                        ## kill: def $al killed $al killed $eax
	popq	%rbp
	retq
LBB7_4:
	movl	%esi, (%rdi,%rax,4)
	movq	%rcx, 384(%rdi)
	movb	$1, %al
                                        ## kill: def $al killed $al killed $eax
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
.subsections_via_symbols
