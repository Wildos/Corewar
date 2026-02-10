/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_extract_label.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/09/28 18:54:03 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/05 12:14:22 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

/*
** Return if a label with the same name already exist
** return 1 if a label is found
*/

int			ft_label_exist(t_prgm *prgm, char *label_name)
{
	t_list		*lb_l;

	lb_l = prgm->label_start;
	while (lb_l != NULL)
	{
		if (ft_strcmp(((t_label *)(lb_l->content))->name, label_name) == 0)
			return (1);
		lb_l = lb_l->next;
	}
	return (0);
}

/*
** Add the label to the label_list
** set his name and adress
** return 0 if an error occur
** return 1 otherwhise
*/

int			ft_add_label(t_prgm *prgm, char *label_name)
{
	t_list	*lb_l;
	t_label	*lb;
	t_list	*tmp_l;

	if (ft_label_exist(prgm, label_name))
		return (0);
	lb_l = prgm->label_start;
	if (!(lb = (t_label*)malloc(sizeof(t_label))))
		return (0);
	lb->name = label_name;
	lb->address = prgm->header.prog_size;
	if (!(tmp_l = (t_list*)malloc(sizeof(t_list))))
		return (0);
	tmp_l->content = lb;
	tmp_l->next = NULL;
	if (lb_l == NULL)
		prgm->label_start = tmp_l;
	else
	{
		while (lb_l->next != NULL)
			lb_l = lb_l->next;
		lb_l->next = tmp_l;
	}
	return (1);
}

char		*ft_handle_ex_label(char *str, t_prgm *prgm)
{
	char		*tmp;
	char		*res;

	tmp = ft_strchr(str, LABEL_CHAR);
	if (tmp == NULL || tmp[0] == '\0')
		return (NULL);
	if (!(res = ft_strsub(str, 0, (tmp - str))))
		return (NULL);
	if (!ft_add_label(prgm, res))
	{
		ft_print_error_join("Error invalid label : ", str);
		return (NULL);
	}
	if (tmp[1] == '\0')
		return (ft_strdup(""));
	else
		return (ft_strtrim((tmp + 1)));
}

char		*ft_extract_label(char *str, t_prgm *prgm)
{
	int		ret;
	char	*res;

	ret = ft_contain_label(str);
	if (ret == 1)
	{
		res = ft_handle_ex_label(str, prgm);
		if (res == NULL)
		{
			free(str);
			return (NULL);
		}
	}
	else
		res = ft_strtrim(str);
	free(str);
	return (res);
}
