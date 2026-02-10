/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pthread_bis.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/29 16:33:01 by dcooray           #+#    #+#             */
/*   Updated: 2018/11/13 12:16:14 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "display.h"

static void	sequel(t_stock *stock, t_coord *coord, t_display *display, t_env *e)
{
	int	tmp;

	tmp = getch();
	pthread_mutex_lock(&((t_stock *)stock)->s_mutex);
	display->get_char = tmp;
	getmaxyx(stdscr, coord->y, coord->x);
	info_key_input(display, e);
}

void		*thread_info_key_input(void *stock)
{
	t_env		*e;
	t_display	*display;
	t_coord		coord;

	pthread_mutex_lock(&((t_stock *)stock)->s_mutex);
	e = ((t_stock *)stock)->e;
	display = ((t_stock *)stock)->display;
	pthread_mutex_unlock(&((t_stock *)stock)->s_mutex);
	while (1)
	{
		sequel(stock, &coord, display, e);
		if (display->get_char == 'q'
			|| coord.x != display->init_x || coord.y != display->init_y)
		{
			display->i = (coord.x != display->init_x
					|| coord.y != display->init_y) ? 0 : 1;
			break ;
		}
		pthread_mutex_unlock(&((t_stock *)stock)->s_mutex);
		usleep(50);
	}
	pthread_mutex_unlock(&((t_stock *)stock)->s_mutex);
	pthread_exit(NULL);
}
