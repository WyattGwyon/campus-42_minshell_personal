/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 04:49:46 by lde-medi          #+#    #+#             */
/*   Updated: 2025/09/29 04:03:28 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static char	*remove_quotes(t_mini_data *data, char *str);
static void	token_normal(t_mini_data	*data, char	**str, int *state);
static int	handle_quote_transitions(char **str, int *state);
static void	process_character(t_mini_data	*data,
				char **str, int *i, int state);

void	tokenizer(t_mini_data	*data, char	*str)
{
	int	state;

	state = NORM;
	while (*str)
	{
		if (ft_isspace(*str))
			str++;
		else if (is_metachar(*str))
			token_metachar(data, &str, &state);
		else
			token_normal(data, &str, &state);
	}
}

static void	token_normal(t_mini_data	*data, char	**str, int *state)
{
	int		i;
	int		has_qt;
	char	*output;

	has_qt = 0;
	ft_bzero(data->token_buffer, MAX_TOKEN_LEN);
	i = 0;
	while (**str)
	{
		if ((*state == NORM || *state == HEREDOC_NEXT)
			&& (ft_isspace(**str) || is_metachar(**str)))
			break ;
		if (handle_quote_transitions(str, state))
			has_qt = 1;
		process_character(data, str, &i, *state);
	}
	if (data->token_buffer[0])
	{
		if (has_qt && *state == NORM)
			output = remove_quotes(data, data->token_buffer);
		else
			output = safe_strdup(data, data->token_buffer);
		append_token(data, output);
	}
	*state = NORM;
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

static int	handle_quote_transitions(char **str, int *state)
{
	if (**str == '"' && (*state == NORM || *state == IN_DB_QT))
	{
		if (*state == NORM)
			*state = IN_DB_QT;
		else
			*state = NORM;
		return (1);
	}
	if (**str == '\'' && (*state == NORM || *state == IN_SG_QT))
	{
		if (*state == NORM)
			*state = IN_SG_QT;
		else
			*state = NORM;
		return (1);
	}
	return (0);
}

static void	process_character(t_mini_data	*data,
		char **str, int *i, int state)
{
	if (**str == '$' && state != IN_SG_QT && state != HEREDOC_NEXT)
		expand_dollar(data, str, data->token_buffer, i);
	else
		data->token_buffer[(*i)++] = **str;
	(*str)++;
}
