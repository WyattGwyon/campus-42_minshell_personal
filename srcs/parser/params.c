/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   params.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/05 14:47:49 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/22 05:12:09 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static int		count_args(char	**args);
static void		realloc_cmd_args(t_mini_data	*data, t_cmd *cmd, int i);
static void		set_shell_params(t_mini_data	*data, t_cmd	*cmd);

void	find_shell_params_declarations(t_mini_data	*data)
{
	t_cmd	*cmd;
	int		i;

	cmd = data->commands;
	while (cmd)
	{
		i = 0;
		if (!cmd->args)
		{
			cmd = cmd->next;
			continue ;
		}
		while (check_export_syntax(cmd->args[i]))
			i++;
		if (cmd->args[i])
			realloc_cmd_args(data, cmd, i);
		else
			set_shell_params(data, cmd);
		cmd = cmd->next;
	}
}

static int	count_args(char	**args)
{
	int	len;

	len = 0;
	while (args[len])
		len++;
	return (len);
}

static void	realloc_cmd_args(t_mini_data	*data, t_cmd *cmd, int i)
{
	char	**new_args;
	int		j;

	j = 0;
	new_args = safe_calloc(data, count_args(cmd->args) - i + 1, sizeof(char *));
	while (cmd->args[i])
	{
		new_args[j] = safe_strdup(data, cmd->args[i]);
		j++;
		i++;
	}
	free_array(cmd->args);
	cmd->args = new_args;
}

static void	set_shell_params(t_mini_data	*data, t_cmd	*cmd)
{
	int		i;
	t_env	var;

	i = 0;
	while (check_export_syntax(cmd->args[i]))
	{
		var.name = parse_env_var_name(data, cmd->args[i]);
		var.value = parse_env_var_value(data, cmd->args[i]);
		set_env_var(data, var.name, var.value, SH_PARAM);
		ft_multifree(2, &var.name, &var.value);
		i++;
	}
	cmd->builtin = NULCMD_BLTIN;
}
