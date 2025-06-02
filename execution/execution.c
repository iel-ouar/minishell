/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 15:25:32 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/05/26 13:34:05 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

void	restore_origin_fd(t_exec *exec)
{
	dup2(exec->save_in, 0);
	dup2(exec->save_out, 1);
	if (exec->save_in > 2)
		close(exec->save_in);
	if (exec->save_out > 2)
		close(exec->save_out);
}

void	get_all_paths(t_command **cmd, t_var **stock_env)
{
	t_command	*tmp;

	tmp = (*cmd);
	while (tmp)
	{
		if (tmp->args && *tmp->args)
			tmp->path_cmd = get_valid_path(tmp->args[0], stock_env);
		tmp = tmp->next;
	}
}

int	msg_signals(int sig)
{
	if (sig == SIGQUIT)
		write(2, "Quit (core dumped)\n", 19);
	else if (sig == SIGINT)
		write(2, "\n", 1);
	return (1);
}

void	wait_childs(t_exec *exec)
{
	int	i;
	int	status;
	int	sig;
	int	sig_msg;

	i = 0;
	sig_msg = 0;
	while (i < exec->count)
	{
		if (exec->child_pid[i])
		{
			waitpid(exec->child_pid[i], &status, 0);
			if (WIFEXITED(status))
				g_exit = WEXITSTATUS(status);
			else if (WIFSIGNALED(status))
			{
				sig = WTERMSIG(status);
				if (sig_msg == 0)
					sig_msg = msg_signals(sig);
				g_exit = 128 + sig;
			}
		}
		i++;
	}
}

void	execution(t_command **cmd, t_var **stock_env)
{
	t_exec	exec;

	if (!*cmd)
		return ;
	ft_bzero(&exec, sizeof(t_exec));
	exec.count = add_info(cmd);
	if (exec.count == 1 && (*cmd)->is_builtin && (*cmd)->is_change)
		builtin_change_shell(cmd, &exec, stock_env);
	else
	{
		apply_redirection(cmd);
		if (get_pipes_fds(&exec) == 1)
			return (close_all_red_fd(cmd), close_all_fd(exec.pipe_fd));
		get_all_paths(cmd, stock_env);
		if (run_commands(&exec, cmd, stock_env) == 1)
			return ;
		close_all_red_fd(cmd);
		close_all_fd(exec.pipe_fd);
		wait_childs(&exec);
		signal(SIGINT, handle_ctr_c);
	}
}
