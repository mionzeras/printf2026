/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_put_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcampos <gcampos@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:06:19 by gcampos           #+#    #+#             */
/*   Updated: 2026/11/27 17:41:47 by gcampos          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	ft_pfputchar(int n)
{
	char	c;

	c = n;
	write(1, &c, 1);
	return (1);
}

int	ft_pfputstr(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (ft_pfputstr("(null)"));
	while (str[i])
	{
		ft_pfputchar(str[i]);
		i++;
	}
	return (i);
}

int	ft_pfputnbr(int n)
{
	long	nb;
	int		i;

	nb = n;
	i = 0;
	if (nb < 0)
	{
		i += ft_pfputchar('-');
		nb *= -1;
	}
	if (nb >= 10)
		i += ft_pfputnbr(nb / 10);
	i += ft_pfputchar((nb % 10) + '0');
	return (i);
}
