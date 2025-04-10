#include "lib/ft_string.h"


size_t	ft_strlen(const char *s) {
	size_t len = 0;
	while(s[len]) len++;
	return len;
}

void	*ft_memmove(void *dest, const void *src, size_t n) {
	unsigned char		*new_d = dest;
	const unsigned char	*new_s = src;

	if (new_d == new_s || n == 0)
		return dest;

	if (new_d < new_s) {
		for (size_t i = 0; i < n; i++)
			new_d[i] = new_s[i];
	} else {
		for (size_t i = n; i > 0; i--)
			new_d[i - 1] = new_s[i - 1];
	}
	return dest;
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

size_t	terminal_write(const char* data, size_t size) {
	size_t i;

	for (i = 0; i < size; i++) {
		terminal_putchar(data[i]);
	}
	return (i);
}

size_t	terminal_writestring(const char* data) {
	return terminal_write(data, ft_strlen(data));
}

int	ft_putchar(char c)
{
	terminal_putchar(c);
	return (1);
}

size_t	ft_putstr(char *s)
{
	if (!s)
		return (terminal_writestring("(null)"), 6);
	return (terminal_writestring(s));
}

void	ft_putnbr(int nb, int *result)
{
	char	n;

	if (nb == -2147483648)
	{
		terminal_writestring("-2147483648");
		(*result) += 11;
	}
	else
	{
		if (nb < 0)
		{
			nb = nb * -1;
			*result += ft_putchar('-');
		}
		if (nb > 9)
		{
			ft_putnbr(nb / 10, result);
			ft_putnbr(nb % 10, result);
		}
		else
		{
			n = nb + '0';
			*result += ft_putchar(n);
		}
	}
}

void	ft_nbunsigned(unsigned int nb, int *result)
{
	unsigned char	n;

	if (nb > 9)
	{
		ft_putnbr(nb / 10, result);
		ft_putnbr(nb % 10, result);
	}
	else
	{
		n = nb + '0';
		(*result)++;
		ft_putchar(n);
	}
}

void	ft_hexadecimal(unsigned int nb, int *result, char c)
{
	char	*hexa;

	if (nb == 0)
	{
		ft_putchar('0'); // verifier et mettre terminal_writestring a la place
		*result += 1;
	}
	else
	{
		if (c == 'x')
			hexa = "0123456789abcdef";
		else
			hexa = "0123456789ABCDEF";
		if (nb >= 16)
		{
			ft_hexadecimal(nb / 16, result, c);
			ft_hexadecimal(nb % 16, result, c);
		}
		else
		{
			(*result)++;
			ft_putchar(hexa[nb]);
		}
	}
}

void	ft_hexpointer(uintptr_t nb, int *result)
{
	char			*hexa;
	int				n;

	hexa = "0123456789abcdef";
	if (nb >= 16)
	{
		ft_hexpointer(nb / 16, result);
		ft_hexpointer(nb % 16, result);
	}
	else
	{
		n = (int)nb;
		(*result)++;
		ft_putchar(hexa[n]);
	}
}

void	ft_pointer(void *n, int *result)
{
	uintptr_t	s;

	s = (uintptr_t)n;
	if (n == 0)
	{
		terminal_writestring("(nil)");
		*result += 5;
	}
	else
	{
		ft_putchar('0');
		ft_putchar('x');
		*result += 2;
		ft_hexpointer(s, result);
	}
}