/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 02:46:26 by lde-medi          #+#    #+#             */
/*   Updated: 2025/09/23 03:12:51 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	handle_pipes(t_mini_data	*data, int i)
{
	if (data->exec.cmd_num > 1)
	{
		if (i > 0)
			safe_dup2(data, data->exec.pipe[i - 1][0], STDIN_FILENO);
		if (i < data->exec.cmd_num - 1)
			safe_dup2(data, data->exec.pipe[i][1], STDOUT_FILENO);
		close_all_pipes(data);
	}
}
