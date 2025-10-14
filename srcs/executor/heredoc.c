/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 05:15:45 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/05 18:28:03 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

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

static int	heredoc_expansions(char	*lim)
{
	char	qt;

	qt = 0;
	if (!(*lim == '\'' || *lim == '\"'))
		return (1);
	else
	{
		qt = *lim;
		while (*lim && *lim != qt)
			lim++;
		if (*lim == qt && !*lim + 1)
			return (0);
		else
			return (1);
	}
}

static void	heredoc_file(t_mini_data	*data, t_cmd	*cmd, int i)
{
	int		pid;
	int		fd_hd;
	char	*limit;
	char	*hd_path;

	pid = safe_fork(data);
	int hd_exp = heredoc_expansions(cmd->infile);
	hd_path = join_heredoc_path(data, i);
	signal(SIGINT, SIG_IGN);
	if (pid == 0)
	{
		signal(SIGINT, SIG_DFL);
		if (hd_exp == 0)
		{
			limit = safe_strdup(data, cmd->infile + 1);
			printf("\n%s <- LIMIT!\n", limit);
			limit[ft_strlen(cmd->infile) - 2] = '\n';
			printf("\n%s <- LIMIT!\n", limit);
		}
		else
			limit = safe_strjoin(data, cmd->infile, "\n");
		
		fd_hd = open(hd_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (fd_hd == -1)
		{
			ft_dprintf(2, "minishell: heredoc: %s\n", strerror(errno));
			ft_multifree(3, &limit, &hd_path, &cmd->infile);
			return ;
		}
		write_until_lim(data, fd_hd, limit, hd_exp);
		ft_multifree(2, &limit, &hd_path);
		clean_all_data(data);
		exit(0);
	}
	waitpid(pid, &fd_hd, 0);
	if (WIFSIGNALED(fd_hd))
	{
		if (WTERMSIG(fd_hd) == SIGINT)
		{
			data->last_exit_code = 130;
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
			if (var->value)
				ft_dprintf(fd, "%s", var->value);
			while (ft_isalnum(line[i]) || line[i] == '_')
				i++;
		}
	}
}

static void	write_until_lim(t_mini_data *data, int fd, char	*lim, int exp)
{
	char	*line;

	write(1, "> ", 2);
	line = ft_get_next_line(0, 0);
	while (ft_strcmp(line, lim) != 0)
	{
		if (!exp)
			ft_dprintf(fd, "%s", line);
		else
			hd_write_expansions(data, fd, line);
		free(line);
		write(1, "> ", 2);
		line = ft_get_next_line(0, 0);
		if (!line)
			break ;
	}
	ft_get_next_line(0, GNL_FLUSH);
	if (line)
		free(line);
	close(fd);
}
