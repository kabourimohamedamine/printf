/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkabouri <mkabouri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 11:36:00 by mkabouri          #+#    #+#             */
/*   Updated: 2026/11/17 11:36:01 by mkabouri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

# define DEC "0123456789"
# define HEX_LOW "0123456789abcdef"
# define HEX_UP "0123456789ABCDEF"

typedef struct s_flag
{
	int		point;
	int		zero;
	int		dash;
	int		hash;
	int		space;
	int		plus;
	int		width;
	int		precision;
	char	spec;
}	t_flag;

int			ft_printf(const char *format, ...);
int			dispatch(t_flag *f, va_list *ap);
int			add_ret(int *count, int ret);

int			parser(const char *buffer, va_list *par);
int			all_flag(const char **buffer, va_list *par);
int			valid_specifier(char a);

void		init_flags(t_flag *a);
int			is_flag(char a);
void		flags(const char **buffer, t_flag *flag);
int			parse_num(const char **buffer);
void		count_precision(const char **buffer, t_flag *flag);

int			put_char(char c);
int			put_n(char c, int n);
int			put_str(const char *s, int len);
int			ft_strlen(const char *s);
int			fill_str(unsigned long n, unsigned long base,
				const char *set, char *buf);

int			put_padded(t_flag *f, const char *s, int len);
int			print_char(t_flag *f, int c);
int			print_str(t_flag *f, const char *s);
int			print_ptr(t_flag *f, void *p);

void		make_digits(t_flag *f, unsigned long n,
				const char *set, char *dig);
int			print_num(t_flag *f, const char *pre, const char *dig);
int			print_int(t_flag *f, int n);
int			print_unsigned(t_flag *f, unsigned int n);
int			print_hex(t_flag *f, unsigned int n, int upper);

#endif