/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 03:00:21 by lde-medi          #+#    #+#             */
/*   Updated: 2025/09/30 18:07:47 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

#define WELCOME_MSG "Exit the program by hitting ctrl+D on an empty prompt\n(can do ctrl+d twice on written prompt in debug mode, yes it is a bug.)\n"
#define DEBUG_WELCOME "DEBUG mode on, be extra careful with your keystrokes\nmy custom readline function does not leak but only works properly\nif you write or delete with backspace, if you use\nthe arrow keys it will do all kinds of crazy things.\n"



int		count_args(char	**args)
{
	int	len;

	len = 0;
	while(args[len])
		len++;
	return (len);
}

void	realloc_cmd_args(t_mini_data	*data, t_cmd *cmd, int i)
{
	char	**new_args;
	int j;

	j = 0;
	new_args = safe_calloc(data, count_args(cmd->args) - i + 1, sizeof(char *));
	while (cmd->args[i])
	{
		new_args[j] = safe_strdup(data, cmd->args[i]);
		j++;
		i++;
	}
	free_array(cmd->args);
	cmd->args = new_args;
}

void	set_shell_params(t_mini_data	*data, t_cmd	*cmd)
{
	int		i;
	t_env	var;

	i = 0;
	while (check_export_syntax(cmd->args[i]))
	{
		var.name = parse_env_var_name(data, cmd->args[i]);
		var.value = parse_env_var_value(data, cmd->args[i]);
		set_env_var(data, var.name, var.value, SH_PARAM);
		ft_multifree(2, &var.name, &var.value);
		i++;
	}
	cmd->builtin = NULCMD_BLTIN;
}

void	find_shell_params_declarations(t_mini_data	*data)
{
	t_cmd	*cmd;
	int 	i;

	cmd = data->commands;
	while (cmd)
	{
		i = 0;
		while (check_export_syntax(cmd->args[i]))
			i++;
		if (cmd->args[i])
			realloc_cmd_args(data, cmd, i);
		else
			set_shell_params(data, cmd);
		cmd = cmd->next;
	}
}

void	input_loop(t_mini_data	*data)
{
	while (1)
	{
		if (g_last_signal == SIGINT)
		{
			data->last_exit_code = 130;
			g_last_signal = 0;
		}
		refresh_prompt(data);
		data->prompt_d.line = readline(data->prompt_d.prompt);
		if (!data->prompt_d.line)
			break ;
		if (g_last_signal == SIGINT)
		{
			data->last_exit_code = 130;
			g_last_signal = 0;
		}
		tokenizer(data, data->prompt_d.line);
		print_tokens(data); //debug
		parse_tokens(data);
		print_commands(data->commands); //debug 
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
#ifdef	DEBUG
	ft_printf("%s%s%s" , ORANGE, DEBUG_WELCOME, DEFAULT);
#endif
	ft_printf("%s%s%s", CYAN, WELCOME_MSG, DEFAULT);
	input_loop(&data);
	clean_all_data(&data);
	return (0);
}
