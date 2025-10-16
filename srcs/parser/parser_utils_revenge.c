/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils_revenge.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 01:51:04 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/17 01:54:56 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

int	new_is_operator_token(t_tkn_tp token)
{
	if (!token)
		return (0);
	if (token == PIPE || token == REDIR_HD
		|| token == REDIR_INF || token == REDIR_OUT_A
		|| token == REDIR_OUT_T)
		return (1);
	return (0);
}

static void	add_outfile_write_mode(t_mini_data	*data, int	**arr, int mode)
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

static int	handle_input_redirection(t_mini_data	*data, t_cmd *cmd)
{
	t_tkn	*curr_token;
	t_tkn	*next_token;

	curr_token = data->tokens;
	next_token = data->tokens->next;
	if (!next_token || new_is_operator_token((next_token->type)))
		return (report_parser_syntax_error(data), 0);
	if (curr_token->type == REDIR_HD)
	{
		if (next_token->type == HD_LIM)
			cmd->is_heredoc = LIT_HDOC;
		else
			cmd->is_heredoc = EXP_HDOC;
	}
	else
		cmd->is_heredoc = 0;
	shift_token(&data->tokens);
	if (cmd->infile)
		ft_multifree(1, &cmd->infile);
	cmd->infile = safe_strdup(data, next_token->token);
	return (1);
}

static int	handle_output_redirection(t_mini_data	*data, t_cmd *cmd)
{
	t_tkn	*curr_token;
	t_tkn	*next_token;

	curr_token = data->tokens;
	next_token = data->tokens->next;
	if (!next_token || new_is_operator_token((next_token->type)))
		return (report_parser_syntax_error(data), 0);
	if (curr_token->type == REDIR_OUT_A)
		add_outfile_write_mode(data, &cmd->write_mode,
			O_WRONLY | O_CREAT | O_APPEND);
	else
		add_outfile_write_mode(data, &cmd->write_mode,
			O_WRONLY | O_CREAT | O_TRUNC);
	shift_token(&data->tokens);
	add_curr_token_to_array(data, &cmd->outfile);
	return (1);
}
