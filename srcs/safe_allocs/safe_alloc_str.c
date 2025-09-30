/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   safe_alloc_str.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 23:43:44 by lde-medi          #+#    #+#             */
/*   Updated: 2025/09/20 02:21:45 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

char	*safe_strdup(t_mini_data	*data, const char *src)
{
	char	*ptr;

	ptr = ft_strdup(src);
	if (!ptr)
		exit_with_error(data, "ft_strdup");
	return (ptr);
}

char	**safe_split(t_mini_data	*data, const char	*s, char c)
{
	char	**ptr;

	ptr = ft_split(s, c);
	if (!ptr)
		exit_with_error(data, "ft_split");
	return (ptr);
}

char	*safe_substr(t_mini_data	*data,
		const char *src, unsigned int start, size_t len)
{
	char	*ptr;

	ptr = ft_substr(src, start, len);
	if (!ptr)
		exit_with_error(data, "ft_substr");
	return (ptr);
}

char	*safe_substr_free(t_mini_data	*data,
		char *src, unsigned int start, size_t len)
{
	char	*ptr;

	ptr = ft_substr(src, start, len);
	if (!ptr)
	{
		free(src);
		exit_with_error(data, "ft_substr");
	}
	free(src);
	return (ptr);
}

char	*safe_itoa(t_mini_data	*data, int nb)
{
	char	*ptr;

	ptr = ft_itoa(nb);
	if (!ptr)
		exit_with_error(data, "ft_itoa");
	return (ptr);
}
