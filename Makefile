CC = cc
CFLAGS = -Wall -Werror -Wextra -g -fsanitize=address
CFLAGS += -Iinclude
READLINE_PREFIX = $(shell brew --prefix readline)
READLINE_INC_DIR = $(READLINE_PREFIX)/include
READLINE_LIB_DIR = $(READLINE_PREFIX)/lib
LDFLAGS = -L$(READLINE_LIB_DIR)
LIBS_TO_LINK = -lreadline
INCLUDES += -I$(READLINE_INC_DIR)
SRCS =	exe/execute/start_building.c \
		exe/execute/start_building_helper.c \
		exe/built_in/echo.c \
		exe/built_in/pwd.c \
		exe/built_in/ft_cd.c \
		exe/built_in/cd_utils.c \
		exe/built_in/ft_exit.c \
		exe/built_in/ft_unset.c \
		exe/built_in/ft_export.c \
		exe/built_in/ft_export_utils.c \
		exe/env/env.c \
		exe/env/print_env.c \
		exe/env/list_to_string.c \
		exe/execute/one_cmd_utils.c \
		exe/execute/one_cmd.c \
		exe/execute/redirection.c \
		exe/execute/ambiguous.c \
		exe/execute/redirection_utils.c \
		exe/execute/multi_cmd.c \
		exe/execute/multi_cmd_utils1.c \
		exe/execute/multi_cmd_utils2.c \
		exe/here_doc/here_doc.c \
		exe/here_doc/here_doc_utils.c \
		Libft/ft_atoi.c \
		Libft/ft_alpha.c \
		Libft/ft_lstadd_back.c \
		Libft/ft_lstclear.c \
		Libft/ft_lstdelone.c \
		Libft/ft_lstiter.c \
		Libft/ft_lstlast.c \
		Libft/ft_lstnew.c \
		Libft/ft_lstsize.c \
		Libft/ft_putchar_fd.c \
		Libft/ft_putnbr_fd.c \
		Libft/ft_putstr_fd.c \
		Libft/ft_split.c \
		Libft/ft_strchr.c \
		Libft/ft_strdup.c \
		Libft/ft_strjoin.c \
		Libft/ft_strlen.c \
		Libft/ft_strncmp.c \
		Libft/ft_strrchr.c \
		Libft/ft_strtrim.c \
		Libft/ft_substr.c\
		parser/parsing/fill_args.c \
		parser/parsing/parse.c \
		parser/parsing/redirection_handling.c \
		parser/parsing/parse_tokens.c \
		parser/parsing/detect_the_last_file_type.c \
		parser/parsing/count_redirections.c \
		parser/syntax_error/syntax_error_utils.c \
		parser/syntax_error/syntax_error.c \
		parser/tokenizing/add_token.c \
		parser/tokenizing/extract_operator.c \
		parser/tokenizing/extract_word.c \
		parser/tokenizing/tokenize.c \
		parser/tokenizing/utils.c \
		parser/tokenizing/utils2.c \
		parser/garbage_collector.c \
		parser/utils.c\
		parser/expanding/expanding.c \
		parser/expanding/expanding_utils.c \
		parser/expanding/spliting_param.c \
		utils.c \
		main.c \
		signals_handling.c

OBJS = $(SRCS:.c=.o)
NAME = minishell

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) $(LIBS_TO_LINK) -o $(NAME)

%.o: %.c include/minishell.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all
