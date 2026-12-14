	.file	"exo1.c"
	.text
	.globl	ab
	.data
	.align 4
ab:
	.long	3
	.globl	cn
	.section .rdata,"dr"
	.align 4
cn:
	.long	5
.LC0:
	.ascii "Hello: %d\12\0"
	.text
	.globl	main
	.def	main;	.scl	2;	.type	32;	.endef
	.seh_proc	main
main:
	pushq	%rbp
	.seh_pushreg	%rbp
	movq	%rsp, %rbp
	.seh_setframe	%rbp, 0
	subq	$48, %rsp
	.seh_stackalloc	48
	.seh_endprologue
	call	__main
	movl	$12, -4(%rbp)
	movl	ab(%rip), %eax
	movl	$5, %edx
	addl	%eax, %edx
	movq	.refptr.vex(%rip), %rax
	movl	(%rax), %eax
	addl	%eax, %edx
	movl	-4(%rbp), %eax
	addl	%eax, %edx
	leaq	.LC0(%rip), %rax
	movq	%rax, %rcx
	call	printf
	movl	$0, %ecx
	call	exit
	nop
	.seh_endproc
	.def	__main;	.scl	2;	.type	32;	.endef
	.ident	"GCC: (Rev4, Built by MSYS2 project) 16.2.0"
	.def	printf;	.scl	2;	.type	32;	.endef
	.def	exit;	.scl	2;	.type	32;	.endef
	.section	.rdata$.refptr.vex, "dr"
	.p2align	3, 0
	.globl	.refptr.vex
	.linkonce	discard
.refptr.vex:
	.quad	vex
