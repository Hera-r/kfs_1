section .note.GNU-stack noalloc noexec nowrite progbits

MBALIGN		equ	1 << 0
MEMINFO		equ	1 << 1
MBFLAGS		equ MBALIGN | MEMINFO ; multiboot 'flag'
MAGIC		equ 0x1BADB002
CHECKSUM	equ -(MAGIC + MBFLAGS)


section .multiboot
align 4
	dd MAGIC
	dd MBFLAGS
	dd CHECKSUM

section .bss
align 16
stack_bottom:
resb 16384 ; 16 Kib
stack_top:

section .text
global _start:function (_start.end - _start)
_start:

mov esp, stack_top


extern kernel_main
call kernel_main



	cli
.hang:	hlt
	jmp	.hang
.end:

