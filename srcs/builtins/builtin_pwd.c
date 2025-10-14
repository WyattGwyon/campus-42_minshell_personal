/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_pwd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 03:37:49 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/14 19:37:31 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

int	builtin_pwd(t_mini_data	*data, char	**args)
{
	(void)args;
	if (data->cwd)
	{
		ft_printf("%s\n", data->cwd);
		return (0);
	}
	else
	{
		ft_dprintf(2, "minishell: pwd: something broke... cwd is gone.\n");
		return (1);
	}
}
