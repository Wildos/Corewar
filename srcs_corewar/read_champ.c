/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_champ.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/10 09:05:06 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/10 09:05:09 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "corewar.h"

static void	place_champ_arena(t_player *player, unsigned int i, t_env *e)
{
	int				j;
	unsigned char	c;

	j = read(player->fd, e->arena + i, player->header.prog_size);
	if (j < (int)player->header.prog_size)
	{
		if (errno)
			error(INVALID_ERRNO, player->name, 0, e);
		error(UNDER_PROG_SIZE, player->name, player->header.prog_size, e);
	}
	if (read(player->fd, &c, 1))
	{
		if (errno)
			error(INVALID_ERRNO, player->name, 0, e);
		error(OVER_PROG_SIZE, player->name, player->header.prog_size, e);
	}
}

static void	place_champ(t_env *e)
{
	if (e->number_player == 1)
		place_champ_arena(ret_player(1, e), 0, e);
	else if (e->number_player == 2)
	{
		place_champ_arena(ret_player(1, e), 0, e);
		place_champ_arena(ret_player(2, e), MEM_SIZE / 2, e);
	}
	else if (e->number_player == 3)
	{
		place_champ_arena(ret_player(1, e), 0, e);
		place_champ_arena(ret_player(2, e), MEM_SIZE / 3, e);
		place_champ_arena(ret_player(3, e), MEM_SIZE * 2 / 3, e);
	}
	else
	{
		place_champ_arena(ret_player(1, e), 0, e);
		place_champ_arena(ret_player(2, e), MEM_SIZE / 4, e);
		place_champ_arena(ret_player(3, e), MEM_SIZE / 2, e);
		place_champ_arena(ret_player(4, e), MEM_SIZE * 3 / 4, e);
	}
}

static void	read_header_bis(t_player *player, char *header, char *str, t_env *e)
{
	unsigned int	size;

	size = 0;
	ft_memcpy(player->header.prog_name, header, PROG_NAME_LENGTH + 1);
	header += PROG_NAME_LENGTH + 1 + 3;
	size |= (header[0] & 0xFF) << 24;
	size |= (header[1] & 0xFF) << 16;
	size |= (header[2] & 0xFF) << 8;
	size |= (header[3] & 0xFF);
	(size > CHAMP_MAX_SIZE) ? error(BIG_CHAMP, str, size, e) : 0;
	player->header.prog_size = size;
	header += 4;
	ft_memcpy(player->header.comment, header, COMMENT_LENGTH + 1);
}

static void	read_header(t_player *player, char *str, t_env *e)
{
	char			header[HEADER_SIZE];
	unsigned int	magic;
	int				j;

	ft_bzero(header, HEADER_SIZE);
	j = read(player->fd, header, HEADER_SIZE);
	if (j < HEADER_SIZE)
	{
		if (errno)
			error(INVALID_ERRNO, str, 0, e);
		if (!j)
			error(EMPTY_FILE, NULL, 0, e);
		error(INCORRECT_HEADER_SIZE, NULL, 0, e);
	}
	magic = 0;
	magic |= (header[0] & 0xFF) << 24;
	magic |= (header[1] & 0xFF) << 16;
	magic |= (header[2] & 0xFF) << 8;
	magic |= (header[3] & 0xFF);
	(magic != COREWAR_EXEC_MAGIC) ? error(MAGIC_ERROR, NULL, 0, e) : 0;
	player->header.magic = magic;
	read_header_bis(player, header + 4, str, e);
}

void		read_champ(t_env *e)
{
	int	i;

	i = 0;
	while (i < e->number_player)
	{
		e->player[i].fd = open(e->player[i].name, O_RDONLY);
		(errno) ? error(INVALID_ERRNO, e->player[i].name, 0, e) : 0;
		read_header(&e->player[i], e->player[i].name, e);
		i++;
	}
	place_champ(e);
}
