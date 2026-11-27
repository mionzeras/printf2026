/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_put_utils2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcampos <gcampos@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:45:54 by gcampos           #+#    #+#             */
/*   Updated: 2026/11/27 18:07:26 by gcampos          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_pfputbase(unsigned long n, char *base)
{
	int				i;
	unsigned long	b;

	i = 0;
	b = (unsigned long)ft_strlen(base);
	if (n >= b)
		i += ft_pfputbase(n / b, base);
	i += ft_pfputchar(base[n % b]);
	return (i);
}

int	ft_pfputptr(unsigned long ptr)
{
	int	i;

	i = 0;
	if (!ptr)
		return (ft_pfputstr("(nil)"));
	i += ft_pfputstr("0x");
	i += ft_pfputbase(ptr, "0123456789abcdef");
	return (i);
}
