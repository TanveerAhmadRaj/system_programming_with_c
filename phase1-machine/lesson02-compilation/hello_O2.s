	.file	"hello.c"
	.intel_syntax noprefix
	.text
	.p2align 4
	.globl	add
	.type	add, @function
add:
	endbr64
	lea	eax, [rdi+rsi]
	ret
	.size	add, .-add
	.section	.rodata.str1.1,"aMS",@progbits,1
.LC0:
	.string	"Assalam o Alaikum"
.LC1:
	.string	"%s! 3 + 4 = %d, squared = %d\n"
	.section	.text.startup,"ax",@progbits
	.p2align 4
	.globl	main
	.type	main, @function
main:
	endbr64
	sub	rsp, 8
	mov	ecx, 7
	mov	edi, 1
	xor	eax, eax
	mov	r8d, 49
	lea	rdx, .LC0[rip]
	lea	rsi, .LC1[rip]
	call	__printf_chk@PLT
	xor	eax, eax
	add	rsp, 8
	ret
	.size	main, .-main
	.ident	"GCC: (Ubuntu 11.4.0-1ubuntu1~22.04.3) 11.4.0"
	.section	.note.GNU-stack,"",@progbits
	.section	.note.gnu.property,"a"
	.align 8
	.long	1f - 0f
	.long	4f - 1f
	.long	5
0:
	.string	"GNU"
1:
	.align 8
	.long	0xc0000002
	.long	3f - 2f
2:
	.long	0x3
3:
	.align 8
4:
