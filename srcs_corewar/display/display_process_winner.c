/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display_process_winner.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/25 16:30:20 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/25 18:27:36 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "display.h"

static void	print_reg_process(t_display *display, t_process *process)
{
	wprintw(display->info, "reg[0]  : %.8x\t\treg[1]  : %.8x\n",
			process->reg[0], process->reg[1]);
	wprintw(display->info, "reg[2]  : %.8x\t\treg[3]  : %.8x\n",
			process->reg[2], process->reg[3]);
	wprintw(display->info, "reg[4]  : %.8x\t\treg[5]  : %.8x\n",
			process->reg[4], process->reg[5]);
	wprintw(display->info, "reg[6]  : %.8x\t\treg[7]  : %.8x\n",
			process->reg[6], process->reg[7]);
	wprintw(display->info, "reg[8]  : %.8x\t\treg[9]  : %.8x\n",
			process->reg[8], process->reg[9]);
	wprintw(display->info, "reg[10] : %.8x\t\treg[11] : %.8x\n",
			process->reg[10], process->reg[11]);
	wprintw(display->info, "reg[12] : %.8x\t\treg[13] : %.8x\n",
			process->reg[12], process->reg[13]);
	wprintw(display->info, "reg[14] : %.8x\t\treg[15] : %.8x",
			process->reg[14], process->reg[15]);
}

static void	print_process(t_display *display, t_env *e)
{
	int			i;
	t_process	*p;

	i = 1;
	p = e->process;
	while (i < display->proc && i < e->nbr_process)
	{
		p = p->next;
		i++;
	}
	wprintw(display->info, "Process belongs to : ");
	wattron(display->info, COLOR_PAIR(p->player));
	wprintw(display->info, "%.30s\n\n",
			ret_player(p->player, e)->header.prog_name);
	wattroff(display->info, COLOR_PAIR(p->player));
	wprintw(display->info, "Carry\t: %d\t\t\tLive\t: %d\n", p->carry, p->live);
	wprintw(display->info, "PC\t: %d\t\t\tValue\t: %.2x\n", p->pc, p->tmp_char);
	wprintw(display->info, "Cycle\t: %d\n\n", p->cycle);
	print_reg_process(display, p);
}

void		info_process_winner(t_display *display, t_env *e)
{
	int	place;

	mvwprintw(display->info, 41, 0, "Process %d/%d\n\n",
			display->proc, e->nbr_process);
	(e->process) ? print_process(display, e) : 0;
	mvwhline(display->info, 58, 0, FULL, 52);
	mvwhline(display->info, 63, 0, FULL, 52);
	mvwvline(display->info, 58, 0, FULL, 6);
	mvwvline(display->info, 58, 51, FULL, 6);
	mvwprintw(display->info, 60, 19, "The winner is :");
	if (!e->process)
	{
		place = 26 - (ft_strlen(e->gagnant->header.prog_name) / 2);
		place = ((place < 1) ? 1 : place);
		wattron(display->info, COLOR_PAIR(e->gagnant->number));
		mvwprintw(display->info, 61, place, "%.50s",
				e->gagnant->header.prog_name);
		wattroff(display->info, COLOR_PAIR(e->gagnant->number));
	}
	wattroff(display->info, A_BOLD);
	wrefresh(display->info);
}

void		info_display_player(int i, t_display *display, t_env *e)
{
	t_player	*player;

	while (i <= e->number_player)
	{
		player = ret_player(i, e);
		wprintw(display->info, "Player %d : ", player->number);
		wattron(display->info, COLOR_PAIR(i));
		wprintw(display->info, "%.40s\n", player->header.prog_name);
		wattroff(display->info, COLOR_PAIR(i));
		wprintw(display->info, "  Last live :%23d\n", player->last_live);
		wprintw(display->info, "  Lives in current period :%9d\n\n",
				player->current_live);
		i++;
	}
}
