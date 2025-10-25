/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 01:52:49 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/25 02:41:23 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	exit_with_error(t_mini_data	*data, const char *msg)
{
	ft_dprintf(2, "minishell: %s: %s\n", msg, strerror(errno));
	clean_all_data(data);
	exit(1);
}

void	free_env_list(t_env	**env)
{
	t_env	*temp;

	while (*env)
	{
		temp = (*env)->next;
		free_env_var(*env);
		(*env) = temp;
	}
}

void	free_tokens_list(t_tkn	**tokens)
{
	t_tkn	*temp;

	while (*tokens)
	{
		temp = (*tokens)->next;
		if ((*tokens)->token)
			free((*tokens)->token);
		free(*tokens);
		*tokens = temp;
	}
	*tokens = NULL;
}

void	free_cmd_list(t_cmd	**commands)
{
	t_cmd	*temp;

	while (*commands)
	{
		temp = (*commands)->next;
		free_cmd(commands);
		*commands = temp;
	}
	*commands = NULL;
}

void	clean_all_data(t_mini_data	*data)
{
	free_tokens_list(&data->tokens);
	free_env_list(&data->env);
	free_array(data->envp);
	free_cmd_list(&data->commands);
	free_prompt_data(&data->prompt_d);
	free_exec(&data->exec);
	free_cwd(data);
	rl_clear_history();
	ft_multifree(2, &data->tkn_buffer, &data->tmp_cmd);
}
