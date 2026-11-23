/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbiais-l <tbiais-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 11:44:25 by tbiais-l          #+#    #+#             */
/*   Updated: 2026/11/12 17:31:52 by tbiais-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	put_choose(char str, va_list args)
{
	if (str == '%')
		return (ft_putchar('%'));
	else if (str == 'c')
		return (ft_putchar(va_arg(args, int)));
	else if (str == 's')
		return (ft_putstr(va_arg(args, char *)));
	else if (str == 'd' || str == 'i')
		return (ft_putnbr(va_arg(args, int)));
	else if (str == 'u')
		return (ft_putnbr(va_arg(args, unsigned int)));
	else if (str == 'x' || str == 'X')
		return (ft_puthex(va_arg(args, unsigned int), str));
	else if (str == 'p')
		return (ft_putptr(va_arg(args, void *)));
	return (-1);
}

int	ft_printf(const char *str, ...)
{
	va_list	args;
	int		len;
	int		tmp;

	if (!str)
		return (-1);
	len = 0;
	tmp = 0;
	va_start(args, str);
	while (*str)
	{
		if (*str == '%')
			tmp = put_choose(*(++str), args);
		else
			tmp = ft_putchar(*(str));
		if (tmp == -1)
			return (va_end(args), -1);
		len += tmp;
		str++;
	}
	return (va_end(args), len);
}
