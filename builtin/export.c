/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 13:32:49 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/05/23 15:03:37 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

int	print_export(t_var **stock_var)
{
	t_var	*tmp;

	tmp = *stock_var;
	while (tmp)
	{
		if (tmp->is_exported == true)
		{
			if (write(1, "declare -x ", 11) == -1)
			{
				error_write_p(errno, "export");
				return (1);
			}
			write(1, tmp->key, ft_strlen(tmp->key));
			if (tmp->value)
			{
				write(1, "=", 1);
				write(1, "\"", 1);
				write(1, tmp->value, ft_strlen(tmp->value));
				write(1, "\"", 1);
			}
			write(1, "\n", 1);
		}
		tmp = tmp->next;
	}
	return (0);
}

int	is_exist_var(char *str, t_var **stock_env)
{
	int		sep;
	t_var	*tmp;
	char	*key;

	tmp = (*stock_env);
	sep = search_sep_pos(str);
	key = get_key(str, sep);
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key) == 0 && tmp->is_exported == true)
		{
			ft_check_free(key);
			return (1);
		}
		tmp = tmp->next;
	}
	ft_check_free(key);
	return (0);
}

void	change_value(char *str, t_var **stock_env)
{
	t_var	*tmp;
	int		sep;
	char	*value;
	char	*key;

	tmp = (*stock_env);
	sep = search_sep_pos(str);
	key = get_key(str, sep);
	value = get_value(str, sep);
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key) == 0 && tmp->is_exported == true)
		{
			if (value)
			{
				ft_check_free(tmp->value);
				tmp->value = value;
			}
			ft_check_free(key);
			return ;
		}
		tmp = tmp->next;
	}
	ft_check_free(key);
}

int	is_key_correct(char *str)
{
	int	sep;
	int	i;

	sep = search_sep_pos(str);
	if (sep == -1)
		sep = ft_strlen(str);
	i = 1;
	while (i < sep)
	{
		if (!((str[i] >= '0' && str[i] <= '9') || str[i] == '_'
				|| (str[i] >= 'A' && str[i] <= 'Z') || (str[i] >= 'a'
					&& str[i] <= 'z')))
			return (0);
		i++;
	}
	return (1);
}

int	builtin_export(char **av, t_var **stock_env)
{
	int	i;
	int	ac;
	int	last_exit;

	i = 1;
	last_exit = 0;
	ac = count_env(av);
	if (ac == 1)
		return (print_export(stock_env));
	while (av[i])
	{
		if (correct_name(av[i][0]))
		{
			if (is_exist_var(av[i], stock_env))
				change_value(av[i], stock_env);
			else if (is_key_correct(av[i]))
				add_var(av[i], stock_env);
			else
				last_exit = export_msg("export", av[i]);
		}
		else
			last_exit = export_msg("export", av[i]);
		i++;
	}
	return (last_exit);
}
