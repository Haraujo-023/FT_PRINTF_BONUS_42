/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haraujo- <haraujo-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/26 10:54:16 by haraujo-          #+#    #+#             */
/*   Updated: 2026/05/29 14:55:47 by haraujo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	print_format(char specifier, va_list args)
{
	int	count;

	count = 0;
	if (specifier == 'c')
		count += ft_print_char(va_arg(args, int));
	else if (specifier == 's')
		count += ft_print_str(va_arg(args, char *));
	else if (specifier == 'd')
		count += ft_print_digit(va_arg(args, int));
	else if (specifier == 'i')
		count += ft_print_digit(va_arg(args, int));
	else if (specifier == 'u')
		count += ft_putnbr_base(va_arg(args, unsigned int), specifier);
	else if (specifier == 'x')
		count += ft_putnbr_base(va_arg(args, unsigned int), specifier);
	else if (specifier == 'X')
		count += ft_putnbr_base(va_arg(args, unsigned int), specifier);
	else if (specifier == 'p')
		count += ft_print_ptr((unsigned long)va_arg(args, void *));
	else if (specifier == '%')
		count += ft_print_char('%');
	return (count);
}

int	ft_printf(const char *format, ...)
{
	int		count;
	va_list	args;

	if (!format)
		return (-1);
	va_start(args, format);
	count = 0;
	while (*format)
	{
		if (*format == '%')
		{
			format++;
			if (*format == '\0')
				break ;
			count += print_format(*format, args);
		}
		else
			count += write(1, format, 1);
		format++;
	}
	va_end(args);
	return (count);
}
