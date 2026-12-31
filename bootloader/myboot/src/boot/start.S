.arm
.syntax unified
.cpu cortex-a9

.section .text.start, "ax"

.global vector_table
.global setup_vectors
.type setup_vectors, %function

setup_vectors:
	ldr r1,=vector_table
	mcr p15, 0, r1, c12, c0, 0
	bx lr	

.size setup_vectors, . - setup_vectors

.global _start
.type _start,%function

_start:
	cps #0x12		@ switch to irq mode
	ldr sp, =__irq_stack_top
	cps #0x13		@ switch to svc mode
	ldr sp, =__stack_top
	

zeroing_bss:
	ldr r1, =__bss_start
	ldr r2, =__bss_end
	movs r0, #0	
clear_bss_loop:
	cmp r1,r2
	bcs startup_finish

	str r0,[r1]
	adds r1,#4
	b clear_bss_loop

startup_finish:
	bl setup_vectors
	bl main

main_returned:
	b main_returned

.size _start, . - _start


