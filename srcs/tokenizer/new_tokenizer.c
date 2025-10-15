/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   new_tokenizer.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 05:01:03 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/15 06:23:55 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static void	handle_quote_transitions(char **str, t_tknz_st *state);

int	is_metachar(unsigned char	c)
{
	return (c == '<' || c == '>' || c == '|');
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
	else if (prev_tkn && (prev_tkn->type == REDIR_OUT_A || prev_tkn->type == REDIR_OUT_T))
		tp = OUTFILE_NM;
	else
		tp = TOKEN;
	return (tp);
}

static void	check_buffer_size(t_mini_data	*data, size_t *buf_size, size_t len)
{
	while (len >= *buf_size)
    {
		if (buf_size == 0)
			*buf_size = 1;
        data->tkn_buffer = safe_realloc(data, data->tkn_buffer, *buf_size + 1, (*buf_size * 2) + 1);
        *buf_size *= 2;
    }
}

void    new_token_normal(t_mini_data *data, char **str, t_tknz_st state)
{
    char    *tmp;
    size_t  len;

    data->buf_size = MAX_TOKEN_LEN;
    len = 0;
    data->tkn_buffer = safe_calloc(data, data->buf_size + 1, sizeof(char));
    while (**str)
    {
        if ((state == NORM) && (ft_isspace(**str) || is_metachar(**str)))
            break;
        handle_quote_transitions(str, &state);
		check_buffer_size(data, &data->buf_size, len);
        data->tkn_buffer[len++] = **str;
        (*str)++;
    }
    if (data->tkn_buffer[0] && state == NORM)
    {
        tmp = safe_strdup(data, data->tkn_buffer);
        append_token(data, tmp, get_token_type(data->tokens, tmp, state));
    }
    ft_multifree(1, &data->tkn_buffer);
}

void	new_token_metachar(t_mini_data	*data, char	**str)
{
	int					i;
	int					len;
	char				*token;
	static t_tkn	tokens[] = {{">>", REDIR_OUT_A, NULL}, {"<<", REDIR_HD, NULL},
		{">", REDIR_OUT_T, NULL}, {"<", REDIR_INF, NULL}, {"|", PIPE, NULL}, {NULL, -1, NULL}};

	i = -1;
	while (tokens[++i].token)
	{
		len = ft_strlen(tokens[i].token);
		if (ft_strncmp(*str, tokens[i].token, len) == 0)
		{
			token = safe_strdup(data, tokens[i].token);
			append_token(data, token, tokens[i].type);
			(*str) += len;
			return ;
		}
	}
}

int	find_unclosed_quotes(char	*input)
{
	t_tknz_st state;
	bool	has_quote;

	state = NORM;
	has_quote = false;
	while (*input)
	{
		if (*input == '"' || *input == '\'')
			has_quote = true;
		handle_quote_transitions(&input, &state);
		input++;
	}
	if (has_quote && state != NORM)
		return (1);
	else
		return (0);
}

void	new_tokenizer(t_mini_data	*data,	char	*input)
{
	if (find_unclosed_quotes(input))
	{
		ft_dprintf(2, "minishell: syntax error: unclosed quote.\n");
		data->last_exit_code = 2;
		return ;
	}
	while (*input)
	{
		if (ft_isspace(*input))
			input++;
		else if (is_metachar(*input))
			new_token_metachar(data, &input);
		else
			new_token_normal(data, &input, NORM);
	}
	new_expand_tokens(data);
}

static void	handle_quote_transitions(char **str, t_tknz_st *state)
{
	if (**str == '"' && (*state == NORM || *state == IN_DB_QT))
	{
		if (*state == NORM)
			*state = IN_DB_QT;
		else
			*state = NORM;
	}
	if (**str == '\'' && (*state == NORM || *state == IN_SG_QT))
	{
		if (*state == NORM)
			*state = IN_SG_QT;
		else
			*state = NORM;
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

static void	copy_var_to_token(t_mini_data	*data,
				char	**str, size_t *buf_size, size_t *len)
{
	t_env	*env;

	env = get_env_var(data->env, *str);
	if (env && env->value)
	{
		(*len) += ft_strlen(env->value);
		check_buffer_size(data, buf_size, *len);
		ft_strlcat(data->tkn_buffer, env->value, *buf_size + 1);
	}
	while (ft_isalnum(**str) || **str == '_')
		(*str)++;
}

static void	new_expand_dollar(t_mini_data	*data, char	**str, size_t *buf_size, size_t *len)
{
	char	*env_val;

	(*str)++;
	if (**str == '?')
	{
		env_val = safe_itoa(data, data->last_exit_code);
		(*len) += ft_strlen(env_val);
		check_buffer_size(data, buf_size, *len);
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
		check_buffer_size(data, buf_size, *len);
		data->tkn_buffer[(*len) - 2] = '$';
		data->tkn_buffer[(*len) - 1] = **str;
		(*str)++;
	}
}

static void	expand_single_token(t_mini_data	*data, t_tkn	*token)
{
	t_exp_st	state;
	char		*tok;
	size_t  	len;

    len = 0;
    data->tkn_buffer = safe_calloc(data, data->buf_size + 1, sizeof(char));
	state = EXP_ON;
	tok = token->token;
	while (*tok)
	{
		check_expansion_state(tok, &state);
		if (*tok == '$' && 	*(tok + 1) && state == EXP_ON)
			new_expand_dollar(data, &tok, &data->buf_size, &len);
		else
		{
			check_buffer_size(data, &data->buf_size, len + 1);
        	data->tkn_buffer[len++] = *tok;
        	tok++;
		}
	}
	ft_multifree(1, &token->token);
    token->token = safe_strdup(data, data->tkn_buffer);
    ft_multifree(1, &data->tkn_buffer);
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

void	new_expand_tokens(t_mini_data	*data)
{
	t_tkn	*token;
	char	*tmp;

	token = data->tokens;
	while (token)
	{
		data->buf_size = MAX_TOKEN_LEN;
		expand_single_token(data, token);
		tmp = remove_quotes(data, token->token);
		ft_multifree(1, &token->token);
		token->token = tmp;
		token = token->next;
	}
}
