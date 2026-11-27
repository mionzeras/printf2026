/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcampos <gcampos@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 15:10:18 by gcampos           #+#    #+#             */
/*   Updated: 2026/11/27 17:49:25 by gcampos          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <limits.h>
# include <unistd.h>

int	ft_printf(const char *str, ...);
int	ft_print_args(va_list *args, const char type);
int	ft_strlen(char *str);
int	ft_pfputchar(int c);
int	ft_pfputstr(char *str);
int	ft_pfputnbr(int n);
int	ft_pfputbase(unsigned long n, char *base);
int	ft_putptr(unsigned long ptr);

#endif