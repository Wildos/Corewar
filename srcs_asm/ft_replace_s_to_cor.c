/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_replace_s_to_cor.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/11/05 10:47:50 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/05 10:48:26 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

char		*ft_replace_s_to_cor(char *str, char *s)
{
	int		i;
	int		j;
	int		len;
	char	*res;

	len = 0;
	i = 0;
	j = 0;
	while (str[len])
		len++;
	if (!(res = (char*)malloc(sizeof(char) * len + 5)))
		return (NULL);
	while (i < len - 2)
	{
		res[i] = str[i];
		i++;
	}
	while (s[j])
	{
		res[i] = s[j];
		i++;
		j++;
	}
	res[i] = '\0';
	return (res);
}
