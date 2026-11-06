#ifndef UTILS_H
# define UTILS_H

# include <stdarg.h>
# include <stdio.h>
# include <unistd.h>

int     specifier_counter();
int     ft_counter(const char *c, va_list par);
int		ft_printf(const char *str, ...);
void	hash(const char **c, va_list *par);
void	ft_putnbr(int n);
void	ft_putstr(char const *s);
void	ft_putchar(char c);
void	ft_putnbr_u(unsigned int n);
void	ft_hex(unsigned int n);
void	ft_print_memory(unsigned long n);
void	adress(void *nb);
void	ft_hex_up(unsigned int n);
void	ft_pointer(void *n);
void	choice(char str, va_list *par);
void	flags(const char **c, va_list *par);
void	minus(const char **c, va_list *par);
int		ft_atoi(const char **c);
int		ft_ult_len(char c, va_list par);
int		ft_len(const char *a);
int		ft_len_unum(unsigned int a);
int		ft_len_num(int a);
int		ft_len_hex(int a);
void	zeros(const char **c, va_list *par);
void	points(const char **c, va_list *par);
void	plus(const char **c, va_list *par);
void	space(const char **c, va_list *par);
int ft_atoi_space(const char **c);
#endif
