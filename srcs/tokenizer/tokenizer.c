/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 05:01:03 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/28 00:18:41 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static void	handle_quote_transitions(char **str, t_tknz_st *state);
static void	new_token_metachar(t_mini_data	*data, char	**str);
static int	find_unclosed_quotes(char	*input);
static void	new_token_normal(t_mini_data *data, char **str, t_tknz_st state);

static void	new_token_normal(t_mini_data *data, char **str, t_tknz_st state)
{
	char	*tmp;
	size_t	len;

	data->buf_size = MAX_TOKEN_LEN;
	len = 0;
	data->tkn_buffer = safe_calloc(data, data->buf_size + 1, sizeof(char));
	while (**str)
	{
		if ((state == NORM) && (ft_isspace(**str) || is_metachar(**str)))
			break ;
		handle_quote_transitions(str, &state);
		realloc_buffer(data, &data->buf_size, len);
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

static void	new_token_metachar(t_mini_data	*data, char	**str)
{
	int					i;
	int					len;
	char				*token;
	static t_tkn		tokens[] = {{">>", REDIR_OUT_A, NULL},
	{"<<", REDIR_HD, NULL},
	{">", REDIR_OUT_T, NULL},
	{"<", REDIR_INF, NULL},
	{"|", PIPE, NULL},
	{NULL, -1, NULL}};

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

static int	find_unclosed_quotes(char	*input)
{
	t_tknz_st	state;
	bool		has_quote;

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

void	tokenizer(t_mini_data	*data,	char	*input)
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
	append_token(data, NULL, END);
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
