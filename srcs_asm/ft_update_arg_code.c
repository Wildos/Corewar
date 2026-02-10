/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_update_arg_code.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tfernand <tfernand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2018/11/05 10:47:38 by tfernand          #+#    #+#             */
/*   Updated: 2018/11/05 10:47:41 by tfernand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

void	ft_update_arg_code(int arg_nb, int arg_type, t_instr *instr)
{
	if (arg_type & T_REG)
		instr->args_code |= REG_CODE << (2 * (1 + 2 - arg_nb));
	else if (arg_type & T_DIR)
		instr->args_code |= DIR_CODE << (2 * (1 + 2 - arg_nb));
	else if (arg_type & T_IND)
		instr->args_code |= IND_CODE << (2 * (1 + 2 - arg_nb));
}
