/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zjmp_ldi_sti_fork.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/10 09:10:15 by dcooray           #+#    #+#             */
/*   Updated: 2018/11/13 12:13:28 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "instructions.h"

void	zjmp(t_val v, t_process *process, t_env *e)
{
	v.dir_two = 1;
	v.ret = 1;
	v.i = init_arg(DIR_CODE, &v, process, e);
	(e->arg & DISPLAY) ? reinit_info(process->pc, 1, process, e) : 0;
	if (process->carry)
		process->pc = ret_pc(v.i % IDX_MOD, process);
	else
		process->pc = ret_pc(3, process);
	(e->arg & DISPLAY) ? reinit_info(process->pc, 2, process, e) : 0;
}

void	ldi(t_val v, t_process *process, t_env *e)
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
			process->reg[v.k - 1] = load_data((v.i + v.j) % IDX_MOD,
					process, e);
		}
	}
	(e->arg & DISPLAY) ? reinit_info(process->pc, 1, process, e) : 0;
	process->pc = ret_pc(return_jump(v, 3), process);
	(e->arg & DISPLAY) ? reinit_info(process->pc, 2, process, e) : 0;
}

void	sti(t_val v, t_process *process, t_env *e)
{
	int	i;

	v.dir_two = 1;
	if (v.arg1 == REG_CODE && v.arg2 && (v.arg3 == REG_CODE
			|| v.arg3 == DIR_CODE))
	{
		i = 0;
		i |= manage_arg(&v, process, e);
		i |= manage_arg(&v, process, e);
		i |= manage_arg(&v, process, e);
		if (!i)
		{
			v.j = ((v.arg2 == IND_CODE) ?
					return_true_value(v.arg2, v.j % IDX_MOD, process, e) :
					return_true_value(v.arg2, v.j, process, e));
			v.k = return_true_value(v.arg3, v.k, process, e);
			write_data(process->reg[v.i - 1], (v.j + v.k) % IDX_MOD,
					process, e);
		}
	}
	(e->arg & DISPLAY) ? reinit_info(process->pc, 1, process, e) : 0;
	process->pc = ret_pc(return_jump(v, 3), process);
	(e->arg & DISPLAY) ? reinit_info(process->pc, 2, process, e) : 0;
}

void	ft_fork(t_val v, t_process *process, t_env *e)
{
	int			i;
	t_process	*tmp;

	v.dir_two = 1;
	v.ret = 1;
	v.i = init_arg(DIR_CODE, &v, process, e);
	init_process(process->reg[0], ret_pc(v.i % IDX_MOD, process), e);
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
	e->info[ret_pc(v.i % IDX_MOD, process)].process = process->player;
	(e->arg & DISPLAY) ? reinit_info(process->pc, 1, process, e) : 0;
	process->pc = ret_pc(3, process);
	(e->arg & DISPLAY) ? reinit_info(process->pc, 2, process, e) : 0;
}
