#include "rush02.h"

void	ancir_bacatnery(int fd, char *buffer, int *busy_count)
{
	int	i;

	while (buffer[0] == ' ' && *busy_count > 0)
	{
		i = 0;
		while (buffer[i] == ' ' && i < *busy_count)
			++i;
		*busy_count = buf_manipul(fd, buffer, i, *busy_count);
	}
}

int	hashvir_tvery(int fd, char *buffer, int *busy_count)
{
	int	i;
	int	count;

	count = 0;
	while (ft_is_digit(buffer[0]) == 1 && *busy_count > 0)
	{
		i = 0;
		while (ft_is_digit(buffer[i]) && i < *busy_count)
			++i;
		count += i;
		*busy_count = buf_manipul(fd, buffer, i, *busy_count);
	}
	return (count);
}

int	ancir_verjaket_bacatnery(int fd, char *buffer, int *busy_count)
{
	int	i;

	i = 0;
	if (buffer[0] == ':')
		++i;
	*busy_count = buf_manipul(fd, buffer, i, *busy_count);
	ancir_bacatnery(fd, buffer, busy_count);
	return (i);
}

int	hashvir_tarery(int fd, char *buffer, int *busy_count)
{
	int	i;
	int	count;

	count = 0;
	while (ft_printable(buffer[0]) == 1 && *busy_count > 0)
	{
		i = 0;
		while (ft_printable(buffer[i]) && i < *busy_count)
			++i;
		count += i;
		*busy_count = buf_manipul(fd, buffer, i, *busy_count);
	}
	return (count);
}

int	ancir_bacatnery_ev_n(int fd, char *buffer, int *busy_count)
{
	int	i;

	i = 0;
	ancir_bacatnery(fd, buffer, busy_count);
	if (buffer[0] == '\n')
		++i;
	*busy_count = buf_manipul(fd, buffer, i, *busy_count);
	return (i);
}