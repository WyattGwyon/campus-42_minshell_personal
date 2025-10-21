/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 01:13:46 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/21 01:18:36 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTOR_H
# define EXECUTOR_H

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
	int		**pipe;
	int		*pid;
	char	**all_paths;
}	t_exec;

void		execute_commands(t_mini_data *data);
void		process_heredocs(t_mini_data *data, t_exec *exec);
int			handle_redirections(t_mini_data *data, t_cmd *cmd, int i);
void		handle_pipes(t_mini_data *data, int i);
t_builtin	is_cmd_builtin(const char *cmd);
void		close_all_pipes(t_mini_data *data);
void		free_all_pipes(t_mini_data *data);
void		restore_std_fds(t_mini_data *data);
void		close_fd_array(int *fd, int cmd_num);
char		*get_cmd_path(t_mini_data *data, char	*cmd_name);
void		hd_write_expansions(t_mini_data *data, int fd, char	*line);
void		hdoc_exp_dollar(t_mini_data	*data, int fd, char **line);

#endif