/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_process.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/10 10:00:16 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/10 10:08:31 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "instructions.h"

int			return_jump(t_val v, int j)
{
	int	i;

	i = 0;
	if (j >= 1)
	{
		i += ((v.arg1 == REG_CODE) ? 1 : 0);
		i += ((v.arg1 == IND_CODE) ? 2 : 0);
		i += ((v.arg1 == DIR_CODE && v.dir_two) ? 2 : 0);
		i += ((v.arg1 == DIR_CODE && !v.dir_two) ? 4 : 0);
	}
	if (j >= 2)
	{
		i += ((v.arg2 == REG_CODE) ? 1 : 0);
		i += ((v.arg2 == IND_CODE) ? 2 : 0);
		i += ((v.arg2 == DIR_CODE && v.dir_two) ? 2 : 0);
		i += ((v.arg2 == DIR_CODE && !v.dir_two) ? 4 : 0);
	}
	if (j >= 3)
	{
		i += ((v.arg3 == REG_CODE) ? 1 : 0);
		i += ((v.arg3 == IND_CODE) ? 2 : 0);
		i += ((v.arg3 == DIR_CODE && v.dir_two) ? 2 : 0);
		i += ((v.arg3 == DIR_CODE && !v.dir_two) ? 4 : 0);
	}
	return (i + 2);
}

static void	init_param(t_val *v, t_process *process, t_env *e)
{
	v->c = *(e->arena + ret_pc(1, process));
	v->arg1 = ((unsigned int)v->c & 0xC0) >> 6;
	v->arg2 = ((unsigned int)v->c & 0x30) >> 4;
	v->arg3 = ((unsigned int)v->c & 0xC) >> 2;
	v->i = 0;
	v->j = 0;
	v->k = 0;
	v->ret = 2;
	v->dir_two = 0;
	v->arg_i = 0;
}

static void	exec_instruction(t_process *process, t_env *e)
{
	t_val	v;

	init_param(&v, process, e);
	(process->tmp_char == 1) ? live(v, process, e) : 0;
	(process->tmp_char == 2) ? ld(v, process, e) : 0;
	(process->tmp_char == 3) ? st(v, process, e) : 0;
	(process->tmp_char == 4) ? add(v, process, e) : 0;
	(process->tmp_char == 5) ? sub(v, process, e) : 0;
	(process->tmp_char == 6) ? and(v, process, e) : 0;
	(process->tmp_char == 7) ? or(v, process, e) : 0;
	(process->tmp_char == 8) ? xor(v, process, e) : 0;
	(process->tmp_char == 9) ? zjmp(v, process, e) : 0;
	(process->tmp_char == 10) ? ldi(v, process, e) : 0;
	(process->tmp_char == 11) ? sti(v, process, e) : 0;
	(process->tmp_char == 12) ? ft_fork(v, process, e) : 0;
	(process->tmp_char == 13) ? lld(v, process, e) : 0;
	(process->tmp_char == 14) ? lldi(v, process, e) : 0;
	(process->tmp_char == 15) ? lfork(v, process, e) : 0;
	(process->tmp_char == 16) ? aff(v, process, e) : 0;
}

void		exec_process(t_env *e)
{
	t_process	*proc;

	proc = e->process;
	while (proc)
	{
		if (!proc->cycle)
		{
			proc->tmp_char = *(e->arena + proc->pc);
			reinit_cycle(proc, e);
		}
		proc->cycle--;
		if (!proc->cycle)
		{
			if (proc->tmp_char >= 1 && proc->tmp_char <= 16)
				exec_instruction(proc, e);
			else
			{
				(e->arg & DISPLAY) ? reinit_info(proc->pc, 1, proc, e) : 0;
				proc->pc = ret_pc(1, proc);
				(e->arg & DISPLAY) ? reinit_info(proc->pc, 2, proc, e) : 0;
				proc->tmp_char = *(e->arena + proc->pc);
			}
		}
		proc = proc->next;
	}
}
