/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_exec.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 05:37:12 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/28 03:34:14 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static char	**get_all_paths(t_mini_data	*data);

void	init_exec(t_mini_data	*data)
{
	t_exec	*exec;

	exec = &data->exec;
	ft_bzero(exec, sizeof(t_exec));
	exec->orig_stdin = safe_dup(data, STDIN_FILENO);
	exec->orig_stdout = safe_dup(data, STDOUT_FILENO);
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
