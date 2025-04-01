ENTRY(_start)

SECTIONS
{
	. = 2M;

	.text BLOCK(4K) : ALIGN(4K)
	{
		*(.multiboot)
		*(.text)
	} :text

	/* Read-only data. */
	.rodata BLOCK(4K) : ALIGN(4K)
	{
		*(.rodata)
	} :rodata

	/* Read-write data (initiliazed) */
	.data BLOCK(4K) : ALIGN(4K)
	{
		*(.data)
	} :data

	/* Read-write data (unitialized) and stack */
	.bss BLOCK(4K) : ALIGN(4K)
	{	*(COMMON)
		*(.bss)
	} :data
}

PHDRS
{
	text	PT_LOAD	FLAGS(0x5);
	rodata	PT_LOAD	FLAGS(0x4);
	data	PT_LOAD	FLAGS(0x6);
}

