/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 02:58:11 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/21 01:57:59 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define _GNU_SOURCE

# include <errno.h>
# include <stdlib.h>
# include <stdbool.h>
# include <stddef.h>
# include <signal.h>
# include <sys/stat.h>
# include <sys/wait.h>
# include <readline/readline.h>
# include <readline/history.h>

# include <libft.h>
# include <builtins.h>
# include <cleanup.h>
# include <environment.h>
# include <executor.h>
# include <init.h>
# include <list.h>
# include <parser.h>
# include <safe_allocs.h>
# include <signal_handler.h>
# include <tokenizer.h>

# define YELLOW "\e[0;93m"
# define DEFAULT "\033[0m"
# define BLUE "\e[0;94m"

# define BOLD        "\033[1m"
# define DIM         "\033[2m"

# define CYAN        "\033[36m"   
# define PURPLE      "\033[35m"     
# define GREEN       "\033[32m" 
# define RED         "\033[31m"   
# define MAGENTA     "\033[95m"   
# define ORANGE      "\033[38;5;208m"

typedef struct s_minishell_data
{
	t_prompt_d					prompt_d;
	t_tkn						*tokens;
	char						*tkn_buffer;
	size_t						buf_size;
	t_cmd						*commands;
	t_env						*env;
	t_exec						exec;
	char						**envp;
	char						*cwd;
	char						*oldpwd;
	int							last_exit_code;	
}	t_mini_data;

extern volatile sig_atomic_t	g_last_signal;

void		print_commands(t_cmd *cmd);
void		print_tokens(t_mini_data *data);
void		input_loop(t_mini_data	*data);

#endif
