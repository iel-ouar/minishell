/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_heredoc.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 11:35:52 by sdriouec          #+#    #+#             */
/*   Updated: 2025/05/29 15:43:45 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../globals/globals.h"

char	*get_heredoc_line_expended(char *input, t_var *vars)
{
	char	*content;
	char	*tmp;

	content = NULL;
	tmp = input;
	while (*input)
	{
		if (*input == '$' && should_expand(input))
			content = expand_variable(NULL, &input, content, vars);
		else
			content = ft_join_char(content, *input);
		input++;
	}
	return (content);
}

void	print_heredoc(int fd, char *input, t_token **tmp, t_var *vars)
{
	char	*value;

	value = NULL;
	if (char_found(input, '$') && !(*tmp)->next->quoted)
		value = get_heredoc_line_expended(input, vars);
	write_heredoc(input, value, fd);
}

void	handle_child_c(int signum)
{
	(void)signum;
	gc_calloc(-1);
	ft_free_vars(ft_save_vars(NULL));
	ft_fds_collector(-100, 1);
	write(2, "\n", 1);
	exit (130);
}

void	child_heredoc(int fd, t_token **tmp, t_var *vars, t_token *token)
{
	char	*input;
	char	*tmp_input;

	ft_save_vars(vars);
	signal(SIGINT, handle_child_c);
	while (true)
	{
		input = readline("> ");
		tmp_input = ft_strdup(input);
		if (!input)
		{
			msg_heredoc((*tmp)->next->value);
			break ;
		}
		free(input);
		if (!ft_strcmp(tmp_input, (*tmp)->next->value))
			break ;
		else
			print_heredoc(fd, tmp_input, tmp, vars);
	}
	free_close_exit(fd, vars, token);
}

int	run_heredoc(t_token **tmp, t_var *vars, t_token *token)
{
	static int	count;
	char		*path;
	int			pid;

	count++;
	path = get_name_heredoc(count);
	(*tmp)->fd_heredoc = open(path, O_CREAT | O_WRONLY, 0644);
	ft_fds_collector((*tmp)->fd_heredoc, 0);
	signal(SIGINT, SIG_IGN);
	pid = fork();
	if (pid == 0)
		child_heredoc((*tmp)->fd_heredoc, tmp, vars, token);
	close((*tmp)->fd_heredoc);
	g_exit = wait_child_heredoc(pid);
	(*tmp)->fd_heredoc = open(path, O_RDONLY);
	ft_fds_collector((*tmp)->fd_heredoc, 0);
	unlink(path);
	signal(SIGINT, handle_ctr_c);
	return (g_exit);
}
