/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_shell.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 20:21:53 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/16 07:36:43 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static void	init_environment_from_envp(t_mini_data	*data, char	**envp);

void	init_minishell_data(t_mini_data	*data, char **envp)
{
	ft_bzero(data, sizeof(t_mini_data));
	signal(SIGQUIT, SIG_IGN);
	signal(SIGINT, handle_sigint);
	init_environment_from_envp(data, envp);
	init_cwd(data);
	init_prompt(data);
	init_home(data);
	create_envp_array(data);
}

static void	init_environment_from_envp(t_mini_data	*data, char	**envp)
{
	char	*env_var;
	char	*name;
	char	*shlvl;
	char	*value;

	shlvl = NULL;
	if (!envp)
		return ;
	while (*envp)
	{
		env_var = safe_strdup(data, *envp);
		name = ft_strtok(env_var, "=");
		value = ft_strtok(NULL, "");
		if (ft_strcmp(name, "SHLVL") == 0 && isatty(STDIN_FILENO))
		{
			shlvl = ft_itoa(ft_atoi(value) + 1);
			value = shlvl;
		}
		if (!value)
			value = "";
		set_env_var(data, name, value, SH_VAR);
		ft_multifree(2, &env_var, &shlvl);
		envp++;
	}
}

void	create_envp_array(t_mini_data	*data)
{
	int		i;
	int		len;
	t_env	*tmp;

	tmp = data->env;
	len = env_list_len(data->env);
	free_array(data->envp);
	data->envp = safe_calloc(data, len + 1, sizeof(char *));
	i = 0;
	while (tmp && i < len)
	{
		if (tmp->export == SH_VAR)
		{
			if (tmp->value)
			{
				data->envp[i] = ft_join_n_str(tmp->name, "=", tmp->value, NULL);
				if (!data->envp[i])
					exit_with_error(data, "ft_join_n_str");
			}
			else
				data->envp[i] = safe_strjoin(data, tmp->name, "=");
			i++;
		}
		tmp = tmp->next;
	}
}
