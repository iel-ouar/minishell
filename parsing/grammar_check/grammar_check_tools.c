/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grammar_check_tools.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 12:51:00 by sdriouec          #+#    #+#             */
/*   Updated: 2025/05/29 15:39:18 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../globals/globals.h"

bool	is_valid_delimiter(t_token *tmp)
{
	if (tmp && tmp->token_type == E_WORD && !tmp->unclosed)
		return (true);
	return (false);
}

bool	char_found(char *input, char c)
{
	int	i;

	i = 0;
	while (input[i])
	{
		if (input[i] == c)
			return (true);
		i++;
	}
	return (false);
}

int	wait_child_heredoc(int pid)
{
	int	status;
	int	last_exit;

	last_exit = 0;
	waitpid(pid, &status, 0);
	if (WIFEXITED(status))
		last_exit = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
	{
		if (WTERMSIG(status) == SIGINT)
			last_exit = 128 + WTERMSIG(status);
	}
	return (last_exit);
}

void	free_close_exit(int fd, t_var *vars, t_token *token)
{
	while (token)
	{
		if (token->fd_heredoc)
			close(token->fd_heredoc);
		token = token->next;
	}
	gc_calloc(-1);
	free_stock_env(&vars);
	ft_fds_collector(-100, 1);
	close(fd);
	exit(0);
}

int	update_old_pwd(t_var **stock_env, char *old_pwd)
{
	t_var	*tmp;

	tmp = *stock_env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, "OLDPWD") == 0 && tmp->is_exported == true)
		{
			ft_check_free(tmp->value);
			tmp->value = old_pwd;
			return (1);
		}
		tmp = tmp->next;
	}
	return (0);
}
