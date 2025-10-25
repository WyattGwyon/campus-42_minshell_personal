/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   automata.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 03:44:51 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/25 02:58:22 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

/* ST\TOK	WORD	REDIR	PIPE 

START		1		3		4

ARG			1		3		5

F_NAME		1		3		5

REDIR		2		4		4

ERROR		4		4		4

EXIT		5		5		5*/

static void	automa_add_filename(t_mini_data	*data, t_cmd	*cmd)
{
	t_tkn_tp	type;

	type = data->tokens->type;
	if (type == INFILE_NM || type == HD_LIM || type == HD_LIM_EXP)
	{
		add_curr_token_to_array(data, &cmd->infile);
		if (type == HD_LIM)
			add_heredoc_type(data, &cmd->is_heredoc, LIT_HDOC);
		else if (type == HD_LIM_EXP)
			add_heredoc_type(data, &cmd->is_heredoc, EXP_HDOC);
		else
			add_heredoc_type(data, &cmd->is_heredoc, NO_HDOC);
	}
	else
	{
		add_curr_token_to_array(data, &cmd->outfile);
		if (type == OUTF_AP_NM)
			add_outfile_write_mode(data, &cmd->write_mode,
				O_WRONLY | O_CREAT | O_APPEND);
		else
			add_outfile_write_mode(data, &cmd->write_mode,
				O_WRONLY | O_CREAT | O_TRUNC);
	}
}

static void	automa_syntax_error(t_mini_data	*data,	t_cmd	*cmd)
{
	(void)cmd;
	report_parser_syntax_error(data);
}

static void	load_state_functions(
	void (*state_functions[])(t_mini_data	*data, t_cmd	*cmd))
{
	state_functions[START] = NULL;
	state_functions[ARG] = automa_add_arg;
	state_functions[F_NAME] = automa_add_filename;
	state_functions[REDIR] = NULL;
	state_functions[ERROR] = automa_syntax_error;
	state_functions[EXIT] = NULL;
}

static void	move_to_next_state(t_mini_data	*data, int	*state)
{
	int			token;
	int			new_state;
	const int	map[6][3] = {
	{1, 3, 4},
	{1, 3, 5},
	{1, 3, 5},
	{2, 4, 4},
	{4, 4, 4},
	{5, 5, 5}
	};

	if (data->tokens->type == PIPE)
		token = 2;
	else if (data->tokens->type >= REDIR_HD
		&& data->tokens->type <= REDIR_OUT_A)
		token = 1;
	else
		token = 0;
	new_state = map[*state][token];
	if (new_state == EXIT && !data->tokens->next)
		new_state = ERROR;
	if (new_state == REDIR && !data->tokens->next)
		new_state = ERROR;
	*state = new_state;
}

void	parse_automata(t_mini_data *data)
{
	void	(*state_funcs[6])(t_mini_data *, t_cmd *);
	int		curr_state;

	load_state_functions(state_funcs);
	while (data->tokens)
	{
		data->tmp_cmd = safe_calloc(data, 1, sizeof(t_cmd));
		curr_state = START;
		while (data->tokens && curr_state != ERROR)
		{
			move_to_next_state(data, &curr_state);
			if (curr_state == EXIT)
				break ;
			if (state_funcs[curr_state] != NULL)
				state_funcs[curr_state](data, data->tmp_cmd);
			if (curr_state == ERROR)
				return (free_cmd(&data->tmp_cmd), free_cmd_list(&data->commands));
			shift_token(&data->tokens);
		}
		data->tmp_cmd->builtin = is_cmd_builtin(data->tmp_cmd);
		append_command(data, &data->tmp_cmd);
		data->tmp_cmd = NULL;
		if (curr_state == EXIT && data->tokens)
			shift_token(&data->tokens);
	}
}
