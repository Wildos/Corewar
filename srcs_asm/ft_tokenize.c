/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tokenize.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/09/12 18:47:40 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/14 14:36:21 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

int		ft_tokenize(int fd, t_prgm *prgm)
{
	char	*instr;

	if (!(ft_get_name_n_comment(fd, prgm)))
		return (0);
	while (get_next_line(fd, &instr))
	{
		if (*instr != '\0')
		{
			instr = ft_extract_comment(instr);
			if (instr != NULL && *instr != '\0')
			{
				if (!(instr = ft_extract_label(instr, prgm)))
					return (0);
				if (*instr != '\0' && !ft_handle_instr(instr, prgm))
				{
					free(instr);
					return (0);
				}
			}
		}
		free(instr);
	}
	if (prgm->inst_start == NULL)
		return (0);
	return (1);
}
