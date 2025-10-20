/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 00:35:05 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/21 00:43:41 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLEANUP_H
# define CLEANUP_H

typedef struct s_minishell_data		t_mini_data;
typedef struct s_prompt_data		t_prompt_d;
typedef struct s_command_list		t_cmd;
typedef struct s_environment_var	t_env;
typedef struct s_token_list			t_tkn;
typedef struct s_executor_data		t_exec;

void		free_array(char **arr);
void		free_cwd(t_mini_data *data);
void		free_prompt_data(t_prompt_d *prompt_d);
void		free_cmd(t_cmd **cmd);
void		free_exec(t_mini_data *data, t_exec *exec);
void		exit_with_error(t_mini_data *data, const char *msg);
void		free_env_list(t_env **env);
void		free_tokens_list(t_tkn **tokens);
void		free_cmd_list(t_cmd **commands);
void		clean_all_data(t_mini_data *data);

#endif