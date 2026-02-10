/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_is_number.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zakboudi <zakboudi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/11 10:19:48 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/09 15:25:11 by zakboudi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int			ft_is_all_digit(char *str)
{
	int		i;

	i = 0;
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

int			ft_is_number(char *str)
{
	int		i;
	int		neg;
	long	res;

	i = 0;
	res = 0;
	neg = 1;
	if (str[i] == '-')
		neg = -1;
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (!ft_is_all_digit(&(str[i])))
		return (0);
	while (str[i] >= '0' && str[i] <= '9' && str[i] != '\0')
	{
		if ((neg == 1 && res >= 214748364 && str[i] > '7')
		|| (neg == -1 && res >= 214748364 && str[i] > '8')
				|| (res >= 1000000000))
			return (0);
		res *= 10;
		res += str[i] - '0';
		i++;
	}
	return (1);
}
