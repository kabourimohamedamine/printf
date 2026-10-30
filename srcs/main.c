#include "../includes/utils.h"

int	ft_printf(const char *str, ...)
{
	va_list	par;
	int		count;

	count = 0;
	va_start(par, str);
	while (*str != '\0')
	{
		if (*str == '%')
		{
			str++;
			flags(&str, &par);
		}
		else
			write(1, str, 1);
		str++;
	}
	va_end(par);
	return (count);
}

void	flags(const char **c, va_list *par)
{
	if (**c == '-')
		minus(c, par);
	else if (**c == '0')
		zeros(c, par);
	else if (**c == '.')
		points(c, par);
	else if (**c == '+')
		plus(c, par);
	else if (**c == '#')
		hash(c, par);
	else
		choise(**c, par);
}

void	points(const char **c, va_list *par)
{
	int	i;
	int	j;

	(*c)++;
	i = ft_atoi(c);
	j = ft_ult_len(**c, *par);
	if (**c != 's')
	{
		while (j < i)
		{
			write(1, "0", 1);
			j++;
		}
		choise(**c, par);
	}
	else
		write(1, va_arg(*par, char *), i);
}

void	zeros(const char **c, va_list *par)
{
	int	i;
	int	j;

	(*c)++;
	i = ft_atoi(c);
	j = ft_ult_len(**c, *par);
	while (j < i)
	{
		write(1, "0", 1);
		j++;
	}
	choise(**c, par);
}

void	minus(const char **c, va_list *par)
{
	int	i;
	int	j;

	(*c)++;
	i = ft_atoi(c);
	j = ft_ult_len(**c, *par);
	choise(**c, par);
	while (j < i)
	{
		write(1, " ", 1);
		j++;
	}
}

void	plus(const char **c, va_list *par)
{
	int	i;

	(*c)++;
	if (**c == 'd')
	{
		i = va_arg(*par, int);
		if (i >= 0)
			write(1, "+", 1);
		ft_putnbr(i);
	}
	else
		choise(**c, par);
}
void	hash(const char **c, va_list *par)
{
	(*c)++;
	if (**c == 'p')
		ft_pointer(va_arg(*par, void *));
	else
		choise(**c, par);
}
void	space(const char **c, va_list *par)
{
}