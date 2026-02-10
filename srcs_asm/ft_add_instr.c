/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_add_instr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zakboudi <zakboudi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/02 12:11:30 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/09 15:26:02 by zakboudi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

static int	ft_add_instr_to_prgm(t_instr *instr, t_prgm *prgm)
{
	t_list	*tl;
	t_list	*tmp;

	if (!(tl = (t_list*)malloc(sizeof(t_list))))
		return (0);
	tl->content = instr;
	tl->next = NULL;
	if (prgm->inst_start == NULL)
		prgm->inst_start = tl;
	else
	{
		tmp = prgm->inst_start;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = tl;
	}
	return (1);
}

static int	ft_get_instr_size(t_instr *instr)
{
	int		res;
	int		code;
	int		i;

	res = 1;
	i = 2;
	while (i >= 0)
	{
		code = ((instr->args_code) >> (2 * (i + 1))) & 3;
		if (code == REG_CODE)
			res += REG_SIZE;
		else if (code == DIR_CODE
		&& (g_op_tab[(int)instr->op_nbr].dir_size_two))
			res += 2;
		else if (code == DIR_CODE)
			res += DIR_SIZE;
		else if (code == IND_CODE)
			res += IND_SIZE;
		i--;
	}
	if (g_op_tab[(int)instr->op_nbr].arg_coding_byte)
		res += 1;
	return (res);
}

/*
** Add the instruction to the prgm list
** /!\ Warning: if an argument is a label, it don't check if it's a valid one,
** nor treat it, always use ft_handle_label_args after this function
** Return 0 if an error occur
** Return 1 otherwise
*/

int			ft_add_instr(char *str, int op_nb, t_prgm *prgm)
{
	t_instr		*instr;

	if (!(instr = (t_instr *)malloc(sizeof(t_instr))))
		return (0);
	ft_bzero(instr, sizeof(t_instr));
	instr->str = ft_strdup(str);
	instr->pc = prgm->header.prog_size;
	instr->op_nbr = op_nb;
	if (!(ft_add_instr_to_prgm(instr, prgm)))
		return (0);
	if (!(ft_handle_args(str, op_nb, instr)))
		return (0);
	prgm->header.prog_size += ft_get_instr_size(instr);
	return (1);
}
