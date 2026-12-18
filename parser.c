/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkabouri <mkabouri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 11:35:57 by mkabouri          #+#    #+#             */
/*   Updated: 2026/11/17 11:36:45 by mkabouri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	parser(const char *buffer, va_list *par)
{
	int	count;
	int	hold;

	count = 0;
	while (*buffer)
	{
		if (*buffer == '%' && buffer[1])
		{
			hold = all_flag(&buffer, par);
			if (hold == -1)
				return (-1);
			count += hold;
		}
		else
		{
			if (write(1, buffer, 1) == -1)
				return (-1);
			count++;
			buffer++;
		}
	}
	return (count);
}

int	all_flag(const char **buffer, va_list *par)
{
	t_flag	flag;

	(*buffer)++;
	init_flags(&flag);
	flags(buffer, &flag);
	flag.width = parse_num(buffer);
	count_precision(buffer, &flag);
	if (!valid_specifier(**buffer))
		return (-1);
	flag.spec = **buffer;
	(*buffer)++;
	return (dispatch(&flag, par));
}

int	valid_specifier(char a)
{
	return (a == 'd' || a == 'i' || a == 'c' || a == 's'
		|| a == 'u' || a == 'p' || a == 'X' || a == 'x' || a == '%');
}
