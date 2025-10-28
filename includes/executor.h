/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 01:13:46 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/28 02:38:48 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTOR_H
# define EXECUTOR_H

# define HD_EOF_WARN_1 "minishell: here-document at line %d"
# define HD_EOF_WARN_2 " delimited by end-of-file (wanted `%s')\n"
# define EXEC_SIGQUIT_MSG "Quit (core NOT dumped)\n"
# define EXEC_ERR_PERM "minishell: permission denied: %s\n"
# define EXEC_ERR_CMDNF "minishell: command not found: %s\n"
# define EXEC_ERR_FILE "minishell: %s: %s\n"

# define R 0
# define W 1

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

typedef struct s_executor_data
{
	int		cmd_num;
	int		orig_stdin;
	int		orig_stdout;
	int		*in_fd;
	int		*out_fd;
	int		p[2];
	int		err_p[2];
	int		prev_fd;
	int		*pid;
	char	**all_paths;
}	t_exec;

void		new_execute_commands(t_mini_data	*data);
void		execute_commands(t_mini_data *data);
void		process_heredocs(t_mini_data *data, t_exec *exec);
int			handle_redirections(t_mini_data *data, t_cmd *cmd, int i);
void		handle_pipes(t_mini_data *data, int i);
void		handle_pipeline_stderr(t_mini_data	*data);
void		print_pipeline_stderr(t_mini_data	*data);
t_builtin	is_cmd_builtin(t_cmd *cmd);
void		restore_std_fds(t_mini_data *data);
void		close_fd_array(int *fd, int cmd_num);
char		*get_cmd_path(t_mini_data *data, char	*cmd_name);
void		hd_write_expansions(t_mini_data *data, int fd, char	*line);
void		hdoc_exp_dollar(t_mini_data	*data, int fd, char **line);

#endif