/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_handle_label_args.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/03 16:32:27 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/05 11:00:42 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

/*
** For every arguments that is NULL instead of a tab : handle the verification
** and addition of the arguments
** Return 0 if an error occur
*/

int			ft_handle_label_args(t_prgm *prgm)
{
	t_list		*tl;
	t_instr		*instr;

	tl = prgm->inst_start;
	while (tl)
	{
		if (tl->content != NULL)
		{
			instr = (t_instr *)tl->content;
			if (instr == NULL)
			{
				ft_printf("#KC\n");
				return (0);
			}
			if (ft_strchr(instr->str, LABEL_CHAR) != NULL)
			{
				if (!ft_add_label_args(instr, prgm))
					return (0);
			}
		}
		else
			return (0);
		tl = tl->next;
	}
	return (1);
}
