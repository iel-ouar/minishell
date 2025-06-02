/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_word_data.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdriouec <sdriouec@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 11:18:25 by sdriouec          #+#    #+#             */
/*   Updated: 2025/05/23 11:19:03 by sdriouec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../globals/globals.h"

int	count_args(char **args)
{
	int	i;

	i = 0;
	while (args[i])
		i++;
	return (i);
}

char	**create_args(int count)
{
	char	**arg;

	arg = gc_calloc(sizeof(char **) * count);
	if (!arg)
		return (NULL);
	return (arg);
}

char	**set_word_data(char **args, t_token **token)
{
	char	**last;
	int		i;

	i = 0;
	last = args;
	if (!last)
		last = create_args(2);
	else
	{
		last = create_args(count_args(args) + 2);
		while (args[i])
		{
			last[i] = args[i];
			i++;
		}
	}
	last[i] = (*token)->value;
	last[i + 1] = NULL;
	return (last);
}
