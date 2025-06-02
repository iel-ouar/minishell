/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 13:33:01 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/05/26 23:54:56 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

char	**get_env_exec(t_var *stock_env)
{
	char	**envp;
	int		count;
	int		i;
	t_var	*tmp;
	char	*tmp1;

	count = count_node_env(stock_env);
	envp = (char **)gc_calloc((count + 1) * sizeof(char *));
	if (!envp)
		return (NULL);
	i = 0;
	tmp = stock_env;
	while (i < count)
	{
		if (tmp->is_exported == true && tmp->value)
		{
			tmp1 = ft_strjoin(tmp->key, "=");
			envp[i] = ft_strjoin(tmp1, tmp->value);
		}
		tmp = tmp->next;
		i++;
	}
	envp[i] = NULL;
	return (envp);
}

int	correct_name(char c)
{
	if (c == '_' || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
		return (1);
	else
		return (0);
}

void	add_var(char *str, t_var **stock_var)
{
	int	sep;

	sep = search_sep_pos(str);
	if (sep == -1)
		add_node_back(stock_var, ft_strdup_env(str), NULL, true);
	else
		add_node_back(stock_var, get_key(str, sep), get_value(str, sep), true);
}

void	print_env(t_var **stock_env)
{
	t_var	*tmp;

	tmp = *stock_env;
	while (tmp)
	{
		if (tmp->value && tmp->is_exported == true)
		{
			if (write(1, tmp->key, ft_strlen(tmp->key)) == -1)
				error_write(errno, "env");
			write(1, "=", 1);
			write(1, tmp->value, ft_strlen(tmp->value));
			write(1, "\n", 1);
		}
		tmp = tmp->next;
	}
}

int	builtin_env(char **av, t_var **stock_env)
{
	int	ac;

	ac = count_env(av);
	if (ac == 1)
		return (print_env(stock_env), 0);
	else if (ac > 1)
		return (msg_env(av[1]));
	return (0);
}
