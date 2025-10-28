/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 19:02:25 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/28 04:37:17 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static int	new_redir_loop(t_mini_data	*data, t_cmd *cmd, bool infile)
{
	int		i;
	int		in_out;
	int		fd;
	char	**arr;

	i = 0;
	in_out = ft_ternop_int(infile, STDIN_FILENO, STDOUT_FILENO);
	arr = ft_ternop(infile, cmd->infile, cmd->outfile);
	while (arr[i])
	{
		if (infile)
			fd = open(arr[i], O_RDONLY);
		else
			fd = open(arr[i], cmd->write_mode[i], 0644);
		if (fd < 0)
			return (ft_dprintf(2, EXEC_ERR_FILE, arr[i], strerror(errno)), 0);
		safe_dup2(data, fd, in_out);
		close(fd);
		if (infile && cmd->is_heredoc[i])
			unlink(arr[i]);
		i++;
	}
	return (1);
}

static int	new_redir(t_mini_data *data, t_cmd *cmd)
{
	if (cmd->infile)
	{
		if (!new_redir_loop(data, cmd, true))
			return (0);
	}
	if (cmd->outfile)
	{
		if (!new_redir_loop(data, cmd, false))
			return (0);
	}
	return (1);
}

int	builtin_null_cmd(t_mini_data *data, char **args)
{
	(void)data;
	(void)args;
	return (data->last_exit_code);
}

static void	load_builtin_array(int (*array[])(t_mini_data	*data, char **))
{
	array[NO_BLTIN] = NULL;
	array[ECHO_BLTIN] = builtin_echo;
	array[PWD_BLTIN] = builtin_pwd;
	array[EXIT_BLTIN] = builtin_exit;
	array[ENV_BLTIN] = builtin_env;
	array[UNSET_BLTIN] = builtin_unset;
	array[EXPORT_BLTIN] = builtin_export;
	array[CD_BLTIN] = builtin_cd;
	array[NULCMD_BLTIN] = builtin_null_cmd;
}

static int	new_builtin(t_mini_data	*data, t_cmd	*cmd)
{
	int	(*builtin_function[9])(t_mini_data *, char **);

	load_builtin_array(builtin_function);
	if (!new_redir(data, cmd))
		return (1);
	return (builtin_function[cmd->builtin](data, cmd->args));
}

static void	clean_and_exit(t_mini_data	*data, int exit_code)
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
	if (execve(cmd->cmd_path, cmd->args, data->envp) != 0)
	{
		ft_dprintf(2, EXEC_ERR_PERM, cmd->args[0]);
		clean_and_exit(data, 127);
	}
}

static void	handle_stdin(t_mini_data *data, int in_fd)
{
	if (in_fd != STDIN_FILENO)
	{
		safe_dup2(data, in_fd, STDIN_FILENO);
		close(in_fd);
	}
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

static void	get_final_status(t_mini_data *data, int status)
{
	if (WIFSIGNALED(status))
	{
		if (WTERMSIG(status) == SIGINT)
		{
			data->last_exit_code = 130;
			ft_printf("\n");
		}
		else if (WTERMSIG(status) == SIGQUIT)
		{
			data->last_exit_code = 131;
			ft_dprintf(2, EXEC_SIGQUIT_MSG);
		}
	}
	else
		data->last_exit_code = WEXITSTATUS(status);
	while (wait(NULL) > 0)
		;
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
