/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 03:38:49 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/28 00:50:02 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static int	str_isnum(char	*str);

int	builtin_exit(t_mini_data	*data, char	**args)
{
	int	exit_code;

	if (isatty(STDIN_FILENO))
		ft_dprintf(1, "exit\n");
	if (!args[1])
		exit_code = 0;
	else if (!str_isnum(args[1]))
	{
		ft_dprintf(2, ERR_EXIT_INV_ARG, args[1]);
		exit_code = 2;
	}
	else
	{
		exit_code = ft_atoi(args[1]);
		if (args[2])
		{
			ft_dprintf(STDERR_FILENO, ERR_EXIT_ARGS_N);
			return (1);
		}
	}
	clean_all_data(data);
	exit(exit_code);
}

static int	str_isnum(char	*str)
{
	if (!str || !*str)
		return (0);
	if (*str == '+' || *str == '-')
		str++;
	while (*str)
	{
		if (!ft_isdigit(*str))
			return (0);
		str++;
	}
	return (1);
}
