/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 04:53:50 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/16 06:00:08 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

#ifdef DEBUG

void	handle_sigint(int sig)
{
	(void)sig;
	ft_putchar_fd('\n', 1);
	ft_putstr_fd("prompt@debug:path$ ", 1);
	fflush(stdout);
}

#else

void	handle_sigint(int sig)
{
	(void)sig;
	rl_replace_line("\n", 0);
	rl_done = 1;
	g_last_signal = SIGINT;
}
#endif

void	check_if_sigint(t_mini_data *data)
{
	if (g_last_signal == SIGINT)
	{
		data->last_exit_code = 130;
		g_last_signal = 0;
	}
}
