/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 03:53:28 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/21 03:19:50 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

t_env	*get_env_var(t_env *env, char	*name)
{
	t_env		*tmp;
	int			len;

	if (!name)
		return (NULL);
	len = 0;
	while (name[len] && (name[len] == '_' || ft_isalnum(name[len])))
		len++;
	tmp = env;
	while (tmp)
	{
		if (ft_strncmp(tmp->name, (char *)name, len) == 0
			&& ft_strlen(tmp->name) == len)
			return (tmp);
		tmp = tmp->next;
	}
	return (NULL);
}

t_env	*create_env_var(t_mini_data	*data,
			const char *name, const char *value, bool exp)
{
	t_env	*new_var;

	new_var = safe_calloc(data, 1, sizeof(t_env));
	new_var->exp = exp;
	new_var->name = safe_strdup(data, name);
	if (value)
		new_var->value = safe_strdup(data, value);
	else
		new_var->value = NULL;
	return (new_var);
}

void	update_env_var_value(t_mini_data	*data,
		t_env *env_var, const char *value, bool exp)
{
	if (env_var->exp != SH_VAR)
		env_var->exp = exp;
	if (env_var->value)
		free(env_var->value);
	if (value)
		env_var->value = safe_strdup(data, value);
	else
		env_var->value = NULL;
}

void	free_env_var(t_env *env_var)
{
	ft_multifree(2, &(env_var)->name, &(env_var)->value);
	free(env_var);
}

int	env_list_len(t_env	*env)
{
	int			len;
	t_env		*list;

	list = env;
	len = 0;
	while (list)
	{
		if (list->exp == SH_VAR)
			len++;
		list = list->next;
	}
	return (len);
}
