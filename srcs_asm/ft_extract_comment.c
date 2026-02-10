/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_extract_comment.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/02 11:05:19 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/05 11:05:06 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

/*
** Renvoi la ligne sans l'eventuel commentaire (garde le label si present)
** Renvoi NULL si erreur au niveau d'un malloc
*/

char		*ft_extract_comment(char *str)
{
	char	*tmp;
	char	*res;

	tmp = ft_strchr(str, COMMENT_CHAR);
	if (tmp == NULL)
		return (str);
	res = ft_strsub(str, 0, (tmp - str));
	tmp = res;
	if (*res == '\0')
		res = ft_strdup("");
	else
		res = ft_strtrim(res);
	free(str);
	free(tmp);
	return (res);
}
