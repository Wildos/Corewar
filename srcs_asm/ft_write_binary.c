/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_write_binary.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/11/05 10:39:43 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/05 10:46:49 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

static void		ft_write_arg(int fd, char *arg, int type, int dir_s_t)
{
	int		size;

	if (type == IND_CODE)
		size = IND_SIZE;
	else if (type == DIR_CODE && dir_s_t)
		size = 2;
	else if (type == DIR_CODE)
		size = DIR_SIZE;
	else if (type == REG_CODE)
		size = REG_SIZE;
	else
		return ;
	write(fd, arg, size);
}

void			ft_write_binary(int fd, t_prgm *prgm)
{
	t_list		*list;
	t_instr		*inst;
	int			tmp;

	tmp = prgm->header.prog_size;
	prgm->header.prog_size = ((tmp >> 24) & 0xff) | ((tmp << 8) & 0xff0000)
		| ((tmp >> 8) & 0xff00) | ((tmp << 24) & 0xff000000);
	write(fd, &prgm->header, (sizeof(t_header)));
	list = prgm->inst_start;
	while (list)
	{
		inst = (t_instr*)list->content;
		ft_putchar_fd(g_op_tab[(int)(inst->op_nbr)].opcode, fd);
		if (g_op_tab[(int)(inst->op_nbr)].arg_coding_byte)
			ft_putchar_fd(inst->args_code, fd);
		ft_write_arg(fd, inst->fst_arg, (inst->args_code >> 6) & 3,
			g_op_tab[(int)(inst->op_nbr)].dir_size_two);
		if (g_op_tab[(int)inst->op_nbr].arg_nbr >= 2)
			ft_write_arg(fd, inst->scnd_arg, (inst->args_code >> 4) & 3,
				g_op_tab[(int)(inst->op_nbr)].dir_size_two);
		if (g_op_tab[(int)inst->op_nbr].arg_nbr == 3)
			ft_write_arg(fd, inst->thrd_arg, (inst->args_code >> 2) & 3,
				g_op_tab[(int)(inst->op_nbr)].dir_size_two);
		list = list->next;
	}
}
