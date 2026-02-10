/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   del_err.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/10 09:03:14 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/10 10:03:12 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "corewar.h"

void		del_env(t_env *e)
{
	t_process	*process;
	t_process	*next;
	int			i;

	i = 0;
	process = e->process;
	while (i < e->number_player)
	{
		if (e->player[i].fd)
			close(e->player[i].fd);
		i++;
	}
	while (process)
	{
		next = process->next;
		ft_memdel((void **)&process);
		process = next;
	}
}

static void	error_ter(t_error err, char *str, unsigned int size)
{
	if (err == NO_CHAMP)
		ft_putstr_fd("No champion in the arena\n", 2);
	if (err == UNDER_PROG_SIZE || err == OVER_PROG_SIZE)
	{
		ft_putstr_fd(str, 2);
		if (err == UNDER_PROG_SIZE)
			ft_putstr_fd(" has a code lower than ", 2);
		if (err == OVER_PROG_SIZE)
			ft_putstr_fd(" has a code higher than ", 2);
		ft_putnbr_fd((int)size, 2);
		ft_putstr_fd(" bytes\n", 2);
	}
	if (err == MALLOC_ERROR)
		ft_putstr_fd("Malloc error\n", 2);
	if (err == INVALID_WINDOW_SIZE)
		ft_putstr_fd("Window's coordinates x < 254 || y < 68\n", 2);
	if (err == WINDOW_RESIZE_FORBIDDEN)
		ft_putstr_fd("Window resize forbidden\n", 2);
	if (err == SAME_NUMBER)
		ft_putstr_fd("At least 2 players have the same player number\n", 2);
	if (err == NEG_NUMBER)
		ft_putstr_fd("Negative number\n", 2);
}

static void	error_bis(t_error err, char *str, unsigned int size)
{
	if (err == INVALID_ERRNO)
	{
		if (errno == EISDIR)
		{
			ft_putstr_fd(str, 2);
			ft_putstr_fd(" ", 2);
			ft_putstr_fd(strerror(errno), 2);
		}
		else
			ft_putstr_fd(strerror(errno), 2);
		ft_putstr_fd("\n", 2);
	}
	if (err == INCORRECT_HEADER_SIZE)
		ft_putstr_fd("Incorrect header size\n", 2);
	if (err == BIG_CHAMP)
	{
		ft_putstr_fd(str, 2);
		ft_putstr_fd(" has a code too large (", 2);
		ft_putnbr_fd((int)size, 2);
		ft_putstr_fd(" bytes > ", 2);
		ft_putnbr_fd(CHAMP_MAX_SIZE, 2);
		ft_putstr_fd(" bytes)\n", 2);
	}
	error_ter(err, str, size);
}

void		error(t_error err, char *str, unsigned int size, t_env *e)
{
	ft_putstr_fd("Error: ", 2);
	if (err == NO_VALUE)
		ft_putstr_fd("No value after -dump|-n\n", 2);
	if (err == INVALID_CHAMP)
		ft_putstr_fd("No champion after -n number\n", 2);
	if (err == INVALID_FILE)
		ft_putstr_fd("Invalid format file .cor\n", 2);
	if (err == TOO_MUCH_CHAMP)
		ft_putstr_fd("More than 4 champions\n", 2);
	if (err == NOT_NUMBER)
		ft_putstr_fd("Not a number\n", 2);
	if (err == CYCLE_OVERFLOW)
		ft_putstr_fd("nbr_cycle > 2147483647\n", 2);
	if (err == INVALID_PLAYER_NUMBER)
		ft_putstr_fd("Player's number must be between 1 and 4\n", 2);
	if (err == PLAYER_OVERFLOW)
		ft_putstr_fd("Player's number over the number of player\n", 2);
	if (err == EMPTY_FILE)
		ft_putstr_fd("Empty file\n", 2);
	if (err == MAGIC_ERROR)
		ft_putstr_fd("Corewar magic code error\n", 2);
	error_bis(err, str, size);
	del_env(e);
	exit(EXIT_SUCCESS);
}
