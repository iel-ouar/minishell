/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 13:59:30 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/05/26 15:08:21 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

void	get_fd_redirection(t_command **cmd, t_exec *exec)
{
	exec->last_in = -1;
	exec->last_out = -1;
	exec->last_out = get_last_fd_out(cmd);
	if (exec->last_out > -1)
		dup2(exec->last_out, 1);
	exec->last_in = get_last_fd_in(cmd);
	if (exec->last_in > -1)
		dup2(exec->last_in, 0);
}

int	open_red_out(char *target, t_command *cmd)
{
	int	fd;

	fd = open(target, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	ft_fds_collector(fd, 0);
	if (fd == -1)
	{
		msg_open(errno, target);
		cmd->is_open_faild = true;
		return (-1);
	}
	return (fd);
}

int	open_red_app(char *target, t_command *cmd)
{
	int	fd;

	fd = open(target, O_WRONLY | O_CREAT | O_APPEND, 0644);
	ft_fds_collector(fd, 0);
	if (fd == -1)
	{
		msg_open(errno, target);
		cmd->is_open_faild = true;
		return (-1);
	}
	return (fd);
}

int	open_red_in(char *target, t_command *cmd)
{
	int	fd;

	fd = open(target, O_RDONLY);
	ft_fds_collector(fd, 0);
	if (fd == -1)
	{
		msg_open(errno, target);
		cmd->is_open_faild = true;
		return (-1);
	}
	return (fd);
}

void	apply_redirection(t_command **cmd)
{
	t_command		*tmp;
	t_redirection	*red;

	tmp = (*cmd);
	while (tmp)
	{
		red = tmp->redirection;
		while (red && tmp->is_open_faild == false)
		{
			if (red->type == E_RED_IN)
				red->fd = open_red_in(red->target, tmp);
			else if (red->type == E_RED_OUT)
				red->fd = open_red_out(red->target, tmp);
			else if (red->type == E_RED_APP)
				red->fd = open_red_app(red->target, tmp);
			red = red->next;
		}
		tmp = tmp->next;
	}
}
