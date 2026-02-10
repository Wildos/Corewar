/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_contain_label.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/09/28 18:44:26 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/05 11:05:14 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

/*
** Return:
** 0 if no label
** 1 if a valid label
** 2 if an invalid label (unauthorized character)
*/

int			ft_contain_label(char *str)
{
	char	*tmp;
	int		res;

	res = 0;
	tmp = ft_strchr(str, LABEL_CHAR);
	if (tmp == NULL)
		return (0);
	if (!(tmp = ft_strsub(str, 0, (tmp - str))))
		return (0);
	res = 1;
	if (!ft_only_valid_chars(tmp, LABEL_CHARS))
		res = 2;
	free(tmp);
	return (res);
}
