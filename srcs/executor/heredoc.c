/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 05:15:45 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/17 04:02:24 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

#define EOF_WARN_1 "minishell: here-document at line %d"
#define EOF_WARN_2 " delimited by end-of-file (wanted `%s')\n"

static void	heredoc_file(t_mini_data	*data, t_cmd	*cmd, int i);
static char	*join_heredoc_path(t_mini_data	*data, int i);
static void	write_until_lim(t_mini_data *data, int fd, char	*lim, int exp);

void	process_heredocs(t_mini_data	*data, t_exec *exec)
{
	int		i;
	t_cmd	*cmd;

	i = 0;
	cmd = data->commands;
	while (i < exec->cmd_num)
	{
		if (cmd->is_heredoc)
		{
			heredoc_file(data, cmd, i);
			if (!cmd->infile)
			{
				free_cmd_list(&data->commands);
				return ;
			}
		}
		i++;
		cmd = cmd->next;
	}
}

static void	heredoc_file(t_mini_data	*data, t_cmd	*cmd, int i)
{
	int		pid;
	int		fd_hd;
	char	*hd_path;

	pid = safe_fork(data);
	hd_path = join_heredoc_path(data, i);
	signal(SIGINT, SIG_IGN);
	if (pid == 0)
	{
		signal(SIGINT, SIG_DFL);
		fd_hd = open(hd_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (fd_hd == -1)
		{
			ft_dprintf(2, "minishell: heredoc: %s\n", strerror(errno));
			ft_multifree(2, &hd_path, &cmd->infile);
			return ;
		}
		if (cmd->is_heredoc == LIT_HDOC)
			write_until_lim(data, fd_hd, cmd->infile, 0);
		else
			write_until_lim(data, fd_hd, cmd->infile, 1);
		ft_multifree(1, &hd_path);
		clean_all_data(data);
		exit(0);
	}
	waitpid(pid, &fd_hd, 0);
	if (WIFSIGNALED(fd_hd))
	{
		if (WTERMSIG(fd_hd) == SIGINT)
		{
			data->last_exit_code = 130;
			unlink(hd_path);
			ft_printf("\n", data->last_exit_code);
			ft_multifree(2, &hd_path, &cmd->infile);
		}
	}
	else
	{
		free(cmd->infile);
		cmd->infile = hd_path;
	}
	signal(SIGINT, handle_sigint);
}

static char	*join_heredoc_path(t_mini_data	*data, int i)
{
	char	*hd_path;
	char	*hd_n;

	hd_n = safe_itoa(data, i);
	hd_path = safe_strjoin(data, ".heredoc_", hd_n);
	free(hd_n);
	return (hd_path);
}

static void	hd_write_expansions(t_mini_data *data, int fd, char	*line)
{
	int		i;
	t_env	*var;

	i = 0;
	while (line[i])
	{
		if (line[i] != '$')
		{
			write(fd, &line[i], 1);
			i++;
		}
		else
		{
			i++;
			var = get_env_var(data->env, &line[i]);
			if (var && var->value)
				ft_dprintf(fd, "%s", var->value);
			while (ft_isalnum(line[i]) || line[i] == '_')
				i++;
		}
	}
}

static void	write_until_lim(t_mini_data *data, int fd, char	*lim, int exp)
{
	int		lines_n;
	char	*line;
	char	*n_lim;

	n_lim = safe_strjoin(data, lim, "\n");
	lines_n = 0;
	line = ft_get_next_line(0, 0);
	while (line && ft_strcmp(line, n_lim) != 0)
	{
		if (!exp)
			ft_dprintf(fd, "%s", line);
		else
			hd_write_expansions(data, fd, line);
		free(line);
		line = ft_get_next_line(0, 0);
		if (!line)
		{
			ft_dprintf(2, EOF_WARN_1 EOF_WARN_2, lines_n, lim);
			break ;
		}
		lines_n++;
	}
	ft_get_next_line(0, GNL_FLUSH);
	ft_multifree(2, &line, &n_lim);
	close(fd);
}
