/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 04:53:50 by lde-medi          #+#    #+#             */
/*   Updated: 2025/09/23 03:16:09 by lde-medi         ###   ########.fr       */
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
	ft_putchar_fd('\n', 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
	g_last_signal = SIGINT;
}
#endif
