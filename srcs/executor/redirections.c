/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 05:26:05 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/22 03:09:25 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static int	redirect_file_stdin(t_mini_data	*data, t_cmd	*cmd, int i);
static int	redirect_file_stdout(t_mini_data	*data, t_cmd	*cmd, int i);
static int	redirect_single_cmd_error_infile(t_mini_data *data,
				t_cmd *cmd, int i);
static int	redirect_single_cmd_error_outfile(t_mini_data *data,
				t_cmd *cmd, int i);

int	handle_redirections(t_mini_data	*data, t_cmd	*cmd, int i)
{
	int exit_code;

	exit_code = 1;
	if (cmd->infile)
		if (!redirect_file_stdin(data, cmd, i))
			exit_code = 0;
	if (cmd->outfile)
		if (!redirect_file_stdout(data, cmd, i))
			exit_code = 0;
	return (exit_code);
}

static int	redirect_single_cmd_error_infile(t_mini_data *data,
		t_cmd *cmd, int	i)
{
	if (data->exec.cmd_num > 1 || cmd->builtin == NO_BLTIN)
		exit_with_error(data, cmd->infile[i]);
	else
		ft_dprintf(2, "minishell: %s: %s\n", cmd->infile, strerror(errno));
	return (0);
}

static int	redirect_single_cmd_error_outfile(t_mini_data *data,
		t_cmd *cmd, int i)
{
	if (data->exec.cmd_num > 1 || cmd->builtin == NO_BLTIN)
		exit_with_error(data, cmd->outfile[i]);
	else
		ft_dprintf(2, "minishell: %s: %s\n", cmd->outfile[i], strerror(errno));
	return (0);
}

static int	redirect_file_stdin(t_mini_data	*data, t_cmd	*cmd, int i)
{
	int	j;

	j = 0;
	while (cmd->infile[j + 1])
	{
		data->exec.in_fd[i] = open(cmd->infile[j], O_RDONLY);
		if (data->exec.in_fd[i] == -1)
		{
			redirect_single_cmd_error_infile(data, cmd, j);
			return (0);
		}
		close(data->exec.in_fd[i]);
		j++;
	}
	data->exec.in_fd[i] = open(cmd->infile[j], O_RDONLY);
	if (data->exec.in_fd[i] == -1)
	{
		redirect_single_cmd_error_infile(data, cmd, j);
		return (0);
	}
	if (cmd->builtin == NO_BLTIN)
		safe_dup2(data, data->exec.in_fd[i], STDIN_FILENO);
	if (data->exec.in_fd[i] != -1)
		close(data->exec.in_fd[i]);
	if (cmd->is_heredoc[j])
		unlink(cmd->infile[j]);
	return (1);
}

static int	redirect_file_stdout(t_mini_data	*data, t_cmd	*cmd, int i)
{
	int	j;

	j = 0;
	while (cmd->outfile[j + 1])
	{
		data->exec.out_fd[i] = open(cmd->outfile[j], *cmd->write_mode, 0644);
		if (data->exec.out_fd[i] == -1)
		{
			redirect_single_cmd_error_outfile(data, cmd, j);
			return (0);
		}
		close(data->exec.out_fd[i]);
		j++;
	}
	data->exec.out_fd[i] = open(cmd->outfile[j], *cmd->write_mode, 0644);
	if (data->exec.out_fd[i] == -1)
	{
		redirect_single_cmd_error_outfile(data, cmd, i);
		return (0);
	}
	safe_dup2(data, data->exec.out_fd[i], STDOUT_FILENO);
	return (1);
}
