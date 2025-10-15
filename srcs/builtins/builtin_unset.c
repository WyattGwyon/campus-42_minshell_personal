/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_unset.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 03:42:19 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/15 07:12:50 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

#define ERROR_UNSET "minishell: export: `%s': not a valid identifier\n"

int	builtin_unset(t_mini_data	*data, char	**args)
{
	int	i;
	int	exit_code;

	i = 1;
	exit_code = 0;
	while (args[i])
	{
		if (is_valid_var_name(args[i]))
		{
			unset_env_var(data, args[i]);
			create_envp_array(data);
			exit_code = 0;
		}
		else
		{
			ft_dprintf(2, ERROR_UNSET, args[i]);
			exit_code = 1;
		}
		i++;
	}
	return (exit_code);
}

