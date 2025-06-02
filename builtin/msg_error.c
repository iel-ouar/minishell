/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   msg_error.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 14:53:46 by iel-ouar          #+#    #+#             */
/*   Updated: 2025/05/26 23:18:29 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

void	cd_error(int err, char *arg)
{
	write(2, "minishell: cd: ", 15);
	write(2, arg, ft_strlen(arg));
	write(2, ": ", 2);
	write(2, strerror(err), ft_strlen(strerror(err)));
	write(2, "\n", 1);
}

int	msg_env(char *str)
{
	write(2, "env: ", 6);
	write(2, str, ft_strlen(str));
	write(2, ": No such file or directory\n", 29);
	return (127);
}

void	error_write_p(int err, char *str)
{
	write(2, "minishell: ", 11);
	write(2, str, ft_strlen(str));
	write(2, ": write error: ", 15);
	write(2, strerror(err), ft_strlen(strerror(err)));
	write(2, "\n", 1);
}

void	error_write(int err, char *str)
{
	write(2, "minishell: ", 11);
	write(2, str, ft_strlen(str));
	write(2, ": write error: ", 15);
	write(2, strerror(err), ft_strlen(strerror(err)));
	write(2, "\n", 1);
	exit(1);
}

void	write_pwd(char *str)
{
	if (write(1, str, ft_strlen(str)) == -1)
		error_write(errno, "pwd");
	write(1, "\n", 1);
}
