/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haraujo- <haraujo-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/26 13:48:28 by haraujo-          #+#    #+#             */
/*   Updated: 2026/05/31 18:34:59 by haraujo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_BONUS_H
# define FT_PRINTF_BONUS_H

# include <unistd.h>
# include <stdlib.h>
# include <stdarg.h>

typedef struct s_flags
{
	int	minus;
	int	zero;
	int	dot;
	int	width;
	int	precision;
	int	cardinal;
	int	space;
	int	plus;
}	t_flags;

int		ft_printf(const char *format, ...);
int		ft_print_char(int c);
int		ft_print_str(char *str);
int		ft_print_digit(long nbr);
int		ft_putnbr_base(unsigned long nbr, char specifier);
int		ft_print_ptr(unsigned long ptr);
int		calc_total_len(unsigned long num, t_flags flags, char spec, int is_neg);
int		handle_numeric_padding(unsigned long num, t_flags flags,
			char spec, int is_neg);
int		print_spec_int(char spec, va_list args, t_flags flags);
int		print_spec_str(va_list args, t_flags flags);
void	ft_parse_flags(const char **format, t_flags *flags);
int		ft_print_padding(int total_spaces, char c);
int		ft_nbr_base_len(unsigned long nbr, int base);

#endif
