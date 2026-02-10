/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/25 16:27:41 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/29 16:50:39 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "display.h"

static void	return_color(int i, t_info *info, t_display *display, t_env *e)
{
	info->duration -= ((info->duration) ? 1 : 0);
	if (info->nbr_process >= 2 && info->color)
		wattron(display->arena, COLOR_PAIR(info->process + 4));
	else if (info->nbr_process == 1 && info->color)
		wattron(display->arena, COLOR_PAIR(info->process));
	else
		wattron(display->arena, COLOR_PAIR(info->color));
	(info->duration) ? wattron(display->arena, A_BOLD) : 0;
	(info->process) ? wattron(display->arena, A_REVERSE) : 0;
	mvwprintw(display->arena, 1 + (i / 64), 2 + (i % 64) * 3,
			"%.2x", e->arena[i]);
	(info->duration) ? wattroff(display->arena, A_BOLD) : 0;
	(info->process) ? wattroff(display->arena, A_REVERSE) : 0;
	if (info->nbr_process >= 2 && info->color)
		wattroff(display->arena, COLOR_PAIR(info->process + 4));
	else if (info->nbr_process == 1 && info->color)
		wattroff(display->arena, COLOR_PAIR(info->process));
	else
		wattroff(display->arena, COLOR_PAIR(info->color));
	info->update = ((!info->duration) ? 0 : 1);
}

void		print_arena(int i, t_display *display, t_env *e)
{
	while (i < MEM_SIZE)
	{
		if (e->info[i].update)
			return_color(i, &e->info[i], display, e);
		i++;
	}
	wrefresh(display->arena);
}

void		info_key_input(t_display *display, t_env *e)
{
	if (display->get_char == KEY_LEFT && e->process)
		display->proc -= ((display->proc - 1 >= 1) ? 1 : 0);
	if (display->get_char == KEY_RIGHT && e->process)
		display->proc += ((display->proc + 1 <= e->nbr_process) ? 1 : 0);
	if (display->proc > e->nbr_process)
		display->proc = e->nbr_process;
	if (display->get_char == ' ' && e->process)
	{
		if (display->launch)
			display->launch = 0;
		else
			display->launch = 1;
	}
	if (display->get_char == 's' && e->process)
		display->fpf = 1;
	if (display->get_char == 'p')
		display->fps = ((display->fps + 10 <= 1000) ? display->fps + 10 : 1000);
	if (display->get_char == 'o')
		display->fps = ((display->fps + 1 <= 1000) ? display->fps + 1 : 1000);
	if (display->get_char == 'i')
		display->fps = ((display->fps - 1 >= 1) ? display->fps - 1 : 1);
	if (display->get_char == 'u')
		display->fps = ((display->fps - 10 >= 1) ? display->fps - 10 : 1);
}

void		display(t_env *e)
{
	t_display	display;

	initscr();
	nodelay(stdscr, TRUE);
	noecho();
	keypad(stdscr, TRUE);
	start_color();
	init_display(&display, e);
	getmaxyx(stdscr, display.init_y, display.init_x);
	if (display.init_x < 254 || display.init_y < 68)
	{
		endwin();
		error(INVALID_WINDOW_SIZE, NULL, 0, e);
	}
	print_arena(0, &display, e);
	init_thread(&display, e);
	endwin();
	(!display.i) ? error(WINDOW_RESIZE_FORBIDDEN, NULL, 0, e) : 0;
}
