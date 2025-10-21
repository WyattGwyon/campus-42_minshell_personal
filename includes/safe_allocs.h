/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   safe_allocs.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 01:42:59 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/21 01:44:45 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SAFE_ALLOCS_H
# define SAFE_ALLOCS_H

typedef struct s_minishell_data		t_mini_data;

char	*safe_strdup(t_mini_data *data, const char *src);
char	**safe_split(t_mini_data *data, const char *s, char c);
char	*safe_substr(t_mini_data *data,
			const char *src, unsigned int start, size_t len);
char	*safe_substr_free(t_mini_data *data,
			char *src, unsigned int start, size_t len);
char	*safe_itoa(t_mini_data *data, int nb);
int		safe_dup(t_mini_data *data, int fd);
int		safe_dup2(t_mini_data *data, int fd, int fd_d);
void	safe_pipe(t_mini_data *data, int *pip);
int		safe_fork(t_mini_data *data);
void	*safe_calloc(t_mini_data *data, size_t count, size_t size);
void	*safe_realloc(t_mini_data *data,
			void *orig_ptr, size_t old_size, size_t new_size);
char	*safe_strjoin(t_mini_data *data, const char *s1, const char *s2);

#endif
