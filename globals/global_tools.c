/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   global_tools.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/25 19:56:45 by sdriouec          #+#    #+#             */
/*   Updated: 2025/05/29 15:44:03 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "globals.h"

void	ft_free_vars(t_var *vars)
{
	t_var	*tmp;

	tmp = vars;
	while (tmp)
	{
		vars = vars->next;
		free(tmp->key);
		free(tmp->value);
		free(tmp);
		tmp = vars;
	}
}

t_var	*ft_save_vars(t_var *vars)
{
	static t_var	*tmp;

	if (!vars)
		return (tmp);
	tmp = vars;
	return (NULL);
}

int	*ft_fds_collector(int n, int flag)
{
	static int	*nums;
	int			*tmp;
	static int	i;

	if (n == -100)
	{
		while (flag && i > 0)
		{
			if (nums[i - 1])
				close(nums[i - 1]);
			i--;
		}
		free(nums);
		nums = NULL;
		return (NULL);
	}
	tmp = nums;
	nums = malloc(sizeof(int) * (i + 1));
	if (tmp)
		memcpy(nums, tmp, i * sizeof(int));
	nums[i++] = n;
	free(tmp);
	return (nums);
}

void	write_heredoc(char *input, char *value, int fd)
{
	char	*tmp;

	if (value)
		tmp = value;
	else
		tmp = input;
	write(fd, tmp, ft_strlen(tmp));
	write(fd, "\n", 1);
}
