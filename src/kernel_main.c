#include "kernel_main.h"


static inline uint8_t	vga_entry_color(enum vga_color fg, enum vga_color bg) {
	return fg | bg << 8;
}

static inline uint16_t	vga_entry(unsigned char uc, uint8_t color) {
	return (uint16_t) uc | (uint16_t)color << 8;
}


size_t terminal_row;
size_t terminal_column;
uint8_t terminal_color;
uint16_t* terminal_buffer = (uint16_t *)VGA_MEMORY;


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

void	terminal_putentry_at(char c, uint8_t color, size_t x, size_t y) {
	const size_t index = y *  VGA_WIDTH + x;
	terminal_buffer[index] = vga_entry(c, color);
}


void	scroll_terminal(void) {

	void *src =	terminal_buffer + VGA_WIDTH;
	void *dest =	terminal_buffer;
	size_t size =	(VGA_HEIGHT - 1) * VGA_WIDTH * sizeof(uint16_t);

	ft_memmove(dest, src, size);
	for(size_t x = 0; x < VGA_WIDTH; x++) {
		size_t index = (VGA_HEIGHT - 1) * VGA_WIDTH + x;
		terminal_buffer[index] = vga_entry(' ', terminal_color);
	}
}

void terminal_putchar(char c) {
	if (c == '\n') {
		terminal_column = 0;
		terminal_row++;
		if (terminal_row == VGA_HEIGHT)
			terminal_row = 0;
		return;
	}

	terminal_putentry_at(c, terminal_color, terminal_column, terminal_row);

	terminal_column++;
	if (terminal_column == VGA_WIDTH) {
		terminal_column = 0;
		terminal_row++;
		if (terminal_row == VGA_HEIGHT)
			scroll_terminal();
	}
}

void	terminal_write(const char* data, size_t size) {
	for (size_t i = 0; i < size; i++) {
		terminal_putchar(data[i]);
	}
}

void	terminal_writestring(const char* data) {
	terminal_write(data, ft_strlen(data));
}

void	kernel_main(void)
{
	terminal_initialize();
	terminal_writestring("42 hrandria\n");
	terminal_writestring("\n");
	terminal_writestring("\n");
	terminal_writestring("\n");
	terminal_writestring("\n");
	terminal_writestring("\n");
	terminal_writestring("FIN");
}
