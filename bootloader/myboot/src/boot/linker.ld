ENTRY(_start)

MEMORY
{
	RAM (rxw) : ORIGIN = 0x60000000, LENGTH = 128M

}

SECTIONS
{
	. = ORIGIN(RAM);

    	.vector_table ALIGN(32) :
    	{
		KEEP(*(.vectors))
    	} > RAM

	.text :
	{
		KEEP(*(.text.start))
		*(.text*)
	} > RAM

	.rodata :
	{
		*(.rodata*)
	} > RAM

	.data :
	{
		*(.data*)
	} > RAM
	
	.bss :
	{
		. = ALIGN(4);
		__bss_start = .;

		*(.bss*)
		*(COMMON)

		. = ALIGN(4);
		__bss_end = .;
	} > RAM

	__static_sections_end = .;

	__stack_top = (ORIGIN(RAM) + LENGTH(RAM)) & ~7;
	__stack_limit = __stack_top - 0x4000;

	__irq_stack_top = __stack_limit;
	__irq_stack_limit = __irq_stack_top - 0x1000;

	ASSERT(__static_sections_end <= __stack_limit, 
		"RAM overflow: static sections overlap reserved stack")
}
