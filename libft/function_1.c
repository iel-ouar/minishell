/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   function_1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdriouec <sdriouec@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 13:22:48 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/05/23 14:45:09 by sdriouec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i] != '\0')
		i++;
	return (i);
}

char	*ft_strdup(char *s)
{
	char	*tmp;
	size_t	i;

	i = 0;
	if (!s)
		return (NULL);
	tmp = (char *)gc_calloc(ft_strlen(s) + 1);
	while (s[i])
	{
		tmp[i] = s[i];
		i++;
	}
	tmp[i] = '\0';
	return (tmp);
}

char	*ft_substr(char *s, int start, int len)
{
	char	*sub_str;
	int		slen;
	int		i;

	if (!s)
		return (NULL);
	i = 0;
	slen = ft_strlen(s);
	if (len > slen - start)
		len = slen - start;
	sub_str = (char *)gc_calloc(len + 1);
	while (i < len)
	{
		sub_str[i] = s[start + i];
		i++;
	}
	sub_str[len] = '\0';
	return (sub_str);
}

static size_t	nbrlen(int n)
{
	size_t	i;

	i = 0;
	if (n < 0)
	{
		i++;
		n = n * (-1);
	}
	while (n > 9)
	{
		n = n / 10;
		i++;
	}
	if (n <= 9)
		i++;
	return (i);
}

char	*ft_itoa(int n)
{
	char	*tmp;
	size_t	nlen;
	size_t	i;

	if (n == -2147483648)
		return (ft_strdup("-2147483648"));
	nlen = nbrlen(n);
	tmp = (char *)gc_calloc((nlen + 1) * sizeof(char));
	i = nlen - 1;
	if (n < 0)
	{
		tmp[0] = '-';
		n = -n;
	}
	while (n > 9)
	{
		tmp[i] = (n % 10) + '0';
		n = n / 10;
		i--;
	}
	tmp[i] = n + '0';
	tmp[nlen] = '\0';
	return (tmp);
}
