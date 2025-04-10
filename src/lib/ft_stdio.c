#include "lib/ft_string.h"
#include "lib/ft_stdio.h"

void	ft_format(char fmt, va_list vl, int *result)
{
	if (fmt == 'c')
		*result += ft_putchar(va_arg(vl, int));
	else if (fmt == 's')
		*result += ft_putstr(va_arg(vl, char *));
	else if (fmt == 'd')
		ft_putnbr(va_arg(vl, int), result);
	else if (fmt == 'i')
		ft_putnbr(va_arg(vl, int), result);
	else if (fmt == 'u')
		ft_nbunsigned(va_arg(vl, unsigned int), result);
	else if (fmt == 'x')
		ft_hexadecimal(va_arg(vl, unsigned int), result, fmt);
	else if (fmt == 'X')
		ft_hexadecimal(va_arg(vl, unsigned int), result, fmt);
	else if (fmt == 'p')
		ft_pointer(va_arg(vl, void *), result);
	else
		*result += ft_putchar(fmt);
}

int	ft_printf(const char *fmt, ...)
{
	int		result;
	va_list	vl;

	va_start(vl, fmt);
	result = 0;
	while (*fmt != '\0')
	{
		if (*fmt == '%')
		{
			fmt++;
			ft_format(*fmt, vl, &result);
		}
		else
			result += ft_putchar(*fmt);
		fmt++;
	}
	va_end(vl);
	return (result);
}