NAME=minishell
CFLAGS= -Wall -Wextra -Werror
SRCS=main/main.c parsing/parsing.c\
	parsing/tokenization/tokenize.c\
	parsing/tokenization/tokenize_tools.c\
	parsing/tokenization/set_others_date.c\
	parsing/tokenization/set_pipe_redirection_data.c\
	parsing/tokenization/set_others_data_tools.c\
	parsing/tokenization/tokenize_tools2.c\
	parsing/grammar_check/grammar_check.c\
	parsing/grammar_check/grammar_check_tools.c\
	parsing/grammar_check/run_heredoc.c\
	parsing/build_command/build_command_list.c\
	parsing/build_command/set_word_data.c\
	parsing/build_command/set_redirection_data.c\
	globals/garbage_collector.c\
	execution/execution.c\
	execution/redirections.c\
	execution/run_builtin.c\
	execution/run_childs.c\
	execution/run_external.c\
	libft/ft_split.c\
	libft/function_1.c\
	libft/functions_2.c\
	builtin/cd_and_exit.c\
	builtin/env.c\
	builtin/env_utils.c\
	builtin/export.c\
	builtin/pwd_and_echo.c\
	builtin/unset.c\
	builtin/free_close.c\
	builtin/msg_error2.c\
	builtin/msg_error3.c\
	builtin/msg_error.c\
	libft/functions_env.c\
	globals/global_tools.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@ -lreadline

clean:
	rm -rf $(OBJS)

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re

.SECONDARY: $(OBJS)
