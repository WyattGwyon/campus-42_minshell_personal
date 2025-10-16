/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_unset.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 03:42:19 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/16 07:04:47 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

#define ERROR_UNSET "minishell: export: `%s': not a valid identifier\n"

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
	int	exit_code;

	i = 1;
	exit_code = 0;
	while (args[i])
	{
		if (is_valid_unset_identifier(args[i]))
		{
			unset_env_var(data, args[i]);
			create_envp_array(data);
			exit_code = 0;
		}
		else if (args[i][0])
		{
			ft_dprintf(2, ERROR_UNSET, args[i]);
			exit_code = 1;
		}
		i++;
	}
	return (exit_code);
}
