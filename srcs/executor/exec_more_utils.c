/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_more_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 23:58:43 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/29 00:17:55 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static void	load_builtin_array(int (*array[])(t_mini_data	*data, char **));

int	new_builtin(t_mini_data	*data, t_cmd	*cmd)
{
	int	(*builtin_function[9])(t_mini_data *, char **);

	load_builtin_array(builtin_function);
	if (!new_redir(data, cmd))
		return (1);
	return (builtin_function[cmd->builtin](data, cmd->args));
}

void	handle_stdin(t_mini_data *data, int in_fd)
{
	if (in_fd != STDIN_FILENO)
	{
		safe_dup2(data, in_fd, STDIN_FILENO);
		close(in_fd);
	}
}

void	validate_path_and_exec(t_mini_data *data, t_cmd *cmd)
{
	struct stat	path_stat;

	if (stat(cmd->cmd_path, &path_stat) == 0)
	{
		if (S_ISDIR(path_stat.st_mode))
		{
			ft_dprintf(2, EXEC_ERR_DIR, cmd->args[0]);
			clean_and_exit(data, 126);
		}
	}
	if (execve(cmd->cmd_path, cmd->args, data->envp) != 0)
	{
		ft_dprintf(2, EXEC_ERR_FILE, cmd->args[0], strerror(errno));
		clean_and_exit(data, ft_ternop_int(errno == EACCES, 126, 127));
	}
}

void	get_final_status(t_mini_data *data, int status)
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
