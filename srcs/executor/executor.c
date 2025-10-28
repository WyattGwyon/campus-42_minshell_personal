/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 19:02:25 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/29 00:04:49 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	clean_and_exit(t_mini_data	*data, int exit_code)
{
	clean_all_data(data);
	exit(exit_code);
}

static void	child_logic(t_mini_data	*data, t_cmd	*cmd)
{
	signal(SIGQUIT, SIG_DFL);
	signal(SIGINT, SIG_DFL);
	if (cmd->builtin)
	{
		data->last_exit_code = new_builtin(data, cmd);
		clean_and_exit(data, data->last_exit_code);
	}
	if (!new_redir(data, cmd))
		clean_and_exit(data, 1);
	cmd->cmd_path = get_cmd_path(data, cmd->args[0]);
	if (!cmd->cmd_path)
	{
		ft_dprintf(2, EXEC_ERR_CMDNF, cmd->args[0]);
		clean_and_exit(data, 127);
	}
	validate_path_and_exec(data, cmd);
}

static int	last_cmd(t_mini_data *data, t_cmd *cmd, int in_fd)
{
	int	pid;

	pid = safe_fork(data);
	if (pid == 0)
	{
		handle_stdin(data, in_fd);
		child_logic(data, cmd);
	}
	if (in_fd != STDIN_FILENO)
		close(in_fd);
	return (pid);
}

int	pipeline(t_mini_data	*data, t_cmd	*cmd, int in_fd)
{
	int		pip[2];
	pid_t	pid;
	pid_t	last_pid;

	if (!cmd->next)
		return (last_cmd(data, cmd, in_fd));
	safe_pipe(data, pip);
	pid = safe_fork(data);
	if (pid == 0)
	{
		close(pip[R]);
		handle_stdin(data, in_fd);
		safe_dup2(data, pip[W], STDOUT_FILENO);
		close(pip[W]);
		child_logic(data, cmd);
	}
	close(pip[W]);
	if (in_fd != STDIN_FILENO)
		close(in_fd);
	last_pid = pipeline(data, cmd->next, pip[R]);
	waitpid(pid, NULL, 0);
	return (last_pid);
}

void	new_execute_commands(t_mini_data	*data)
{
	int		status;
	int		last_pid;
	t_cmd	*cmd;

	if (data->commands)
	{
		init_exec(data);
		if (!data->commands)
			return (free_exec(&data->exec));
		cmd = data->commands;
		if (cmd && cmd->builtin && !cmd->next)
		{
			data->last_exit_code = new_builtin(data, cmd);
		}
		else
		{
			signal(SIGINT, SIG_IGN);
			last_pid = pipeline(data, cmd, STDIN_FILENO);
			waitpid(last_pid, &status, 0);
			get_final_status(data, status);
			signal(SIGINT, handle_sigint);
		}
		restore_std_fds(data);
		free_exec(&data->exec);
	}
}
