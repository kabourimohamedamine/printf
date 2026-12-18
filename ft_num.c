/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_num.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkabouri <mkabouri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 11:35:41 by mkabouri          #+#    #+#             */
/*   Updated: 2026/11/19 13:26:02 by mkabouri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	make_digits(t_flag *f, unsigned long n,
		const char *set, char *dig)
{
	int	len;

	if (f->precision == 0 && n == 0)
	{
		dig[0] = '\0';
		return ;
	}
	len = fill_str(n, ft_strlen(set), set, dig);
	dig[len] = '\0';
}

int	print_num(t_flag *f, const char *pre, const char *dig)
{
	int		count;
	int		values[4];

	values[0] = ft_strlen(pre);
	values[1] = ft_strlen(dig);
	values[2] = 0;
	if (f->precision > values[1])
		values[2] = f->precision - values[1];
	values[3] = f->width - (values[0] + values[2] + values[1]);
	if (values[3] < 0)
		values[3] = 0;
	if (f->zero && !f->dash && f->precision < 0)
	{
		values[2] += values[3];
		values[3] = 0;
	}
	count = 0;
	if ((!f->dash && add_ret(&count, put_n(' ', values[3])) == -1)
		|| add_ret(&count, put_str(pre, values[0])) == -1
		|| add_ret(&count, put_n('0', values[2])) == -1
		|| add_ret(&count, put_str(dig, values[1])) == -1
		|| (f->dash && add_ret(&count, put_n(' ', values[3])) == -1))
		return (-1);
	return (count);
}

int	print_int(t_flag *f, int n)
{
	char			pre[2];
	char			dig[24];
	unsigned long	mag;

	pre[0] = '\0';
	pre[1] = '\0';
	if (n < 0)
		pre[0] = '-';
	else if (f->plus)
		pre[0] = '+';
	else if (f->space)
		pre[0] = ' ';
	mag = n;
	if (n < 0)
		mag = -mag;
	make_digits(f, mag, DEC, dig);
	return (print_num(f, pre, dig));
}

int	print_unsigned(t_flag *f, unsigned int n)
{
	char	dig[24];

	make_digits(f, n, DEC, dig);
	return (print_num(f, "", dig));
}

int	print_hex(t_flag *f, unsigned int n, int upper)
{
	char		dig[24];
	const char	*pre;
	const char	*set;

	pre = "";
	set = HEX_LOW;
	if (upper)
		set = HEX_UP;
	if (f->hash && n != 0)
	{
		pre = "0x";
		if (upper)
			pre = "0X";
	}
	make_digits(f, n, set, dig);
	return (print_num(f, pre, dig));
}
