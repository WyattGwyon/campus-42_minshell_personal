/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 03:40:12 by lde-medi          #+#    #+#             */
/*   Updated: 2025/09/25 01:59:32 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

#define ERROR_EXPORT "minishell: export: `%s': not a valid identifier\n"

static void	handle_export_var(t_mini_data *data, char *arg);

int	builtin_export(t_mini_data	*data, char	**args)
{
	int		i;
	int		j;
	int		exit_code;

	i = 1;
	exit_code = 0;
	while (args[i])
	{
		j = 0;
		while (args[i][j] && (ft_isalnum(args[i][j]) || args[i][j] == '_'))
			j++;
		if (!args[i][j] || check_export_syntax(args[i]))
			handle_export_var(data, args[i]);
		else
		{
			ft_dprintf(2, ERROR_EXPORT, args[i]);
			exit_code = 1;
		}
		i++;
	}
	convert_env_list_to_array(data);
	return (exit_code);
}

static void	handle_export_var(t_mini_data *data, char *arg)
{
	t_env	var;
	t_env	*tmp;

	var.name = parse_env_var_name(data, arg);
	if (check_export_syntax(arg))
	{
		var.value = parse_env_var_value(data, arg);
		set_env_var(data, var.name, var.value, SH_VAR);
		free(var.value);
	}
	else
	{
		tmp = find_env_var(data->env, var.name);
		if (tmp)
		{
			var.value = safe_strdup(data, tmp->value);
			set_env_var(data, var.name, var.value, SH_VAR);
			free(var.value);
		}
		else
			set_env_var(data, var.name, NULL, SH_VAR);
	}
	free(var.name);
}

int	check_export_syntax(const char	*str)
{
	int	i;
	int	equals;

	i = 0;
	equals = 0;
	if (!str || !str[0])
		return (0);
	while (str[i] && !ft_isspace(str[i]))
	{
		if (str[i] == '=' && i == 0)
			return (0);
		if (!ft_isalnum(str[i]) && str[i] != '_'
			&& str[i] != '=' && equals == 0)
			return (0);
		if (str[i] == '=')
			equals++;
		i++;
	}
	if (equals == 0)
		return (0);
	return (1);
}

char	*parse_env_var_name(t_mini_data	*data, const char	*str)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != '=')
		i++;
	return (safe_substr(data, str, 0, i));
}

char	*parse_env_var_value(t_mini_data	*data, const char	*str)
{
	int	i;

	i = 0;
	while (str[i] != '=')
		i++;
	return (safe_substr(data, str, i + 1, ft_strlen(str) - (i + 1)));
}
