.arm
.syntax unified
.cpu cortex-a9

.section .vectors, "ax"
.balign 32

.global vector_table
.type vector_table, %object

vector_table:
    b Reset_Handler
    b UndefinedInstruction_Handler
    b SVC_Handler
    b PrefetchAbort_Handler
    b DataAbort_Handler
    b Reserved_Handler
    b IRQ_Handler
    b FIQ_Handler

.size vector_table, . - vector_table


.section .text.Default_Handler, "ax"
.global Default_Handler
.type Default_Handler, %function

Default_Handler:
	b Default_Handler

.weak Reset_Handler
.set Reset_Handler,Default_Handler

.weak UndefinedInstruction_Handler
.set UndefinedInstruction_Handler,Default_Handler

.weak SVC_Handler
.set SVC_Handler,Default_Handler

.weak PrefetchAbort_Handler
.set PrefetchAbort_Handler,Default_Handler

.weak DataAbort_Handler
.set DataAbort_Handler,Default_Handler

.weak Reserved_Handler
.set Reserved_Handler,Default_Handler

.weak IRQ_Handler
.set IRQ_Handler,Default_Handler

.weak FIQ_Handler
.set FIQ_Handler,Default_Handler

