/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 01:19:52 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/21 01:58:46 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INIT_H
# define INIT_H

# define PMPT_PRFX "\033[1m\e[44m\033[38;5;208m-minishell-\e[40m\033[0m: "

typedef struct s_prompt_data
{
	char	*prompt;
	char	*line;
}	t_prompt_d;

typedef struct s_minishell_data		t_mini_data;

void		init_prompt(t_mini_data *data);
void		refresh_prompt(t_mini_data	*data);
void		init_home(t_mini_data *data);
void		init_exec(t_mini_data *data);
void		init_minishell_data(t_mini_data *data, char **envp);
void		create_envp_array(t_mini_data *data);
void		init_cwd(t_mini_data *data);

#endif