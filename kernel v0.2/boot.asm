bits 32
section .text
	global _start
	extern kernel_main

align 4
dd 0x1BADB002
dd 0x00
dd - (0x1BADB002 + 0x00)

_start:
	cli
	call kernel_main
	hlt
