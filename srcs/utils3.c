#include "../includes/ft_printf.h"

int	ft_atoi(const char **c)
{
	int	res;

	res = 0;
	while (**c >= '0' && **c <= '9')
	{
		res = res * 10 + (**c - '0');
		(*c)++;
	}
	return (res);
}

int ft_ult_len(char c, va_list par)
{
    va_list copy;
    int len;

    va_copy(copy, par);
    if (c == 's')
        len = ft_len(va_arg(copy, char *));
    else if (c == 'd' || c == 'i')
        len = ft_len_num(va_arg(copy, int));
    else if (c == 'u')
        len = ft_len_unum(va_arg(copy, unsigned int));
    else if (c == 'x' || c == 'X')
        len = ft_len_hex(va_arg(copy, unsigned int));
    else if (c == 'p')
        len = ft_len_hex(va_arg(copy, unsigned long)) + 2;
    else
        len = 1;
    va_end(copy);
    return (len);
}

void	choice(char str, va_list *par)
{
	if (str == 'c')
		ft_putchar(va_arg(*par, int));
	else if (str == 's')
		ft_putstr(va_arg(*par, char *));
	else if (str == 'd' || str == 'i')
		ft_putnbr(va_arg(*par, int));
	else if (str == 'u')
		ft_putnbr_u(va_arg(*par, unsigned int));
	else if (str == 'p')
		adress(va_arg(*par, void *));
	else if (str == 'x')
		ft_hex(va_arg(*par, int));
	else if (str == 'X')
		ft_hex_up(va_arg(*par, int));
	else if (str == '%')
		write(1, "%", 1);
	else
	{
		write(1, "\033[31m", 5);
    	write(1, "error a l7mar", 13);
    	write(1, "\033[0m", 4);
	}
}

int	ft_len_num(int a)
{
	int	i;

	i = 1;
	while (a / 10 != 0)
	{
		a /= 10;
		i++;
	}
	return (i);
}

int	ft_len_unum(unsigned int a)
{
	int	i;

	i = 1;
	while (a / 10 != 0)
	{
		a /= 10;
		i++;
	}
	return (i);
}
