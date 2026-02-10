/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/10 10:05:16 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/25 17:14:50 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DISPLAY_H
# define DISPLAY_H

# include <pthread.h>
# include <ncurses.h>
# include <time.h>
# include "corewar.h"

# define FULL	A_REVERSE

typedef struct	s_coord
{
	int	x;
	int	y;
}				t_coord;

typedef struct	s_breakdown
{
	int	pl1;
	int	pl2;
	int	pl3;
	int	pl4;
	int	total;
}				t_breakdown;

typedef struct	s_display
{
	WINDOW	*background;
	WINDOW	*arena;
	WINDOW	*info;
	int		launch;
	int		fps;
	int		fpf;
	int		get_char;
	int		*pl1;
	int		*pl2;
	int		*pl3;
	int		*pl4;
	int		lpl1;
	int		lpl2;
	int		lpl3;
	int		lpl4;
	int		proc;
	int		init_x;
	int		init_y;
	int		i;
}				t_display;

typedef struct	s_stock
{
	t_display		*display;
	t_env			*e;
	pthread_t		thread[3];
	pthread_mutex_t	s_mutex;
	pthread_cond_t	arena_cond;
	pthread_cond_t	key_cond;
	pthread_cond_t	display_cond;
}				t_stock;

void			init_display(t_display *display, t_env *e);
void			info_process_winner(t_display *display, t_env *e);
void			print_arena(int i, t_display *display, t_env *e);
void			info_key_input(t_display *display, t_env *e);
void			info_display(t_display *display, t_env *e);
void			info_display_player(int i, t_display *display, t_env *e);
void			init_thread(t_display *display, t_env *e);
void			*thread_info_key_input(void *stock);

#endif
