/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   new_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 22:08:52 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/14 19:45:39 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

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

static int	new_is_operator_token(t_tkn_tp token)
{
	if (!token)
		return (0);
	if (token == PIPE || token == REDIR_HD
		|| token == REDIR_INF || token == REDIR_OUT_A
		|| token == REDIR_OUT_T)
		return (1);
	return (0);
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

int	new_process_single_token(t_mini_data	*data, t_cmd *cmd)
{
	if (data->tokens->type == REDIR_INF
		|| data->tokens->type == REDIR_HD)
		return (handle_input_redirection(data, cmd));
	else if (data->tokens->type == REDIR_OUT_A
		|| data->tokens->type == REDIR_OUT_T)
		return (handle_output_redirection(data, cmd));
	else
	{
		if (*data->tokens->token)
			add_curr_token_to_array(data, &cmd->args);
		return (1);
	}
}

int	new_fill_single_command(t_mini_data	*data, t_cmd *cmd)
{
	while (data->tokens && data->tokens->type != PIPE)
	{
		if (!new_process_single_token(data, cmd))
			return (0);
		shift_token(&data->tokens);
	}
	if (!cmd->args)
		cmd->args = safe_calloc(data, 1, sizeof(char *));
	return (1);
}


void	new_parse_tokens(t_mini_data	*data)
{
	t_cmd	*new;

	if (!data->tokens)
		return ;
	if (data->tokens->type == PIPE)
		return (report_parser_syntax_error(data));
	while (data->tokens)
	{
		new = safe_calloc(data, 1, sizeof(t_cmd));
		if (!new_fill_single_command(data, new))
			return (free_cmd(&new));
		new->builtin = is_cmd_builtin(new->args[0]);
		append_command(data, &new);
		if (!data->tokens || data->tokens->type != PIPE)
			break ;
		shift_token(&data->tokens);
		if (!data->tokens || data->tokens->type == PIPE)
			return (report_parser_syntax_error(data));
	}
}

void	report_parser_syntax_error(t_mini_data	*data)
{
	if (data->tokens && data->tokens->type == PIPE)
		ft_dprintf(2, "minishell: syntax error near unexpected token `%s'\n",
			data->tokens->token);
	else if (data->tokens && data->tokens->next)
		ft_dprintf(2, "minishell: syntax error near unexpected token `%s'\n",
			(data->tokens)->next->token);
	else
		ft_dprintf(2, "minishell: syntax error near unexpected token `newline'\n");
	data->last_exit_code = 2;
	free_cmd_list(&data->commands);
	free_tokens_list(&data->tokens);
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
