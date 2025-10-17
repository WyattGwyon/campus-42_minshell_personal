/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 03:52:38 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/17 07:47:38 by lde-medi         ###   ########.fr       */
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
	t_env	*tmp;
	int		i;
	char	**list;

	list = safe_calloc(data, env_list_len(data->env) + 1, sizeof(char *));
	i = 0;
	tmp = data->env;
	while (tmp)
	{
		if (tmp->export == SH_VAR)
		{
			if (tmp->value)
				list[i] = ft_join_n_str(tmp->name,
						"=", "\"", tmp->value, "\"", NULL);
			else
				list[i] = safe_strdup(data, tmp->name);
			i++;
		}
		tmp = tmp->next;
	}
	sort_env(list);
	i = 0;
	while (list[i])
		ft_dprintf(1, "declare -x %s\n", list[i++]);
	free_array(list);
}
