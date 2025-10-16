/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 01:44:04 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/17 01:54:41 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	report_parser_syntax_error(t_mini_data *data)
{
	t_tkn	*curr;
	t_tkn	*next;

	curr = data->tokens;
	next = NULL;
	if (curr)
		next = curr->next;
	print_syntax_error(curr, next);
	data->last_exit_code = 2;
	free_cmd_list(&data->commands);
	free_tokens_list(&data->tokens);
}

int	should_show_newline(t_tkn *curr, t_tkn *next)
{
	t_tkn	*next_next;

	if (!next && is_any_redir(curr->type))
		return (1);
	if (!next)
		return (0);
	next_next = next->next;
	if (curr->type == REDIR_OUT_T && next->type == PIPE && !next_next)
		return (1);
	if (curr->type == REDIR_INF && next->type == REDIR_OUT_T && !next_next)
		return (1);
	return (0);
}

int	is_input_redir(t_tkn_tp type)
{
	return (type == REDIR_INF || type == REDIR_HD);
}

int	is_output_redir(t_tkn_tp type)
{
	return (type == REDIR_OUT_A || type == REDIR_OUT_T);
}

int	is_any_redir(t_tkn_tp type)
{
	return (is_input_redir(type) || is_output_redir(type));
}
