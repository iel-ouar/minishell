/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd_and_echo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 13:33:17 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/05/26 23:19:01 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

char	*get_pwd_env(t_var **stock_env, char *key, bool exported)
{
	t_var	*tmp;

	if (!stock_env || !*stock_env)
		return (NULL);
	tmp = *stock_env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key) == 0 && tmp->is_exported == exported)
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}

int	builtin_pwd(t_var **stock_env)
{
	char	*cwd;
	char	*pwd_env;

	cwd = getcwd(NULL, 0);
	if (cwd)
		return (write_pwd(cwd), free(cwd), 0);
	pwd_env = get_pwd_env(stock_env, "PWD", true);
	if (pwd_env)
		return (write_pwd(pwd_env), 0);
	pwd_env = get_pwd_env(stock_env, "pwd_reserve", false);
	if (pwd_env)
		return (write_pwd(pwd_env), 0);
	if (!cwd)
	{
		write(2, "minishell: ", 11);
		write(2, "pwd : getcwd :", 14);
		write(2, " not found the current directory\n", 33);
		exit(1);
	}
	return (0);
}

void	echo_work(char **av, char *cmd)
{
	int	i;
	int	space;

	i = 0;
	space = 0;
	while (av[i])
	{
		if (space == 0)
		{
			if (write(1, av[i], ft_strlen(av[i])) == -1)
				error_write(errno, cmd);
			space = 1;
		}
		else
		{
			write(1, " ", 1);
			write(1, av[i], ft_strlen(av[i]));
		}
		i++;
	}
}

int	check_option(char *str)
{
	int	i;

	i = 0;
	if (str[i++] == '-')
	{
		if (str[i++] == 'n')
		{
			while (str[i])
			{
				if (str[i] != 'n')
					return (1);
				i++;
			}
			return (0);
		}
	}
	return (1);
}

int	builtin_echo(char **av)
{
	int	rm_newline;
	int	i;
	int	status;
	int	ac;

	rm_newline = 0;
	i = 1;
	ac = count_env(av);
	if (ac > 1)
	{
		while (av[i])
		{
			status = check_option(av[i]);
			if (status == 1)
				break ;
			i++;
			rm_newline = 1;
		}
		if (i < ac)
			echo_work(av + i, av[0]);
	}
	if (rm_newline != 1)
		write(1, "\n", 1);
	return (0);
}
