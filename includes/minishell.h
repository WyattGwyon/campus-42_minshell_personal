/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 02:58:11 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/18 07:47:10 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define _GNU_SOURCE

# include <errno.h>
# include <stdlib.h>
# include <stdbool.h>
# include <stdint.h>
# include <stddef.h>
# include <stdio.h>
# include <signal.h>
# include <unistd.h>
# include <limits.h>
# include <string.h>
# include <fcntl.h>
# include <termios.h>
# include <sys/time.h>
# include <sys/stat.h>
# include <sys/ioctl.h>
# include <sys/wait.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <libft.h>

# define MINI_PRFX "\e[44m-minishell-\e[40m\033[0m: "
# define YELLOW "\e[0;93m"
# define DEFAULT "\033[0m"
# define BLUE "\e[0;94m"

# define BOLD        "\033[1m"
# define DIM         "\033[2m"

# define CYAN        "\033[36m"   
# define PURPLE      "\033[35m"     
# define GREEN       "\033[32m" 
# define RED         "\033[31m"   
# define MAGENTA     "\033[95m"   
# define ORANGE      "\033[38;5;208m"

# define MAX_TOKEN_LEN 128
# define BUILTIN_NBR 9

# define SH_PARAM 0
# define SH_VAR 1

typedef enum e_token_type
{
	TOKEN,
	INFILE_NM,
	OUTFILE_NM,
	HD_LIM,
	HD_LIM_EXP,
	REDIR_HD,
	REDIR_INF,
	REDIR_OUT_T,
	REDIR_OUT_A,
	PIPE
}	t_tkn_tp;

typedef enum e_tokenizer_states
{
	NORM,
	IN_DB_QT,
	IN_SG_QT,
}	t_tknz_st;

typedef enum e_expander_states
{
	EXP_ON,
	EXP_OFF
} t_exp_st;

typedef enum e_heredoc_type
{
	NO_HDOC,
	EXP_HDOC,
	LIT_HDOC
} t_hdoc_tp;

typedef enum e_builtin
{
	NO_BLTIN,
	ECHO_BLTIN,
	PWD_BLTIN,
	EXIT_BLTIN,
	ENV_BLTIN,
	UNSET_BLTIN,
	EXPORT_BLTIN,
	CD_BLTIN,
	NULCMD_BLTIN,
}	t_builtin;

typedef struct s_environment_var
{
	int							export;
	char						*name;
	char						*value;
	struct s_environment_var	*next;
}	t_env;

typedef struct s_prompt_data
{
	char	*prompt;
	char	*line;
}	t_prompt_d;

typedef struct s_token_list
{
	char				*token;
	t_tkn_tp			type;
	struct s_token_list	*next;
}	t_tkn;

typedef struct s_command_list
{
	char					**args;
	char					*infile;
	char					**outfile;
	int						*write_mode;
	t_hdoc_tp				is_heredoc;
	char					*cmd_path;
	t_builtin				builtin;
	struct s_command_list	*next;
}	t_cmd;

typedef struct s_executor_data
{
	int		cmd_num;
	int		orig_stdin;
	int		orig_stdout;
	int		*in_fd;
	int		*out_fd;
	int		**pipe;
	int		*pid;
	char	**all_paths;
}	t_exec;

typedef struct s_minishell_data
{
	t_prompt_d					prompt_d;
	t_tkn						*tokens;
	char						*tkn_buffer;
	size_t						buf_size;
	t_cmd						*commands;
	t_env						*env;
	t_exec						exec;
	char						**envp;
	char						*cwd;
	char						*oldpwd;
	int							last_exit_code;	
}	t_mini_data;

extern volatile sig_atomic_t	g_last_signal;

char		*get_cmd_path(t_mini_data *data, char	*cmd_name);
void		hd_write_expansions(t_mini_data *data, int fd, char	*line);
void		hdoc_exp_dollar(t_mini_data	*data, int fd, char **line);
void		add_outfile_write_mode(t_mini_data	*data, int	**arr, int mode);
int			new_is_operator_token(t_tkn_tp token);
int			handle_output_redirection(t_mini_data	*data, t_cmd *cmd);
int			handle_input_redirection(t_mini_data	*data, t_cmd *cmd);
void		print_syntax_error(t_tkn *curr, t_tkn *next);
void		print_sorted_env(t_mini_data	*data);
int			is_input_redir(t_tkn_tp type);
int			is_output_redir(t_tkn_tp type);
int			is_any_redir(t_tkn_tp type);
int			should_show_newline(t_tkn *curr, t_tkn *next);
void		report_parser_syntax_error(t_mini_data *data);
void		check_if_sigint(t_mini_data *data);
void        print_commands(t_cmd *cmd);
void 		print_tokens(t_mini_data *data);
void		refresh_prompt(t_mini_data	*data);
void		find_shell_params_declarations(t_mini_data	*data);
void		copy_var_to_token(t_mini_data	*data,
				char	**str, size_t *buf_size, size_t *len);
void		realloc_buffer(t_mini_data	*data, size_t *buf_size, size_t len);
t_tkn_tp	get_token_type(t_tkn	*prev_tkn, char	*curr_tkn, int state);

// init_prompt.c

void		init_prompt(t_mini_data *data);

// init_home.c

void		init_home(t_mini_data *data);
int			get_len_til_ch(char *line, char c);

// init_exec.c

void		init_exec(t_mini_data *data, t_exec *exec);

// init_shell.c

void		init_minishell_data(t_mini_data *data, char **envp);
void		create_envp_array(t_mini_data *data);

// init_cwd.c

void		init_cwd(t_mini_data *data);

// signals.c

void		handle_sigint(int sig);

// tokenizer.c

void		tokenizer(t_mini_data	*data,	char	*input);

int			is_metachar(unsigned char c);
void		new_expand_tokens(t_mini_data	*data);

// env_utils.c

t_env		*create_env_var(t_mini_data *data,
				const char *name, const char *value, int export);
void		update_env_var_value(t_mini_data *data,
				t_env *env_var, const char *value, int export);
void		free_env_var(t_env *env_var);
int			env_list_len(t_env *env);

// env_ops.c

int			set_env_var(t_mini_data *data, char *name, char *value, int export);
int			unset_env_var(t_mini_data *data, const char *name);
t_env		*get_env_var(t_env *env, char *name);
int			is_valid_var_name(char	*name);

// builtin_exit.c

int			builtin_exit(t_mini_data *data, char **args);

// builtin_cd.c

int			builtin_cd(t_mini_data *data, char **args);
void		refresh_pwd(t_mini_data *data);

// builtin_env.c

int			builtin_env(t_mini_data *data, char **args);

// builtin_pwd.c

int			builtin_pwd(t_mini_data *data, char **args);

// builtin_unset.c

int			builtin_unset(t_mini_data *data, char **args);

// builtin_echo.c

int			builtin_echo(t_mini_data *data, char **args);

// builtin_export.c

int			builtin_export(t_mini_data *data, char **args);
int			check_export_syntax(const char	*str);
char		*parse_env_var_name(t_mini_data	*data, const char	*str);
char		*parse_env_var_value(t_mini_data	*data, const char	*str);

// list_shift.c

void		*shift_from_list(void **list_head, size_t next_offset);
void		shift_token(t_tkn **tokens);
void		shift_command(t_cmd **commands);

// list_append.c

void		append_to_list(void **list_head,
				void *new_node, size_t next_offset);
void		append_token(t_mini_data	*data, char	*token, t_tkn_tp tp);
void		append_command(t_mini_data *data, t_cmd **cmd);

// exec_utils.c

t_builtin	is_cmd_builtin(const char *cmd);
void		close_all_pipes(t_mini_data *data);
void		free_all_pipes(t_mini_data *data);
void		restore_std_fds(t_mini_data *data);
void		close_fd_array(int *fd, int cmd_num);

// redirections.c

int			handle_redirections(t_mini_data *data, t_cmd *cmd, int i);
void		handle_pipes(t_mini_data *data, int i);

// executor.c

void		execute_commands(t_mini_data *data);

// heredoc.c

void		process_heredocs(t_mini_data *data, t_exec *exec);

// cleanup_utils.c

void		free_array(char **arr);
void		free_cwd(t_mini_data *data);
void		free_prompt_data(t_prompt_d *prompt_d);
void		free_cmd(t_cmd **cmd);
void		free_exec(t_mini_data *data, t_exec *exec);

// cleanup.c

void		exit_with_error(t_mini_data *data, const char *msg);
void		free_env_list(t_env **env);
void		free_tokens_list(t_tkn **tokens);
void		free_cmd_list(t_cmd **commands);
void		clean_all_data(t_mini_data *data);

// safe_alloc_str.c

char		*safe_strdup(t_mini_data *data, const char *src);
char		**safe_split(t_mini_data *data, const char *s, char c);
char		*safe_substr(t_mini_data *data,
				const char *src, unsigned int start, size_t len);
char		*safe_substr_free(t_mini_data *data,
				char *src, unsigned int start, size_t len);
char		*safe_itoa(t_mini_data *data, int nb);

// safe_pipops.c

int			safe_dup(t_mini_data *data, int fd);
int			safe_dup2(t_mini_data *data, int fd, int fd_d);
void		safe_pipe(t_mini_data *data, int *pip);
int			safe_fork(t_mini_data *data);

// safe_alloc.c

void		*safe_calloc(t_mini_data *data, size_t count, size_t size);
void		*safe_realloc(t_mini_data *data,
				void *orig_ptr, size_t old_size, size_t new_size);
char		*safe_strjoin(t_mini_data *data, const char *s1, const char *s2);

// parser.c

void		parse_tokens(t_mini_data *data);
void		new_parse_tokens(t_mini_data	*data);
int			process_single_token(t_mini_data *data, t_cmd *cmd);

// parser_utils.c

void		report_parser_syntax_error(t_mini_data *data);
void		add_curr_token_to_array(t_mini_data *data, char ***arr);

#endif
