/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_arg.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcooray <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/10 10:02:05 by dcooray           #+#    #+#             */
/*   Updated: 2018/10/10 10:02:07 by dcooray          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "corewar.h"

static void	put_number(int i, int j, t_player *player, t_env *e)
{
	int	number;

	number = 1;
	while (number <= e->number_player)
	{
		i = 0;
		j = 0;
		while (i < e->number_player)
		{
			if (player[i].number > e->number_player)
				error(PLAYER_OVERFLOW, NULL, 0, e);
			j += ((number == player[i].number) ? 1 : 0);
			i++;
		}
		(j > 1) ? error(SAME_NUMBER, NULL, 0, e) : 0;
		i = 0;
		while (i < e->number_player && !j)
		{
			j = ((!player[i].number) ? 1 : 0);
			if (!player[i].number)
				player[i].number = number;
			i++;
		}
		number++;
	}
}

static int	check_number(char *str, t_env *e, int i)
{
	int		j;
	long	ret;

	j = 0;
	if (str[j] == '-')
		j++;
	while (str[j])
		if (!ft_isdigit(str[j++]))
			error(NOT_NUMBER, NULL, 0, e);
	((ret = ft_atol(str)) < 0) ? error(NEG_NUMBER, NULL, 0, e) : 0;
	if (i)
	{
		if (ret > 2147483647)
			error(CYCLE_OVERFLOW, NULL, 0, e);
		e->dump = (int)ret;
	}
	else
	{
		if (ret > MAX_PLAYERS || ret < 1)
			error(INVALID_PLAYER_NUMBER, NULL, 0, e);
		while (i < MAX_PLAYERS && e->player[i].name)
			i++;
		e->player[i].number = ret;
	}
	return (i);
}

static void	check_file(char *file, t_env *e)
{
	int	i;

	i = 0;
	while (file[i])
		i++;
	while (i > 0 && file[i] != '.')
		i--;
	if (!(ft_strequ(file + i, ".cor")))
		error(INVALID_FILE, NULL, 0, e);
	i = 0;
	while (i < MAX_PLAYERS - 1 && e->player[i].name)
		i++;
	if (!e->player[i].name)
		e->player[i].name = file;
	else
		error(TOO_MUCH_CHAMP, NULL, 0, e);
}

static void	check_valid_arg_bis(int *i, char **argv, int ret, t_env *e)
{
	if (ret <= 0)
	{
		if (ret <= -2)
		{
			e->arg |= (ret == -2 ? LIVE : 0);
			e->arg |= (ret == -3 ? AFF : 0);
			e->arg |= (ret == -4 ? DISPLAY : 0);
		}
		else if (argv[*i + 1])
		{
			if ((check_number(argv[*i + 1], e, ret)) != -1)
			{
				if (argv[*i + 2])
					check_file(argv[*i + 2], e);
				else
					error(INVALID_CHAMP, NULL, 0, e);
				*i += 1;
			}
			*i += 1;
		}
		else
			error(NO_VALUE, NULL, 0, e);
	}
	else
		check_file(argv[*i], e);
}

void		check_valid_arg(int argc, char **argv, t_env *e)
{
	int			i;
	int			ret;
	t_player	*player;

	i = 1;
	while (i < argc)
	{
		ret = 1;
		ret = (ft_strequ(argv[i], "-dump") ? -1 : ret);
		ret = (ft_strequ(argv[i], "-l") ? -2 : ret);
		ret = (ft_strequ(argv[i], "-a") ? -3 : ret);
		ret = (ft_strequ(argv[i], "-d") ? -4 : ret);
		ret = (ft_strequ(argv[i], "-n") ? 0 : ret);
		check_valid_arg_bis(&i, argv, ret, e);
		i++;
	}
	player = e->player;
	while (player[e->number_player].name && e->number_player < MAX_PLAYERS)
		e->number_player++;
	(!e->number_player) ? error(NO_CHAMP, NULL, 0, e) : 0;
	put_number(0, 0, e->player, e);
}
