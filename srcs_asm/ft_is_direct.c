/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_is_direct.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/05 14:54:53 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/05 10:45:24 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

int		ft_is_direct(char *arg)
{
	if (arg[0] == DIRECT_CHAR)
	{
		if (ft_is_number(&arg[1]))
			return (1);
		else if (arg[1] == LABEL_CHAR)
		{
			if (ft_only_valid_chars((arg + 2), LABEL_CHARS))
				return (1);
			else
				return (0);
		}
	}
	return (0);
}
