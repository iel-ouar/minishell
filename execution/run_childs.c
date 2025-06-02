/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_childs.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 14:05:28 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/05/26 15:14:31 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

int	get_last_fd_out(t_command **cmd)
{
	t_redirection	*tmp;
	int				last_fd;

	tmp = (*cmd)->redirection;
	last_fd = -1;
	while (tmp)
	{
		if (tmp->type == E_RED_OUT || tmp->type == E_RED_APP)
			last_fd = tmp->fd;
		tmp = tmp->next;
	}
	return (last_fd);
}

int	get_last_fd_in(t_command **cmd)
{
	t_redirection	*tmp;
	int				last_fd;

	last_fd = -1;
	tmp = (*cmd)->redirection;
	while (tmp)
	{
		if (tmp->type == E_RED_IN || tmp->type == E_HEREDOC)
			last_fd = tmp->fd;
		tmp = tmp->next;
	}
	return (last_fd);
}

void	first_child(t_exec *exec, t_command **cmd, t_var **stock_env)
{
	exec->last_out = -1;
	if ((*cmd)->redirection)
		get_fd_redirection(cmd, exec);
	if (exec->count > 1 && exec->last_out == -1)
		dup2(exec->pipe_fd[0][1], 1);
	if ((*cmd)->is_builtin)
	{
		g_exit = run_builtin_p(exec, (*cmd)->args, stock_env);
		close_all_fd(exec->pipe_fd);
		ft_fds_collector(-100, 1);
		free_memory_child(stock_env);
		exit(g_exit);
	}
	close_all_fd(exec->pipe_fd);
	ft_fds_collector(-100, 1);
	if (!(*cmd)->path_cmd)
		command_not_found((*cmd)->args[0], stock_env);
	else if (execve((*cmd)->path_cmd, (*cmd)->args, exec->envp) == -1)
		msg_execve(errno, (*cmd)->args[0], stock_env);
}

void	last_child(t_exec *exec, t_command **cmd, t_var **stock_env,
		int nbr_cmd)
{
	exec->last_in = -1;
	if ((*cmd)->redirection)
		get_fd_redirection(cmd, exec);
	if (exec->count > 1 && exec->last_in == -1)
		dup2(exec->pipe_fd[nbr_cmd][0], 0);
	if ((*cmd)->is_builtin)
	{
		g_exit = run_builtin_p(exec, (*cmd)->args, stock_env);
		close_all_fd(exec->pipe_fd);
		ft_fds_collector(-100, 1);
		free_memory_child(stock_env);
		exit(g_exit);
	}
	close_all_fd(exec->pipe_fd);
	ft_fds_collector(-100, 1);
	if (!(*cmd)->path_cmd)
		command_not_found((*cmd)->args[0], stock_env);
	else if (execve((*cmd)->path_cmd, (*cmd)->args, exec->envp) == -1)
		msg_execve(errno, (*cmd)->args[0], stock_env);
}

void	midle_child(t_exec *exec, t_command **cmd, t_var **stock_env,
		int nbr_cmd)
{
	exec->last_out = -1;
	exec->last_in = -1;
	if ((*cmd)->redirection)
		get_fd_redirection(cmd, exec);
	if (exec->count > 1 && exec->last_out == -1)
		dup2(exec->pipe_fd[nbr_cmd][1], 1);
	if (exec->count > 1 && exec->last_in == -1)
		dup2(exec->pipe_fd[nbr_cmd - 1][0], 0);
	if ((*cmd)->is_builtin)
	{
		g_exit = run_builtin_p(exec, (*cmd)->args, stock_env);
		close_all_fd(exec->pipe_fd);
		ft_fds_collector(-100, 1);
		free_memory_child(stock_env);
		exit(g_exit);
	}
	close_all_fd(exec->pipe_fd);
	ft_fds_collector(-100, 1);
	if (!(*cmd)->path_cmd)
		command_not_found((*cmd)->args[0], stock_env);
	else if (execve((*cmd)->path_cmd, (*cmd)->args, exec->envp) == -1)
		msg_execve(errno, (*cmd)->args[0], stock_env);
}
