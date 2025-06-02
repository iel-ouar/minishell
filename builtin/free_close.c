/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_close.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdriouec <sdriouec@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 15:02:47 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/05/25 23:18:04 by sdriouec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

void	ft_check_free(char *str)
{
	if (str)
		free(str);
}

void	close_all_fd(int **fd)
{
	int	i;

	if (!fd)
		return ;
	i = 0;
	while (fd[i])
	{
		close(fd[i][0]);
		close(fd[i][1]);
		i++;
	}
}

void	close_all_red_fd(t_command **cmd)
{
	t_command		*tmp;
	t_redirection	*red;

	tmp = *cmd;
	while (tmp)
	{
		red = tmp->redirection;
		while (red)
		{
			if (red->fd > 2)
				close(red->fd);
			red = red->next;
		}
		tmp = tmp->next;
	}
}

void	free_stock_env(t_var **head)
{
	t_var	*tmp;

	while (*head)
	{
		tmp = (*head)->next;
		ft_check_free((*head)->key);
		ft_check_free((*head)->value);
		free(*head);
		*head = tmp;
	}
}
