/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   safe_pipops.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/18 07:14:17 by lde-medi          #+#    #+#             */
/*   Updated: 2025/09/20 02:21:51 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

int	safe_dup(t_mini_data	*data, int fd)
{
	int	n_fd;

	n_fd = dup(fd);
	if (n_fd == -1)
		exit_with_error(data, "dup");
	return (n_fd);
}

int	safe_dup2(t_mini_data	*data, int fd, int fd_d)
{
	int	n_fd;

	n_fd = dup2(fd, fd_d);
	if (n_fd == -1)
		exit_with_error(data, "dup");
	return (n_fd);
}

void	safe_pipe(t_mini_data	*data, int *pip)
{
	if (pipe(pip) == -1)
		exit_with_error(data, "pipe");
}

int	safe_fork(t_mini_data	*data)
{
	int	pid;

	pid = fork();
	if (pid == -1)
		exit_with_error(data, "fork");
	return (pid);
}
