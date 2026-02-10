/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_add_label_args.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/05 14:38:32 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/05 11:00:22 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

static char	*ft_get_arg(t_instr *instr, int nb)
{
	int		i;
	char	**tab;
	char	*res;

	i = ft_strlen(g_op_tab[(int)(instr->op_nbr)].instruction);
	tab = ft_strsplit(&instr->str[i], ',');
	if (tab == NULL)
		return (NULL);
	i = 0;
	while (i < nb && tab[i] != NULL)
		i++;
	if (i == nb)
	{
		res = ft_strtrim(tab[nb]);
	}
	else
		return (NULL);
	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
	return (res);
}

/*
** Return the address of the label
** Return -1 if an error occur
*/

static int	ft_get_label_address(char *arg, t_prgm *prgm)
{
	t_list		*tl;
	t_label		*lb;

	tl = prgm->label_start;
	while (tl)
	{
		if (!(lb = (t_label *)tl->content))
			return (-1);
		if (!ft_strcmp(lb->name, arg))
			return (lb->address);
		tl = tl->next;
	}
	return (-1);
}

static int	ft_fill_label_arg(t_instr *instr, int nb, int addr, int arg_type)
{
	char	*tmp;
	int		size;

	if (arg_type == T_DIR && g_op_tab[(int)instr->op_nbr].dir_size_two)
		size = 2;
	else if (arg_type == T_DIR)
		size = DIR_SIZE;
	else if (arg_type == T_IND)
		size = IND_SIZE;
	else
		return (0);
	if (!(tmp = (char *)malloc(size + 1)))
		return (0);
	ft_add_to_tab((long)addr, tmp, size);
	if (nb == 1)
		instr->fst_arg = tmp;
	else if (nb == 2)
		instr->scnd_arg = tmp;
	else if (nb == 3)
		instr->thrd_arg = tmp;
	else
		return (0);
	return (1);
}

static int	ft_add_label_arg(t_instr *instr, t_prgm *prgm, int nb)
{
	char	*arg;
	int		addr;
	int		ret;

	ret = 0;
	if (!(arg = ft_get_arg(instr, nb - 1)))
		return (0);
	if (ft_is_direct(arg))
	{
		if ((addr = ft_get_label_address((arg + 2), prgm)) != -1)
		{
			ft_fill_label_arg(instr, nb, (addr - instr->pc), T_DIR);
			instr->args_code |= DIR_CODE << (2 * (2 + 2 - nb));
			ret = 1;
		}
	}
	else if (ft_is_indirect(arg))
		if ((addr = ft_get_label_address((arg + 1), prgm)) != -1)
		{
			ft_fill_label_arg(instr, nb, (addr - instr->pc), T_IND);
			instr->args_code |= IND_CODE << (2 * (2 + 2 - nb));
			ret = 1;
		}
	free(arg);
	return (ret);
}

/*
** Check every arguments and handle them if they are label ones
** Return 1 if succeed
** Return 0 otherwise
*/

int			ft_add_label_args(t_instr *instr, t_prgm *prgm)
{
	int		i;

	i = g_op_tab[(int)(instr->op_nbr)].arg_nbr;
	if (instr->fst_arg == NULL && i >= 1)
		if (!(ft_add_label_arg(instr, prgm, 1)))
			return (0);
	if (instr->scnd_arg == NULL && i >= 2)
		if (!(ft_add_label_arg(instr, prgm, 2)))
			return (0);
	if (instr->thrd_arg == NULL && i >= 3)
		if (!(ft_add_label_arg(instr, prgm, 3)))
			return (0);
	return (1);
}
