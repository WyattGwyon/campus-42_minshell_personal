/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_expansion.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 04:53:21 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/17 05:10:38 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	hdoc_exp_dollar(t_mini_data	*data, int fd, char **line)
{
	t_env	*var;

	(*line)++;
	if (**line == '?')
	{
		ft_putnbr_fd(data->last_exit_code, fd);
		(*line)++;
	}
	else if (ft_isalpha(**line) || **line == '_')
	{
		var = get_env_var(data->env, *line);
		if (var && var->value)
			ft_putstr_fd(var->value, fd);
		while (ft_isalnum(**line) || **line == '_')
			(*line)++;
	}
	else if (ft_isdigit(**line))
		return ;
	else
	{
		ft_putchar_fd('$', fd);
		ft_putchar_fd(**line, fd);
		(*line)++;
	}
}

void	hd_write_expansions(t_mini_data *data, int fd, char	*line)
{
	while (*line)
	{
		if (*line == '$')
		{
			hdoc_exp_dollar(data, fd, &line);
		}
		else
		{
			write(fd, line, 1);
			line++;
		}
	}
}
