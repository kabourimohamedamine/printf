/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_put.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkabouri <mkabouri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 11:35:50 by mkabouri          #+#    #+#             */
/*   Updated: 2026/11/20 10:52:30 by mkabouri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	put_char(char c)
{
	return (write(1, &c, 1));
}

int	put_n(char c, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		if (put_char(c) == -1)
			return (-1);
		i++;
	}
	return (i);
}

int	put_str(const char *s, int len)
{
	int	i;

	i = 0;
	if (len <= 0)
		return (0);
	if (!s[0])
		return (write(1, "", 1));
	while (s[i] && i < len)
	{
		if (write(1, &s[i], 1) == -1)
			return (-1);
		i++;
	}
	return (len);
}

int	ft_strlen(const char *s)
{
	int	len;

	len = 0;
	while (s[len])
		len++;
	return (len);
}

int	fill_str(unsigned long n, unsigned long base,
		const char *set, char *buf)
{
	int	len;

	len = 0;
	if (n >= base)
		len = fill_str(n / base, base, set, buf);
	buf[len] = set[n % base];
	return (len + 1);
}
