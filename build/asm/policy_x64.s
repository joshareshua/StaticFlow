	.section	__TEXT,__text,regular,pure_instructions
	.build_version macos, 15, 0	sdk_version 15, 5
	.globl	__Z15policy_acq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_15acquire_releaseENS_14uncached_indexENS_8unpaddedEEEERKi ## -- Begin function _Z15policy_acq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_15acquire_releaseENS_14uncached_indexENS_8unpaddedEEEERKi
	.p2align	4, 0x90
__Z15policy_acq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_15acquire_releaseENS_14uncached_indexENS_8unpaddedEEEERKi: ## @_Z15policy_acq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_15acquire_releaseENS_14uncached_indexENS_8unpaddedEEEERKi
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
	je	LBB0_2
## %bb.1:
	movl	(%rsi), %esi
	movl	%esi, (%rdi,%rcx,4)
	movq	%rax, 264(%rdi)
LBB0_2:
	cmpq	%rdx, %rax
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z14policy_acq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_15acquire_releaseENS_14uncached_indexENS_8unpaddedEEEERi ## -- Begin function _Z14policy_acq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_15acquire_releaseENS_14uncached_indexENS_8unpaddedEEEERi
	.p2align	4, 0x90
__Z14policy_acq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_15acquire_releaseENS_14uncached_indexENS_8unpaddedEEEERi: ## @_Z14policy_acq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_15acquire_releaseENS_14uncached_indexENS_8unpaddedEEEERi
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
	.globl	__Z15policy_seq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEERKi ## -- Begin function _Z15policy_seq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEERKi
	.p2align	4, 0x90
__Z15policy_seq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEERKi: ## @_Z15policy_seq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEERKi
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
	.globl	__Z14policy_seq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEERi ## -- Begin function _Z14policy_seq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEERi
	.p2align	4, 0x90
__Z14policy_seq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEERi: ## @_Z14policy_seq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_22sequential_consistencyEEEERi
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
	.globl	__Z18policy_padded_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_13cache_alignedILm128EEEEEERKi ## -- Begin function _Z18policy_padded_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_13cache_alignedILm128EEEEEERKi
	.p2align	4, 0x90
__Z18policy_padded_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_13cache_alignedILm128EEEEEERKi: ## @_Z18policy_padded_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_13cache_alignedILm128EEEEEERKi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	384(%rdi), %rcx
	leal	1(%rcx), %eax
	andl	$63, %eax
	movq	256(%rdi), %rdx
	cmpq	%rdx, %rax
	je	LBB4_2
## %bb.1:
	movl	(%rsi), %esi
	movl	%esi, (%rdi,%rcx,4)
	movq	%rax, 384(%rdi)
LBB4_2:
	cmpq	%rdx, %rax
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z17policy_padded_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_13cache_alignedILm128EEEEEERi ## -- Begin function _Z17policy_padded_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_13cache_alignedILm128EEEEEERi
	.p2align	4, 0x90
__Z17policy_padded_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_13cache_alignedILm128EEEEEERi: ## @_Z17policy_padded_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_13cache_alignedILm128EEEEEERi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	256(%rdi), %rax
	movq	384(%rdi), %rcx
	cmpq	%rcx, %rax
	je	LBB5_2
## %bb.1:
	movl	(%rdi,%rax,4), %edx
	movl	%edx, (%rsi)
	leal	1(%rax), %edx
	andl	$63, %edx
	movq	%rdx, 256(%rdi)
LBB5_2:
	cmpq	%rcx, %rax
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z18policy_cached_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_15acquire_releaseEEEERKi ## -- Begin function _Z18policy_cached_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_15acquire_releaseEEEERKi
	.p2align	4, 0x90
__Z18policy_cached_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_15acquire_releaseEEEERKi: ## @_Z18policy_cached_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_15acquire_releaseEEEERKi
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
	cmpq	392(%rdi), %rcx
	jne	LBB6_4
## %bb.1:
	movq	256(%rdi), %rdx
	movq	%rdx, 392(%rdi)
	cmpq	%rdx, %rcx
	jne	LBB6_4
## %bb.2:
	xorl	%eax, %eax
                                        ## kill: def $al killed $al killed $eax
	popq	%rbp
	retq
LBB6_4:
	movl	(%rsi), %edx
	movl	%edx, (%rdi,%rax,4)
	movq	%rcx, 384(%rdi)
	movb	$1, %al
                                        ## kill: def $al killed $al killed $eax
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z17policy_cached_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_15acquire_releaseEEEERi ## -- Begin function _Z17policy_cached_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_15acquire_releaseEEEERi
	.p2align	4, 0x90
__Z17policy_cached_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_15acquire_releaseEEEERi: ## @_Z17policy_cached_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_15acquire_releaseEEEERi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	256(%rdi), %rax
	cmpq	264(%rdi), %rax
	jne	LBB7_4
## %bb.1:
	movq	384(%rdi), %rcx
	movq	%rcx, 264(%rdi)
	cmpq	%rcx, %rax
	jne	LBB7_4
## %bb.2:
	xorl	%eax, %eax
                                        ## kill: def $al killed $al killed $eax
	popq	%rbp
	retq
LBB7_4:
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
	.globl	__Z22policy_cached_seq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_22sequential_consistencyEEEERKi ## -- Begin function _Z22policy_cached_seq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_22sequential_consistencyEEEERKi
	.p2align	4, 0x90
__Z22policy_cached_seq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_22sequential_consistencyEEEERKi: ## @_Z22policy_cached_seq_pushRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_22sequential_consistencyEEEERKi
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
	cmpq	392(%rdi), %rcx
	jne	LBB8_4
## %bb.1:
	movq	256(%rdi), %rdx
	movq	%rdx, 392(%rdi)
	cmpq	%rdx, %rcx
	jne	LBB8_4
## %bb.2:
	xorl	%eax, %eax
                                        ## kill: def $al killed $al killed $eax
	popq	%rbp
	retq
LBB8_4:
	movl	(%rsi), %edx
	movl	%edx, (%rdi,%rax,4)
	xchgq	%rcx, 384(%rdi)
	movb	$1, %al
                                        ## kill: def $al killed $al killed $eax
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z21policy_cached_seq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_22sequential_consistencyEEEERi ## -- Begin function _Z21policy_cached_seq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_22sequential_consistencyEEEERi
	.p2align	4, 0x90
__Z21policy_cached_seq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_22sequential_consistencyEEEERi: ## @_Z21policy_cached_seq_popRN10staticflow10spsc_queueIiJNS_8capacityILm64EEENS_12cached_indexENS_13cache_alignedILm128EEENS_22sequential_consistencyEEEERi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	256(%rdi), %rax
	cmpq	264(%rdi), %rax
	jne	LBB9_4
## %bb.1:
	movq	384(%rdi), %rcx
	movq	%rcx, 264(%rdi)
	cmpq	%rcx, %rax
	jne	LBB9_4
## %bb.2:
	xorl	%eax, %eax
                                        ## kill: def $al killed $al killed $eax
	popq	%rbp
	retq
LBB9_4:
	movl	(%rdi,%rax,4), %ecx
	movl	%ecx, (%rsi)
	incl	%eax
	andl	$63, %eax
	xchgq	%rax, 256(%rdi)
	movb	$1, %al
                                        ## kill: def $al killed $al killed $eax
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z11stage3_pushRN10staticflow18spsc_queue_seq_cstIiLm64EEERKi ## -- Begin function _Z11stage3_pushRN10staticflow18spsc_queue_seq_cstIiLm64EEERKi
	.p2align	4, 0x90
__Z11stage3_pushRN10staticflow18spsc_queue_seq_cstIiLm64EEERKi: ## @_Z11stage3_pushRN10staticflow18spsc_queue_seq_cstIiLm64EEERKi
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
	je	LBB10_2
## %bb.1:
	movl	(%rsi), %esi
	movl	%esi, (%rdi,%rcx,4)
	movq	%rax, %rcx
	xchgq	%rcx, 264(%rdi)
LBB10_2:
	cmpq	%rdx, %rax
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z10stage3_popRN10staticflow18spsc_queue_seq_cstIiLm64EEERi ## -- Begin function _Z10stage3_popRN10staticflow18spsc_queue_seq_cstIiLm64EEERi
	.p2align	4, 0x90
__Z10stage3_popRN10staticflow18spsc_queue_seq_cstIiLm64EEERi: ## @_Z10stage3_popRN10staticflow18spsc_queue_seq_cstIiLm64EEERi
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
	je	LBB11_2
## %bb.1:
	movl	(%rdi,%rax,4), %edx
	movl	%edx, (%rsi)
	leal	1(%rax), %edx
	andl	$63, %edx
	xchgq	%rdx, 256(%rdi)
LBB11_2:
	cmpq	%rcx, %rax
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z11stage4_pushRN10staticflow18spsc_queue_acq_relIiLm64EEERKi ## -- Begin function _Z11stage4_pushRN10staticflow18spsc_queue_acq_relIiLm64EEERKi
	.p2align	4, 0x90
__Z11stage4_pushRN10staticflow18spsc_queue_acq_relIiLm64EEERKi: ## @_Z11stage4_pushRN10staticflow18spsc_queue_acq_relIiLm64EEERKi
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
	je	LBB12_2
## %bb.1:
	movl	(%rsi), %esi
	movl	%esi, (%rdi,%rcx,4)
	movq	%rax, 264(%rdi)
LBB12_2:
	cmpq	%rdx, %rax
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z10stage4_popRN10staticflow18spsc_queue_acq_relIiLm64EEERi ## -- Begin function _Z10stage4_popRN10staticflow18spsc_queue_acq_relIiLm64EEERi
	.p2align	4, 0x90
__Z10stage4_popRN10staticflow18spsc_queue_acq_relIiLm64EEERi: ## @_Z10stage4_popRN10staticflow18spsc_queue_acq_relIiLm64EEERi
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
	je	LBB13_2
## %bb.1:
	movl	(%rdi,%rax,4), %edx
	movl	%edx, (%rsi)
	leal	1(%rax), %edx
	andl	$63, %edx
	movq	%rdx, 256(%rdi)
LBB13_2:
	cmpq	%rcx, %rax
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z18stage5_padded_pushRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERKi ## -- Begin function _Z18stage5_padded_pushRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERKi
	.p2align	4, 0x90
__Z18stage5_padded_pushRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERKi: ## @_Z18stage5_padded_pushRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERKi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	384(%rdi), %rcx
	leal	1(%rcx), %eax
	andl	$63, %eax
	movq	256(%rdi), %rdx
	cmpq	%rdx, %rax
	je	LBB14_2
## %bb.1:
	movl	(%rsi), %esi
	movl	%esi, (%rdi,%rcx,4)
	movq	%rax, 384(%rdi)
LBB14_2:
	cmpq	%rdx, %rax
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z17stage5_padded_popRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERi ## -- Begin function _Z17stage5_padded_popRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERi
	.p2align	4, 0x90
__Z17stage5_padded_popRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERi: ## @_Z17stage5_padded_popRN10staticflow17spsc_queue_paddedIiLm64ELm128EEERi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	256(%rdi), %rax
	movq	384(%rdi), %rcx
	cmpq	%rcx, %rax
	je	LBB15_2
## %bb.1:
	movl	(%rdi,%rax,4), %edx
	movl	%edx, (%rsi)
	leal	1(%rax), %edx
	andl	$63, %edx
	movq	%rdx, 256(%rdi)
LBB15_2:
	cmpq	%rcx, %rax
	setne	%al
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z18stage5_cached_pushRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERKi ## -- Begin function _Z18stage5_cached_pushRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERKi
	.p2align	4, 0x90
__Z18stage5_cached_pushRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERKi: ## @_Z18stage5_cached_pushRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERKi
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
	cmpq	392(%rdi), %rcx
	jne	LBB16_4
## %bb.1:
	movq	256(%rdi), %rdx
	movq	%rdx, 392(%rdi)
	cmpq	%rdx, %rcx
	jne	LBB16_4
## %bb.2:
	xorl	%eax, %eax
                                        ## kill: def $al killed $al killed $eax
	popq	%rbp
	retq
LBB16_4:
	movl	(%rsi), %edx
	movl	%edx, (%rdi,%rax,4)
	movq	%rcx, 384(%rdi)
	movb	$1, %al
                                        ## kill: def $al killed $al killed $eax
	popq	%rbp
	retq
	.cfi_endproc
                                        ## -- End function
	.globl	__Z17stage5_cached_popRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERi ## -- Begin function _Z17stage5_cached_popRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERi
	.p2align	4, 0x90
__Z17stage5_cached_popRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERi: ## @_Z17stage5_cached_popRN10staticflow17spsc_queue_cachedIiLm64ELm128EEERi
	.cfi_startproc
## %bb.0:
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register %rbp
	movq	256(%rdi), %rax
	cmpq	264(%rdi), %rax
	jne	LBB17_4
## %bb.1:
	movq	384(%rdi), %rcx
	movq	%rcx, 264(%rdi)
	cmpq	%rcx, %rax
	jne	LBB17_4
## %bb.2:
	xorl	%eax, %eax
                                        ## kill: def $al killed $al killed $eax
	popq	%rbp
	retq
LBB17_4:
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
