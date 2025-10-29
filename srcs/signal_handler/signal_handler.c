/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_handler.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 04:53:50 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/29 14:59:08 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

// might want to remove rl_on_new_line

void	handle_sigint(int sig)
{
	(void)sig;
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
	rl_done = 1;
	g_last_signal = SIGINT;
}

void	check_if_sigint(t_mini_data *data)
{
	if (g_last_signal == SIGINT)
	{
		data->last_exit_code = 130;
		g_last_signal = 0;
	}
}
