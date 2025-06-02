/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_pipe_redirection_data.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 11:43:29 by sdriouec          #+#    #+#             */
/*   Updated: 2025/05/24 18:26:20 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../globals/globals.h"

void	set_pipe_data(t_token *token, char **input)
{
	char	*start;
	int		len;

	start = *input;
	len = 0;
	while (is_pipe(**input))
	{
		len++;
		(*input)++;
	}
	token->token_type = E_PIPE;
	token->value = ft_substr(start, 0, len);
}

void	set_redirection_data(t_token *token, char **input)
{
	char	*start;
	int		len;

	start = *input;
	len = 0;
	while (is_redirection(**input))
	{
		len++;
		(*input)++;
	}
	if (*start == '<')
	{
		if (*(start + 1) == *start)
		{
			token->token_type = E_HEREDOC;
			*(is_delimiter()) = true;
		}
		else
			token->token_type = E_RED_IN;
	}
	else if (*start == '>' && *(start + 1) == '>')
		token->token_type = E_RED_APP;
	else
		token->token_type = E_RED_OUT;
	token->value = ft_substr(start, 0, len);
}

char	*get_name_heredoc(int count)
{
	char	*pid_count;
	char	*name;

	pid_count = ft_itoa(count);
	name = ft_strjoin("/tmp/heredoc_", pid_count);
	while (access(name, F_OK) == 0)
	{
		count++;
		pid_count = ft_itoa(count);
		name = ft_strjoin("/tmp/heredoc_", pid_count);
	}
	return (name);
}

void	msg_heredoc(char *delimiter)
{
	write(2,
		"minishell: warning: here-document delimited"
		"by end-of-file (wanted `", 68);
	write(2, delimiter, ft_strlen(delimiter));
	write(2, "')\n", 3);
}
