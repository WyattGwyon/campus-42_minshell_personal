/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 18:02:26 by lde-medi          #+#    #+#             */
/*   Updated: 2025/09/30 18:07:40 by lde-medi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

#ifdef DEBUG
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

char	*fake_readline(const char *prompt)
{
	char	*line;
	size_t	len;
	ssize_t	read_len;

	line = NULL;
	len = 0;
	if (prompt)
		ft_printf("%s", prompt);
	read_len = getline(&line, &len, stdin);
	if (read_len == -1)
	{
		free(line);
		return (NULL);
	}
	if (line[read_len - 1] == '\n')
		line[read_len - 1] = '\0';
	return (line);
}
# define readline(x) fake_readline(x)
#else
# include <readline/readline.h>
# include <readline/history.h>
#endif

void print_tokens(t_mini_data *data)
{
    t_tkn   *tkn;
    int     count;

    if (!data || !data->tokens)
    {
        printf("\n" CYAN "╔══════════════════════════════════════╗\n");
        printf("║         TOKENS LIST (EMPTY)          ║\n");
        printf("╚══════════════════════════════════════╝\n" DEFAULT "\n");
        return;
    }

    tkn = data->tokens;
    count = 0;

    printf("\n" CYAN BOLD "╔══════════════════════════════════════╗\n");
    printf("║            TOKENS LIST               ║\n");
    printf("╠══════════════════════════════════════╣\n" DEFAULT);

    while (tkn)
    {
        printf(CYAN "║" DEFAULT " [" DIM "%3d" DEFAULT "] " MAGENTA "%-30s" DEFAULT " " CYAN "║\n" DEFAULT, 
            count++, tkn->token);
        tkn = tkn->next;
    }

    printf(CYAN "╠══════════════════════════════════════╣\n");
    printf("║ " DEFAULT "Total tokens: " BOLD "%d" DEFAULT CYAN "                      ║\n", count);
    printf("╚══════════════════════════════════════╝\n" DEFAULT "\n");
}

static void print_string_array(const char *label, char **array, const char *color)
{
    int j;

    printf(CYAN "  ┣━ " DEFAULT "%s: ", label);
    if (!array)
    {
        printf(DIM "NULL\n" DEFAULT);
        return;
    }

    printf("\n");
    for (j = 0; array[j] != NULL; j++)
        printf(CYAN "  ┃    " DEFAULT DIM "[%d]" DEFAULT " %s\"%s\"" DEFAULT "\n", j, color, array[j]);
}

static void print_write_modes(int *modes)
{
    int j;

    printf(CYAN "  ┣━ " DEFAULT "Write modes: ");
    if (!modes)
    {
        printf(DIM "NULL\n" DEFAULT);
        return;
    }

    printf("\n");
    for (j = 0; modes[j] != -1; j++)
    {
        printf(CYAN "  ┃    " DEFAULT DIM "[%d]" DEFAULT " " ORANGE "%s" DEFAULT " " DIM "(%d)" DEFAULT "\n", 
            j, modes[j] == (O_CREAT | O_WRONLY | O_TRUNC) ? "OVERWRITE" : "APPEND", modes[j]);
    }
}

static const char *get_builtin_name(t_builtin builtin)
{
    if (builtin == ECHO_BLTIN)
        return "ECHO";
    if (builtin == CD_BLTIN)
        return "CD";
    if (builtin == PWD_BLTIN)
        return "PWD";
    if (builtin == EXPORT_BLTIN)
        return "EXPORT";
    if (builtin == UNSET_BLTIN)
        return "UNSET";
    if (builtin == ENV_BLTIN)
        return "ENV";
    if (builtin == EXIT_BLTIN)
        return "EXIT";
    return "NOT A BUILTIN";
}

void print_commands(t_cmd *cmd)
{
    int     i;
    t_cmd   *current;
    const char *infile_color;
    const char *heredoc_color;

    if (!cmd)
    {
        printf("\n" CYAN "╔══════════════════════════════════════╗\n");
        printf("║       COMMAND LIST (EMPTY)           ║\n");
        printf("╚══════════════════════════════════════╝\n" DEFAULT "\n");
        return;
    }

    i = 0;
    current = cmd;

    printf("\n" CYAN BOLD "╔══════════════════════════════════════════════════════════════╗\n");
    printf("║                        COMMAND LIST                          ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n" DEFAULT "\n");

    while (current != NULL)
    {
        // Scegli i colori in base al tipo di input
        if (current->is_heredoc)
        {
            infile_color = BLUE;
            heredoc_color = BLUE;
        }
        else
        {
            infile_color = PURPLE;
            heredoc_color = DIM;
        }

        printf(CYAN "┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\n");
        printf("┃ " DEFAULT BOLD "Command #%-3d" DEFAULT CYAN "                                              ┃\n", i);
        printf("┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫\n" DEFAULT);

        print_string_array("Arguments", current->args, MAGENTA);
        
        printf(CYAN "  ┣━ " DEFAULT "Input file: ");
        if (current->infile)
            printf("%s%s" DEFAULT "\n", infile_color, current->infile);
        else
            printf(DIM "NULL" DEFAULT "\n");
        
        print_string_array("Output files", current->outfile, YELLOW);
        print_write_modes(current->write_mode);
        
        printf(CYAN "  ┣━ " DEFAULT "Command path: ");
        if (current->cmd_path)
            printf(RED "%s" DEFAULT "\n", current->cmd_path);
        else
            printf(DIM "NULL" DEFAULT "\n");

        printf(CYAN "  ┣━ " DEFAULT "Builtin: ");
        if (current->builtin != 0)  // Assumo che 0 = NONE
            printf(GREEN "%s" DEFAULT "\n", get_builtin_name(current->builtin));
        else
            printf(DIM "%s" DEFAULT "\n", get_builtin_name(current->builtin));

        printf(CYAN "  ┣━ " DEFAULT "Is heredoc: %s%s" DEFAULT "\n", 
            heredoc_color, current->is_heredoc ? "YES" : "NO");
        
        printf(CYAN "  ┗━ " DEFAULT "Next command: ");
        if (current->next)
            printf(GREEN "EXISTS" DEFAULT "\n");
        else
            printf(DIM "NULL" DEFAULT "\n");
        
        printf(CYAN "┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\n" DEFAULT);

        if (current->next)
            printf(CYAN "                          ↓\n" DEFAULT);

        current = current->next;
        i++;
    }

    printf("\n" CYAN BOLD "╔══════════════════════════════════════════════════════════════╗\n");
    printf("║ " DEFAULT "Total commands: " BOLD "%d" DEFAULT CYAN "                                            ║\n", i);
    printf("╚══════════════════════════════════════════════════════════════╝\n" DEFAULT "\n");
}
