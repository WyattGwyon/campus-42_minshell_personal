/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_ops.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 03:51:12 by lde-medi          #+#    #+#             */
/*   Updated: 2025/09/25 01:27:20 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static void	remove_env_node(t_mini_data	*data, t_env	*current, t_env	*prev);

int	set_env_var(t_mini_data	*data, const char
			*name, const char	*value, int export)
{
	t_env	*existing;
	t_env	*new_var;

	if (!name)
		return (0);
	existing = find_env_var(data->env, name);
	if (existing)
	{
		update_env_var_value(data, existing, value, export);
		return (1);
	}
	new_var = create_env_var(data, name, value, export);
	append_to_list((void **)&data->env, new_var, offsetof(t_env, next));
	return (1);
}

int	unset_env_var(t_mini_data	*data, const char	*name)
{
	t_env		*current;
	t_env		*prev;
	int			len;

	if (!name || !data->env)
		return (0);
	len = 0;
	while (name[len] && (name[len] == '_' || ft_isalnum(name[len])))
		len++;
	current = data->env;
	prev = NULL;
	while (current)
	{
		if (ft_strncmp(current->name, (char *)name, len) == 0
			&& ft_strlen(current->name) == len)
		{
			remove_env_node(data, current, prev);
			return (1);
		}
		prev = current;
		current = current->next;
	}
	return (0);
}

char	*get_env_var(t_env	*env, char	*name)
{
	int			len;
	t_env		*tmp;

	len = 0;
	tmp = env;
	while (name[len] && (name[len] == '_' || ft_isalnum(name[len])))
		len++;
	while (tmp)
	{
		if (ft_strncmp(tmp->name, name, len) == 0
			&& ft_strlen(tmp->name) == len)
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}

static void	remove_env_node(t_mini_data	*data, t_env	*current, t_env	*prev)
{
	if (prev)
		prev->next = current->next;
	else
		data->env = current->next;
	free_env_var(current);
}
