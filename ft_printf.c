/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbiais-l <tbiais-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 11:44:25 by tbiais-l          #+#    #+#             */
/*   Updated: 2026/11/26 16:51:04 by tbiais-l         ###   ########.fr       */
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

// int	main(void)
// {
// 	int	x = 42;

// 	// 	// a = ft_printf("ft : [%c%c]\n", 'a', 'b');
// 	// 	// b = printf("std: [%c%c]\n", 'a', 'b');
// 	// 	// printf("%s (%d / %d)\n\n", a == b ? "OK" : "KO", a, b);
// 	// 	// a = ft_printf("ft : [%s|%s]\n", "hello", "");
// 	// 	// b = printf("std: [%s|%s]\n", "hello", "");
// 	// 	// printf("%s (%d / %d)\n\n", a == b ? "OK" : "KO", a, b);
// 	// 	// a = ft_printf("ft : [%s]\n", (char *)NULL);
// 	// 	// b = printf("std: [%s]\n", (char *)NULL);
// 	// 	// printf("%s (%d / %d)\n\n", a == b ? "OK" : "KO", a, b);
// 	ft_printf("%p\n", &x);
// 	printf("%p\n", &x);
// 	// 	// a = ft_printf("ft : [%d|%d|%d|%i]\n", 0, INT_MAX, INT_MIN, -42);
// 	// 	// b = printf("std: [%d|%d|%d|%i]\n", 0, INT_MAX, INT_MIN, -42);
// 	// 	// printf("%s (%d / %d)\n\n", a == b ? "OK" : "KO", a, b);
// 	// 	// a = ft_printf("ft : [%u|%u]\n", 0u, UINT_MAX);
// 	// 	// b = printf("std: [%u|%u]\n", 0u, UINT_MAX);
// 	// 	// printf("%s (%d / %d)\n\n", a == b ? "OK" : "KO", a, b);
// 	// 	// a = ft_printf("ft : [%x|%X|%x]\n", 0, 255, UINT_MAX);
// 	// 	// b = printf("std: [%x|%X|%x]\n", 0, 255, UINT_MAX);
// 	// 	// printf("%s (%d / %d)\n\n", a == b ? "OK" : "KO", a, b);
// 	// 	// a = ft_printf("ft : [100%%]\n");
// 	// 	// b = printf("std: [100%%]\n");
// 	// 	// printf("%s (%d / %d)\n\n", a == b ? "OK" : "KO", a, b);
// 	// 	// printf("%d\n", printf(NULL));
// 	// 	// printf("%d\n", ft_printf(NULL));
// 	// 	// ft_printf("Hi %s, %d%%\n", "Bob", 7);
// 	// 	// printf("Hi %s, %d%%\n", "Bob", 7);
// 	return (0);
// }
