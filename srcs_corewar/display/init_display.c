/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_display.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/25 16:32:26 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/25 18:28:43 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "display.h"

static void	init_first_color(t_env *e)
{
	t_player		*player;
	int				n;
	unsigned int	i;

	n = 0;
	while (n < e->number_player)
	{
		i = 0;
		player = ret_player(n + 1, e);
		while (i < player->header.prog_size)
			e->info[MEM_SIZE * n / e->number_player + i++].color = n + 1;
		n++;
	}
}

static void	init_display_live(t_display *d, t_env *e)
{
	int	i;

	i = 0;
	while (i < MAX_PLAYERS)
	{
		if (e->player[i].number == 1)
			d->pl1 = &e->player[i].current_live;
		else if (e->player[i].number == 2)
			d->pl2 = &e->player[i].current_live;
		else if (e->player[i].number == 3)
			d->pl3 = &e->player[i].current_live;
		else if (e->player[i].number == 4)
			d->pl4 = &e->player[i].current_live;
		else
		{
			d->pl1 = ((!d->pl1) ? &e->player[i].current_live : d->pl1);
			d->pl2 = ((!d->pl2) ? &e->player[i].current_live : d->pl2);
			d->pl3 = ((!d->pl3) ? &e->player[i].current_live : d->pl3);
			d->pl4 = ((!d->pl4) ? &e->player[i].current_live : d->pl4);
		}
		i++;
	}
}

static void	init_display_var(t_display *display, t_env *e)
{
	display->launch = 0;
	display->fps = 60;
	display->fpf = 0;
	display->get_char = 0;
	display->pl1 = NULL;
	display->pl2 = NULL;
	display->pl3 = NULL;
	display->pl4 = NULL;
	display->lpl1 = 0;
	display->lpl2 = 0;
	display->lpl3 = 0;
	display->lpl4 = 0;
	display->proc = 1;
	display->init_x = 0;
	display->init_y = 0;
	display->i = 1;
	init_display_live(display, e);
	init_first_color(e);
}

void		init_display(t_display *display, t_env *e)
{
	init_display_var(display, e);
	init_color(COLOR_WHITE, 500, 500, 500);
	init_color(COLOR_GREEN, 0, 748, 200);
	init_color(COLOR_BLUE, 0, 219, 760);
	init_color(COLOR_RED, 807, 98, 51);
	init_color(COLOR_CYAN, 0, 776, 780);
	init_pair(1, COLOR_GREEN, COLOR_BLACK);
	init_pair(2, COLOR_BLUE, COLOR_BLACK);
	init_pair(3, COLOR_RED, COLOR_BLACK);
	init_pair(4, COLOR_CYAN, COLOR_BLACK);
	init_pair(5, COLOR_GREEN, COLOR_WHITE);
	init_pair(6, COLOR_BLUE, COLOR_WHITE);
	init_pair(7, COLOR_RED, COLOR_WHITE);
	init_pair(8, COLOR_CYAN, COLOR_WHITE);
	curs_set(0);
	refresh();
	display->background = newwin(68, 254, 0, 0);
	display->arena = newwin(66, 195, 1, 1);
	display->info = newwin(64, 52, 2, 199);
	wborder(display->background,
			FULL, FULL, FULL, FULL, FULL, FULL, FULL, FULL);
	mvwvline(display->background, 0, 196, FULL, 68);
	wrefresh(display->background);
}
