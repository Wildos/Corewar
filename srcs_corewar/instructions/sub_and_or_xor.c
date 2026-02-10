/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sub_and_or_xor.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/10 09:06:33 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/10 09:09:27 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "instructions.h"

void	sub(t_val v, t_process *process, t_env *e)
{
	int	i;

	if (v.arg1 == REG_CODE && v.arg2 == REG_CODE && v.arg3 == REG_CODE)
	{
		i = 0;
		i |= manage_arg(&v, process, e);
		i |= manage_arg(&v, process, e);
		i |= manage_arg(&v, process, e);
		if (!i)
		{
			process->reg[v.k - 1] = process->reg[v.i - 1]
				- process->reg[v.j - 1];
			process->carry = !process->reg[v.k - 1];
		}
	}
	(e->arg & DISPLAY) ? reinit_info(process->pc, 1, process, e) : 0;
	process->pc = ret_pc(return_jump(v, 3), process);
	(e->arg & DISPLAY) ? reinit_info(process->pc, 2, process, e) : 0;
}

void	and(t_val v, t_process *process, t_env *e)
{
	int	i;

	if (v.arg1 && v.arg2 && v.arg3 == REG_CODE)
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
			v.j = ((v.arg2 == IND_CODE) ?
					return_true_value(v.arg2, v.j % IDX_MOD, process, e) :
					return_true_value(v.arg2, v.j, process, e));
			process->reg[v.k - 1] = v.i & v.j;
			process->carry = !process->reg[v.k - 1];
		}
	}
	(e->arg & DISPLAY) ? reinit_info(process->pc, 1, process, e) : 0;
	process->pc = ret_pc(return_jump(v, 3), process);
	(e->arg & DISPLAY) ? reinit_info(process->pc, 2, process, e) : 0;
}

void	or(t_val v, t_process *process, t_env *e)
{
	int	i;

	if (v.arg1 && v.arg2 && v.arg3 == REG_CODE)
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
			v.j = ((v.arg2 == IND_CODE) ?
					return_true_value(v.arg2, v.j % IDX_MOD, process, e) :
					return_true_value(v.arg2, v.j, process, e));
			process->reg[v.k - 1] = v.i | v.j;
			process->carry = !process->reg[v.k - 1];
		}
	}
	(e->arg & DISPLAY) ? reinit_info(process->pc, 1, process, e) : 0;
	process->pc = ret_pc(return_jump(v, 3), process);
	(e->arg & DISPLAY) ? reinit_info(process->pc, 2, process, e) : 0;
}

void	xor(t_val v, t_process *process, t_env *e)
{
	int	i;

	if (v.arg1 && v.arg2 && v.arg3 == REG_CODE)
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
			v.j = ((v.arg2 == IND_CODE) ?
					return_true_value(v.arg2, v.j % IDX_MOD, process, e) :
					return_true_value(v.arg2, v.j, process, e));
			process->reg[v.k - 1] = v.i ^ v.j;
			process->carry = !process->reg[v.k - 1];
		}
	}
	(e->arg & DISPLAY) ? reinit_info(process->pc, 1, process, e) : 0;
	process->pc = ret_pc(return_jump(v, 3), process);
	(e->arg & DISPLAY) ? reinit_info(process->pc, 2, process, e) : 0;
}
