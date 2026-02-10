/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/10 09:26:21 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/10 09:26:23 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "corewar.h"

static void	print_usage(char *str)
{
	ft_printf("Usage: %s [-dump nbr_cycle] [[-n number] ", str);
	ft_printf("champion1.cor] ...\n");
	ft_printf("\t-dump NBR_CYCLE\t: Dumps memory after NBR_CYCLES ");
	ft_printf("cycles then exits\n");
	ft_printf("\t-n NUMBER\t: Sets the NUMBER of the next player\n");
	ft_printf("\t-l\t\t: Hides all live instructions\n");
	ft_printf("\t-a\t\t: Hides all aff instructions\n");
	ft_printf("\t-d\t\t: Displays Ncurses interface ");
	ft_printf("(activates automaticaly -l and -a options ");
	ft_printf("and cancels -dump option)\n");
	exit(EXIT_SUCCESS);
}

static void	starting_process(t_env *e)
{
	if (e->number_player == 1)
		init_process(-1, 0, e);
	else if (e->number_player == 2)
	{
		init_process(-1, 0, e);
		init_process(-2, MEM_SIZE / 2, e);
	}
	else if (e->number_player == 3)
	{
		init_process(-1, 0, e);
		init_process(-2, MEM_SIZE / 3, e);
		init_process(-3, MEM_SIZE * 2 / 3, e);
	}
	else
	{
		init_process(-1, 0, e);
		init_process(-2, MEM_SIZE / 4, e);
		init_process(-3, MEM_SIZE / 2, e);
		init_process(-4, MEM_SIZE * 3 / 4, e);
	}
	e->gagnant = ret_player(-e->process->reg[0], e);
}

static void	intro(t_env *e)
{
	t_player	*player;
	int			i;

	i = 0;
	player = e->player;
	ft_printf("Introducing contestants...\n");
	while (i < e->number_player)
	{
		ft_printf("* Player %d, weighing %u bytes, ", i + 1,
				player[i].header.prog_size);
		ft_printf("\"%s\" ", player[i].header.prog_name);
		ft_printf("(\"%s\") !\n", player[i].header.comment);
		i++;
	}
}

t_player	*ret_player(int i, t_env *e)
{
	int			j;
	t_player	*player;

	j = 0;
	player = e->player;
	while (j < e->number_player)
	{
		if (player[j].number == i)
			return (&player[j]);
		j++;
	}
	return (NULL);
}

int			main(int argc, char **argv)
{
	t_env	e;

	init_env(&e);
	if (argc == 1)
		print_usage(argv[0]);
	else
	{
		check_valid_arg(argc, argv, &e);
		read_champ(&e);
		starting_process(&e);
		if (e.arg & DISPLAY)
			display(&e);
		else
		{
			intro(&e);
			while (e.process)
				arena(&e);
			ft_printf("le joueur %d", e.gagnant->number);
			ft_printf("(%s) a gagne\n", e.gagnant->header.prog_name);
		}
		del_env(&e);
	}
	return (0);
}
