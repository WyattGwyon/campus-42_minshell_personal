/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 05:31:50 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/23 00:30:08 by lde-medi         ###   ########.fr       */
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

void	handle_pipes(t_mini_data *data, int i)
{
	if (data->exec.prev_fd != -1)
	{
		safe_dup2(data, data->exec.prev_fd, STDIN_FILENO);
		close(data->exec.prev_fd);
	}
	if (i < data->exec.cmd_num - 1)
	{
		safe_dup2(data, data->exec.p[W], STDOUT_FILENO);
		close(data->exec.p[R]);
		close(data->exec.p[W]);
	}
	handle_pipeline_stderr(data);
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

char	*get_cmd_path(t_mini_data *data, char	*cmd_name)
{
	int		i;
	char	*path;

	if (!cmd_name)
		return (ft_strdup(""));
	if (access(cmd_name, X_OK) == 0 || ft_strchr(cmd_name, '/') != NULL)
		return (ft_strdup(cmd_name));
	i = 0;
	path = NULL;
	if (!data->exec.all_paths)
		return (ft_strdup(cmd_name));
	while (data->exec.all_paths[i])
	{
		path = ft_join_n_str(data->exec.all_paths[i++], "/", cmd_name, NULL);
		if (!path)
			exit_with_error(data, "ft_join_n_str");
		if (access(path, X_OK) == 0)
			return (path);
		free(path);
	}
	return (NULL);
}
