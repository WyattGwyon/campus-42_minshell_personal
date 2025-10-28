/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 19:02:25 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/28 02:49:56 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static void	fork_all_commands(t_mini_data	*data, t_cmd	*cmd);
static void	child_process(t_mini_data	*data, t_cmd	*cmd, int i);
static void	get_last_exit_code(t_mini_data	*data);
static int	execute_builtin(t_mini_data	*data, t_cmd	*cmd, int i);

void	execute_commands(t_mini_data	*data)
{
	t_cmd	*cmd;

	if (data->commands)
	{
		init_exec(data);
		if (!data->commands)
			return (free_exec(&data->exec));
		cmd = data->commands;
		if (cmd && cmd->builtin && !cmd->next)
		{
			data->last_exit_code = execute_builtin(data, cmd, 0);
		}
		else
		{
			signal(SIGINT, SIG_IGN);
			fork_all_commands(data, cmd);
			get_last_exit_code(data);
			signal(SIGINT, handle_sigint);
		}
		restore_std_fds(data);
		free_exec(&data->exec);
	}
}

static int  new_redir(t_mini_data *data, t_cmd *cmd)
{
    int i;
    int fd;

    if (cmd->infile)
    {
        i = 0;
        while (cmd->infile[i])
        {
            fd = open(cmd->infile[i], O_RDONLY);
            if (fd < 0)
            {
                ft_dprintf(2, "minishell: %s: %s\n", cmd->infile[i], strerror(errno));
                return (0);
            }
            safe_dup2(data, fd, STDIN_FILENO);
            close(fd);
			if (cmd->is_heredoc[i])
				unlink(cmd->infile[i]);
            i++;
        }
    }
    if (cmd->outfile)
    {
        i = 0;
        while (cmd->outfile[i])
        {
            fd = open(cmd->outfile[i], cmd->write_mode[i], 0644);
            if (fd < 0)
            {
                ft_dprintf(2, "minishell: %s: %s\n", cmd->outfile[i], strerror(errno));
                return (0);
            }
            safe_dup2(data, fd, STDOUT_FILENO);
            close(fd);
            i++;
        }
    }
    return (1);
}

static int	new_builtin(t_mini_data	*data, t_cmd	*cmd)
{
	int	exit_code;

	if (!new_redir(data, cmd))
		return (1);
	if (cmd->builtin == NULCMD_BLTIN)
		return (0);
	if (cmd->builtin == CD_BLTIN)
		exit_code = builtin_cd(data, cmd->args);
	if (cmd->builtin == ECHO_BLTIN)
		exit_code = builtin_echo(data, cmd->args);
	if (cmd->builtin == ENV_BLTIN)
		exit_code = builtin_env(data, cmd->args);
	if (cmd->builtin == EXIT_BLTIN)
		exit_code = builtin_exit(data, cmd->args);
	if (cmd->builtin == EXPORT_BLTIN)
		exit_code = builtin_export(data, cmd->args);
	if (cmd->builtin == PWD_BLTIN)
		exit_code = builtin_pwd(data, cmd->args);
	if (cmd->builtin == UNSET_BLTIN)
		exit_code = builtin_unset(data, cmd->args);
	return (exit_code);
}

static void	child_logic(t_mini_data	*data, t_cmd	*cmd)
{
	signal(SIGQUIT, SIG_DFL);
	signal(SIGINT, SIG_DFL);
	if (cmd->builtin)
	{
		data->last_exit_code = new_builtin(data, cmd);
		clean_all_data(data);
		exit(data->last_exit_code);
	}
	if (!new_redir(data, cmd))
	{
		clean_all_data(data);
		exit(1);
	}
	cmd->cmd_path = get_cmd_path(data, cmd->args[0]);
	if (!cmd->cmd_path)
	{
		ft_dprintf(2, EXEC_ERR_CMDNF, cmd->args[0]);
		clean_all_data(data);
		exit(127);
	}
	if (execve(cmd->cmd_path, cmd->args, data->envp) != 0)
	{
		ft_dprintf(2, EXEC_ERR_PERM, cmd->args[0]);
		clean_all_data(data);
		exit(127);
	}
	clean_all_data(data);
	exit(data->last_exit_code);
}

int	pipeline(t_mini_data	*data, t_cmd	*cmd, int in_fd)
{
	int		pip[2];
	pid_t	pid;
	pid_t	last_pid;

	if (!cmd->next)
	{
		pid = safe_fork(data);
		if (pid == 0)
		{
			if (in_fd != STDIN_FILENO)
			{
				safe_dup2(data, in_fd, STDIN_FILENO);
				close(in_fd);
			}
			child_logic(data, cmd);
		}
		if (in_fd != STDIN_FILENO)
            close(in_fd);
		return (pid);
	}
	safe_pipe(data, pip);
	pid = safe_fork(data);
	if (pid == 0)
	{
		close(pip[R]);
		if (in_fd != STDIN_FILENO)
		{
			safe_dup2(data, in_fd, STDIN_FILENO);
			close(in_fd);
		}
		safe_dup2(data, pip[W], STDOUT_FILENO);
		close(pip[W]);
		child_logic(data,cmd);
	}
	close(pip[W]);
	if (in_fd != STDIN_FILENO)
        close(in_fd);
	last_pid = pipeline(data, cmd->next, pip[R]);
	waitpid(pid, NULL, 0);
	return (last_pid);
}

static void get_final_status(t_mini_data *data, int status)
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
			while (wait(NULL) > 0)
				;
			signal(SIGINT, handle_sigint);
		}
		restore_std_fds(data);
		free_exec(&data->exec);
	}
}

static void	fork_all_commands(t_mini_data	*data, t_cmd	*cmd)
{
	int	i;

	i = 0;
	safe_pipe(data, data->exec.err_p);
	while (i < data->exec.cmd_num && cmd)
	{
		if (i < data->exec.cmd_num - 1)
			safe_pipe(data, data->exec.p);
		data->exec.pid[i] = safe_fork(data);
		if (data->exec.pid[i] == 0)
			child_process(data, cmd, i);
		if (data->exec.prev_fd != -1)
			close(data->exec.prev_fd);
		if (i < data->exec.cmd_num - 1)
		{
			close(data->exec.p[W]);
			data->exec.prev_fd = data->exec.p[R];
		}
		i++;
		cmd = cmd->next;
	}
	if (data->exec.prev_fd != -1)
		close(data->exec.prev_fd);
	close(data->exec.err_p[W]);
}

static void	child_process(t_mini_data	*data, t_cmd	*cmd, int i)
{
	signal(SIGQUIT, SIG_DFL);
	signal(SIGINT, SIG_DFL);
	handle_pipes(data, i);
	if (cmd->builtin)
	{
		data->last_exit_code = execute_builtin(data, cmd, i);
		clean_all_data(data);
		exit(data->last_exit_code);
	}
	handle_redirections(data, cmd, i);
	cmd->cmd_path = get_cmd_path(data, cmd->args[0]);
	if (!cmd->cmd_path)
	{
		ft_dprintf(2, EXEC_ERR_CMDNF, cmd->args[0]);
		clean_all_data(data);
		exit(127);
	}
	if (execve(cmd->cmd_path, cmd->args, data->envp) != 0)
	{
		ft_dprintf(2, EXEC_ERR_PERM, cmd->args[0]);
		clean_all_data(data);
		exit(127);
	}
	clean_all_data(data);
	exit(data->last_exit_code);
}

static void	get_last_exit_code(t_mini_data	*data)
{
	int		i;
	int		status;

	i = 0;
	while (i < data->exec.cmd_num - 1)
		waitpid(data->exec.pid[i++], &status, 0);
	waitpid(data->exec.pid[i], &status, 0);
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
	print_pipeline_stderr(data);
}

static int	execute_builtin(t_mini_data	*data, t_cmd	*cmd, int i)
{
	int	exit_code;

	if (!handle_redirections(data, cmd, i))
		return (1);
	if (cmd->builtin == NULCMD_BLTIN)
		return (0);
	if (cmd->builtin == CD_BLTIN)
		exit_code = builtin_cd(data, cmd->args);
	if (cmd->builtin == ECHO_BLTIN)
		exit_code = builtin_echo(data, cmd->args);
	if (cmd->builtin == ENV_BLTIN)
		exit_code = builtin_env(data, cmd->args);
	if (cmd->builtin == EXIT_BLTIN)
		exit_code = builtin_exit(data, cmd->args);
	if (cmd->builtin == EXPORT_BLTIN)
		exit_code = builtin_export(data, cmd->args);
	if (cmd->builtin == PWD_BLTIN)
		exit_code = builtin_pwd(data, cmd->args);
	if (cmd->builtin == UNSET_BLTIN)
		exit_code = builtin_unset(data, cmd->args);
	return (exit_code);
}
