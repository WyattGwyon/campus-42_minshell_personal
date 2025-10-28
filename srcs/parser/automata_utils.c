/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   automata_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 04:05:39 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/29 00:36:35 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	add_outfile_write_mode(t_mini_data	*data, int	**arr, int mode)
{
	int	i;

	i = 0;
	if (!*arr)
	{
		*arr = safe_calloc(data, 2, sizeof(int));
		(*arr)[0] = mode;
		(*arr)[1] = -1;
	}
	else
	{
		while ((*arr)[i] != -1)
			i++;
		*arr = safe_realloc(data, *arr, sizeof(int) * (i + 1),
				sizeof(int) * (i + 2));
		(*arr)[i] = mode;
		(*arr)[i + 1] = -1;
	}
}

void	add_curr_token_to_array(t_mini_data	*data, char	***arr)
{
	int	i;

	i = 0;
	if (!data->tokens->token)
		return ;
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

void	report_parser_syntax_error(t_mini_data *data)
{
	ft_dprintf(2, P_SYNT_ERR);
	data->last_exit_code = 2;
	free_cmd_list(&data->commands);
	free_tokens_list(&data->tokens);
}

void	automa_add_arg(t_mini_data	*data, t_cmd	*cmd)
{
	add_curr_token_to_array(data, &cmd->args);
}

void	add_heredoc_type(t_mini_data *data,
		t_hdoc_tp	**heredocs, t_hdoc_tp type)
{
	int	i;

	if (!*heredocs)
	{
		*heredocs = safe_calloc(data, 2, sizeof(t_hdoc_tp));
		(*heredocs)[0] = type;
		(*heredocs)[1] = -1;
	}
	else
	{
		i = 0;
		while ((int)(*heredocs)[i] != -1)
			i++;
		*heredocs = safe_realloc(data, *heredocs,
				(i + 1) * sizeof(t_hdoc_tp), (i + 2) * sizeof(t_hdoc_tp));
		(*heredocs)[i] = type;
		(*heredocs)[i + 1] = -1;
	}
}
