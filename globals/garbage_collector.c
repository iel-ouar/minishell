/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage_collector.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdriouec <sdriouec@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 14:37:30 by sdriouec          #+#    #+#             */
/*   Updated: 2025/05/23 14:40:30 by sdriouec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "globals.h"

void	*ft_calloc(int size)
{
	void	*ptr;

	ptr = malloc(size);
	if (!ptr)
		return (NULL);
	ft_bzero(ptr, size);
	return (ptr);
}

void	free_all(t_gc **head)
{
	t_gc	*tmp;

	while (*head)
	{
		tmp = (*head)->next;
		free((*head)->ptr);
		free(*head);
		*head = tmp;
	}
	*head = NULL;
}

void	*gc_calloc(int size)
{
	static t_gc	*head;
	static t_gc	*last;
	t_gc		*tmp;
	void		*block;

	if (size == -1)
		return (free_all(&head), NULL);
	if (!head)
	{
		head = (t_gc *)ft_calloc(sizeof(t_gc));
		last = head;
	}
	else
	{
		tmp = (t_gc *)ft_calloc(sizeof(t_gc));
		last->next = tmp;
		last = tmp;
	}
	block = ft_calloc(size);
	last->ptr = block;
	return (block);
}
