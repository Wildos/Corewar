/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pthread.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/25 16:57:44 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/29 17:18:50 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "display.h"

static void	thread_arena_bis(t_stock *stock, t_env *e, t_display *display)
{
	clock_t	frame_delay;
	clock_t	frame_start;

	if ((display->launch || display->fpf) && e->process)
	{
		frame_delay = CLOCKS_PER_SEC * 2 / display->fps;
		frame_start = clock();
		arena(e);
		display->lpl1 = ((!e->current_cycle) ? e->lpl1 : display->lpl1);
		display->lpl2 = ((!e->current_cycle) ? e->lpl2 : display->lpl2);
		display->lpl3 = ((!e->current_cycle) ? e->lpl3 : display->lpl3);
		display->lpl4 = ((!e->current_cycle) ? e->lpl4 : display->lpl4);
		print_arena(0, display, e);
		if (display->fpf || !e->process)
			display->launch = 0;
		display->fpf = 0;
		pthread_mutex_unlock(&((t_stock *)stock)->s_mutex);
		while (frame_delay > clock() - frame_start)
		{
		}
		pthread_mutex_lock(&((t_stock *)stock)->s_mutex);
	}
}

static void	*thread_arena(void *stock)
{
	t_env		*e;
	t_display	*display;
	int			tmp;
	int			i;

	tmp = '\0';
	pthread_mutex_lock(&((t_stock *)stock)->s_mutex);
	e = ((t_stock *)stock)->e;
	display = ((t_stock *)stock)->display;
	i = display->i;
	pthread_mutex_unlock(&((t_stock *)stock)->s_mutex);
	while (tmp != 'q' && i)
	{
		pthread_mutex_lock(&((t_stock *)stock)->s_mutex);
		i = display->i;
		thread_arena_bis(stock, e, display);
		tmp = display->get_char;
		pthread_mutex_unlock(&((t_stock *)stock)->s_mutex);
	}
	pthread_exit(NULL);
}

static void	*thread_info_display(void *stock)
{
	t_env		*e;
	t_display	*display;
	int			tmp;
	int			i;

	tmp = '\0';
	pthread_mutex_lock(&((t_stock *)stock)->s_mutex);
	e = ((t_stock *)stock)->e;
	display = ((t_stock *)stock)->display;
	i = display->i;
	pthread_mutex_unlock(&((t_stock *)stock)->s_mutex);
	while (tmp != 'q' && i)
	{
		pthread_mutex_lock(&((t_stock *)stock)->s_mutex);
		i = display->i;
		info_display(display, e);
		tmp = display->get_char;
		pthread_mutex_unlock(&((t_stock *)stock)->s_mutex);
		usleep(50);
	}
	pthread_exit(NULL);
}

void		init_thread(t_display *display, t_env *e)
{
	t_stock	stock;

	stock.display = display;
	stock.e = e;
	pthread_mutex_init(&stock.s_mutex, NULL);
	pthread_cond_init(&stock.arena_cond, NULL);
	pthread_cond_init(&stock.key_cond, NULL);
	pthread_cond_init(&stock.display_cond, NULL);
	if (pthread_create(&stock.thread[0], NULL, &thread_arena, (void *)&stock))
		error(INVALID_ERRNO, NULL, 0, e);
	if (pthread_create(&stock.thread[1], NULL, &thread_info_key_input,
				(void *)&stock))
		error(INVALID_ERRNO, NULL, 0, e);
	if (pthread_create(&stock.thread[2], NULL, &thread_info_display,
				(void *)&stock))
		error(INVALID_ERRNO, NULL, 0, e);
	if (pthread_join(stock.thread[0], NULL))
		error(INVALID_ERRNO, NULL, 0, e);
	if (pthread_join(stock.thread[1], NULL))
		error(INVALID_ERRNO, NULL, 0, e);
	if (pthread_join(stock.thread[2], NULL))
		error(INVALID_ERRNO, NULL, 0, e);
}
