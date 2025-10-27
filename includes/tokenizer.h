/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 01:51:36 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/28 00:00:58 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TOKENIZER_H
# define TOKENIZER_H

# define MAX_TOKEN_LEN 128

typedef enum e_token_type
{
	TOKEN,
	INFILE_NM,
	OUTF_TR_NM,
	OUTF_AP_NM,
	HD_LIM,
	HD_LIM_EXP,
	REDIR_HD,
	REDIR_INF,
	REDIR_OUT_T,
	REDIR_OUT_A,
	PIPE,
	END
}	t_tkn_tp;

typedef enum e_tokenizer_states
{
	NORM,
	IN_DB_QT,
	IN_SG_QT,
}	t_tknz_st;

typedef enum e_expander_states
{
	EXP_ON,
	EXP_OFF
}	t_exp_st;

typedef struct s_token_list
{
	char				*token;
	t_tkn_tp			type;
	struct s_token_list	*next;
}	t_tkn;

void		tokenizer(t_mini_data	*data,	char	*input);
int			is_metachar(unsigned char c);
void		new_expand_tokens(t_mini_data	*data);
void		copy_var_to_token(t_mini_data	*data,
				char	**str, size_t *buf_size, size_t *len);
void		realloc_buffer(t_mini_data	*data, size_t *buf_size, size_t len);
t_tkn_tp	get_token_type(t_tkn	*prev_tkn, char	*curr_tkn, int state);

#endif