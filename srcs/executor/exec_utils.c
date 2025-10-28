/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 05:31:50 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/29 00:35:52 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static int	new_redir_loop(t_mini_data	*data, t_cmd *cmd, bool infile);

static int	new_redir_loop(t_mini_data	*data, t_cmd *cmd, bool infile)
{
	int		i;
	int		in_out;
	int		fd;
	char	**arr;

	i = 0;
	in_out = ft_ternop_int(infile, STDIN_FILENO, STDOUT_FILENO);
	arr = ft_ternop(infile, cmd->infile, cmd->outfile);
	while (arr[i])
	{
		if (infile)
			fd = open(arr[i], O_RDONLY);
		else
			fd = open(arr[i], cmd->write_mode[i], 0644);
		if (fd < 0)
			return (ft_dprintf(2, EXEC_ERR_FILE, arr[i], strerror(errno)), 0);
		safe_dup2(data, fd, in_out);
		close(fd);
		if (infile && cmd->is_heredoc[i])
			unlink(arr[i]);
		i++;
	}
	return (1);
}

int	new_redir(t_mini_data *data, t_cmd *cmd)
{
	if (cmd->infile)
	{
		if (!new_redir_loop(data, cmd, true))
			return (0);
	}
	if (cmd->outfile)
	{
		if (!new_redir_loop(data, cmd, false))
			return (0);
	}
	return (1);
}

t_builtin	is_cmd_builtin(t_cmd *cmd)
{
	if (!cmd->args)
		return (NULCMD_BLTIN);
	if (ft_strcmp(cmd->args[0], "echo") == 0)
		return (ECHO_BLTIN);
	if (ft_strcmp(cmd->args[0], "pwd") == 0)
		return (PWD_BLTIN);
	if (ft_strcmp(cmd->args[0], "exit") == 0)
		return (EXIT_BLTIN);
	if (ft_strcmp(cmd->args[0], "env") == 0)
		return (ENV_BLTIN);
	if (ft_strcmp(cmd->args[0], "unset") == 0)
		return (UNSET_BLTIN);
	if (ft_strcmp(cmd->args[0], "export") == 0)
		return (EXPORT_BLTIN);
	if (ft_strcmp(cmd->args[0], "cd") == 0)
		return (CD_BLTIN);
	return (NO_BLTIN);
}

void	restore_std_fds(t_mini_data	*data)
{
	safe_dup2(data, data->exec.orig_stdin, STDIN_FILENO);
	close(data->exec.orig_stdin);
	safe_dup2(data, data->exec.orig_stdout, STDOUT_FILENO);
	close(data->exec.orig_stdout);
}

char	*get_cmd_path(t_mini_data *data, char	*cmd_name)
{
	int		i;
	char	*path;

	if (!cmd_name || !*cmd_name)
		return (NULL);
	if (ft_strchr(cmd_name, '/') != NULL)
		return (ft_strdup(cmd_name));
	i = -1;
	path = NULL;
	if (!data->exec.all_paths)
		return (NULL);
	while (data->exec.all_paths[++i])
	{
		path = ft_join_n_str(data->exec.all_paths[i], "/", cmd_name, NULL);
		if (!path)
			exit_with_error(data, "ft_join_n_str");
		if (access(path, X_OK) == 0)
			return (path);
		free(path);
	}
	return (NULL);
}
