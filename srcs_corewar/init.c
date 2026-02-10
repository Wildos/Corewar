/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/10 10:02:36 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/10 12:01:06 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "corewar.h"

void		init_process(int player, int pc, t_env *e)
{
	t_process	*new;
	int			i;

	if (!(new = (t_process *)ft_memalloc(sizeof(t_process))))
		error(MALLOC_ERROR, NULL, 0, e);
	i = 0;
	while (i < REG_NUMBER)
		new->reg[i++] = 0;
	new->reg[0] = player;
	new->pc = pc;
	new->cycle = 0;
	new->carry = 0;
	new->live = 0;
	new->tmp_char = 0;
	new->player = -player;
	(e->arg & DISPLAY) ? reinit_info(pc, 2, new, e) : 0;
	e->nbr_process++;
	new->next = e->process;
	e->process = new;
}

static void	init_info(t_info *info)
{
	info->color = 0;
	info->duration = 0;
	info->process = 0;
	info->nbr_process = 0;
	info->update = 1;
}

static void	init_header(t_header *header)
{
	header->magic = 0;
	ft_bzero(header->prog_name, PROG_NAME_LENGTH + 1);
	header->prog_size = 0;
	ft_bzero(header->comment, COMMENT_LENGTH + 1);
}

static void	init_player(t_player *player)
{
	player->fd = 0;
	init_header(&player->header);
	player->number = 0;
	player->name = NULL;
	player->last_live = 0;
	player->current_live = 0;
}

void		init_env(t_env *e)
{
	int	i;

	i = 0;
	errno = 0;
	while (i < MAX_PLAYERS)
		init_player(&e->player[i++]);
	ft_bzero(e->arena, MEM_SIZE);
	i = 0;
	while (i < MEM_SIZE)
		init_info(&e->info[i++]);
	e->process = NULL;
	e->arg = 0;
	e->dump = -1;
	e->number_player = 0;
	e->cycle_total = 0;
	e->cycle_to_die = CYCLE_TO_DIE;
	e->cycle_delta = CYCLE_DELTA;
	e->current_cycle = 0;
	e->check = 0;
	e->nb_live = 0;
	e->gagnant = 0;
	e->nbr_process = 0;
}
