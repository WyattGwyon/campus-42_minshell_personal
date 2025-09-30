/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 23:52:50 by lde-medi          #+#    #+#             */
/*   Updated: 2025/09/30 17:17:52 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	free_array(char	**arr)
{
	int	i;

	if (arr)
	{
		i = 0;
		while (arr[i])
		{
			free(arr[i]);
			i++;
		}
		free(arr);
	}
}

void	free_cwd(t_mini_data	*data)
{
	free(data->cwd);
}

void	free_prompt_data(t_prompt_d	*prompt_d)
{
	ft_multifree(2, &prompt_d->prompt, &prompt_d->line);
}

void	free_cmd(t_cmd	**cmd)
{
	free_array((*cmd)->outfile);
	free_array((*cmd)->args);
	ft_multifree(3, &(*cmd)->infile, &(*cmd)->write_mode, &(*cmd)->cmd_path);
	free(*cmd);
}
