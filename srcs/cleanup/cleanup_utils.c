/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 23:52:50 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/22 02:20:00 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	free_array(char	**arr)
{
	int	i;

	if (arr)
	{
		i = 0;
		while (arr[i])
		{
			free(arr[i]);
			i++;
		}
		free(arr);
	}
}

void	free_cwd(t_mini_data	*data)
{
	ft_multifree(2, &data->cwd, &data->oldpwd);
}

void	free_prompt_data(t_prompt_d	*prompt_d)
{
	ft_multifree(2, &prompt_d->prompt, &prompt_d->line);
}

void	free_cmd(t_cmd	**cmd)
{
	free_array((*cmd)->outfile);
	free_array((*cmd)->infile);
	free_array((*cmd)->args);
	ft_multifree(4, &(*cmd)->is_heredoc, &(*cmd)->write_mode,
		&(*cmd)->cmd_path, cmd);
}

void	free_exec(t_mini_data	*data, t_exec	*exec)
{
	if (exec->orig_stdin > 2)
		close(exec->orig_stdin);
	if (exec->orig_stdout > 2)
		close(exec->orig_stdout);
	if (exec->in_fd)
	{
		close_fd_array(exec->in_fd, exec->cmd_num);
		free(exec->in_fd);
	}
	if (exec->out_fd)
	{
		close_fd_array(exec->out_fd, exec->cmd_num);
		free(exec->out_fd);
	}
	if (exec->pipe)
	{
		close_all_pipes(data);
		free_all_pipes(data);
		free(exec->pipe);
	}
	if (exec->pid)
		free(exec->pid);
	if (exec->all_paths)
		free_array(exec->all_paths);
	ft_bzero(exec, sizeof(t_exec));
}
