/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   functions_env.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 14:57:22 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/05/23 15:05:34 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

char	*ft_strdup_env(char *s)
{
	char	*tmp;
	size_t	i;

	i = 0;
	tmp = (char *)malloc(ft_strlen(s) + 1);
	if (!tmp)
		return (NULL);
	while (s[i])
	{
		tmp[i] = s[i];
		i++;
	}
	tmp[i] = '\0';
	return (tmp);
}

char	*ft_strjoin_env(char *s1, char *s2)
{
	char	*tmp;
	size_t	j;
	size_t	i;

	if (!s1 && !s2)
		return (NULL);
	if (!s1)
		return (ft_strdup_env(s2));
	if (!s2)
		return (ft_strdup_env(s1));
	tmp = (char *)malloc((ft_strlen(s1) + ft_strlen(s2) + 1) * sizeof(char));
	if (!tmp)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		tmp[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j])
		tmp[i++] = s2[j++];
	tmp[i] = '\0';
	return (tmp);
}

int	search_sep_pos(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '=')
			return (i);
		i++;
	}
	return (-1);
}

int	count_node_env(t_var *stock_env)
{
	t_var	*tmp;
	int		i;

	tmp = stock_env;
	i = 0;
	while (tmp)
	{
		if (tmp->is_exported == true && tmp->value)
			i++;
		tmp = tmp->next;
	}
	return (i);
}

int	count_env(char **av)
{
	int	i;

	i = 0;
	while (av[i])
		i++;
	return (i);
}
