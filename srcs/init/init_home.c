/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_home.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 04:08:22 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/14 19:32:47 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	init_home(t_mini_data	*data)
{
	t_env	*home;

	home = get_env_var(data->env, "HOME");
	if (!home || !home->value)
	{
		set_env_var(data, "HOME", "/", SH_VAR);
		ft_dprintf(2, "minishell: Could not find HOME, "
			"setting HOME '/' as fallback\n");
	}
}
