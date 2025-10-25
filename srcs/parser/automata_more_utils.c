/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   automata_more_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 03:40:08 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/25 03:44:20 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	automa_rmv_pipe(t_mini_data *data, t_cmd	*cmd)
{
	(void)cmd;
	shift_token(&data->tokens);
}

void	automa_takes_a_break(t_mini_data	*data, t_cmd	*cmd)
{
	(void)cmd;
	(void)data;
}
