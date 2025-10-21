/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 01:29:52 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/21 01:59:23 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIST_H
# define LIST_H

typedef struct s_minishell_data		t_mini_data;
typedef struct s_token_list			t_tkn;
typedef struct s_command_list		t_cmd;
typedef enum e_token_type			t_tkn_tp;

void		*shift_from_list(void **list_head, size_t next_offset);
void		append_to_list(void **list_head,
				void *new_node, size_t next_offset);
void		shift_token(t_tkn **tokens);
void		shift_command(t_cmd **commands);
void		append_token(t_mini_data	*data, char	*token, t_tkn_tp tp);
void		append_command(t_mini_data *data, t_cmd **cmd);

#endif