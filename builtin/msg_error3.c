/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   msg_error3.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 15:14:52 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/05/29 15:39:47 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

void	msg_open(int err, char *str)
{
	write(2, "minishell: ", 12);
	write(2, str, ft_strlen(str));
	write(2, ": ", 2);
	write(2, strerror(err), ft_strlen(strerror(err)));
	write(2, "\n", 1);
	g_exit = 1;
}

void	msg_execve(int err, char *str, t_var **stock_env)
{
	write(2, "minishell: ", 11);
	write(2, str, ft_strlen(str));
	write(2, ": ", 2);
	write(2, strerror(err), ft_strlen(strerror(err)));
	write(2, "\n", 1);
	free_memory_child(stock_env);
	if (err == ENOENT)
		exit(127);
	else if (err == EACCES || err == EISDIR)
		exit(126);
	else
		exit(1);
}

void	free_memory_child(t_var **stock_env)
{
	gc_calloc(-1);
	free_stock_env(stock_env);
}

void	ft_free_unset(t_var *tmp)
{
	tmp->next = NULL;
	free(tmp->key);
	free(tmp->value);
	free(tmp);
}

void	env_empty(t_var **var)
{
	char	*pwd;

	pwd = getcwd(NULL, 0);
	add_node_back(var, ft_strdup_env("PWD"), ft_strdup_env(pwd), true);
	add_node_back(var, ft_strdup_env("OLDPWD"), NULL, true);
	add_node_back(var, ft_strdup_env("SHLVL"), ft_strdup_env("1"), true);
	add_node_back(var, ft_strdup_env("_"),
		ft_strjoin_env(pwd, "/./minishell"), true);
	free(pwd);
}
