/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_base.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haraujo- <haraujo-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/26 11:59:59 by haraujo-          #+#    #+#             */
/*   Updated: 2026/05/31 17:51:33 by haraujo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putnbr_base(unsigned long nbr, char spec)
{
	int		count;
	char	*base;
	int		base_len;

	base = "0123456789";
	base_len = 10;
	if (spec == 'x')
		base = "0123456789abcdef";
	if (spec == 'X')
		base = "0123456789ABCDEF";
	if (spec == 'x' || spec == 'X')
		base_len = 16;
	count = 0;
	if (nbr >= (unsigned long)base_len)
		count += ft_putnbr_base(nbr / base_len, spec);
	count += write(1, &base[nbr % base_len], 1);
	return (count);
}
