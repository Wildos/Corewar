/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_name_n_comment.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/10/05 18:47:54 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/05 11:47:47 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

static int	ft_is_strt(char *str1, char *strt)
{
	int		i;

	i = 0;
	while (str1[i] && strt[i] && (str1[i] == strt[i]))
	{
		i++;
	}
	if (strt[i] == '\0')
		return (1);
	return (0);
}

static int	ft_add_to_str(char *str, char *dst, int size)
{
	int		len;

	len = ft_strlen(dst);
	if (len >= size)
		return (0);
	while (len < size && *str)
	{
		dst[len] = *str;
		str++;
		len++;
	}
	if (*str == '\0')
		return (1);
	else
		return (0);
}

static int	ft_add_string(int fd, char *str, char *dst, int dst_size)
{
	char	tmp[8];

	ft_bzero(tmp, 8);
	while (*str && ft_isspace(*str))
		str++;
	if (*str == '\0')
	{
		while (tmp[0] != '"')
			if (read(fd, tmp, 1) <= 0)
				break ;
		if (read(fd, tmp, 1) <= 0)
			return (0);
	}
	else if (*str == '"')
		ft_add_to_str((str + 1), dst, dst_size);
	else
		return (0);
	while (tmp[0] != '"')
	{
		if (!ft_add_to_str(tmp, dst, dst_size))
			return (0);
		if (read(fd, tmp, 1) < 0)
			break ;
	}
	return ((tmp[0] == '\0') ? 0 : 1);
}

static int	ft_handle_attribut(int fd, char *tmp, int *flag, t_prgm *prgm)
{
	read(fd, (tmp + 1), 7);
	if (ft_is_strt(tmp, NAME_CMD_STRING) && !(*flag & 1))
	{
		if (ft_add_string(fd, &tmp[5], prgm->header.prog_name,
				PROG_NAME_LENGTH))
			*flag |= 1;
	}
	else if (ft_is_strt(tmp, COMMENT_CMD_STRING) && !(*flag & 2))
	{
		if (ft_add_string(fd, "", prgm->header.comment, COMMENT_LENGTH))
			*flag |= 2;
	}
	else
		return (0);
	return (1);
}

int			ft_get_name_n_comment(int fd, t_prgm *prgm)
{
	int		flag;
	char	tmp[9];

	flag = 0;
	ft_bzero(tmp, 9);
	while (flag != 3)
	{
		if (read(fd, tmp, 1) <= 0)
			return (0);
		if (tmp[0] == COMMENT_CHAR)
		{
			while (tmp[0] != '\n')
				read(fd, tmp, 1);
		}
		else if (tmp[0] == '.')
		{
			if (!ft_handle_attribut(fd, tmp, &flag, prgm))
				return (0);
		}
		else if (!ft_isspace(tmp[0]))
			return (0);
		ft_bzero(tmp, 8);
	}
	return (1);
}
