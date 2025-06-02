/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize_tools.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdriouec <sdriouec@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 11:45:07 by sdriouec          #+#    #+#             */
/*   Updated: 2025/05/23 15:39:43 by sdriouec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../globals/globals.h"

void	ft_bzero(void *s, int n)
{
	unsigned char	*str;
	int				i;

	str = (unsigned char *)s;
	i = 0;
	while (i < n)
	{
		str[i] = '\0';
		i++;
	}
}

int	is_digit(char c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}

int	is_alpha(char c)
{
	if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
		return (1);
	return (0);
}

int	is_valid_varname(char c)
{
	if (is_alpha(c) || c == '_' || c == '?')
		return (1);
	return (0);
}

char	*ft_join_char(char *quoted_content, char c)
{
	char	*tmp;
	int		tmp_len;
	int		i;

	tmp = quoted_content;
	tmp_len = ft_strlen(tmp);
	quoted_content = gc_calloc(sizeof(char) * tmp_len + 2);
	if (!quoted_content)
		return (NULL);
	i = 0;
	while (tmp && tmp[i])
	{
		quoted_content[i] = tmp[i];
		i++;
	}
	quoted_content[i] = c;
	quoted_content[i + 1] = 0;
	return (quoted_content);
}
