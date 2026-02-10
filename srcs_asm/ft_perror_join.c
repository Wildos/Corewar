/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_perror_join.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/09/12 19:35:32 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/05 10:46:02 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include "libft.h"

void		ft_perror_join(char *str, char *var, char *str2)
{
	char		*final;

	if (str == NULL || var == NULL)
		return ;
	final = ft_strjoin(str, var);
	if (final == NULL || str2 == NULL)
		return ;
	final = ft_strjoin(final, str2);
	if (final == NULL)
		return ;
	perror(final);
	free(final);
}
