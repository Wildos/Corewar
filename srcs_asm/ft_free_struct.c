/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_free_struct.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/11/05 11:03:36 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/05 11:03:47 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

static void	ft_free_label(t_list *start)
{
	t_list	*tl;
	t_list	*tl_o;
	t_label	*tlab;

	tl = start;
	while (tl != NULL)
	{
		tlab = (t_label*)(tl->content);
		if (tlab != NULL)
		{
			free(tlab->name);
			free(tlab);
		}
		tl_o = tl;
		tl = tl->next;
		free(tl_o);
	}
}

void		ft_free_struct(t_prgm *prgm)
{
	t_list	*tl;
	t_list	*tl_o;
	t_instr	*ti;

	tl = prgm->inst_start;
	while (tl != NULL)
	{
		ti = (t_instr*)(tl->content);
		if (ti != NULL)
		{
			free(ti->str);
			free(ti->fst_arg);
			free(ti->scnd_arg);
			free(ti->thrd_arg);
			free(ti);
		}
		tl_o = tl;
		tl = tl->next;
		free(tl_o);
	}
	ft_free_label(prgm->label_start);
}
