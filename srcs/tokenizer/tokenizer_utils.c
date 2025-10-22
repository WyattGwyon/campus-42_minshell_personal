/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 07:58:51 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/22 00:37:17 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	realloc_buffer(t_mini_data	*data, size_t *buf_size, size_t len)
{
	while (len >= *buf_size)
	{
		if (buf_size == 0)
			*buf_size = 1;
		data->tkn_buffer = safe_realloc(data, data->tkn_buffer,
				*buf_size + 1, (*buf_size * 2) + 1);
		*buf_size *= 2;
	}
}

int	is_metachar(unsigned char c)
{
	return (c == '<' || c == '>' || c == '|');
}

void	copy_var_to_token(t_mini_data	*data,
				char	**str, size_t *buf_size, size_t *len)
{
	t_env	*env;

	env = get_env_var(data->env, *str);
	if (env && env->value)
	{
		(*len) += ft_strlen(env->value);
		realloc_buffer(data, buf_size, *len);
		ft_strlcat(data->tkn_buffer, env->value, *buf_size + 1);
	}
	while (ft_isalnum(**str) || **str == '_')
		(*str)++;
}

t_tkn_tp	get_token_type(t_tkn	*prev_tkn, char	*curr_tkn, int state)
{
	t_tkn_tp	tp;

	while (prev_tkn && prev_tkn->next)
		prev_tkn = prev_tkn->next;
	if (prev_tkn && prev_tkn->type == REDIR_HD)
	{
		if (state == NORM && (*curr_tkn == '\'' || *curr_tkn == '"'))
			tp = HD_LIM;
		else
			tp = HD_LIM_EXP;
	}
	else if (prev_tkn && prev_tkn->type == REDIR_INF)
		tp = INFILE_NM;
	else if (prev_tkn && prev_tkn->type == REDIR_OUT_A)
		tp = OUTF_AP_NM;
	else if (prev_tkn && prev_tkn->type == REDIR_OUT_T)
		tp = OUTF_TR_NM;
	else
		tp = TOKEN;
	return (tp);
}
