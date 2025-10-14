/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 05:26:05 by lde-medi          #+#    #+#             */
/*   Updated: 2025/09/23 03:12:29 by lde-medi         ###   ########.fr       */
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
	if (cmd->infile)
		if (!redirect_file_stdin(data, cmd, i))
			return (0);
	if (cmd->outfile)
		if (!redirect_file_stdout(data, cmd, i))
			return (0);
	return (1);
}

static int	redirect_single_cmd_error_infile(t_mini_data *data,
		t_cmd *cmd, int i)
{
	(void)i;
	if (data->exec.cmd_num > 1 || cmd->builtin == NO_BLTIN)
		exit_with_error(data, cmd->infile);
	else
		ft_dprintf(2, "minishell: %s: %s\n", cmd->infile, strerror(errno));
	return (0);
}

static int	redirect_single_cmd_error_outfile(t_mini_data *data,
		t_cmd *cmd, int i)
{
	if (data->exec.cmd_num > 1)
		exit_with_error(data, cmd->outfile[i]);
	else
		ft_dprintf(2, "minishell: %s: %s\n", cmd->outfile[i], strerror(errno));
	return (0);
}

static int	redirect_file_stdin(t_mini_data	*data, t_cmd	*cmd, int i)
{
	data->exec.in_fd[i] = open(cmd->infile, O_RDONLY);
	if (data->exec.in_fd[i] == -1)
	{
		redirect_single_cmd_error_infile(data, cmd, i);
		return (0);
	}
	if (cmd->builtin != NULCMD_BLTIN)
		safe_dup2(data, data->exec.in_fd[i], STDIN_FILENO);
	if (data->exec.in_fd[i] != -1)
		close(data->exec.in_fd[i]);
	if (cmd->is_heredoc)
		unlink(cmd->infile);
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
			redirect_single_cmd_error_outfile(data, cmd, i);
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
	if (data->exec.in_fd[i] != -1)
		close(data->exec.out_fd[i]);
	return (1);
}
