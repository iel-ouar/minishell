/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_splite.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 22:34:24 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/05/20 19:56:52 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

char	*ft_strjoin(char *s1, char *s2)
{
	char	*p;
	int		len1;
	int		len2;

	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	if (!len1 && !len2)
		return (NULL);
	p = (char *)gc_calloc(len1 + len2 + 1);
	ft_strncpy(p, s1, len1);
	ft_strncpy(p + len1, s2, len2);
	return (p);
}

static int	count_words(char *s, char c)
{
	int	count;
	int	b;
	int	i;

	i = 0;
	count = 0;
	b = 0;
	while (s[i])
	{
		if (s[i] != c && b == 0)
		{
			b = 1;
			count++;
		}
		else if (s[i] == c)
			b = 0;
		i++;
	}
	return (count);
}

static char	*get_next_word(char *s, char c, size_t *j)
{
	unsigned int	start;
	size_t			len;
	size_t			i;

	i = *j;
	while (s[i] && s[i] == c)
		i++;
	start = i;
	len = 0;
	while (s[i] && s[i] != c)
	{
		len++;
		i++;
	}
	*j = i;
	return (ft_substr(s, start, len));
}

char	**ft_split(char *s, char c)
{
	char	**tmp;
	size_t	i;
	size_t	count;
	size_t	j;

	if (!s)
		return (NULL);
	count = count_words(s, c);
	tmp = (char **)gc_calloc((count + 1) * sizeof(char *));
	i = 0;
	j = 0;
	while (i < count)
	{
		tmp[i] = get_next_word(s, c, &j);
		i++;
	}
	tmp[i] = NULL;
	return (tmp);
}
