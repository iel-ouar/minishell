/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   globals.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 14:41:07 by sdriouec          #+#    #+#             */
/*   Updated: 2025/05/29 15:43:31 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GLOBALS_H
# define GLOBALS_H

# include <errno.h>
# include <fcntl.h>
# include <limits.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

extern int					g_exit;

typedef struct s_var
{
	char					*key;
	char					*value;
	bool					is_exported;
	struct s_var			*next;
}							t_var;

typedef struct s_exec
{
	int						last_in;
	int						last_out;
	int						count;
	int						save_out;
	int						save_in;
	int						last_exit;
	int						**pipe_fd;
	int						*child_pid;
	char					*cmd_path;
	char					**envp;
}							t_exec;

typedef enum s_type
{
	E_WORD,
	E_PIPE,
	E_RED_IN,
	E_RED_OUT,
	E_RED_APP,
	E_HEREDOC
}							t_type;

typedef struct s_token
{
	int						fd_heredoc;
	t_type					token_type;
	char					*value;
	bool					quoted;
	bool					unclosed;
	char					*var_name;
	struct s_token			*next;
}							t_token;

typedef struct s_redirection
{
	t_type					type;
	int						fd;
	char					*target;
	struct s_redirection	*next;
}							t_redirection;

typedef struct s_command
{
	int						is_open_faild;
	int						is_builtin;
	int						is_change;
	char					**args;
	char					*path_cmd;
	t_redirection			*redirection;
	struct s_command		*next;
}							t_command;

typedef struct s_gc
{
	void					*ptr;
	struct s_gc				*next;
}							t_gc;

// parsing
t_command					*parsing(char *input, t_var *vars);

// tokenize
t_token						*tokenize(char **input, t_var *vars);

// tokenize_tools
int							is_space(char c);
int							is_quote(char c);
int							is_redirection(char c);
int							is_pipe(char c);
void						ft_bzero(void *s, int n);
bool						*is_delimiter(void);
void						set_pipe_data(t_token *token, char **input);
void						set_redirection_data(t_token *token, char **input);
void						set_others_data(t_token *token, char **input,
								t_var *vars);
char						*ft_join_char(char *quoted_content, char c);
int							is_valid_varname(char c);
bool						should_expand(char *input);
char						*put_empty_string(char *content,
								char *current_quote);
int							is_space_pipe_red(char c);
char						*ft_getenv(char *var, t_var *vars);
void						print_error(char *s);

// expan_saad
char						*expand_variable(t_token *token, char **input,
								char *quoted_content, t_var *vars);
bool						should_expand(char *input);
char						*ft_join_char(char *quoted_content, char c);

void						print_error(char *s);

// grammar
int							grammar_check(t_token **token, t_var *vars);
int							run_heredoc(t_token **tmp, t_var *vars,
								t_token *token);
bool						is_valid_delimiter(t_token *tmp);
bool						char_found(char *input, char c);
void						free_close_exit(int fd, t_var *vars,
								t_token *token);
int							wait_child_heredoc(int pid);

// build command
t_command					*build_command_list(t_token *token);
char						**set_word_data(char **args, t_token **token);
t_redirection				*set_redirection_list(t_redirection *redirection,
								t_token **token);

// garbage collector
void						*gc_calloc(int size);

// libft_functions
char						**ft_split(char *s, char c);
char						*ft_strjoin(char *s1, char *s2);
int							ft_strlen(char *str);
char						*ft_strdup(char *s);
int							ft_strcmp(char *s1, char *s2);
int							is_digit(char c);
char						*ft_substr(char *s, int start, int len);
int							is_alpha(char c);
char						*ft_itoa(int n);
int							ft_atoi(char *str);
int							ft_isdigit(int c);
char						*ft_strncpy(char *s1, char *s2, int n);
int							ft_atoi_check(char *str);

//              builtin and they utils
// builtin :
int							builtin_cd(char **av, t_var **stock_env);
int							builtin_exit(t_exec *exec, char **av,
								t_var **stock_env);
int							builtin_env(char **av, t_var **stock_env);
int							builtin_export(char **av, t_var **stock_env);
int							builtin_unset(char **av, t_var **stock_env);
int							builtin_pwd(t_var **stock_env);
int							builtin_echo(char **av);

// utils :
int							check_nbrs(char *s);
void						add_var(char *str, t_var **stock_var);
int							correct_name(char c);
int							count_node_env(t_var *stock_env);
char						**get_env_exec(t_var *stock_env);
t_var						*copy_envp(char **env);
char						*get_value(char *str, int sep);
char						*get_key(char *str, int sep);
int							search_sep_pos(char *str);
void						add_node_back(t_var **head, char *key, char *value,
								bool exported);
int							is_key_correct(char *str);
int							is_key_exist(char *key, t_var **stock_env);
void						change_value(char *str, t_var **stock_env);
int							is_exist_var(char *str, t_var **stock_env);
int							print_export(t_var **stock_var);
void						remove_env(char *key, t_var **stock_env);
t_var						*ft_lstlast(t_var *lst);
t_var						*ft_lstnew(char *key, char *value, bool exported);
int							count_env(char **av);
void						echo_work(char **av, char *cmd);
int							check_option(char *str);
void						update_pwd_reserve(t_var **stock_env, char *pwd);
void						change_old_curr_pwd(t_var **stock_env, char *pwd);
void						write_pwd(char *str);

//        Redirections
int							open_red_out(char *target, t_command *cmd);
int							open_red_app(char *target, t_command *cmd);
int							open_red_in(char *target, t_command *cmd);
void						apply_redirection(t_command **cmd);
char						*get_name_heredoc(int count);
int							get_last_fd_out(t_command **cmd);
int							get_last_fd_in(t_command **cmd);
void						get_fd_redirection(t_command **cmd, t_exec *exec);

//    executions
void						execution(t_command **cmd, t_var **stock_env);
int							run_commands(t_exec *exec, t_command **cmd,
								t_var **stock_env);
int							run_builtin_p(t_exec *exec, char **av,
								t_var **stock_env);
void						first_child(t_exec *exec, t_command **cmd,
								t_var **stock_env);
void						last_child(t_exec *exec, t_command **cmd,
								t_var **stock_env, int nbr_cmd);
void						midle_child(t_exec *exec, t_command **cmd,
								t_var **stock_env, int nbr_cmd);
int							get_pipes_fds(t_exec *exec);
void						restore_origin_fd(t_exec *exec);
void						save_origin_fd(t_exec *exec);
int							add_info(t_command **cmd);
int							is_builtin(char *str);
void						run_builtin(t_exec *exec, t_command **cmd,
								t_var **stock_env);
void						builtin_change_shell(t_command **cmd, t_exec *exec,
								t_var **stock_env);
char						**get_path(t_var **stock_env);
char						*get_valid_path(char *str, t_var **stock_env);
void						env_empty(t_var **var);
int							update_old_pwd(t_var **stock_env, char *old_pwd);

//       clean work
void						close_all_red_fd(t_command **cmd);
void						close_all_fd(int **fd);
void						command_not_found(char *str, t_var **stock_env);
int							export_msg(char *cmd, char *arg);
void						exit_msg(int n, char *str, t_var **stock_env);
void						free_memory_child(t_var **stock_env);
void						ft_exit(int n, t_var **stock_env);
char						*ft_strjoin_env(char *s1, char *s2);
char						*ft_strdup_env(char *s);
void						ft_check_free(char *str);
void						error_write(int err, char *str);
void						free_stock_env(t_var **head);

// error msg
void						cd_error(int err, char *arg);
int							msg_env(char *str);
void						error_write_p(int err, char *str);
void						error_write(int err, char *str);
void						exit_msg(int n, char *str, t_var **stock_env);
int							export_msg(char *cmd, char *arg);
void						msg_open(int err, char *str);
void						msg_execve(int err, char *str, t_var **stock_env);
void						msg_heredoc(char *delimiter);
void						ft_free_unset(t_var *tmp);
void						write_heredoc(char *input, char *value, int fd);

// signal
void						handle_ctr_c(int signum);
t_var						*ft_save_vars(t_var *vars);
void						ft_free_vars(t_var *vars);
int							*ft_fds_collector(int n, int flag);

#endif