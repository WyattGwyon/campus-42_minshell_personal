/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_unset.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 03:42:19 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/20 23:55:33 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static int	is_valid_unset_identifier(char *arg)
{
	while (*arg)
	{
		if (!ft_isalnum(*arg) && *arg != '_')
			return (0);
		arg++;
	}
	return (1);
}

int	builtin_unset(t_mini_data	*data, char	**args)
{
	int	i;

	i = 1;
	while (args[i])
	{
		if (is_valid_unset_identifier(args[i]))
		{
			unset_env_var(data, args[i]);
			create_envp_array(data);
		}
		i++;
	}
	return (0);
}
