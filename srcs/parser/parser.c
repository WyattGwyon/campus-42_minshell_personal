/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 03:26:22 by lde-medi          #+#    #+#             */
/*   Updated: 2025/09/30 17:19:43 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static int	handle_output_redirection(t_mini_data	*data, t_cmd *cmd);
static int	handle_input_redirection(t_mini_data	*data, t_cmd *cmd);
static void	add_outfile_write_mode(t_mini_data	*data, int	**arr, int mode);

t_builtin	is_cmd_builtin(const char *cmd)
{
	if (!cmd)
		return (NULCMD_BLTIN);
	if (ft_strcmp(cmd, "echo") == 0)
		return (ECHO_BLTIN);
	if (ft_strcmp(cmd, "pwd") == 0)
		return (PWD_BLTIN);
	if (ft_strcmp(cmd, "exit") == 0)
		return (EXIT_BLTIN);
	if (ft_strcmp(cmd, "env") == 0)
		return (ENV_BLTIN);
	if (ft_strcmp(cmd, "unset") == 0)
		return (UNSET_BLTIN);
	if (ft_strcmp(cmd, "export") == 0)
		return (EXPORT_BLTIN);
	if (ft_strcmp(cmd, "cd") == 0)
		return (CD_BLTIN);
	return (NO_BLTIN);
}

void	parse_tokens(t_mini_data	*data)
{
	t_cmd	*new;

	if (!data->tokens)
		return ;
	if (is_pipe_token(data->tokens->token))
		return (report_parser_syntax_error(data));
	while (data->tokens)
	{
		new = safe_calloc(data, 1, sizeof(t_cmd));
		if (!fill_single_command(data, new))
			return (free_cmd(&new));
		new->builtin = is_cmd_builtin(new->args[0]);
		append_command(data, &new);
		if (!data->tokens || !is_pipe_token(data->tokens->token))
			break ;
		shift_token(&data->tokens);
		if (!data->tokens || is_pipe_token(data->tokens->token))
		{
			if (data->tokens)
				return (report_parser_syntax_error(data));
			else
				return (report_parser_syntax_error(data));
		}
	}
	find_shell_params_declarations(data);
}

int	process_single_token(t_mini_data	*data, t_cmd *cmd)
{
	if (ft_strcmp(data->tokens->token, "<") == 0
		|| ft_strcmp(data->tokens->token, "<<") == 0)
		return (handle_input_redirection(data, cmd));
	else if (ft_strcmp(data->tokens->token, ">") == 0
		|| ft_strcmp(data->tokens->token, ">>") == 0)
		return (handle_output_redirection(data, cmd));
	else
	{
		add_curr_token_to_array(data, &cmd->args);
		return (1);
	}
}

static int	handle_output_redirection(t_mini_data	*data, t_cmd *cmd)
{
	if (!data->tokens->next || is_operator_token((data->tokens->next->token)))
	{
		if (data->tokens->next)
			return (report_parser_syntax_error(data), 0);
		else
			return (report_parser_syntax_error(data), 0);
	}
	if (ft_strcmp(data->tokens->token, ">>") == 0)
		add_outfile_write_mode(data, &cmd->write_mode,
			O_WRONLY | O_CREAT | O_APPEND);
	else
		add_outfile_write_mode(data, &cmd->write_mode,
			O_WRONLY | O_CREAT | O_TRUNC);
	shift_token(&data->tokens);
	add_curr_token_to_array(data, &cmd->outfile);
	return (1);
}

static int	handle_input_redirection(t_mini_data	*data, t_cmd *cmd)
{
	if (!data->tokens->next || is_operator_token(data->tokens->next->token))
	{
		if (data->tokens->next)
			return (report_parser_syntax_error(data), 0);
		else
			return (report_parser_syntax_error(data), 0);
	}
	if (ft_strcmp(data->tokens->token, "<<") == 0)
		cmd->is_heredoc = 1;
	else
		cmd->is_heredoc = 0;
	shift_token(&data->tokens);
	if (cmd->infile)
		free(cmd->infile);
	cmd->infile = safe_strdup(data, data->tokens->token);
	return (1);
}

static void	add_outfile_write_mode(t_mini_data	*data, int	**arr, int mode)
{
	int	i;

	i = 0;
	if (!*arr)
	{
		*arr = safe_calloc(data, 2, sizeof(int));
		(*arr)[0] = mode;
		(*arr)[1] = -1;
	}
	else
	{
		while ((*arr)[i] != -1)
			i++;
		*arr = safe_realloc(data, *arr, sizeof(int) * (i + 1),
				sizeof(int) * (i + 2));
		(*arr)[i] = mode;
		(*arr)[i + 1] = -1;
	}
}
