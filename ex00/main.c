#include "rush02.h"

int	buf_manipul(int fd, char *buffer, int readed, int busy)
{
	int	i;
	int temp;

	i = 0;
	while (i < busy && readed + i < busy)
	{
		buffer[i] = buffer[readed + i];
		++i;
	}
	temp = read(fd, buffer + 100 - readed, readed);
	if (temp == -1)
		return -1;
	return (busy - readed + temp);
}

Dict *create_node(int *key_val_length)
{
	Dict	*Node;

	Node = (Dict *)malloc(sizeof(Dict));
	if (Node == 0)
	{
		write(2, "Memory alocation error !\n", 25);
		return (0);
	}
	Node->key_len = key_val_length[0];
	Node->key = (char *)malloc(sizeof(char) * (key_val_length[0] + 1));
	if (Node->key == 0)
	{
		write(2, "Memory alocation error !\n", 25);
		free(Node);
		return (0);
	}
	Node->value = (char *)malloc(sizeof(char) * (key_val_length[1] + 1));
	if (Node->value == 0)
	{
		write(2, "Memory alocation error !\n", 25);
		free(Node->key);
		free(Node);
		return (0);
	}
	Node->next = 0;
	return (Node);
}

void	go_end_create(Dict **first, int *key_val_length)
{
	Dict *temp;

	if (*first == 0)
	{
		*first = create_node(key_val_length);
		return ;
	}
	temp = *first;
	while (temp->next != 0)
		temp = temp->next;
	temp->next = create_node(key_val_length);
}

// void	delete_list(Dict *first)
// {
// 	while (dictionary)
// }

int	create_nodes(int fd, char *buffer, int *busy_count, Dict **first)
{
	int		key_val_length[2];

	*busy_count = read(fd, buffer, 100);
	while (*busy_count != 0)
	{
		ancir_bacatnery(fd, buffer, busy_count);
		if (buffer[0] == '\n')
		{
			*busy_count = buf_manipul(fd, buffer, 1, *busy_count);
			continue ;
		}
		key_val_length[0] = hashvir_tvery(fd, buffer, busy_count);
		printf("key length =%d", key_val_length[0]);
		if (key_val_length[0] == 0)
			break ;
		ancir_bacatnery(fd, buffer, busy_count);
		if (ancir_verjaket_bacatnery(fd, buffer, busy_count) == 0)
			break ;
		key_val_length[1] = hashvir_tarery(fd, buffer, busy_count);
		printf("value length =%d\n", key_val_length[1]);
		if (key_val_length[1] == 0)
			break ;
		if (ancir_bacatnery_ev_n(fd, buffer, busy_count) == 0)
			break ;
		go_end_create(first, key_val_length);
	}
	return (*busy_count);
}

int	init_nodes(int fd, char *buffer, int *busy_count, Dict **first)
{
	Dict *temp;

	temp = *first;
	*busy_count = read(fd, buffer, 100);
	while (*busy_count != 0)
	{
		ancir_bacatnery(fd, buffer, busy_count);
		if (buffer[0] == '\n')
		{
			*busy_count = buf_manipul(fd, buffer, 1, *busy_count);
			continue ;
		}
		grir_tvery(fd, buffer, busy_count, temp);
		ancir_bacatnery(fd, buffer, busy_count);
		ancir_verjaket_bacatnery(fd, buffer, busy_count);
		grir_tarery(fd, buffer, busy_count, temp);
		temp = temp->next;
	}
	return (*busy_count);
}

Dict	*create_dictionary(int	fd)
{
	char	buffer[100];
	int		busy_count;
	Dict	*first;

	first = 0;
	if (create_nodes(fd, buffer, &busy_count, &first) != 0)
	{
		write(1, "Dict Error\n", 11);
		return 0;
	}
	return first;
}

Dict	*init_dictionary(int fd, Dict	*first)
{
	char	buffer[100];
	int		busy_count;

	if (init_nodes(fd, buffer, &busy_count, &first) != 0)
	{
		write(1, "Dict Error\n", 11);
		return 0;
	}
	return first;
}


void	ft_putstr(char *str)
{
	int	i;

	if (str == 0)
		return ;
	i = 0;
	while (str[i] != '\0')
	{
		write(1, &str[i], 1);
		++i;
	}
}

// def n = 0
void print_mianish(Dict *first, char c, char n)
{
	while (first->next != 0)
	{
		if (first->key_len == 1 && first->key[0] == c)
		{
			ft_putstr(first->value);
			if (n)
				ft_putstr(" ");
			return ;
		}
		first = first->next;
	}
}

int	check_zero(char *str)
{
	int i;

	i = 0;
	while (i < 3 && str[i] != '\0')
	{
		if (str[i] != '0')
			break ;
		++i;
	}
	if (i == 3 || str[i] == '\0')
		return (1);
	return (0);
}
void	print_erknish(Dict *f, char *c, char n)
{
	if (c[0] == '1')
	{
		while (f->next != 0)
		{
			if (f->key_len == 2 && f->key[0] == '1' && f->key[1] == c[1])
			{
				ft_putstr(f->value);
				break ;
			}
			f = f->next;
		}
	}
	else
		print_erknish_chmek(f, c);
	if ((n && check_zero(&c[2]) == 0) || (c[0] != '0' && n))
		ft_putstr(" ");
}



void	print_erknish_chmek(Dict *f, char *c)
{
	Dict	*f2;

	f2 = f;
	if (c[0] == '0' && c[1] != '0')
	{
		print_mianish(f2, c[1], 0);
		return ;
	}
	while (f->next != 0)
	{
		if (f->key_len == 2 && f->key[0] == c[0] && f->key[1] == '0')
		{
			ft_putstr(f->value);
			break ;
		}
		f = f->next;
	}
	if (c[1] != '0' )
	{
		ft_putstr(" ");
		print_mianish(f2, c[1], 0);
	}
}

void	print_eranish(Dict *f, char *c, char n)
{
	Dict	*f2;

	f2 = f;
	if (c[0] == '0')
	{
		print_erknish(f2, c + 1, n);
		return ;
	}
	print_mianish(f, c[0], 1);
	while (f->next != 0)
	{
		if (f->key_len == 3 && f->key[0] == '1'
			&& f->key[1] == '0' && f->key[2] == '0')
		{
			ft_putstr(f->value);
			break ;
		}
		f = f->next;
	}
	if (!(c[1] == '0' && c[2] == '0'))
	{
		ft_putstr(" ");
		print_erknish(f2, c + 1, 0);
	}
	if (n)
		ft_putstr(" ");
}


void	print_verj(Dict *first, int n, char *str)
{
	while (first->next != 0)
	{
		if (first->key_len == n)
		{
			ft_putstr(first->value);
			if (check_zero(str) == 0)
				ft_putstr(" ");
			return;
		}
		first = first->next;
	}
}


int main(int argc, char **argv)
{
	int		fd;
	char	*str;
	Dict	*first;

	if (argc == 2)
	{
		fd = open("numbers copy.dict", O_RDONLY);
		str = argv[1];
	}
	else if (argc == 3)
	{
		fd = open(argv[1], O_RDONLY);
		str = argv[2];
	}
	else
		return 1;
	if (fd == 0)
		return (1);
	first = create_dictionary(fd);
	close(fd);
	if (first == 0)
		return 1;

	
	if (argc == 2)
	{
		fd = open("numbers copy.dict", O_RDONLY);
		str = argv[1];
	}
	else if (argc == 3)
	{
		fd = open(argv[1], O_RDONLY);
		str = argv[2];
	}
	init_dictionary(fd, first);

	int	j;
	int	nb_count;

	j = 0;
	nb_count = 0;
	if (str[j] != 0)
	{
		while(str[j] == ' ')
			++j;
		while(str[j] == '0')
			++j;
		while(ft_is_digit(str[j]))
		{
			++nb_count;
			++j;
		}
		// j /= 0;
		if (str[j] != '\0')
		{
			ft_putstr("Error\n");
			return (0);
		}
		if (j > 0 && str[j - 1] == '0' && nb_count == 0)
			++nb_count;
		str = str + j - nb_count;
		j = 0;
		if (nb_count % 3 == 1 && nb_count > 3)
		{
			print_mianish(first, str[0], 1);
			print_verj(first, nb_count / 3 * 3 + 1, &str[1]);
			nb_count -= 1;
			++str;
		}
		if (nb_count % 3 == 2 && nb_count > 3)
		{
			print_erknish(first, str, 1);
			print_verj(first, nb_count / 3 * 3 + 1, &str[2]);
			nb_count -= 2;
			str += 2;
		}
		while (nb_count > 3)
		{
			if (nb_count % 3 == 0 && nb_count > 3)
			{
				print_eranish(first, str, 1);
				if (!(str[0] == '0' && str[1] == '0' && str[2] == '0'))
					print_verj(first, nb_count - 3 + 1, &str[3]);
				str += 3;
			}
			nb_count -= 3;
		}
		if (nb_count == 1)
			print_mianish(first, str[0], 0);
		else if (nb_count == 2)
			print_erknish(first, str, 0);
		else if (nb_count == 3)
			print_eranish(first, str, 0);
	}
	// print_eranish(first, "751", 0);
}