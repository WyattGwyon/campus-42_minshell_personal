/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 03:38:49 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/14 19:37:03 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

#define EXIT_ERROR "minishell: exit: %s: numeric argument required\n"

static int	str_isnum(char	*str);

int	builtin_exit(t_mini_data	*data, char	**args)
{
	int	exit_code;

	if (!args[1])
		exit_code = 0;
	else if (args[2])
	{
		ft_dprintf(2, "minishell: exit: too many arguments\n");
		return (1);
	}
	else if (args[1] && str_isnum(args[1]))
		exit_code = ft_atoi(args[1]);
	else
	{
		ft_dprintf(2, EXIT_ERROR, args[1]);
		exit_code = 2;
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
