/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_builtin.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdriouec <sdriouec@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 13:56:09 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/05/25 14:46:46 by sdriouec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

int	is_builtin(char *str)
{
	int	status;

	status = 0;
	if (ft_strcmp(str, "echo") == 0)
		status = 1;
	else if (ft_strcmp(str, "pwd") == 0)
		status = 1;
	else if (ft_strcmp(str, "env") == 0)
		status = 1;
	else if (ft_strcmp(str, "export") == 0)
		status = 2;
	else if (ft_strcmp(str, "exit") == 0)
		status = 2;
	else if (ft_strcmp(str, "cd") == 0)
		status = 2;
	else if (ft_strcmp(str, "unset") == 0)
		status = 2;
	return (status);
}

int	run_builtin_p(t_exec *exec, char **av, t_var **stock_env)
{
	int	last_exit;

	last_exit = 0;
	if (ft_strcmp(av[0], "export") == 0)
		last_exit = builtin_export(av, stock_env);
	else if (ft_strcmp(av[0], "exit") == 0)
		last_exit = builtin_exit(exec, av, stock_env);
	else if (ft_strcmp(av[0], "cd") == 0)
		last_exit = builtin_cd(av, stock_env);
	else if (ft_strcmp(av[0], "unset") == 0)
		last_exit = builtin_unset(av, stock_env);
	else if (ft_strcmp(av[0], "echo") == 0)
		last_exit = builtin_echo(av);
	else if (ft_strcmp(av[0], "pwd") == 0)
		last_exit = builtin_pwd(stock_env);
	else if (ft_strcmp(av[0], "env") == 0)
		last_exit = builtin_env(av, stock_env);
	return (last_exit);
}

void	run_builtin(t_exec *exec, t_command **cmd, t_var **stock_env)
{
	int	last_fd_in;
	int	last_fd_out;

	last_fd_in = -1;
	last_fd_out = -1;
	if ((*cmd)->redirection && (*cmd)->is_open_faild == false)
	{
		last_fd_out = get_last_fd_out(cmd);
		if (last_fd_out > -1)
			dup2(last_fd_out, 1);
		last_fd_in = get_last_fd_in(cmd);
		if (last_fd_in > -1)
			dup2(last_fd_in, 0);
	}
	close_all_red_fd(cmd);
	g_exit = run_builtin_p(exec, (*cmd)->args, stock_env);
}

void	save_origin_fd(t_exec *exec)
{
	exec->save_out = dup(1);
	exec->save_in = dup(0);
}

void	builtin_change_shell(t_command **cmd, t_exec *exec, t_var **stock_env)
{
	save_origin_fd(exec);
	if ((*cmd)->redirection)
		apply_redirection(cmd);
	run_builtin(exec, cmd, stock_env);
	restore_origin_fd(exec);
}
