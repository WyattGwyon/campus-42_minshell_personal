/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   automata.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 03:44:51 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/28 00:47:07 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

/*
ST\TOK		WORD	REDIR	PIPE	END

START		ARG		REDIR	ERROR	EXIT

ARG			ARG		REDIR	PIPE	EXIT

F_NAME		ARG		REDIR	PIPE	EXIT

REDIR		F_NAME	ERROR	ERROR	ERROR

ERROR		ERROR	ERROR	ERROR	ERROR	*/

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

static void	automa_syntax_error(t_mini_data	*data, t_cmd	*cmd)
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
	state_functions[REDIR] = automa_takes_a_break;
	state_functions[ERROR] = automa_syntax_error;
	state_functions[PIP_S] = automa_rmv_pipe;
	state_functions[EXIT] = automa_takes_a_break;
}

static void	move_to_next_state(t_mini_data	*data, int	*state)
{
	int			token;
	int			new_state;
	const int	map[5][4] = {
	{ARG, REDIR, ERROR, EXIT},
	{ARG, REDIR, PIP_S, EXIT},
	{ARG, REDIR, PIP_S, EXIT},
	{F_NAME, ERROR, ERROR, ERROR},
	{ERROR, ERROR, ERROR, ERROR}
	};

if (data->tokens->type == END)
        token = 3;
    else if (data->tokens->type == PIPE)
        token = 2;
    else if (data->tokens->type >= REDIR_HD
        && data->tokens->type <= REDIR_OUT_A)
        token = 1;
    else
        token = 0;
    new_state = map[*state][token];
    *state = new_state;
}

void	parse_automata(t_mini_data *data)
{
	void	(*state_funcs[7])(t_mini_data *, t_cmd *);
	int		curr_state;

	load_state_functions(state_funcs);
	while (data->tokens && data->tokens->type != END)
	{
		data->tmp_cmd = safe_calloc(data, 1, sizeof(t_cmd));
		curr_state = START;
		while (1)
		{
			move_to_next_state(data, &curr_state);
			state_funcs[curr_state](data, data->tmp_cmd);
			if (curr_state == EXIT || curr_state == PIP_S)
				break ;
			if (curr_state == ERROR)
				return (free_cmd(&data->tmp_cmd),
					free_cmd_list(&data->commands));
			shift_token(&data->tokens);
		}
		data->tmp_cmd->builtin = is_cmd_builtin(data->tmp_cmd);
		append_command(data, &data->tmp_cmd);
		data->tmp_cmd = NULL;
		if (curr_state == PIP_S && data->tokens->type == END)
        {
            report_parser_syntax_error(data);
            return (free_cmd_list(&data->commands));
        }
	}
}
