#include "../includes/ft_printf.h"

int	ft_printf(const char *str, ...)
{
	va_list	par;
	int		count;

	va_start(par, str);
	count = ft_counter(str,par);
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
	else if (**c == ' ')
		space(c,par);
	else
		choice(**c, par);
}

void	points(const char **c, va_list *par)
{
	int	i;
	int	j;
	va_list *cpar;

	cpar = par;
	(*c)++;
	i = ft_atoi(c);
	j = ft_ult_len(**c, *cpar);
	if (**c != 's')
	{
		while (j < i)
		{
			write(1, "0", 1);
			j++;
		}
			choice(**c, par);
	}
	else
		write(1, va_arg(*par, char *), i);
}

void	zeros(const char **c, va_list *par)
{
	int	i;
	int	j;
	va_list *cpar;

	cpar = par;
	(*c)++;
	i = ft_atoi(c);
	j = ft_ult_len(**c, *cpar);
	while (j < i)
	{
		write(1, "0", 1);
		j++;
	}
	choice(**c, par);
}

void	minus(const char **c, va_list *par)
{
	int	i;
	int	j;
	va_list *cpar;

	cpar = par;
	(*c)++;
	i = ft_atoi(c);
	j = ft_ult_len(**c, *cpar);
	choice(**c, par);
	while (j < i)
	{
		write(1, " ", 1);
		j++;
	}
}

void	plus(const char **c, va_list *par)
{
	int	i;
	va_list *cpar;

	cpar = par;

	(*c)++;
	if (**c == 'd')
	{
		i = va_arg(*cpar, int);
		if (i >= 0)
			write(1, "+", 1);
		ft_putnbr(i);
	}
	else
		choice(**c, par);
}
void	hash(const char **c, va_list *par)
{
	(*c)++;
	if (**c == 'p')
		ft_pointer(va_arg(*par, void *));
	else
		choice(**c, par);
}
void	space(const char **c, va_list *par)
{
	int	i;
	int j;
	va_list *cpar;

	cpar = par;
	(*c)++;
	write(1, " ", 1);
	i = ft_atoi_space(c);
	j = ft_ult_len(**c,*cpar);
	while (j < i - 1)
	{
		write(1, " ", 1);
		j++;
	}
	choice(**c, par);
}
int ft_atoi_space(const char **c)
{
	int	res;

	res = 0;
	while(**c < '0' || **c > '9')
		return (1);
	while (**c >= '0' && **c <= '9')
	{
		res = res * 10 + (**c - '0');
		(*c)++;
	}
	return (res);
}
int ft_counter(const char *c, va_list par)
{
	par = 0;
	int count;
	count = 0;
	while(*c)
	{
		if(*c == '%')
			count += specifier_counter();
		else
			count++;
		c++;
	}
	return (count);
}
int specifier_counter()
{
	return 1;
}
int main()
{
	printf("%d\n",ft_printf("amine"));
	printf("%d\n",printf("amine"));
		
}