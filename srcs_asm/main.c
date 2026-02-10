/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zakboudi <zakboudi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/09/11 15:25:18 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/09 15:48:29 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"
#include <fcntl.h>
#include <unistd.h>

static void		ft_add_magic(unsigned int *magic)
{
	*magic = 0;
	*magic = ((COREWAR_EXEC_MAGIC >> 24) & 0xff)
		| ((COREWAR_EXEC_MAGIC & 0xff00) << 8)
		| ((COREWAR_EXEC_MAGIC >> 8) & 0xff00)
		| ((COREWAR_EXEC_MAGIC & 0xff) << 24);
}

static int		check_arg(char *str)
{
	int		i;

	i = 0;
	while (str[i])
		i++;
	return ((str[--i] == 's' && str[--i] == '.') ? 0 : 1);
}

static int		ft_fill_prgm(t_prgm *prgm, int fd_input, char *input_file)
{
	int		fd_output;
	int		ret;
	char	*output;

	ret = 1;
	if (ft_tokenize(fd_input, prgm) && ft_handle_label_args(prgm))
	{
		output = ft_replace_s_to_cor(input_file, ".cor");
		if ((fd_output = open(output, O_WRONLY | O_CREAT
							| O_TRUNC, 0666)) < 0)
		{
			ft_perror_join("Error: opening file \"", input_file, "\"");
			return (0);
		}
		ft_write_binary(fd_output, prgm);
		close(fd_output);
		ft_printf("Output file : %s\n", output);
		free(output);
		ret = 0;
	}
	else
		ft_printf("Error: during parsing of file\n");
	return (ret);
}

/*
** 0 tout nickel
** 1 une erreur
*/

static int		ft_make_binary(t_prgm *prgm, char *input_file)
{
	int		ret;
	int		fd_input;

	ret = 1;
	if (check_arg(input_file) == 1)
	{
		ft_print_error_join("Error: invalid argument: ", input_file);
		return (0);
	}
	fd_input = open(input_file, O_RDONLY);
	if (fd_input < 0)
	{
		ft_perror_join("Error: opening input file \"", input_file, "\"");
		return (0);
	}
	ft_bzero(&(prgm->header), sizeof(t_header));
	ft_add_magic(&(prgm->header.magic));
	prgm->inst_start = NULL;
	prgm->label_start = NULL;
	ret = ft_fill_prgm(prgm, fd_input, input_file);
	close(fd_input);
	ft_free_struct(prgm);
	return (ret);
}

int				main(int argc, char **argv)
{
	t_prgm	prgm;
	int		i;

	i = 1;
	if (argc >= 2)
	{
		while (i < argc)
		{
			ft_make_binary(&prgm, argv[i]);
			i++;
		}
	}
	else
	{
		ft_printf("usage: %s file_to_compile.s\n", argv[0]);
	}
	return (0);
}
