/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_text.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkabouri <mkabouri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 11:35:52 by mkabouri          #+#    #+#             */
/*   Updated: 2026/11/18 15:55:23 by mkabouri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	put_padded(t_flag *f, const char *s, int len)
{
	int	pad;
	int	count;

	pad = f->width - len;
	count = 0;
	if (!f->dash && add_ret(&count, put_n(' ', pad)) == -1)
		return (-1);
	if (add_ret(&count, put_str(s, len)) == -1)
		return (-1);
	if (f->dash && add_ret(&count, put_n(' ', pad)) == -1)
		return (-1);
	return (count);
}

int	print_char(t_flag *f, int c)
{
	char	s[2];

	s[0] = (char)c;
	s[1] = '\0';
	return (put_padded(f, s, 1));
}

int	print_str(t_flag *f, const char *s)
{
	int	len;

	if (!s && (f->precision >= 6 || f->point == 0))
		s = "(null)";
	else if (!s)
		s = "";
	len = ft_strlen(s);
	if (f->precision >= 0 && len > f->precision)
		len = f->precision;
	return (put_padded(f, s, len));
}

int	print_ptr(t_flag *f, void *p)
{
	char	dig[24];

	if (!p)
		return (put_padded(f, "(nil)", 5));
	make_digits(f, (unsigned long)p, HEX_LOW, dig);
	return (print_num(f, "0x", dig));
}
