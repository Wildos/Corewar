/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memccpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2016/11/07 14:28:26 by dcooray           #+#    #+#             */
/*   Updated: 2018/11/09 15:12:44 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memccpy(void *dst, const void *src, int c, size_t n)
{
	char			*s1;
	const char		*s2;
	unsigned char	i;
	size_t			j;

	s1 = (char *)dst;
	s2 = (const char *)src;
	i = (unsigned char)c;
	j = 0;
	while (j < n)
	{
		s1[j] = s2[j];
		if ((unsigned char)s2[j] == i)
			return (&(s1[j + 1]));
		j++;
	}
	return (NULL);
}
