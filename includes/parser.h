/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 01:34:05 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/28 00:41:21 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# define P_SYNT_ERR "minishell: syntax error\n"

typedef enum e_parser_states
{
	START,
	ARG,
	F_NAME,
	REDIR,
	ERROR,
	PIP_S,
	EXIT,
}	t_prs_st;

typedef enum e_heredoc_type
{
	NO_HDOC,
	EXP_HDOC,
	LIT_HDOC
}	t_hdoc_tp;

typedef struct s_command_list
{
	char					**args;
	char					**infile;
	char					**outfile;
	int						*write_mode;
	t_hdoc_tp				*is_heredoc;
	char					*cmd_path;
	t_builtin				builtin;
	struct s_command_list	*next;
}	t_cmd;

typedef struct s_minishell_data		t_mini_data;
typedef struct s_token_list			t_tkn;
typedef enum e_token_type			t_tkn_tp;
typedef enum e_builtin				t_builtin;

void		parse_tokens(t_mini_data	*data);
void		parse_automata(t_mini_data	*data);
void		automa_takes_a_break(t_mini_data	*data, t_cmd	*cmd);
void		automa_rmv_pipe(t_mini_data *data, t_cmd	*cmd);
void		automa_add_arg(t_mini_data	*data, t_cmd	*cmd);
void		add_heredoc_type(t_mini_data *data,
				t_hdoc_tp	**heredocs, t_hdoc_tp type);
int			process_single_token(t_mini_data *data, t_cmd *cmd);
void		report_parser_syntax_error(t_mini_data *data);
void		add_curr_token_to_array(t_mini_data *data, char ***arr);
int			is_input_redir(t_tkn_tp type);
int			is_output_redir(t_tkn_tp type);
int			is_any_redir(t_tkn_tp type);
int			should_show_newline(t_tkn *curr, t_tkn *next);
void		report_parser_syntax_error(t_mini_data *data);
void		add_outfile_write_mode(t_mini_data	*data, int	**arr, int mode);
int			new_is_operator_token(t_tkn_tp token);
int			handle_output_redirection(t_mini_data	*data, t_cmd *cmd);
int			handle_input_redirection(t_mini_data	*data, t_cmd *cmd);
void		print_syntax_error(t_tkn *curr, t_tkn *next);
void		find_shell_params_declarations(t_mini_data	*data);

#endif