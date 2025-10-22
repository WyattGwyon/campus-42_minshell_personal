# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: lde-medi <lde-medi@student.42madrid.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/09 20:22:59 by lde-medi          #+#    #+#              #
#    Updated: 2025/10/22 03:11:10 by lde-medi         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell
CC = cc
CFLAGS = -g3 -Wall -Wextra -Werror -Iincludes -Ilibft/includes #-fsanitize=address
SRCS = 	srcs/main.c \
		srcs/builtins/builtin_cd.c \
		srcs/builtins/builtin_echo.c \
		srcs/builtins/builtin_env.c \
		srcs/builtins/builtin_exit.c \
		srcs/builtins/builtin_export.c \
		srcs/builtins/builtin_export_utils.c \
		srcs/builtins/builtin_pwd.c \
		srcs/builtins/builtin_unset.c \
		srcs/cleanup/cleanup_utils.c \
		srcs/cleanup/cleanup.c \
		srcs/environment/env_ops.c \
		srcs/environment/env_utils.c \
		srcs/executor/heredoc.c \
		srcs/executor/heredoc_expansion.c \
		srcs/executor/executor.c \
		srcs/executor/pipe_utils.c \
		srcs/executor/redirections.c \
		srcs/executor/exec_utils.c \
		srcs/executor/exec_utils_revenge.c \
		srcs/init/init_cwd.c \
		srcs/init/init_exec.c \
		srcs/init/init_home.c \
		srcs/init/init_prompt.c \
		srcs/init/init_shell.c \
		srcs/list/list_append.c \
		srcs/list/list_shift.c \
		srcs/safe_allocs/safe_alloc_str.c \
		srcs/safe_allocs/safe_alloc.c \
		srcs/safe_allocs/safe_pipops.c \
		srcs/signal_handler/signal_handler.c \
		srcs/tokenizer/tokenizer.c \
		srcs/tokenizer/tokenizer_utils.c \
		srcs/tokenizer/expansion.c \
		srcs/parser/params.c \
		srcs/parser/parser.c \
		srcs/parser/automata.c \
		srcs/parser/parser_utils.c \
		srcs/parser/parser_utils_revenge.c 
OBJS = $(SRCS:.c=.o)
DEBUG_OBJS = $(SRCS:.c=.debug.o)
HEADER = includes/minishell.h
LIBFT = libft/libft.a

GREEN = \033[0;32m
DEFAULT = \033[0m

all: $(NAME)

$(NAME): $(OBJS)
	@make -C libft --silent
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -lreadline -o $(NAME)
	@echo "$(GREEN)$(NAME) created!$(DEFAULT)"

debug: $(DEBUG_OBJS)
	@make -C libft --silent
	@$(CC) $(CFLAGS) $(DEBUG_OBJS) $(LIBFT) -lreadline -o $(NAME)
	@echo "$(GREEN)$(NAME) created WITH DEBUG FLAG!!$(DEFAULT)"

%.o: %.c $(HEADER)
	@$(CC) $(CFLAGS) -c $< -o $@

%.debug.o: %.c $(HEADER)
	@$(CC) $(CFLAGS) -DDEBUG -c $< -o $@

clean:
	@rm -f $(OBJS)
	@make -C libft clean --silent
	@echo "$(GREEN)$(NAME) obj files deleted!$(DEFAULT)"

fclean: clean
	@rm -f $(NAME)
	@make -C libft fclean --silent
	@echo "$(GREEN)$(NAME) all files deleted!$(DEFAULT)"

dclean: fclean
	@rm -f $(DEBUG_OBJS)
	@make -C libft fclean --silent
	@echo "$(GREEN)debug obj files deleted!$(DEFAULT)"

re: fclean all

.PHONY: all clean fclean re