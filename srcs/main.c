/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 03:00:21 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/14 20:21:08 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

#define WELCOME_MSG "Exit the program by hitting ctrl+D on an empty prompt\n(can do ctrl+d twice on written prompt in debug mode, yes it is a bug.)\n"
#define DEBUG_WELCOME "DEBUG mode on, be extra careful with your keystrokes\nmy custom readline function does not leak but only works properly\nif you write or delete with backspace, if you use\nthe arrow keys it will do all kinds of crazy things.\n"



int event(void) {
	return (0);
 }

void	input_loop(t_mini_data	*data)
{
	if (isatty(STDIN_FILENO))
		rl_event_hook=event;
	while (1)
	{
		if (g_last_signal == SIGINT)
		{
			data->last_exit_code = 130;
			g_last_signal = 0;
		}
        if (isatty(STDIN_FILENO))
        {
            refresh_prompt(data);
            data->prompt_d.line = readline(data->prompt_d.prompt);
        }
        else
            data->prompt_d.line = ft_get_next_line(0, 0);
		if (!data->prompt_d.line)
			break ;
		if (g_last_signal == SIGINT)
		{
			data->last_exit_code = 130;
			g_last_signal = 0;
		}
		//tokenizer(data, data->prompt_d.line);
		new_tokenizer(data, data->prompt_d.line);
		//print_tokens(data); //debug
		new_parse_tokens(data);
		//print_commands(data->commands); //debug 
        execute_commands(data);
		free_tokens_list(&data->tokens);
		free_cmd_list(&data->commands);
		free(data->prompt_d.line);
	}
}

volatile sig_atomic_t g_last_signal;

int	main(int ac, char	**av, char	**envp)
{
	t_mini_data	data;

	
	if (ac > 1 && av[1])
		return (1);
	init_minishell_data(&data, envp);
	input_loop(&data);
	clean_all_data(&data);
	return (data.last_exit_code);
}