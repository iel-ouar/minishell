/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_others_data_tools.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 15:34:50 by sdriouec          #+#    #+#             */
/*   Updated: 2025/05/25 12:38:54 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../globals/globals.h"

bool	should_expand(char *input)
{
	if (*input == '$' && !(*is_delimiter())
		&& (is_alpha(*(input + 1)) || *(input + 1) == '_'
			|| *(input + 1) == '?'))
		return (true);
	return (false);
}

char	*put_empty_string(char *content, char *current_quote)
{
	char	*new_content;

	new_content = ft_join_char(content, 0);
	*current_quote = 0;
	return (new_content);
}

int	is_space_pipe_red(char c)
{
	if (is_space(c) || is_pipe(c) || is_redirection(c))
		return (1);
	return (0);
}

char	*ft_getenv(char *var, t_var *vars)
{
	t_var	*tmp;

	tmp = vars;
	while (tmp)
	{
		if (!ft_strcmp(var, tmp->key) && tmp->value
			&& tmp->is_exported == true)
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}

void	print_error(char *s)
{
	int	i;

	i = 0;
	while (s[i])
		write(2, &s[i++], 1);
}
