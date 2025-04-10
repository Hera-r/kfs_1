#include "kernel_main.h"

uint16_t* terminal_buffer = (uint16_t *)VGA_MEMORY;
int terminal_row = 0;
int terminal_column = 0;
uint8_t terminal_color = 0x07;


void	terminal_initialize(void) {
	terminal_row = 0;
	terminal_column = 0;
	terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);

	for (size_t y = 0; y < VGA_HEIGHT; y++) {
		for (size_t x = 0; x < VGA_WIDTH; x++) {
			const size_t index = y * VGA_WIDTH + x;
			terminal_buffer[index] = vga_entry(' ', terminal_color);
		}
	}
}

void	kernel_main(void)
{
	terminal_initialize();
	ft_printf("hrandria Manon %d\n", 42);

}
