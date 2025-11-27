/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joperez- <joperez-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 10:41:24 by joperez-          #+#    #+#             */
/*   Updated: 2025/11/24 12:50:18 by joperez-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	compare(const char f, va_list vargs)
{
	int	count;

	count = 0;
	if (f == 'c')
		count += ft_putchar(va_arg(vargs, int));
	else if (f == 's')
		count += ft_putstr(va_arg(vargs, char *));
	else if (f == 'd' || f == 'i')
		count += ft_putnbr(va_arg(vargs, int));
	else if (f == 'u')
		count += ft_putunbr(va_arg(vargs, unsigned int));
	else if (f == 'x')
		count += ft_puthex(va_arg(vargs, unsigned int), 0);
	else if (f == 'X')
		count += ft_puthex(va_arg(vargs, unsigned int), 1);
	else if (f == 'p')
		count += ft_putptr(va_arg(vargs, void *));
	else if (f == '%')
		count += ft_putchar('%');
	return (count);
}

int	ft_printf(const char *f, ...)
{
	va_list	vargs;
	int		count;
	int		i;

	va_start(vargs, f);
	count = 0;
	i = 0;
	while (f[i])
	{
		if (f[i] != '%')
		{
			write(1, &f[i], 1);
			count++;
		}
		else if (f[i + 1] != '\0')
		{
			count += compare(f[i + 1], vargs);
			i++;
		}
		i++;
	}
	va_end(vargs);
	return (count);
}
