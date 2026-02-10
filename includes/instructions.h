/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   instructions.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/10 10:05:40 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/10 10:05:42 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INSTRUCTIONS_H
# define INSTRUCTIONS_H

# include "corewar.h"

typedef struct	s_val
{
	int				arg1;
	int				arg2;
	int				arg3;
	int				i;
	int				j;
	int				k;
	int				ret;
	int				dir_two;
	int				arg_i;
	unsigned char	c;
}				t_val;

typedef struct	s_contain
{
	int	arg;
	int	*value;
}				t_contain;

void			reinit_cycle(t_process *process, t_env *e);
int				ret_pc(int i, t_process *process);
int				return_jump(t_val v, int j);
int				init_arg(int arg, t_val *v, t_process *process, t_env *e);
void			write_data(int write, int i, t_process *process, t_env *e);
int				load_data(int i, t_process *process, t_env *e);
int				return_true_value(int arg, int value, t_process *process,
				t_env *e);
int				manage_arg(t_val *v, t_process *process, t_env *e);
void			live(t_val v, t_process *process, t_env *e);
void			ld(t_val v, t_process *process, t_env *e);
void			st(t_val v, t_process *process, t_env *e);
void			add(t_val v, t_process *process, t_env *e);
void			sub(t_val v, t_process *process, t_env *e);
void			and(t_val v, t_process *process, t_env *e);
void			or(t_val v, t_process *process, t_env *e);
void			xor(t_val v, t_process *process, t_env *e);
void			zjmp(t_val v, t_process *process, t_env *e);
void			ldi(t_val v, t_process *process, t_env *e);
void			sti(t_val v, t_process *process, t_env *e);
void			ft_fork(t_val v, t_process *process, t_env *e);
void			lld(t_val v, t_process *process, t_env *e);
void			lldi(t_val v, t_process *process, t_env *e);
void			lfork(t_val v, t_process *process, t_env *e);
void			aff(t_val v, t_process *process, t_env *e);

#endif
