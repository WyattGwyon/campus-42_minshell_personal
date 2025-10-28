/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list_append.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 23:45:54 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/28 03:32:01 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	append_to_list(void	**list_head, void	*new_node, size_t next_offset)
{
	char	*current;
	char	*new_node_bytes;
	void	**new_next_field;

	new_node_bytes = (char *)new_node;
	new_next_field = (void **)(new_node_bytes + next_offset);
	*new_next_field = NULL;
	if (!*list_head)
	{
		*list_head = new_node;
		return ;
	}
	current = (char *)*list_head;
	while (*(void **)(current + next_offset))
		current = *(char **)(current + next_offset);
	*(void **)(current + next_offset) = new_node;
}

void	append_token(t_mini_data	*data, char	*token, t_tkn_tp tp)
{
	t_tkn	*new;

	new = safe_calloc(data, 1, sizeof(t_tkn));
	new->token = token;
	new->type = tp;
	append_to_list((void **)&data->tokens, new, offsetof(t_tkn, next));
}

void	append_command(t_mini_data	*data, t_cmd	**cmd)
{
	t_cmd	*new;

	new = *cmd;
	new->builtin = is_cmd_builtin(new);
	append_to_list((void **)&data->commands, new, offsetof(t_cmd, next));
}
