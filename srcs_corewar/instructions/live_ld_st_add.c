/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   live_ld_st_add.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/10 10:00:45 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/10 11:56:43 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "instructions.h"

void	live(t_val v, t_process *process, t_env *e)
{
	t_player	*player;

	process->live++;
	e->nb_live++;
	v.ret = 1;
	v.i = init_arg(DIR_CODE, &v, process, e);
	player = ret_player(-v.i, e);
	if (player)
	{
		if (!(e->arg & LIVE) && !(e->arg & DISPLAY))
		{
			ft_printf("un processus dit que le joueur %d(", -v.i);
			ft_printf("%s", player->header.prog_name);
			ft_printf(") est toujours en vie\n");
		}
		player->last_live = e->cycle_total;
		player->current_live++;
		e->gagnant = player;
	}
	(e->arg & DISPLAY) ? reinit_info(process->pc, 1, process, e) : 0;
	process->pc = ret_pc(5, process);
	(e->arg & DISPLAY) ? reinit_info(process->pc, 2, process, e) : 0;
}

void	ld(t_val v, t_process *process, t_env *e)
{
	int	i;

	if ((v.arg1 == DIR_CODE || v.arg1 == IND_CODE) && v.arg2 == REG_CODE)
	{
		i = 0;
		i |= manage_arg(&v, process, e);
		i |= manage_arg(&v, process, e);
		if (!i)
		{
			v.i = ((v.arg1 == IND_CODE) ?
					return_true_value(v.arg1, v.i % IDX_MOD, process, e) :
					return_true_value(v.arg1, v.i, process, e));
			process->reg[v.j - 1] = v.i;
			process->carry = !process->reg[v.j - 1];
		}
	}
	(e->arg & DISPLAY) ? reinit_info(process->pc, 1, process, e) : 0;
	process->pc = ret_pc(return_jump(v, 2), process);
	(e->arg & DISPLAY) ? reinit_info(process->pc, 2, process, e) : 0;
}

void	st(t_val v, t_process *process, t_env *e)
{
	int	i;

	if (v.arg1 == REG_CODE && (v.arg2 == REG_CODE || v.arg2 == IND_CODE))
	{
		i = 0;
		i |= manage_arg(&v, process, e);
		i |= manage_arg(&v, process, e);
		if (!i)
		{
			if (v.arg2 == IND_CODE)
				write_data(process->reg[v.i - 1], v.j % IDX_MOD, process, e);
			else
				process->reg[v.j - 1] = process->reg[v.i - 1];
		}
	}
	(e->arg & DISPLAY) ? reinit_info(process->pc, 1, process, e) : 0;
	process->pc = ret_pc(return_jump(v, 2), process);
	(e->arg & DISPLAY) ? reinit_info(process->pc, 2, process, e) : 0;
}

void	add(t_val v, t_process *process, t_env *e)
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
				+ process->reg[v.j - 1];
			process->carry = !process->reg[v.k - 1];
		}
	}
	(e->arg & DISPLAY) ? reinit_info(process->pc, 1, process, e) : 0;
	process->pc = ret_pc(return_jump(v, 3), process);
	(e->arg & DISPLAY) ? reinit_info(process->pc, 2, process, e) : 0;
}
