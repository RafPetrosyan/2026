#include "rush02.h"

int	ft_is_digit(char c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}

int	ft_printable(char c)
{
	if (!(c >= 32 && c <= 126))
		return (0);
	return (1);
}
