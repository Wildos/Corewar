/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arena.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/10 10:03:48 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/10 10:32:37 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "corewar.h"

static void	manage_process_bis(t_env *e)
{
	t_process	*process;
	t_process	*previous;
	t_process	*next;

	previous = e->process;
	process = (e->process ? e->process->next : NULL);
	while (process)
	{
		next = process->next;
		if (!process->live)
		{
			(e->arg & DISPLAY) ? reinit_info(process->pc, 1, process, e) : 0;
			e->nbr_process--;
			ft_memdel((void **)&process);
			previous->next = next;
			process = next;
		}
		else
		{
			process->live = 0;
			previous = process;
			process = next;
		}
	}
}

static void	manage_process(int i, t_env *e)
{
	t_process	*next;

	while (i < e->number_player)
		e->player[i++].current_live = 0;
	while (e->process)
	{
		if (!e->process->live || e->cycle_to_die <= 0)
		{
			next = e->process->next;
			(e->arg & DISPLAY) ?
				reinit_info(e->process->pc, 1, e->process, e) : 0;
			e->nbr_process--;
			ft_memdel((void **)&e->process);
			e->process = next;
		}
		else
		{
			e->process->live = 0;
			break ;
		}
	}
	manage_process_bis(e);
}

void		reinit_info(int i, int state, t_process *process, t_env *e)
{
	if (!state)
	{
		e->info[i].color = process->player;
		e->info[i].duration = 50;
	}
	if (state == 1)
	{
		e->info[i].nbr_process--;
		if (!e->info[i].nbr_process)
			e->info[i].process = 0;
	}
	if (state == 2)
	{
		e->info[i].process = process->player;
		e->info[i].nbr_process++;
	}
	e->info[i].update = 1;
}

static void	dump(t_env *e)
{
	int				i;
	unsigned long	current;
	unsigned long	first;

	i = 0;
	first = (unsigned long)e->arena;
	ft_printf("0x");
	while (i < MEM_SIZE)
	{
		current = (unsigned long)&e->arena[i];
		if (!(i % 64))
			ft_printf("%#.4x : ", current % first);
		if (!((i + 1) % 64))
			ft_printf("%.2x \n", e->arena[i]);
		else
			ft_printf("%.2x ", e->arena[i]);
		i++;
	}
	del_env(e);
	exit(EXIT_SUCCESS);
}

void		arena(t_env *e)
{
	if (e->cycle_total == e->dump && !(e->arg & DISPLAY))
		dump(e);
	e->cycle_total++;
	e->current_cycle++;
	exec_process(e);
	if (e->current_cycle >= e->cycle_to_die)
	{
		e->check++;
		if (e->arg & DISPLAY)
		{
			e->lpl1 = (ret_player(1, e) ? ret_player(1, e)->current_live : 0);
			e->lpl2 = (ret_player(2, e) ? ret_player(2, e)->current_live : 0);
			e->lpl3 = (ret_player(3, e) ? ret_player(3, e)->current_live : 0);
			e->lpl4 = (ret_player(4, e) ? ret_player(4, e)->current_live : 0);
		}
		manage_process(0, e);
		if (e->nb_live >= NBR_LIVE || e->check == MAX_CHECKS)
		{
			e->cycle_to_die -= e->cycle_delta;
			e->check = 0;
		}
		e->current_cycle = 0;
		e->nb_live = 0;
	}
}
