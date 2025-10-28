/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 07:38:30 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/29 00:11:05 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static char	*remove_quotes(t_mini_data	*data, char	*str);
static void	expand_single_token(t_mini_data	*data, t_tkn	*token);
static void	check_expansion_state(char	*token, t_exp_st	*state);
static void	new_expand_dollar(t_mini_data	*data, char	**str,
				size_t *buf_size, size_t *len);

void	new_expand_tokens(t_mini_data	*data)
{
	t_tkn	*token;
	char	*tmp;

	token = data->tokens;
	while (token)
	{
		data->buf_size = MAX_TOKEN_LEN;
		if (ft_strchr(token->token, '$'))
			expand_single_token(data, token);
		if (ft_strchr(token->token, '"') || ft_strchr(token->token, '\''))
		{
			tmp = remove_quotes(data, token->token);
			ft_multifree(1, &token->token);
			token->token = tmp;
		}
		token = token->next;
	}
}

static char	*remove_quotes(t_mini_data	*data, char	*str)
{
	char	*result;
	int		j;
	int		state;

	result = safe_calloc(data, ft_strlen(str) + 1, sizeof(char));
	j = 0;
	state = NORM;
	while (*str)
	{
		if (*str == '"' && state == NORM)
			state = IN_DB_QT;
		else if (*str == '"' && state == IN_DB_QT)
			state = NORM;
		else if (*str == '\'' && state == NORM)
			state = IN_SG_QT;
		else if (*str == '\'' && state == IN_SG_QT)
			state = NORM;
		else
			result[j++] = *str;
		str++;
	}
	return (result);
}

static void	expand_single_token(t_mini_data	*data, t_tkn	*token)
{
	t_exp_st	state;
	char		*tok;
	size_t		len;

	len = 0;
	data->tkn_buffer = safe_calloc(data, data->buf_size + 1, sizeof(char));
	state = EXP_ON;
	tok = token->token;
	while (*tok)
	{
		check_expansion_state(tok, &state);
		if (*tok == '$' && *(tok + 1) && state == EXP_ON)
			new_expand_dollar(data, &tok, &data->buf_size, &len);
		else
		{
			realloc_buffer(data, &data->buf_size, len + 1);
			data->tkn_buffer[len++] = *tok;
			tok++;
		}
	}
	ft_multifree(1, &token->token);
	if (*data->tkn_buffer)
		token->token = safe_strdup(data, data->tkn_buffer);
	ft_multifree(1, &data->tkn_buffer);
}

static void	new_expand_dollar(t_mini_data	*data, char	**str,
		size_t *buf_size, size_t *len)
{
	char	*env_val;

	(*str)++;
	if (**str == '?')
	{
		env_val = safe_itoa(data, data->last_exit_code);
		(*len) += ft_strlen(env_val);
		realloc_buffer(data, buf_size, *len);
		ft_strlcat(data->tkn_buffer, env_val, *buf_size + 1);
		free(env_val);
		(*str)++;
	}
	else if (ft_isalpha(**str) || **str == '_')
		copy_var_to_token(data, str, buf_size, len);
	else if (ft_isdigit(**str))
		(*str)++;
	else
	{
		(*len) += 2;
		realloc_buffer(data, buf_size, *len);
		data->tkn_buffer[(*len) - 2] = '$';
		data->tkn_buffer[(*len) - 1] = **str;
		(*str)++;
	}
}

static void	check_expansion_state(char	*token, t_exp_st	*state)
{
	if (*token == '\'')
	{
		if (*state == EXP_OFF)
		{
			*state = EXP_ON;
			return ;
		}
		while (*token)
		{
			token++;
			if (*token == '\'')
			{
				*state = EXP_OFF;
				return ;
			}
		}
	}
}
