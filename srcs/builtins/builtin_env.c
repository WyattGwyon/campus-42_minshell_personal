/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_env.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 03:45:41 by lde-medi          #+#    #+#             */
/*   Updated: 2025/09/24 02:46:45 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

int	builtin_env(t_mini_data	*data, char **args)
{
	t_env	*env;

	if (args[1] != NULL)
	{
		ft_dprintf(2, "env: too many arguments\n");
		return (1);
	}
	env = data->env;
	while (env)
	{
		if (env->export == SH_VAR && env->value)
			ft_dprintf(1, "%s=%s\n", env->name, env->value);
		env = env->next;
	}
	return (0);
}
