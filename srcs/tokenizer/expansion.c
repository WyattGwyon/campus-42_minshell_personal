/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 04:51:51 by lde-medi          #+#    #+#             */
/*   Updated: 2025/09/27 01:24:18 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static void	copy_var_to_token(t_mini_data	*data,
				char	**str, char	*token, int *i);
static void	check_var_in_brackets(t_mini_data	*data,
				char	**str, char	*token, int	*i);

void	expand_dollar(t_mini_data	*data, char	**str, char	*token, int *i)
{
	char	*env_val;

	(*str)++;
	if (**str == '?')
	{
		env_val = safe_itoa(data, data->last_exit_code);
		ft_strlcat(token, env_val, MAX_TOKEN_LEN);
		free(env_val);
		(*i) = ft_strlen(token);
	}
	else if (**str == '{')
		check_var_in_brackets(data, str, token, i);
	else if (ft_isalnum(**str) || **str == '_')
		copy_var_to_token(data, str, token, i);
	else
	{
		token[(*i)++] = '$';
		token[(*i)++] = **str;
	}
}

static void	check_var_in_brackets(t_mini_data	*data,
				char	**str, char	*token, int	*i)
{
	int		j;
	char	var_name[MAX_TOKEN_LEN];
	char	*env_val;

	(*str)++;
	j = 0;
	while (**str && **str != '}' && j < MAX_TOKEN_LEN - 1)
	{
		var_name[j++] = **str;
		(*str)++;
	}
	var_name[j] = 0;
	if (**str == '}')
	{
		(*str)++;
		env_val = get_env_var(data->env, var_name);
		if (env_val)
			ft_strlcat(token, env_val, MAX_TOKEN_LEN);
		*i = ft_strlen(token);
	}
}

static void	copy_var_to_token(t_mini_data	*data,
				char	**str, char	*token, int *i)
{
	char	*env_value;

	env_value = get_env_var(data->env, *str);
	if (env_value)
		ft_strlcat(token, env_value, MAX_TOKEN_LEN);
	while (ft_isalnum(**str) || **str == '_')
		(*str)++;
	*i = ft_strlen(token);
	(*str)--;
}

int	is_metachar(unsigned char c)
{
	return (c == '|' || c == '<' || c == '>');
}

void	token_metachar(t_mini_data	*data, char	**str, int *state)
{
	int		i;
	int		token_len;
	char	*token;

	token_len = 2;
	if (**str == '<' || **str == '>')
		if ((**str == '<' && (*str)[1] == '<')
			|| (**str == '>' && (*str)[1] == '>'))
			token_len++;
	token = safe_calloc(data, token_len, sizeof(char));
	i = -1;
	while (++i < token_len - 1)
	{
		token[i] = **str;
		(*str)++;
	}
	if (ft_strcmp(token, "<<") == 0)
		*state = HEREDOC_NEXT;
	append_token(data, token);
}
