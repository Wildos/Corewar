/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_handle_args.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/03 12:01:53 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/05 12:22:37 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

static int	ft_is_valid_arg(int op_nb, int arg_nb, char *str)
{
	char		*arg;
	int			res;

	arg = ft_strtrim(str);
	res = 0;
	if ((g_op_tab[op_nb].coding_byte[arg_nb] & T_REG)
			&& ft_is_register(arg))
		res = T_REG;
	else if ((g_op_tab[op_nb].coding_byte[arg_nb] & T_DIR)
			&& ft_is_direct(arg))
		res = T_DIR;
	else if ((g_op_tab[op_nb].coding_byte[arg_nb] & T_IND)
			&& ft_is_indirect(arg))
		res = T_IND;
	free(arg);
	return (res);
}

/*
** Check the arguments and add them is they are all valid ones
** Return 0 if an error occur, like an invalid argument
** Return a positive number otherwise
*/

int			ft_handle_args(char *str, int op_nb, t_instr *instr)
{
	int		i;
	char	**tab;
	int		tmp;

	i = 0;
	tmp = ft_strlen(g_op_tab[op_nb].instruction);
	if (ft_strchar_count(&(str[tmp]), ',') != (g_op_tab[op_nb].arg_nbr))
		return (0);
	tab = ft_strsplit(&(str[tmp]), ',');
	if (tab == NULL)
		return (0);
	while (tmp > 0 && tab[i])
	{
		if (!(tmp = ft_is_valid_arg(op_nb, i, tab[i])))
			tmp = 0;
		if (tmp != 0 && !(ft_add_arg(tab[i], i, instr, tmp)))
			tmp = 0;
		i++;
	}
	i = -1;
	while (tab[++i])
		free(tab[i]);
	free(tab);
	return (!(!tmp));
}
