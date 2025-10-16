/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   new_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 22:08:52 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/17 01:52:32 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

#define SYNTAX_ERR "minishell: syntax error"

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
		if (data->tokens->token)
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
	find_shell_params_declarations(data);
}

static void	print_syntax_error(t_tkn *curr, t_tkn *next)
{
	t_tkn	*next_next;

	if (curr && curr->type == PIPE)
		ft_dprintf(2, SYNTAX_ERR " near unexpected token `%s'\n",
			curr->token);
	else if (!curr)
		ft_dprintf(2, SYNTAX_ERR ": unexpected end of file\n");
	else if (should_show_newline(curr, next))
		ft_dprintf(2, SYNTAX_ERR" near unexpected token `newline'\n");
	else if (next)
	{
		next_next = next->next;
		if (is_output_redir(curr->type) && next->type == PIPE
			&& next_next && new_is_operator_token(next_next->type))
			ft_dprintf(2, SYNTAX_ERR " near unexpected token `%s'\n",
				next_next->token);
		else
			ft_dprintf(2, SYNTAX_ERR " near unexpected token `%s'\n",
				next->token);
	}
	else
		ft_dprintf(2, SYNTAX_ERR " error near unexpected token `newline'\n");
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
