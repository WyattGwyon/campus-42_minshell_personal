/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_exec.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 05:37:12 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/21 01:58:15 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static char	**get_all_paths(t_mini_data	*data);
static int	count_commands(t_cmd	*cmd);

void	init_exec(t_mini_data	*data)
{
	int		i;
	t_exec	*exec;

	exec = &data->exec;
	ft_bzero(exec, sizeof(t_exec));
	exec->cmd_num = count_commands(data->commands);
	exec->orig_stdin = safe_dup(data, STDIN_FILENO);
	exec->orig_stdout = safe_dup(data, STDOUT_FILENO);
	exec->in_fd = safe_calloc(data, exec->cmd_num, sizeof(int));
	exec->out_fd = safe_calloc(data, exec->cmd_num, sizeof(int));
	if (exec->cmd_num > 1)
	{
		exec->pipe = safe_calloc(data, exec->cmd_num - 1, sizeof(int *));
		i = 0;
		while (i < exec->cmd_num - 1)
		{
			exec->pipe[i] = safe_calloc(data, 2, sizeof(int));
			safe_pipe(data, exec->pipe[i++]);
		}
	}
	exec->pid = safe_calloc(data, exec->cmd_num, sizeof(int));
	exec->all_paths = get_all_paths(data);
	process_heredocs(data, exec);
}

static char	**get_all_paths(t_mini_data	*data)
{
	char	**all_paths;
	t_env	*var;

	var = get_env_var(data->env, "PATH");
	if (!var || !var->value)
	{
		all_paths = safe_calloc(data, 1, sizeof(char *));
		return (all_paths);
	}
	else
		all_paths = safe_split(data, var->value, ':');
	return (all_paths);
}

static int	count_commands(t_cmd	*cmd)
{
	int	len;

	len = 0;
	while (cmd)
	{
		len++;
		cmd = cmd->next;
	}
	return (len);
}
