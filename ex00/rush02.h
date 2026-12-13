#ifndef RUSH02_H
# define RUSH02_H

#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Dictionary
{
	int		key_len;
	char	*key;
	char	*value;
	struct Dictionary	*next;
} Dict;

void	ancir_bacatnery(int fd, char *buffer, int *busy_count);
int     buf_manipul(int fd, char *buffer, int readed, int busy);
int     hashvir_tvery(int fd, char *buffer, int *busy_count);
int     ancir_verjaket_bacatnery(int fd, char *buffer, int *busy_count);
int     hashvir_tarery(int fd, char *buffer, int *busy_count);
int     ancir_bacatnery_ev_n(int fd, char *buffer, int *busy_count);
int     ft_is_digit(char c);
int     ft_printable(char c);
void	grir_tvery(int fd, char *buffer, int *busy_count, Dict *Node);
void	grir_tarery(int fd, char *buffer, int *busy_count, Dict *Node);
void	ft_putstr(char *str);
void	print_erknish(Dict *f, char *c, char n);
void	print_erknish_chmek(Dict *f, char *c);
void	print_eranish(Dict *f, char *c, char n);

#endif