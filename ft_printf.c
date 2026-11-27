/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcampos <gcampos@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 15:15:08 by gcampos           #+#    #+#             */
/*   Updated: 2026/11/27 17:51:50 by gcampos          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include <stdio.h>

int	ft_print_args(va_list *args, const char type)
{
	int	len;

	len = 0;
	if (type == 'c')
		len += ft_pfputchar(va_arg(*args, int));
	else if (type == 's')
		len += ft_pfputstr(va_arg(*args, char *));
	else if (type == 'p')
		len += ft_putptr(va_arg(*args, unsigned long));
	else if (type == 'd' || type == 'i')
		len += ft_pfputnbr(va_arg(*args, int));
	else if (type == 'u')
		len += ft_pfputbase(va_arg(*args, unsigned int), "0123456789");
	else if (type == 'x')
		len += ft_pfputbase(va_arg(*args, unsigned int), "0123456789abcdef");
	else if (type == 'X')
		len += ft_pfputbase(va_arg(*args, unsigned int), "0123456789ABCDEF");
	else if (type == '%')
		len += ft_pfputchar('%');
	return (len);
}

int	ft_printf(const char *str, ...)
{
	va_list	args;
	int		i;
	int		len;

	va_start(args, str);
	i = 0;
	len = 0;
	while (str[i])
	{
		if (str[i] == '%')
		{
			if (!str[i + 1])
			{
				va_end(args);
				return (-1);
			}
			i++;
			len += ft_print_args(&args, str[i]);
		}
		else
			len += ft_pfputchar(str[i]);
		i++;
	}
	va_end(args);
	return (len);
}

int	main()
{
	int x;
	printf("%p\n", &x);
	ft_printf("%p\n", &x);
	printf("%p\n", NULL);
	ft_printf("%p\n", NULL);
}