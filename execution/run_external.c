/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_external.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdriouec <sdriouec@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 14:03:05 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/05/26 00:42:16 by sdriouec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

char	**get_path(t_var **stock_env)
{
	char	*path;
	char	**all_path;

	path = ft_getenv("PATH", *stock_env);
	all_path = ft_split(path, ':');
	return (all_path);
}

int	is_script(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '/')
		return (1);
	else if (str[i] == '.')
	{
		i++;
		if (str[i] == '/')
			return (1);
	}
	return (0);
}

char	*get_valid_path(char *str, t_var **stock_env)
{
	char	**path;
	char	*tmp1;
	char	*full_path;
	int		i;

	if (!*str)
		return (NULL);
	if (is_script(str))
		return (str);
	path = get_path(stock_env);
	tmp1 = ft_strjoin("/", str);
	i = 0;
	while (path && path[i])
	{
		full_path = ft_strjoin(path[i], tmp1);
		if (access(full_path, X_OK) == 0)
			return (full_path);
		i++;
	}
	if (char_found(str, '/') && access(str, X_OK) == 0)
		return (str);
	return (NULL);
}

void	run_child(t_exec *exec, t_command **cmd, t_var **stock_env, int i)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	if (i == 0)
		first_child(exec, cmd, stock_env);
	else if (i == exec->count - 1)
		last_child(exec, cmd, stock_env, i - 1);
	else
		midle_child(exec, cmd, stock_env, i);
}

int	run_commands(t_exec *exec, t_command **cmd, t_var **stock_env)
{
	t_command	*tmp;
	int			i;

	tmp = *cmd;
	i = 0;
	exec->child_pid = (int *)gc_calloc((exec->count) * sizeof(int));
	if (stock_env && *stock_env)
		exec->envp = get_env_exec(*stock_env);
	while (tmp)
	{
		if (tmp->args && tmp->args[0] && tmp->is_open_faild == false)
		{
			signal(SIGINT, SIG_IGN);
			exec->child_pid[i] = fork();
			if (exec->child_pid[i] == -1)
				return (1);
			if (exec->child_pid[i] == 0)
				run_child(exec, &tmp, stock_env, i);
		}
		i++;
		tmp = tmp->next;
	}
	return (0);
}
