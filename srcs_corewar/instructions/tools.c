/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/10 09:16:49 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/10 09:16:51 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "instructions.h"

void	write_data(int write, int i, t_process *process, t_env *e)
{
	(e->arg & DISPLAY) ? reinit_info(ret_pc(i, process), 0, process, e) : 0;
	*(e->arena + ret_pc(i++, process)) = (write & 0xFF000000) >> 24;
	(e->arg & DISPLAY) ? reinit_info(ret_pc(i, process), 0, process, e) : 0;
	*(e->arena + ret_pc(i++, process)) = (write & 0xFF0000) >> 16;
	(e->arg & DISPLAY) ? reinit_info(ret_pc(i, process), 0, process, e) : 0;
	*(e->arena + ret_pc(i++, process)) = (write & 0xFF00) >> 8;
	(e->arg & DISPLAY) ? reinit_info(ret_pc(i, process), 0, process, e) : 0;
	*(e->arena + ret_pc(i++, process)) = write & 0xFF;
}

int		load_data(int i, t_process *process, t_env *e)
{
	int	j;

	j = 0;
	j |= (char)*(e->arena + ret_pc(i++, process)) << 24;
	j |= *(e->arena + ret_pc(i++, process)) << 16;
	j |= *(e->arena + ret_pc(i++, process)) << 8;
	j |= *(e->arena + ret_pc(i++, process));
	return (j);
}

int		return_true_value(int arg, int value, t_process *process, t_env *e)
{
	if (arg == REG_CODE)
		value = process->reg[value - 1];
	if (arg == IND_CODE)
		value = load_data(value, process, e);
	return (value);
}

int		manage_arg(t_val *v, t_process *process, t_env *e)
{
	t_contain	contain[3];

	contain[0].arg = v->arg1;
	contain[1].arg = v->arg2;
	contain[2].arg = v->arg3;
	contain[0].value = &v->i;
	contain[1].value = &v->j;
	contain[2].value = &v->k;
	if (contain[v->arg_i].arg == REG_CODE)
	{
		*contain[v->arg_i].value = init_arg(REG_CODE, v, process, e);
		if (*contain[v->arg_i].value < 1 || *contain[v->arg_i].value > 16)
			return (1);
	}
	if (contain[v->arg_i].arg == IND_CODE)
		*contain[v->arg_i].value = init_arg(IND_CODE, v, process, e);
	if (contain[v->arg_i].arg == DIR_CODE)
		*contain[v->arg_i].value = init_arg(DIR_CODE, v, process, e);
	v->arg_i++;
	return (0);
}

int		init_arg(int arg, t_val *v, t_process *process, t_env *e)
{
	int	i;

	i = 0;
	if (arg == DIR_CODE && !v->dir_two)
	{
		i |= (char)*(e->arena + ret_pc(v->ret++, process)) << 24;
		i |= *(e->arena + ret_pc(v->ret++, process)) << 16;
		i |= *(e->arena + ret_pc(v->ret++, process)) << 8;
		i |= *(e->arena + ret_pc(v->ret++, process));
	}
	if (arg == IND_CODE || (arg == DIR_CODE && v->dir_two))
	{
		i |= (char)*(e->arena + ret_pc(v->ret++, process)) << 8;
		i |= *(e->arena + ret_pc(v->ret++, process));
	}
	if (arg == REG_CODE)
		i = (char)*(e->arena + ret_pc(v->ret++, process));
	return (i);
}
