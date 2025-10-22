/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 05:31:50 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/22 01:31:20 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

t_builtin	is_cmd_builtin(t_cmd *cmd)
{
	if (!cmd->args)
		return (NULCMD_BLTIN);
	if (ft_strcmp(cmd->args[0], "echo") == 0)
		return (ECHO_BLTIN);
	if (ft_strcmp(cmd->args[0], "pwd") == 0)
		return (PWD_BLTIN);
	if (ft_strcmp(cmd->args[0], "exit") == 0)
		return (EXIT_BLTIN);
	if (ft_strcmp(cmd->args[0], "env") == 0)
		return (ENV_BLTIN);
	if (ft_strcmp(cmd->args[0], "unset") == 0)
		return (UNSET_BLTIN);
	if (ft_strcmp(cmd->args[0], "export") == 0)
		return (EXPORT_BLTIN);
	if (ft_strcmp(cmd->args[0], "cd") == 0)
		return (CD_BLTIN);
	return (NO_BLTIN);
}

void	close_all_pipes(t_mini_data	*data)
{
	int	i;

	if (!data->exec.pipe)
		return ;
	i = 0;
	while (i < data->exec.cmd_num - 1)
	{
		if (data->exec.pipe[i][0] != -1)
			close(data->exec.pipe[i][0]);
		if (data->exec.pipe[i][1] != -1)
			close(data->exec.pipe[i][1]);
		i++;
	}
}

void	free_all_pipes(t_mini_data	*data)
{
	int	i;

	i = 0;
	while (i < data->exec.cmd_num - 1)
		if (data->exec.pipe[i])
			free(data->exec.pipe[i++]);
}

void	restore_std_fds(t_mini_data	*data)
{
	safe_dup2(data, data->exec.orig_stdin, STDIN_FILENO);
	close(data->exec.orig_stdin);
	safe_dup2(data, data->exec.orig_stdout, STDOUT_FILENO);
	close(data->exec.orig_stdout);
}

void	close_fd_array(int	*fd, int cmd_num)
{
	int	i;

	i = 0;
	while (i < cmd_num)
	{
		if (fd[i] != -1 && fd[i] > 2)
			close(fd[i]);
		i++;
	}
}
