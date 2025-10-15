/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 03:37:22 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/15 07:28:44 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static int	check_flag(char	*arg)
{
	int	i;

	i = 0;
	if (!arg)
		return (0);
	if (arg[i] && arg[i] != '-')
		return (0);
	if (arg[i])
		i++;
	if (!arg[i])
		return (0);
	while (arg[i])
	{
		if (arg[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

int	builtin_echo(t_mini_data	*data, char	**args)
{
	int	i;
	int	flag;
	int	newline;

	(void)data;
	i = 1;
	newline = 1;
	flag = 0;
	while (args[i])
	{
		if (check_flag(args[i]) && flag == 0)
		{
			newline = 0;
			i++;
		}
		else
		{
			flag = 1;
			ft_printf("%s", args[i]);
			i++;
			if (args[i])
				ft_printf(" ");
		}
	}
	if (newline)
		ft_printf("\n");
	return (0);
}
