/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   msg_error2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdriouec <sdriouec@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 15:10:16 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/05/26 00:41:48 by sdriouec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

void	command_not_found(char *str, t_var **stock_env)
{
	write(2, str, ft_strlen(str));
	write(2, ": command not found\n", 21);
	free_memory_child(stock_env);
	exit(127);
}

int	export_msg(char *cmd, char *arg)
{
	write(2, "minishell: ", 12);
	write(2, cmd, ft_strlen(cmd));
	write(2, ": `", 3);
	write(2, arg, ft_strlen(arg));
	write(2, "': not a valid identifier\n", 27);
	return (1);
}

void	exit_msg(int n, char *str, t_var **stock_env)
{
	if (n == 2)
	{
		write(2, "minishell: exit: ", 18);
		write(2, str, ft_strlen(str));
		write(2, ": numeric argument required\n", 29);
		g_exit = 2;
		ft_exit(1, stock_env);
	}
	else if (n == 1)
		write(2, "minishell: exit: too many arguments\n", 37);
}

int	add_info(t_command **cmd)
{
	t_command	*tmp;
	int			count;

	tmp = *cmd;
	count = 0;
	while (tmp)
	{
		if (tmp->args && tmp->args[0])
		{
			if (is_builtin(tmp->args[0]))
			{
				tmp->is_builtin = 1;
				if (is_builtin(tmp->args[0]) == 2)
					tmp->is_change = 1;
			}
		}
		count++;
		tmp = tmp->next;
	}
	return (count);
}

int	get_pipes_fds(t_exec *exec)
{
	int	i;

	i = 0;
	if (exec->count <= 1)
		return (0);
	exec->pipe_fd = (int **)gc_calloc(exec->count * sizeof(int *));
	while (i < exec->count - 1)
	{
		exec->pipe_fd[i] = (int *)gc_calloc(2 * sizeof(int));
		if (pipe(exec->pipe_fd[i]) == -1)
			return (1);
		i++;
	}
	exec->pipe_fd[i] = NULL;
	return (0);
}
