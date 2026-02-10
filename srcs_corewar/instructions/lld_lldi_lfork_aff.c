/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lld_lldi_lfork_aff.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/10 09:27:38 by dcooray           #+#    #+#             */
/*   Updated: 2018/11/13 12:14:48 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "instructions.h"

void	lld(t_val v, t_process *process, t_env *e)
{
	int	i;

	if ((v.arg1 == DIR_CODE || v.arg1 == IND_CODE) && v.arg2 == REG_CODE)
	{
		i = 0;
		i |= manage_arg(&v, process, e);
		i |= manage_arg(&v, process, e);
		if (!i)
		{
			v.i = return_true_value(v.arg1, v.i, process, e);
			process->reg[v.j - 1] = v.i;
			process->carry = !process->reg[v.j - 1];
		}
	}
	(e->arg & DISPLAY) ? reinit_info(process->pc, 1, process, e) : 0;
	process->pc = ret_pc(return_jump(v, 2), process);
	(e->arg & DISPLAY) ? reinit_info(process->pc, 2, process, e) : 0;
}

void	lldi(t_val v, t_process *process, t_env *e)
{
	int	i;

	v.dir_two = 1;
	if (v.arg1 && (v.arg2 == REG_CODE || v.arg2 == DIR_CODE)
		&& v.arg3 == REG_CODE)
	{
		i = 0;
		i |= manage_arg(&v, process, e);
		i |= manage_arg(&v, process, e);
		i |= manage_arg(&v, process, e);
		if (!i)
		{
			v.i = ((v.arg1 == IND_CODE) ?
					return_true_value(v.arg1, v.i % IDX_MOD, process, e) :
					return_true_value(v.arg1, v.i, process, e));
			v.j = return_true_value(v.arg2, v.j, process, e);
			process->reg[v.k - 1] = load_data(v.i + v.j, process, e);
			process->carry = !process->reg[v.k - 1];
		}
	}
	(e->arg & DISPLAY) ? reinit_info(process->pc, 1, process, e) : 0;
	process->pc = ret_pc(return_jump(v, 3), process);
	(e->arg & DISPLAY) ? reinit_info(process->pc, 2, process, e) : 0;
}

void	lfork(t_val v, t_process *process, t_env *e)
{
	int			i;
	t_process	*tmp;

	v.dir_two = 1;
	v.ret = 1;
	v.i = init_arg(DIR_CODE, &v, process, e);
	init_process(process->reg[0], ret_pc(v.i, process), e);
	tmp = e->process;
	i = 1;
	while (i < 16)
	{
		tmp->reg[i] = process->reg[i];
		i++;
	}
	tmp->carry = process->carry;
	tmp->live = process->live;
	tmp->player = process->player;
	e->info[ret_pc(v.i, process)].process = process->player;
	(e->arg & DISPLAY) ? reinit_info(process->pc, 1, process, e) : 0;
	process->pc = ret_pc(3, process);
	(e->arg & DISPLAY) ? reinit_info(process->pc, 2, process, e) : 0;
}

void	aff(t_val v, t_process *process, t_env *e)
{
	int	i;

	if (v.arg1 == REG_CODE)
	{
		i = 0;
		i |= manage_arg(&v, process, e);
		if (!i && !(e->arg & AFF) && !(e->arg & DISPLAY))
			ft_printf("Aff: %c\n", process->reg[v.i - 1] % 256);
	}
	(e->arg & DISPLAY) ? reinit_info(process->pc, 1, process, e) : 0;
	process->pc = ret_pc(return_jump(v, 1), process);
	(e->arg & DISPLAY) ? reinit_info(process->pc, 2, process, e) : 0;
}
