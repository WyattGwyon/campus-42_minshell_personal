/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list_shift.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 23:47:41 by lde-medi          #+#    #+#             */
/*   Updated: 2025/09/27 03:57:19 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	*shift_from_list(void **list_head, size_t next_offset)
{
	char	*head_bytes;
	void	*removed_node;

	if (!*list_head)
		return (NULL);
	head_bytes = (char *)*list_head;
	removed_node = *list_head;
	*list_head = *(void **)(head_bytes + next_offset);
	return (removed_node);
}

void	shift_token(t_tkn	**tokens)
{
	t_tkn	*removed;

	if (!*tokens)
		return ;
	removed = shift_from_list((void **)tokens, offsetof(t_tkn, next));
	if (removed)
		ft_multifree(2, &removed->token, &removed);
}

void	shift_command(t_cmd	**commands)
{
	t_cmd	*removed;

	if (!*commands)
		return ;
	removed = shift_from_list((void **)commands, offsetof(t_cmd, next));
	if (removed)
		free_cmd(&removed);
}
