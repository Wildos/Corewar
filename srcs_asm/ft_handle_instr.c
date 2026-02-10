/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_handle_instr.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/02 11:05:56 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/14 14:39:20 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

/*
** Check if a string is the start of the other
** return 1 if true, 0 if false
*/

static int	ft_is_strt(char *str1, char *strt)
{
	int		i;

	i = 0;
	if (str1 == NULL || strt == NULL)
		return (0);
	while (str1[i] && strt[i] && (str1[i] == strt[i]))
	{
		i++;
	}
	if (strt[i] == '\0')
		return (1);
	return (0);
}

/*
** Return the corresponding number of the instruction
** Return -1 if an error occur
*/

static int	ft_get_instr(char *str)
{
	char	*tmp;
	int		i;

	if (!(tmp = ft_strtrim(str)))
		return (-1);
	i = 0;
	while (i < (OP_TAB_SIZE - 1))
	{
		if (ft_is_strt(tmp, g_op_tab[i].instruction))
		{
			free(tmp);
			return (i);
		}
		i++;
	}
	free(tmp);
	return (-1);
}

/*
** Break he instructions and add it to the prgm struct
** return 0 if  an error occur
** return 1 otherwise
*/

int			ft_handle_instr(char *str, t_prgm *prgm)
{
	int		i;

	i = ft_get_instr(str);
	if (!(i >= 0 && i < (OP_TAB_SIZE - 1)))
		return (0);
	i = ft_add_instr(str, i, prgm);
	return (i);
}
