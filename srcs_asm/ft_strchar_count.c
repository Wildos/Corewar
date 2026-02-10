/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchar_count.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/11/05 11:54:22 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/05 11:56:01 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

int		ft_strchar_count(char *str, char c)
{
	int		ret;
	char	*s;

	s = str;
	ret = 0;
	if (*str == '\0')
		return (0);
	while (*s)
	{
		if (*s == c)
			ret++;
		s++;
	}
	ret++;
	return (ret);
}
