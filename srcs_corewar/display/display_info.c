/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display_info.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/25 16:33:36 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/25 16:54:23 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "display.h"

static void	init_breakdown(t_breakdown *bd, int mode, t_display *display)
{
	bd->pl1 = ((!mode) ? *display->pl1 : display->lpl1);
	bd->pl2 = ((!mode) ? *display->pl2 : display->lpl2);
	bd->pl3 = ((!mode) ? *display->pl3 : display->lpl3);
	bd->pl4 = ((!mode) ? *display->pl4 : display->lpl4);
	bd->total = bd->pl1 + bd->pl2 + bd->pl3 + bd->pl4;
}

static void	breakdown_off(int i, t_display *display, t_breakdown bd)
{
	if (bd.total)
	{
		if (i < bd.pl1 * 50 / bd.total)
			wattroff(display->info, COLOR_PAIR(1));
		else if (i < (bd.pl1 + bd.pl2) * 50 / bd.total)
			wattroff(display->info, COLOR_PAIR(2));
		else if (i < (bd.pl1 + bd.pl2 + bd.pl3) * 50 / bd.total)
			wattroff(display->info, COLOR_PAIR(3));
		else if (i < (bd.pl1 + bd.pl2 + bd.pl3 + bd.pl4) * 50 / bd.total)
			wattroff(display->info, COLOR_PAIR(4));
	}
}

static void	breakdown_on(int i, int mode, t_display *display)
{
	t_breakdown	bd;

	init_breakdown(&bd, mode, display);
	if (bd.total)
	{
		if (i < bd.pl1 * 50 / bd.total)
			wattron(display->info, COLOR_PAIR(1));
		else if (i < (bd.pl1 + bd.pl2) * 50 / bd.total)
			wattron(display->info, COLOR_PAIR(2));
		else if (i < (bd.pl1 + bd.pl2 + bd.pl3) * 50 / bd.total)
			wattron(display->info, COLOR_PAIR(3));
		else if (i < (bd.pl1 + bd.pl2 + bd.pl3 + bd.pl4) * 50 / bd.total)
			wattron(display->info, COLOR_PAIR(4));
	}
	wprintw(display->info, "-");
	breakdown_off(i, display, bd);
}

static void	info_breakdown(int i, t_display *display, t_env *e)
{
	mvwprintw(display->info, 25, 0, "Live breakdown for current period :\n[");
	i = 0;
	wattroff(display->info, A_BOLD);
	while (i < 50)
		breakdown_on(i++, 0, display);
	wattron(display->info, A_BOLD);
	wprintw(display->info, "]\n");
	wprintw(display->info, "Live breakdown for last period :\n[");
	i = 0;
	wattroff(display->info, A_BOLD);
	while (i < 50)
		breakdown_on(i++, 1, display);
	wattron(display->info, A_BOLD);
	wprintw(display->info, "]\n");
	wprintw(display->info, "CYCLE_TO_DIE : %d\n\n", e->cycle_to_die);
	wprintw(display->info, "CYCLE_DELTA : %d\n\n", e->cycle_delta);
	wprintw(display->info, "NBR_LIVE : %d\n\n", NBR_LIVE);
	wprintw(display->info, "MAX_CHECKS : %d", MAX_CHECKS);
	mvwhline(display->info, 39, 0, FULL, 52);
	info_process_winner(display, e);
}

void		info_display(t_display *display, t_env *e)
{
	werase(display->info);
	wattron(display->info, A_BOLD);
	if (display->launch || display->fpf)
		mvwprintw(display->info, 0, 0, "** RUNNING **\n\n");
	else
		mvwprintw(display->info, 0, 0, "** PAUSED **\n\n");
	wprintw(display->info, "Cycles/second limit : %d\n\n\n", display->fps);
	wprintw(display->info, "Cycle : %d\n\n", e->cycle_total);
	wprintw(display->info, "Processes : %d\n\n", e->nbr_process);
	info_display_player(1, display, e);
	info_breakdown(0, display, e);
}
