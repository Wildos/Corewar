/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_is_indirect.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/05 15:21:16 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/05 10:58:25 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

int		ft_is_indirect(char *arg)
{
	if (ft_is_number(&arg[0]))
		return (1);
	else if (arg[0] == LABEL_CHAR)
	{
		if (ft_only_valid_chars((arg + 1), LABEL_CHARS))
			return (1);
		else
			return (0);
	}
	return (0);
}
