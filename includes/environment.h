/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 00:46:39 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/21 03:18:54 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENVIRONMENT_H
# define ENVIRONMENT_H

# define SH_PARAM false
# define SH_VAR true

typedef struct s_minishell_data		t_mini_data;

typedef struct s_environment_var
{
	int							exp;
	char						*name;
	char						*value;
	struct s_environment_var	*next;
}	t_env;

t_env		*create_env_var(t_mini_data *data,
				const char *name, const char *value, bool exp);
void		update_env_var_value(t_mini_data *data,
				t_env *env_var, const char *value, bool exp);
void		free_env_var(t_env *env_var);
int			env_list_len(t_env *env);
int			set_env_var(t_mini_data *data, char *name, char *value, bool exp);
int			unset_env_var(t_mini_data *data, const char *name);
t_env		*get_env_var(t_env *env, char *name);
int			is_valid_var_name(char	*name);

#endif