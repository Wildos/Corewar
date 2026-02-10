/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   asm.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zakboudi <zakboudi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/09/11 15:30:39 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/05 12:33:47 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ASM_H
# define ASM_H

# include <stdio.h>
# include <string.h>
# include <sys/errno.h>

# include "libft.h"
# include "op.h"

typedef struct		s_label
{
	char			*name;
	int				address;
}					t_label;

typedef struct		s_instr
{
	char			*str;
	int				pc;
	char			op_nbr;
	char			args_code;
	char			*fst_arg;
	char			*scnd_arg;
	char			*thrd_arg;
}					t_instr;

typedef struct		s_prgm
{
	t_header		header;
	t_list			*inst_start;
	t_list			*label_start;
}					t_prgm;

char				*ft_extract_comment(char *str);
int					ft_only_valid_chars(char *str, char *valid_chars);
int					ft_strsplit_count(char *str, char c);
int					ft_contain_label(char *str);
char				*ft_extract_label(char *str, t_prgm *prgm);

void				ft_add_to_tab(long nb, char *tab, int size);

int					ft_add_label_args(t_instr *instr, t_prgm *prgm);

void				ft_print_error_join(char *str, char *str2);
void				ft_perror_join(char *str, char *var, char *str2);

int					ft_is_number(char *str);

int					ft_only_valid_chars(char *str, char *valid_chars);

int					ft_add_arg(char *arg_str, int arg_nb, t_instr *instr,
						int arg_type);

int					ft_is_register(char *arg);
int					ft_is_direct(char *arg);
int					ft_is_indirect(char *arg);

int					ft_strchar_count(char *str, char c);

int					ft_handle_args(char *str, int op_nb, t_instr *instr);

void				ft_update_arg_code(int arg_nb, int arg_type,
						t_instr *instr);
int					ft_add_instr(char *str, int op_nb, t_prgm *prgm);
int					ft_handle_instr(char *str, t_prgm *prgm);

int					ft_handle_label_args(t_prgm *prgm);

int					ft_get_name_n_comment(int fd, t_prgm *prgm);

char				*ft_replace_s_to_cor(char *str, char *s);
void				ft_write_binary(int fd, t_prgm *prgm);

void				ft_free_struct(t_prgm *prgm);

int					ft_tokenize(int fd, t_prgm *prgm);

#endif
