/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_add_to_tab.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/24 14:13:10 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/05 11:05:31 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

void	ft_add_to_tab(long nb, char *tab, int size)
{
	int		i;
	long	nbu;

	nbu = (long)nb;
	i = 0;
	while (i < size)
	{
		tab[i] = (char)((nbu >> (8 * (size - i - 1))) & 255);
		i++;
	}
	tab[size] = '\0';
}
