/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   allput.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbiais-l <tbiais-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 12:20:37 by tbiais-l          #+#    #+#             */
/*   Updated: 2026/11/26 16:46:18 by tbiais-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putchar(char str)
{
	return (write(1, &str, 1));
}

int	ft_putstr(char *str)
{
	int	i;

	if (!str)
	{
		if (write(1, "(null)", 6) == -1)
			return (-1);
		return (6);
	}
	i = 0;
	while (*str)
	{
		if (write(1, str, 1) == -1)
			return (-1);
		i++;
		str++;
	}
	return (i);
}

int	ft_putnbr(long n)
{
	int		len;
	int		tmp;
	long	nb;

	len = 0;
	if (n < 0)
	{
		if (write(1, "-", 1) == -1)
			return (-1);
		len += 1;
		n = -n;
	}
	nb = n % 10 + '0';
	if (n >= 10)
	{
		tmp = ft_putnbr(n / 10);
		if (tmp == -1)
			return (-1);
		len += tmp;
	}
	if (write(1, &nb, 1) == -1)
		return (-1);
	len += 1;
	return (len);
}

int	ft_puthex(unsigned long int nb, char c)
{
	int		i;
	int		len;
	int		tmp;
	char	*stock;

	i = 0;
	len = 0;
	if (c == 'x')
		stock = "0123456789abcdef";
	else
		stock = "0123456789ABCDEF";
	if (nb >= 16)
	{
		tmp = ft_puthex(nb / 16, c);
		if (tmp == -1)
			return (-1);
		len += tmp;
	}
	i = nb % 16;
	if (write(1, &stock[i], 1) == -1)
		return (-1);
	len += 1;
	return (len);
}

int	ft_putptr(void *ptr)
{
	int	len;
	int	tmp;

	len = 0;
	tmp = 0;
	if (!ptr)
		return (write(1, "(nil)", 5));
	if (ft_putstr("0x") == -1)
		return (-1);
	len += 2;
	tmp = ft_puthex((unsigned long) ptr, 'x');
	if (tmp == -1)
		return (-1);
	len += tmp;
	return (len);
}

#include <stdio.h>

// int	main(void)
// {
// 	int	c = ft_putchar('\t');

// 	ft_printf("\n");
// 	int	di = ft_putnbr(-3456789L);

// 	ft_printf("\n");
// 	int	s = ft_putstr("qwertyu");

// 	ft_printf("\n");
// 	int	h = ft_puthex(23456789U, 'X');

// 	ft_printf("\n");
// 	int	p = ft_putptr("Test");

// 	ft_printf("\n\nchr_len : %d - $c", c);
// 	ft_printf("\nnbr_len : %d - $d", di);
// 	ft_printf("\nstr_len : %d - $s", s);
// 	ft_printf("\nhex_len : %d - $h", h);
// 	ft_printf("\nptr_len : %d - $p", p);
// 	ft_printf("\n");
// 	return (0);
// }
