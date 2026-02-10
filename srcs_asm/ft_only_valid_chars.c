/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_only_valid_chars.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/02 18:52:20 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/05 10:43:02 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

/*
** Return:
** 0 if found an invalid char
** 1 if is a valid label
*/

int		ft_only_valid_chars(char *str, char *valid_chars)
{
	int		i;
	int		j;

	i = 0;
	while (str[i])
	{
		j = 0;
		while (valid_chars[j] && valid_chars[j] != str[i])
			j++;
		if (valid_chars[j] == '\0')
			return (0);
		i++;
	}
	return (1);
}
