/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 13:50:57 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/05/29 15:37:13 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

void	add_node_back(t_var **head, char *key, char *value, bool exported)
{
	t_var	*last;

	if (!*head)
	{
		*head = ft_lstnew(key, value, exported);
		return ;
	}
	last = ft_lstlast(*head);
	last->next = ft_lstnew(key, value, exported);
}

char	*get_key(char *str, int sep)
{
	char	*key;
	int		i;

	i = 0;
	if (sep == -1)
		key = malloc(ft_strlen(str) + 1);
	else
		key = malloc(sep + 1);
	if (!key)
		return (NULL);
	if (sep == -1)
		sep = ft_strlen(str);
	while (i < sep)
	{
		key[i] = str[i];
		i++;
	}
	key[i] = '\0';
	return (key);
}

char	*get_value(char *str, int sep)
{
	char	*value;
	int		len;
	int		i;

	if (sep == -1)
		return (NULL);
	len = ft_strlen(str + sep);
	i = 0;
	value = malloc(len + 1);
	if (!value)
		return (NULL);
	while (i < len)
	{
		value[i] = str[sep + 1];
		i++;
		sep++;
	}
	value[i] = '\0';
	return (value);
}

t_var	*copy_envp(char **env)
{
	int		i;
	t_var	*var;
	char	*key;
	char	*value;
	int		sep;

	i = 0;
	var = NULL;
	if (!*env)
		env_empty(&var);
	while (env && env[i])
	{
		sep = search_sep_pos(env[i]);
		key = get_key(env[i], sep);
		value = get_value(env[i], sep);
		add_node_back(&var, key, value, true);
		i++;
	}
	return (var);
}
