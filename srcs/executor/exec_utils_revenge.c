/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils_revenge.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 05:00:26 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/18 05:00:39 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

char	*get_cmd_path(t_mini_data *data, char	*cmd_name)
{
	int		i;
	char	*path;

	if (!cmd_name)
		return (ft_strdup(""));
	if (access(cmd_name, X_OK) == 0 || ft_strchr(cmd_name, '/') != NULL)
		return (ft_strdup(cmd_name));
	i = 0;
	path = NULL;
	if (!data->exec.all_paths)
		return (ft_strdup(cmd_name));
	while (data->exec.all_paths[i])
	{
		path = ft_join_n_str(data->exec.all_paths[i++], "/", cmd_name, NULL);
		if (!path)
			exit_with_error(data, "ft_join_n_str");
		if (access(path, X_OK) == 0)
			return (path);
		free(path);
	}
	return (NULL);
}
