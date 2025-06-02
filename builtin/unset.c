/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 13:33:31 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/05/26 23:48:36 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

t_var	*ft_lstnew(char *key, char *value, bool exported)
{
	t_var	*newnode;

	newnode = (t_var *)malloc(sizeof(t_var));
	if (!newnode)
		return (NULL);
	newnode->key = key;
	newnode->value = value;
	newnode->is_exported = exported;
	newnode->next = NULL;
	return (newnode);
}

t_var	*ft_lstlast(t_var *lst)
{
	t_var	*ptr;

	if (!lst)
		return (NULL);
	ptr = lst;
	while (ptr->next)
		ptr = ptr->next;
	return (ptr);
}

void	remove_env(char *key, t_var **stock_env)
{
	t_var	*tmp;
	t_var	*prev;

	tmp = (*stock_env);
	prev = NULL;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key) == 0 && tmp->is_exported == true)
		{
			if (!prev)
			{
				*stock_env = tmp->next;
				ft_free_unset(tmp);
				return ;
			}
			prev->next = tmp->next;
			ft_free_unset(tmp);
			return ;
		}
		prev = tmp;
		tmp = tmp->next;
	}
}

int	is_key_exist(char *key, t_var **stock_env)
{
	t_var	*tmp;

	tmp = (*stock_env);
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key) == 0 && tmp->is_exported == true)
			return (1);
		tmp = tmp->next;
	}
	return (0);
}

int	builtin_unset(char **av, t_var **stock_env)
{
	int	i;

	i = 1;
	while (av[i])
	{
		if (is_key_exist(av[i], stock_env))
			remove_env(av[i], stock_env);
		i++;
	}
	return (0);
}
