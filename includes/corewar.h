/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   corewar.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/10 10:07:54 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/10 12:01:14 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COREWAR_H
# define COREWAR_H

# include <fcntl.h>
# include <stdio.h>
# include <errno.h>
# include "libft.h"
# include "op.h"

# define HEADER_SIZE	2192
# define LIVE		(1)
# define AFF		(1 << 1)
# define DISPLAY	(1 << 2)

typedef enum	e_error
{
	NO_VALUE,
	INVALID_CHAMP,
	INVALID_FILE,
	TOO_MUCH_CHAMP,
	NOT_NUMBER,
	CYCLE_OVERFLOW,
	INVALID_PLAYER_NUMBER,
	PLAYER_OVERFLOW,
	EMPTY_FILE,
	MAGIC_ERROR,
	INVALID_ERRNO,
	INCORRECT_HEADER_SIZE,
	BIG_CHAMP,
	NO_CHAMP,
	UNDER_PROG_SIZE,
	OVER_PROG_SIZE,
	MALLOC_ERROR,
	INVALID_WINDOW_SIZE,
	WINDOW_RESIZE_FORBIDDEN,
	SAME_NUMBER,
	NEG_NUMBER,
}				t_error;

typedef struct	s_info
{
	int	color;
	int	duration;
	int	nbr_process;
	int	process;
	int	update;
}				t_info;

typedef struct	s_process
{
	int					reg[REG_NUMBER];
	int					pc;
	int					cycle;
	char				carry;
	int					live;
	unsigned char		tmp_char;
	int					player;
	struct s_process	*next;
}				t_process;

typedef struct	s_player
{
	int			fd;
	t_header	header;
	int			number;
	char		*name;
	int			last_live;
	int			current_live;
}				t_player;

typedef struct	s_env
{
	t_player		player[MAX_PLAYERS];
	unsigned char	arena[MEM_SIZE];
	t_info			info[MEM_SIZE];
	t_process		*process;
	int				arg;
	int				dump;
	int				number_player;
	int				cycle_total;
	int				cycle_to_die;
	int				cycle_delta;
	int				current_cycle;
	int				check;
	int				nb_live;
	t_player		*gagnant;
	int				nbr_process;
	int				lpl1;
	int				lpl2;
	int				lpl3;
	int				lpl4;
}				t_env;

t_player		*ret_player(int i, t_env *e);
void			init_process(int player, int pc, t_env *e);
void			init_env(t_env *e);
void			check_valid_arg(int argc, char **argv, t_env *e);
void			del_env(t_env *e);
void			error(t_error err, char *str, unsigned int size, t_env *e);
void			read_champ(t_env *e);
void			reinit_info(int i, int state, t_process *process, t_env *e);
void			arena(t_env *e);
void			exec_process(t_env *e);
void			display(t_env *e);

#endif
