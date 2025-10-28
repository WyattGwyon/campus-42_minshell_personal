/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_env.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 03:45:41 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/28 23:59:47 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

int	builtin_env(t_mini_data	*data, char **args)
{
	t_env	*env;

	if (args[1] != NULL && ft_strcmp(args[1], "env") != 0)
	{
		ft_dprintf(2, ERR_ENV_ARGS_N);
		return (1);
	}
	env = data->env;
	while (env)
	{
		if (env->exp == SH_VAR && env->value)
			ft_dprintf(1, "%s=%s\n", env->name, env->value);
		env = env->next;
	}
	return (0);
}

int	builtin_null_cmd(t_mini_data *data, char **args)
{
	(void)data;
	(void)args;
	return (data->last_exit_code);
}
