#include "rush02.h"

void	grir_tvery(int fd, char *buffer, int *busy_count, Dict *Node)
{
	int	i;
	int	j;
	int	count;

	count = 0;
	j = 0;
	while (ft_is_digit(buffer[0]) == 1 && *busy_count > 0)
	{
		i = 0;
		while (ft_is_digit(buffer[i]) && i < *busy_count)
		{
			Node->key[j] = buffer[i];
			++j;
			++i;
		}
		count += i;
		*busy_count = buf_manipul(fd, buffer, i, *busy_count);
	}
	Node->key[j] = '\0';
	Node->key_len = count;
}

void	grir_tarery(int fd, char *buffer, int *busy_count, Dict *Node)
{
	int	i;
	int	j;
	int	count;

	count = 0;
	j = 0;
	while (ft_printable(buffer[0]) == 1 && *busy_count > 0)
	{
		i = 0;
		while (ft_printable(buffer[i]) && i < *busy_count)
		{
			Node->value[j] = buffer[i];
			++j;
			++i;
		}
		count += i;
		*busy_count = buf_manipul(fd, buffer, i, *busy_count);
	}
	Node->value[j] = '\0';
}

