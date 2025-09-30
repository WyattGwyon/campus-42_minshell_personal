/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_cwd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 04:24:39 by lde-medi          #+#    #+#             */
/*   Updated: 2025/09/30 17:18:28 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	init_cwd(t_mini_data	*data)
{
	char	*env_value;

	data->cwd = getcwd(NULL, 0);
	if (data->cwd == NULL)
	{
		env_value = get_env_var(data->env, "PWD");
		if (env_value)
		{
			data->cwd = safe_strdup(data, env_value);
			ft_dprintf(2, "minishell: warning: using PWD from env\n");
		}
		else
		{
			data->cwd = safe_strdup(data, "/");
			ft_dprintf(2, "minishell: warning: using root as cwd\n");
		}
	}
	set_env_var(data, "PWD", data->cwd, SH_VAR);
}
