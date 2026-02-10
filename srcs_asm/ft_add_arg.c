/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_add_arg.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zakboudi <zakboudi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/03 12:02:04 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/09 15:25:36 by zakboudi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

static int		ft_fill_reg(char *arg, char **arg_c)
{
	char	*tmp;
	long	nb;

	if (!(tmp = ft_strchr(arg, 'r')))
		return (0);
	nb = (ft_atol((tmp + 1)));
	if (nb > REG_NUMBER || nb <= 0)
		return (0);
	if (!(tmp = (char *)malloc(REG_SIZE + 1)))
		return (0);
	ft_add_to_tab(nb, tmp, REG_SIZE);
	*arg_c = tmp;
	return (1);
}

static int		ft_fill_dir(char *arg, char **arg_c, int dst)
{
	long	nb;
	char	*tmp;

	if (arg[0] == DIRECT_CHAR)
	{
		if (ft_is_number(&arg[1]))
		{
			nb = ft_atol((arg + 1));
			if (!(tmp = (char *)malloc(DIR_SIZE + 1)))
				return (0);
			if (dst)
				ft_add_to_tab(nb, tmp, 2);
			else
				ft_add_to_tab(nb, tmp, DIR_SIZE);
			*arg_c = tmp;
			return (1);
		}
		else if (arg[1] == LABEL_CHAR)
		{
			if (ft_only_valid_chars((arg + 2), LABEL_CHARS))
				return (1);
		}
	}
	return (0);
}

static int		ft_fill_ind(char *arg, char **arg_c)
{
	char		*tmp;
	long		nb;

	if (arg[0] == LABEL_CHAR)
	{
		if (ft_only_valid_chars((arg + 1), LABEL_CHARS))
			return (1);
		else
			return (0);
	}
	else if (ft_is_number(arg))
	{
		if (!(tmp = (char *)malloc(IND_SIZE + 1)))
			return (0);
		nb = ft_atol(arg);
		ft_add_to_tab(nb, tmp, IND_SIZE);
		*arg_c = tmp;
		return (1);
	}
	else
		return (0);
}

static int		ft_fill_arg(char *arg, char **arg_c, int arg_type, int dst)
{
	if (arg_type & T_REG)
		return (ft_fill_reg(arg, arg_c));
	else if (arg_type & T_DIR)
		return (ft_fill_dir(arg, arg_c, dst));
	else if (arg_type & T_IND)
		return (ft_fill_ind(arg, arg_c));
	else
		return (0);
}

/*
** Add the argument to the instruction's structure
** Return 0 if an error occur
*/

int				ft_add_arg(char *arg_str, int arg_nb, t_instr *instr,
						int arg_type)
{
	char	*arg;
	int		ret;
	int		dst;
	char	**arg_dst;

	if (!(arg = ft_strtrim(arg_str)) || *arg == '\0')
		return (0);
	dst = g_op_tab[(int)(instr->op_nbr)].dir_size_two;
	ret = 1;
	if (arg_nb == 0)
		arg_dst = &(instr->fst_arg);
	else if (arg_nb == 1)
		arg_dst = &(instr->scnd_arg);
	else if (arg_nb == 2)
		arg_dst = &(instr->thrd_arg);
	else
		ret = 0;
	if (ret)
	{
		(!(ft_fill_arg(arg, arg_dst, arg_type, dst))) ? ret = 0 :
			ft_update_arg_code(arg_nb, arg_type, instr);
	}
	free(arg);
	return (ret);
}
