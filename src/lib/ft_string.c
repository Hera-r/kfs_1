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

