/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_flag.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkabouri <mkabouri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 11:35:55 by mkabouri          #+#    #+#             */
/*   Updated: 2026/11/17 11:36:53 by mkabouri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	init_flags(t_flag *a)
{
	a->point = 0;
	a->zero = 0;
	a->dash = 0;
	a->hash = 0;
	a->space = 0;
	a->plus = 0;
	a->width = 0;
	a->precision = -1;
}

int	is_flag(char a)
{
	return (a == '-' || a == '+' || a == ' ' || a == '0' || a == '#');
}

void	flags(const char **buffer, t_flag *flag)
{
	while (is_flag(**buffer))
	{
		if (**buffer == '+')
			flag->plus = 1;
		else if (**buffer == '-')
			flag->dash = 1;
		else if (**buffer == ' ')
			flag->space = 1;
		else if (**buffer == '0')
			flag->zero = 1;
		else if (**buffer == '#')
			flag->hash = 1;
		(*buffer)++;
	}
}

int	parse_num(const char **buffer)
{
	int	ret;

	ret = 0;
	while (**buffer >= '0' && **buffer <= '9')
	{
		ret = ret * 10 + (**buffer - '0');
		(*buffer)++;
	}
	return (ret);
}

void	count_precision(const char **buffer, t_flag *flag)
{
	if (**buffer == '.')
	{
		flag->point = 1;
		(*buffer)++;
		flag->precision = parse_num(buffer);
	}
}
