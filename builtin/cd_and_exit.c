/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_and_exit.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 13:33:57 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/06/02 15:27:33 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

void	update_pwd_reserve(t_var **stock_env, char *pwd)
{
	t_var	*tmp;

	tmp = *stock_env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, "pwd_reserve") == 0)
		{
			ft_check_free(tmp->value);
			tmp->value = ft_strdup_env(pwd);
			return ;
		}
		tmp = tmp->next;
	}
	add_node_back(stock_env, ft_strdup_env("pwd_reserve"), ft_strdup_env(pwd),
		false);
}

void	change_old_curr_pwd(t_var **stock_env, char *pwd)
{
	t_var	*tmp;
	char	*old_pwd;

	tmp = *stock_env;
	old_pwd = NULL;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, "PWD") == 0 && tmp->is_exported == true)
		{
			old_pwd = tmp->value;
			tmp->value = ft_strdup_env(pwd);
			break ;
		}
		tmp = tmp->next;
	}
	if (update_old_pwd(stock_env, old_pwd))
		return ;
	free(old_pwd);
}

int	builtin_cd(char **av, t_var **stock_env)
{
	int		ac;
	char	*pwd;

	ac = count_env(av);
	if (ac != 2)
	{
		if (ac > 2)
			write(2, "minishell: cd: too many arguments\n", 34);
		else if (ac == 1)
			write(1, "minishell: cd: missing argument\n", 32);
		return (1);
	}
	if (chdir(av[1]) == -1)
		return (cd_error(errno, av[1]), 1);
	pwd = getcwd(NULL, 0);
	if (!pwd)
		return (cd_error(errno, "getcwd"), 1);
	change_old_curr_pwd(stock_env, pwd);
	update_pwd_reserve(stock_env, pwd);
	ft_check_free(pwd);
	return (0);
}

int	check_nbrs(char *s)
{
	int	i;

	i = 0;
	if (s[i] == '-')
	{
		i++;
		if (s[i] == '-' && s[i + 1] == '\0')
			return (0);
		if (!ft_isdigit(s[i]))
			return (1);
	}
	else if (s[i] == '+')
	{
		i++;
		if (!ft_isdigit(s[i]))
			return (1);
	}
	while (s[i])
	{
		if (!ft_isdigit(s[i]))
			return (1);
		i++;
	}
	return (0);
}

int	builtin_exit(t_exec *exec, char **av, t_var **stock_env)
{
	int	nbr;
	int	ac;

	nbr = 0;
	restore_origin_fd(exec);
	ac = count_env(av);
	write(1, "exit\n", 6);
	if (ac == 1)
		ft_exit(1, stock_env);
	if (ac >= 2)
	{
		if (check_nbrs(av[1]))
			exit_msg(2, av[1], stock_env);
		else if (ft_atoi_check(av[1]))
			exit_msg(2, av[1], stock_env);
		else
			nbr = ft_atoi(av[1]);
	}
	if (ac > 2)
		return (exit_msg(1, NULL, stock_env), 1);
	nbr = (unsigned char)nbr;
	g_exit = nbr;
	ft_exit(1, stock_env);
	return (0);
}
