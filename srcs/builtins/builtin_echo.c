/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 03:37:22 by lde-medi          #+#    #+#             */
/*   Updated: 2025/09/23 03:11:37 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static int	check_flag(char	*arg)
{
	int	i;

	i = 0;
	if (arg[i++] != '-')
		return (0);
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
		while (check_flag(args[i]) && flag == 0)
		{
			newline = 0;
			i++;
		}
		flag = 1;
		ft_printf("%s", args[i]);
		if (args[i + 1])
			ft_printf(" ");
		i++;
	}
	if (newline)
		ft_printf("\n");
	return (0);
}
