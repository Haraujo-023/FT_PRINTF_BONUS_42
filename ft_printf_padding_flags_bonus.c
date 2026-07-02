/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_padding_flags_bonus.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haraujo- <haraujo-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/29 12:01:26 by haraujo-          #+#    #+#             */
/*   Updated: 2026/06/28 14:41:31 by haraujo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	print_signs(int is_neg, t_flags flags, char spec, unsigned long num)
{
	int	count;

	count = 0;
	if (is_neg)
		count += ft_print_char('-');
	else if (flags.plus)
		count += ft_print_char('+');
	else if (flags.space && (spec == 'd' || spec == 'i'))
		count += ft_print_char(' ');
	if (flags.cardinal && num != 0)
	{
		if (spec == 'x')
			count += ft_print_str("0x");
		if (spec == 'X')
			count += ft_print_str("0X");
	}
	return (count);
}

int	calc_total_len(unsigned long num, t_flags flags, char spec, int is_neg)
{
	int	digits;
	int	zeros;
	int	base;
	int	base_len;
	int	prefix;

	base = 10;
	if (spec == 'x' || spec == 'X')
		base = 16;
	base_len = ft_nbr_base_len(num, base);
	if (num == 0 && flags.dot == 1 && flags.precision == 0)
		base_len = 0;
	digits = base_len;
	zeros = 0;
	if (flags.dot == 1 && flags.precision > base_len)
		zeros = flags.precision - base_len;
	prefix = (is_neg || flags.plus || flags.space);
	if (flags.cardinal == 1 && (spec == 'x' || spec == 'X') && num != 0)
		prefix += 2;
	return (digits + zeros + prefix);
}

int	handle_numeric_padding(unsigned long num, t_flags flags
						, char spec, int is_neg)
{
	int	count;
	int	total_len;
	int	base_len;
	int	skip;

	count = 0;
	base_len = ft_nbr_base_len(num, 10);
	if (spec == 'x' || spec == 'X')
		base_len = ft_nbr_base_len(num, 16);
	skip = (num == 0 && flags.dot && flags.precision == 0);
	if (skip)
	{
		if (!flags.minus && flags.width > 0)
			count += ft_print_padding(flags.width, ' ');
		return (count);
	}
	total_len = calc_total_len(num, flags, spec, is_neg);
	if (!flags.minus && flags.width > total_len)
		count += ft_print_padding(flags.width - total_len, ' ');
	if (flags.dot && flags.precision > base_len)
		count += ft_print_padding(flags.precision - base_len, '0');
	count += print_signs(is_neg, flags, spec, num);
	return (count);
}

int	print_spec_int(char spec, va_list args, t_flags flags)
{
	int				count;
	long			num;
	unsigned int	u_num;
	unsigned long	value;
	int				neg;

	count = 0;
	if (spec == 'd' || spec == 'i')
	{
		num = va_arg(args, int);
		neg = (num < 0);
		count += handle_numeric_padding((unsigned long)
				(-num * neg + num * !neg), flags, spec, neg);
		value = (unsigned long)(-num * neg + num * !neg);
		if (!(num == 0 && flags.dot && flags.precision == 0))
			count += ft_putnbr_base(value, spec);
	}
	else
	{
		u_num = va_arg(args, unsigned int);
		count += handle_numeric_padding(u_num, flags, spec, 0);
		if (!(u_num == 0 && flags.dot && flags.precision == 0))
			count += ft_putnbr_base(u_num, spec);
	}
	return (count);
}

int	print_spec_str(va_list args, t_flags flags)
{
	int		count;
	char	*str;
	int		len;
	int		i;

	count = 0;
	str = va_arg(args, char *);
	if (!str)
		str = "(null)";
	len = 0;
	while (str[len])
		len++;
	if (flags.dot == 1 && flags.precision < len)
		len = flags.precision;
	if (flags.minus == 0 && flags.width > len)
		count += ft_print_padding(flags.width - len, ' ');
	i = 0;
	while (i < len)
		count += ft_print_char(str[i++]);
	if (flags.minus == 1 && flags.width > len)
		count += ft_print_padding(flags.width - len, ' ');
	return (count);
}
