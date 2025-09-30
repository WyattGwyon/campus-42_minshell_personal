/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 04:52:18 by lde-medi          #+#    #+#             */
/*   Updated: 2025/09/16 06:45:47 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

int	fill_single_command(t_mini_data	*data, t_cmd *cmd)
{
	while (data->tokens && !is_pipe_token(data->tokens->token))
	{
		if (!process_single_token(data, cmd))
			return (0);
		shift_token(&data->tokens);
	}
	if (!cmd->args)
		cmd->args = safe_calloc(data, 1, sizeof(char *));
	return (1);
}

void	report_parser_syntax_error(t_mini_data	*data)
{
	if (data->tokens)
		ft_dprintf(2, "minishell: syntax error near unexpected token '%s'\n",
			(data->tokens)->token);
	else
		ft_dprintf(2, "minishell: syntax error near unexpected token '\\n'\n");
	free_cmd_list(&data->commands);
	free_tokens_list(&data->tokens);
}

int	is_operator_token(char *token)
{
	if (!token)
		return (0);
	if (ft_strcmp(token, "|") == 0 || ft_strcmp(token, "<") == 0
		|| ft_strcmp(token, "<<") == 0 || ft_strcmp(token, ">") == 0
		|| ft_strcmp(token, ">>") == 0)
		return (1);
	return (0);
}

void	add_curr_token_to_array(t_mini_data	*data, char	***arr)
{
	int	i;

	i = 0;
	if (!*arr)
	{
		*arr = safe_calloc(data, 2, sizeof(char *));
		(*arr)[0] = safe_strdup(data, data->tokens->token);
	}
	else
	{
		while ((*arr)[i])
			i++;
		*arr = safe_realloc(data, *arr, sizeof(char *) * (i + 1),
				sizeof(char *) * (i + 2));
		(*arr)[i] = safe_strdup(data, data->tokens->token);
		(*arr)[i + 1] = NULL;
	}
}

int	is_pipe_token(char *token)
{
	if (!token)
		return (0);
	return (*token == '|');
}
