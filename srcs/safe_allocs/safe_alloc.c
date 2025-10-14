/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   safe_alloc.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 06:54:01 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/09 17:32:43 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	*safe_calloc(t_mini_data	*data, size_t count, size_t size)
{
	void	*ptr;

	ptr = ft_calloc(count, size);
	if (!ptr)
		exit_with_error(data, "ft_calloc");
	return (ptr);
}

void	*safe_realloc(t_mini_data	*data,
		void *orig_ptr, size_t old_size, size_t new_size)
{
	void	*ptr;

	ptr = ft_realloc(orig_ptr, old_size, new_size);
	if (!ptr)
	{
		free(orig_ptr);
		exit_with_error(data, "ft_realloc");
	}
	return (ptr);
}

char	*safe_strjoin(t_mini_data	*data, const char	*s1, const char	*s2)
{
	char	*str;

	str = ft_strjoin(s1, s2);
	if (!str)
		exit_with_error(data, "ft_strjoin");
	return (str);
}
