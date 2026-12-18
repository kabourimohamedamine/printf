/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkabouri <mkabouri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 11:35:45 by mkabouri          #+#    #+#             */
/*   Updated: 2026/11/18 15:12:50 by mkabouri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	int		ret;

	if (!format)
		return (-1);
	va_start(ap, format);
	ret = parser(format, &ap);
	va_end(ap);
	return (ret);
}

int	dispatch(t_flag *f, va_list *ap)
{
	if (f->spec == 'c')
		return (print_char(f, va_arg(*ap, int)));
	if (f->spec == 's')
		return (print_str(f, va_arg(*ap, char *)));
	if (f->spec == 'p')
		return (print_ptr(f, va_arg(*ap, void *)));
	if (f->spec == 'd' || f->spec == 'i')
		return (print_int(f, va_arg(*ap, int)));
	if (f->spec == 'u')
		return (print_unsigned(f, va_arg(*ap, unsigned int)));
	if (f->spec == 'x')
		return (print_hex(f, va_arg(*ap, unsigned int), 0));
	if (f->spec == 'X')
		return (print_hex(f, va_arg(*ap, unsigned int), 1));
	if (f->spec == '%')
		return (put_padded(f, "%", 1));
	return (-1);
}

int	add_ret(int *count, int ret)
{
	if (ret == -1)
		return (-1);
	*count += ret;
	return (0);
}
