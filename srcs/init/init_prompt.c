/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_prompt.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 04:10:41 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/21 04:56:45 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	init_prompt(t_mini_data	*data)
{
	char		*out;

	out = ft_join_n_str(PMPT_PRFX, YELLOW, data->cwd, DEFAULT, "$ ", NULL);
	if (!out)
		exit_with_error(data, "ft_join_n_str");
	data->prompt_d.prompt = out;
}

void	refresh_prompt(t_mini_data	*data)
{
	if (data->prompt_d.prompt)
		free(data->prompt_d.prompt);
	data->prompt_d.prompt = ft_join_n_str(PMPT_PRFX,
			YELLOW, data->cwd, DEFAULT, "$ ", NULL);
	if (!data->prompt_d.prompt)
		exit_with_error(data, "ft_join_n_str");
}
