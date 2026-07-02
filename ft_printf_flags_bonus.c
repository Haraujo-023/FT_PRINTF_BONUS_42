/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_flags_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haraujo- <haraujo-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/26 14:00:34 by haraujo-          #+#    #+#             */
/*   Updated: 2026/05/31 18:33:14 by haraujo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	is_flag(char c)
{
	return (c == '-' || c == '0' || c == '#' || c == ' ' || c == '+');
}

static void	get_num(const char **format, int *value)
{
	while (**format >= '0' && **format <= '9')
	{
		*value = (*value * 10) + (**format - '0');
		(*format)++;
	}
}

void	ft_parse_flags(const char **format, t_flags *flags)
{
	while (is_flag(**format))
	{
		if (**format == '-')
			flags->minus = 1;
		else if (**format == '0')
			flags->zero = 1;
		else if (**format == '#')
			flags->cardinal = 1;
		else if (**format == ' ')
			flags->space = 1;
		else if (**format == '+')
			flags->plus = 1;
		(*format)++;
	}
	get_num(format, &flags->width);
	if (**format == '.')
	{
		flags->dot = 1;
		(*format)++;
		get_num(format, &flags->precision);
	}
}

int	ft_print_padding(int total_spaces, char c)
{
	int	count;

	count = 0;
	while (total_spaces > 0)
	{
		write(1, &c, 1);
		count++;
		total_spaces--;
	}
	return (count);
}

int	ft_nbr_base_len(unsigned long nbr, int base)
{
	int	len;

	len = 0;
	if (nbr == 0)
		return (1);
	while (nbr > 0)
	{
		len++;
		nbr /= base;
	}
	return (len);
}
