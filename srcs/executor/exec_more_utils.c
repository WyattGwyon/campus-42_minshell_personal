/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_more_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 00:25:39 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/23 00:27:33 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	handle_pipeline_stderr(t_mini_data	*data)
{
	safe_dup2(data, data->exec.err_p[W], STDERR_FILENO);
	close(data->exec.err_p[R]);
	close(data->exec.err_p[W]);
}

void	print_pipeline_stderr(t_mini_data	*data)
{
	ssize_t	bytes_rd;
	char	buffer[MAX_TOKEN_LEN + 1];

	bytes_rd = read(data->exec.err_p[R], buffer, MAX_TOKEN_LEN);
	while (bytes_rd > 0)
	{
		buffer[bytes_rd] = 0;
		ft_dprintf(2, "%s", buffer);
		bytes_rd = read(data->exec.err_p[R], buffer, MAX_TOKEN_LEN);
	}
	close(data->exec.err_p[R]);
}
