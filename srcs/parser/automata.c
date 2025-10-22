#include <minishell.h>

typedef enum	e_parser_states
{
	START,
	ARG,
	F_NAME,
	REDIR,
	ERROR,
	EXIT,
}	t_prs_st;

/* ST\TOK	WORD	REDIR	PIPE 

START		1		3		4

ARG			1		3		5

F_NAME		1		3		5

REDIR		2		4		4

ERROR		4		4		4

EXIT		5		5		5*/

int	automa_add_arg(t_mini_data	*data, t_cmd	*cmd)
{
	add_curr_token_to_array(data, &cmd->args);
	return 0;
}

void	add_heredoc_type(t_mini_data *data, t_hdoc_tp	**heredocs, t_hdoc_tp type)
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
		*heredocs = safe_realloc(data, *heredocs, (i + 1) * sizeof(t_hdoc_tp), (i + 2) * sizeof(t_hdoc_tp));
		(*heredocs)[i] = type;
		(*heredocs)[i + 1] = -1;
	}
}

int	automa_add_filename(t_mini_data	*data, t_cmd	*cmd)
{
	t_tkn_tp type;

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
	return 0;
}


int	automa_syntax_error(t_mini_data	*data,	t_cmd	*cmd)
{
	(void)cmd;
	report_parser_syntax_error(data);
	data->last_exit_code = 2;
	return 0;
}

void	load_state_functions(int (*state_functions[])(t_mini_data	*data, t_cmd	*cmd))
{
	state_functions[START] = NULL;
	state_functions[ARG] = automa_add_arg;
	state_functions[F_NAME] = automa_add_filename;
	state_functions[REDIR] = NULL;
	state_functions[ERROR] = automa_syntax_error;
	state_functions[EXIT] = NULL;
}

void	move_to_next_state(t_mini_data	*data, int	*state)
{
	int token;
	const int	map[6][3] = {
		{1, 3, 4},
		{1, 3, 5},
		{1, 3, 5},
		{2, 4, 4},
		{4, 4, 4},
		{5, 5, 5}
	};
	if (data->tokens->type <= HD_LIM_EXP)
		token = 0;
	else if (data->tokens->type == PIPE)
		token = 2;
	else if (data->tokens->type >= REDIR_HD && data->tokens->type <= REDIR_OUT_A)
		token = 1;
	*state = map[*state][token];
}

void parse_automata(t_mini_data *data)
{
    t_cmd   *cmd;
    int     (*state_funcs[6])(t_mini_data *data, t_cmd *cmd);
    int     curr_state;

    load_state_functions(state_funcs); 
    while (data->tokens) // Finché ci sono token
    {
        cmd = safe_calloc(data, 1, sizeof(t_cmd));
        curr_state = START;
        while (data->tokens && curr_state != ERROR)
        {
            move_to_next_state(data, &curr_state);
            if (curr_state == EXIT) // Trovato un pipe, fine di questo cmd
                break;
            if (state_funcs[curr_state] != NULL)
                state_funcs[curr_state](data, cmd);
            if (curr_state == ERROR) // L'azione ha riportato un errore
            {
                free_cmd(&cmd);
                return (free_cmd_list(&data->commands));
            }
            shift_token(&data->tokens); // Consuma il token
        }
        if (curr_state == EXIT)
        {
            shift_token(&data->tokens);
            if (!data->tokens)
            {
                automa_syntax_error(data, cmd); // Errore, pipe a fine linea
                free_cmd(&cmd); // Libera il cmd corrente (es. 'echo hi')
                return (free_cmd_list(&data->commands)); // Libera tutto
            }
        }
        else if (!data->tokens)
        {
            if (curr_state == REDIR) // Es. "ls >" o "echo hi | >"
            {
                automa_syntax_error(data, cmd); // Errore, manca file dopo redir
                free_cmd(&cmd); // Libera il cmd corrente (es. quello vuoto)
                return (free_cmd_list(&data->commands));
            }
        }
        cmd->builtin = is_cmd_builtin(cmd);
        append_command(data, &cmd);
    }
}
