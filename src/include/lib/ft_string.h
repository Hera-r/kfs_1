#ifndef LIB_FT_STRING_H
#define LIB_FT_STRING_H

#include <stddef.h>

size_t	ft_strlen(const char *s);
void	*ft_memmove(void *dest, const void *src, size_t n);

int		ft_putchar(char c);
size_t	ft_putstr(const char *s);
void	ft_putnbr(int nb, int *result);
void	ft_hexadecimal(unsigned int nb, int *result, char c);
void	ft_nbunsigned(unsigned int nb, int *result);
void	ft_pointer(void *n, int *result);

#endif
