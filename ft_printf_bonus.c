/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haraujo- <haraujo-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/26 13:47:33 by haraujo-          #+#    #+#             */
/*   Updated: 2026/06/28 13:17:42 by haraujo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static t_flags	ft_init_flags(void)
{
	t_flags	flags;

	flags.minus = 0;
	flags.zero = 0;
	flags.dot = 0;
	flags.width = 0;
	flags.precision = 0;
	flags.cardinal = 0;
	flags.space = 0;
	flags.plus = 0;
	return (flags);
}

static int	ft_ptr_len(unsigned long ptr)
{
	if (ptr == 0)
		return (5);
	return (2 + ft_nbr_base_len(ptr, 16));
}

static int	print_spec_char(char spec, va_list args, t_flags flags)
{
	int		count;
	char	c;

	count = 0;
	if (spec == 'c')
		c = (char)va_arg(args, int);
	else
		c = '%';
	if (flags.minus == 0 && flags.width > 1)
		count += ft_print_padding(flags.width - 1, ' ');
	count += ft_print_char(c);
	return (count);
}

static int	print_format(char specifier, va_list args, t_flags flags)
{
	int				count;
	unsigned long	ptr;
	int				ptr_len;

	count = 0;
	if (specifier == 'd' || specifier == 'i' || specifier == 'u'
		|| specifier == 'x' || specifier == 'X')
		count += print_spec_int(specifier, args, flags);
	else if (specifier == 's')
		count += print_spec_str(args, flags);
	else if (specifier == 'c' || specifier == '%')
		count += print_spec_char(specifier, args, flags);
	else if (specifier == 'p')
	{
		ptr = (unsigned long)va_arg(args, void *);
		ptr_len = ft_ptr_len(ptr);
		if (flags.minus == 0 && flags.width > ptr_len)
			count += ft_print_padding(flags.width - ptr_len, ' ');
		count += ft_print_ptr(ptr);
	}
	if (flags.minus == 1 && flags.width > count)
		count += ft_print_padding(flags.width - count, ' ');
	return (count);
}

int	ft_printf(const char *format, ...)
{
	int		count;
	va_list	args;
	t_flags	flags;

	if (!format)
		return (-1);
	va_start(args, format);
	count = 0;
	while (*format)
	{
		if (*format == '%' && *(format + 1) != '\0')
		{
			format++;
			flags = ft_init_flags();
			ft_parse_flags(&format, &flags);
			count += print_format(*format, args, flags);
			format++;
		}
		else if (*format != '%')
			count += write(1, format++, 1);
		else
			format++;
	}
	va_end(args);
	return (count);
}
