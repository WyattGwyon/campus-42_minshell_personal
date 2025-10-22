/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 03:00:21 by lde-medi          #+#    #+#             */
/*   Updated: 2025/10/22 00:25:27 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static int	event(void)
{
	return (0);
}


void	input_loop(t_mini_data	*data)
{
	if (isatty(STDIN_FILENO))
		rl_event_hook = event;
	while (1)
	{
		if (isatty(STDIN_FILENO))
		{
			refresh_prompt(data);
			data->prompt_d.line = readline(data->prompt_d.prompt);
		}
		else
			data->prompt_d.line = ft_get_next_line(0, 0);
		if (!data->prompt_d.line)
			break ;
		check_if_sigint(data);
		tokenizer(data, data->prompt_d.line);
		if (*data->prompt_d.line)
			add_history(data->prompt_d.line);
		//print_tokens(data); //debug
		parse_automata(data);
		//parse_tokens(data);
		//print_commands(data->commands); //debug 
		execute_commands(data);
		free_tokens_list(&data->tokens);
		free_cmd_list(&data->commands);
		free(data->prompt_d.line);
	}
}

volatile sig_atomic_t	g_last_signal;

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
