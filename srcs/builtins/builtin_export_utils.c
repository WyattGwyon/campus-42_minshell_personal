/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 03:52:38 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/17 03:55:11 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static void	sort_env(char	**env)
{
	int		i;
	bool	is_sort;
	char	*tmp;

	is_sort = false;
	while (!is_sort)
	{
		is_sort = true;
		i = 0;
		while (env[i])
		{
			if (env[i + 1] && ft_strcmp(env[i], env[i + 1]) > 0)
			{
				tmp = env[i + 1];
				env[i + 1] = env[i];
				env[i] = tmp;
				is_sort = false;
			}
			i++;
		}
	}
}

void	print_sorted_env(t_mini_data	*data)
{
	int		len;
	char	**list;

	while (data->envp[len])
		len++;
	list = safe_calloc(data, len + 1, sizeof(char *));
	len = 0;
	while (data->envp[len])
	{
		list[len] = data->envp[len];
		len++;
	}
	sort_env(list);
	len = 0;
	while (list[len])
		ft_dprintf(1, "declare -x %s\n", list[len++]);
	free(list);
}
