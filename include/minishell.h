/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 17:59:59 by aylamiri          #+#    #+#             */
/*   Updated: 2025/07/01 09:30:36 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <unistd.h>
# include <stdio.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <stdlib.h>
# include <errno.h>
# include <libc.h>
# include <termios.h>
# include <dirent.h>
# include <fcntl.h>
# include <sys/types.h>
# include <sys/wait.h>
# define PATH "/usr/gnu/bin:/usr/local/bin:/bin:/usr/bin:."

typedef enum s_token_type
{
	NODE_CMD,
	NODE_PIPE,
	NODE_REDIR_IN,
	NODE_REDIR_OUT,
	NODE_APPEND,
	NODE_HEREDOC,
	NODE_ENV_VAR,
	NODE_HEREDOC_DELIMITER,
}	t_token_type;

typedef struct s_cmd
{
	char			**args;
	char			**redirect_in;
	char			**redirect_out;
	char			**redirect_append;
	int				heredoc_num;
	int				herdoc_expand_flag;
	char			**heredoc_delimiters;
	int				flag;
	t_token_type	last_file_type;
	t_token_type	first_file_in_type;
	int				fd_heredoc;
	t_token_type	type;
	struct s_cmd	*next;
}	t_cmd;

typedef struct s_token
{
	t_token_type	type;
	char			*value;
	int				flag;
	struct s_token	*next;
}	t_token;

typedef struct s_gc_node
{
	void				*ptr;
	struct s_gc_node	*next;
}	t_gc_node;

typedef struct m_gc_node
{
	void				*ptr;
	struct m_gc_node	*next;
}	t_c_gc_node;

typedef struct s_gc_manger
{
	t_gc_node	*gc_env_list;
	t_c_gc_node	*gc_cmd_list;
}	t_gc_manager;

int	g_var;

typedef struct s_env
{
	char			*full_path_line;
	char			*name;
	char			*value;
	int				apperence;
	struct s_env	*next;
	char			*pwd;

}	t_env;

typedef struct s_heredoc
{
	int		fd_read;
	int		fd_write;
	int		index;
	t_cmd	*cmd;
	t_env	**env;
}	t_heredoc;

int				ft_atoi(const char *str);
char			*ft_strchr(const char *s, int c);
size_t			ft_strlen(const char *str);
int				ft_strncmp(const char *s1, const char *s2, size_t n);
int				ft_strcmp(char *s1, char *s2);
char			*ft_strrchr(const char *s, int c);
char			*substr(char *str, int *len, char c);
char			*ft_strdup(char *s1);
char			*ft_strjoin(char const *s1, char const *s2);
char			**ft_split(const char *s, char c);
void			ft_putchar_fd(char c, int fd);
void			ft_putnbr_fd(int n, int fd);
void			ft_putstr_fd(char *s, int fd);
void			ft_bzero(void *s, size_t n);
char			*ft_strtrim(char *s1, char *set);
void			freemyhomie(char **str);
t_env			*ft_lstnew(char *name, char *value, int apperence);
void			ft_lstadd_front(t_env**lst, t_env *new);
int				ft_lstsize(t_env**lst);
t_env			*ft_lstlast(t_env*lst);
void			ft_lstadd_back(t_env**lst, t_env *new);
void			ft_lstdelone(t_env*lst, void (*del)(void *));
void			ft_lstclear(t_env**lst, void (*del)(void *));
void			ft_lstiter(t_env*lst, void (*f)(void *));
int				ft_isalpha(int c);
int				ft_isdigit(int c);
int				ft_isalnum(int c);
char			*ft_itoa(int n);

void			sigint_handler(int sig);
void			shell_loop(t_env **env);
t_token			*tokenize(char *input, t_env **env);
void			skip_space(char *input, int *i);
int				is_operator(char c);
void			extract_operator(char **input, t_token **tokens);
void			extract_word(char **input, t_token **tokens, t_env **env);
int				check_line(char **line);
t_cmd			*parse(char *input, t_env **env);
void			token_type(t_token *tokens);
char			*ft_strndup(const char *s1, size_t n);
void			add_token(t_token **tokens, t_token *new);
void			add_token_if_valid(char **start, char **input,
					t_token **tokens);
t_token			*new_token(t_token_type type, char *data);
int				syntax_error_checker(char *input);
int				redirection_checker(char *input);
int				quotes_checker(char *input);
void			quotes_number(char c, int *s_q, int *d_q);
char			*skip_space_syn(char *input);
int				check_operator(char **input);
int				operators_error_check(char *input);
int				ft_space(char a);
int				logical_operators_check(char *input);
void			fill_args(t_token *token, t_cmd *cmd);
t_cmd			*parse_tokens(t_token *token);
void			redirection_handling(t_token *token, t_cmd *cmd);
t_token_type	detect_the_last_file_type(t_token *token, t_cmd *cmd);
t_token_type	detect_the_first_file_in(t_token *token, t_cmd *cmd);
void			*ft_malloc(size_t size);
void			gc_free_all(void);
void			gc_free_all1(void);
void			signal_handler(void);
char			*expand_token(char *input, t_env **env_cpy);
void			remove_quotes(char **str);
char			*get_env(t_env **head, char *name);
void			set_exit_status(int status);
int				*get_exit_status(void);
char			**ft_split_string_by_whitespace(char *str, int *count);
char			*get_env_value(const char *name, t_env *env);
void			get_status_value(char **result, char **cursor, t_env **env);
void			get_var_value(char **result, char **cursor, t_env **env);
void			join_normal_text(char **result, char **cursor);
void			handle_heredoc_sig(int sig);
void			handle_signals(void);
void			*ft_malloc1(size_t size);
char			*ft_strdup1(char *s1);
char			*substr1(char *str, int *len, char c);
char			*ft_strjoin1(char const *s1, char const *s2);
t_env			*ft_lstnew1(char *name, char *value, int apperence);
void			add_heredoc_delimeter(char *begin, char *end, t_token **tokens);
int				is_delimiter_quoted(char *str);
int				is_after_heredoc_token(t_token *tokens);
int				count_redirections(t_token *token, t_token_type type);
int				contains_whitespace(char *str);
void			quotes_status(char c, int *in_quote, char *quote_char);
int				is_entirely_quoted(char *str);
int				contains_unquoted_variables(char *str);
int				is_after_redirection_token(t_token *tokens);

void			exe_cmd(char **av, char **env);
int				ft_execute(t_cmd *cmd_list, t_env **head);
char			*get_path_line(char *cmd, char **env);
char			*get_path(char **holder, char *cmd);
char			*ft_check(char *cmd);
void			fork_exit(void);
void			hech_file_executable(char **av);
void			check_file_isdirec(char **av);
void			check_file_exists(char **av);
void			exit_error_one_cmd(char *cmd, char *error_msg);
void			exe_multi_cmd(t_cmd *cmd, t_env **env);
int				redirection(t_cmd *cmd);
int				redirection_in(t_cmd *tmp);
int				redirection_out(t_cmd *tmp);
int				redirection_append(t_cmd *tmp);
int				heredoc(t_cmd *tmp);
int				ambiguous_checker(char *name);
void			error_ambiguous(char *name);
int				last_file_case1(t_cmd *tmp);
int				last_file_case2(t_cmd *tmp);
int				first_file_type_case1(t_cmd *tmp);
int				first_file_type_case2(t_cmd *tmp);
int				first_file_in_type_norm(t_cmd *cmd);
int				built_in_with_redirection(t_cmd *cmd_list, t_env **head);
void			ft_wait_for_processes(pid_t *pids, int cmd_count);
int				fork_error(pid_t *pids, int i, int *fd_pipe, t_cmd *tmp);
void			child_process(t_cmd *tmp, t_env **env, int pre_pipe,
					int *fd_pipe);
void			execute_child_command(t_cmd *tmp, t_env **env);
void			setup_child_pipes(int pre_pipe, int *fd_pipe, t_cmd *tmp);
int				count_commands(t_cmd *cmd);

char			*get_target(t_env **env, char **cmd);
void			ft_norm1(char **cmd);
int				ft_echo(char **cmd);
int				ft_pwd(t_env **head);
void			ft_norm2(char **cmd, int *index, int flag);
int				is_builtin(t_cmd *cmd_list);
int				ft_check_n(char *flag);
int				ft_cd(char **cmd, t_env **env);
int				run_built_in(t_cmd *cmd, t_env **head, int flag);
void			ft_exit(t_cmd *cmd, int flag, int *status);
int				is_numeric(const char *str);
void			ft_unset(char **cmd, t_env **head);
int				ft_export(t_cmd *cmd, t_env **env);
void			variable_helper2(char *name, char *value,
					t_env **env, int *flags);
int				variable_helper(char *name, char *value, t_env **env);
int				print_error(char *s);
char			*get_env(t_env **head, char *name);
void			sort_export(t_env *head);

t_env			*ft_env(char **env);
int				print_env(t_env **head);
char			**list_to_string(t_env **env);
int				here_doc(t_cmd *cmd, t_env **env);
void			write_heredoc(int fd_write, char *str, t_env **env, int flag);
void			here_dic_helper(t_heredoc *here);

int				main(int ac, char **av, char **origin_env);
#endif
