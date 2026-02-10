/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools_bis.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/10 09:28:25 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/10 09:28:27 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "instructions.h"

void	reinit_cycle(t_process *process, t_env *e)
{
	unsigned char	c;
	int	i;

	i = 0;
	c = *(e->arena + process->pc);
	while (i < OP_TAB_SIZE - 1 && (int)c != g_op_tab[i].opcode)
		i++;
	process->cycle = ((c >= 1 && c <= 16) ? g_op_tab[i].cycle : 1);
}

int		ret_pc(int i, t_process *process)
{
	return ((process->pc + (i % MEM_SIZE) + MEM_SIZE) % MEM_SIZE);
}
