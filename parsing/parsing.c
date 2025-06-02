/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 12:46:49 by sdriouec          #+#    #+#             */
/*   Updated: 2025/05/24 13:36:01 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

// // for testing
// void	print_token_list(t_token *token)
// {
// 	printf("#######################################\n\n");
// 	printf("TOKEN LIST:\n");
// 	while (token)
// 	{
// 		printf("[%s]", token->value);
// 		token = token->next;
// 	}
// 	printf("\n");
// }

// void	print_command_list(t_command *command)
// {
// 	printf("#######################################\n");
// 	printf("COMMAND LIST:\n");
// 	while (command)
// 	{
// 		int i;
// 		printf("---------------------------------------\n");
// 		printf("Args:\n");
// 		i = 0;
// 		while (command-> args && command->args[i])
// 			printf("[%s]-->", command->args[i++]);
// 		printf("[NULL]\n\n");
// 		printf("Redirects:\n");
// 		while (command->redirection)
// 		{
// 			printf("[%s]-->", command->redirection->target);
// 			command->redirection = command->redirection->next;
// 		}
// 		printf("[NULL]\n");
// 		printf("---------------------------------------\n");
// 		printf("                   |                      \n");
// 		printf("                   |                      \n");
// 		printf("                   |                      \n");
// 		command = command->next;
// 	}
// 		printf("                [NULL]                 \n");
// 		printf("#######################################\n");
// }

void	ft_close_heredoc(t_token *token)
{
	t_token	*tmp;

	tmp = token;
	while (tmp)
	{
		if (tmp->fd_heredoc && tmp->fd_heredoc > 2)
			close(tmp->fd_heredoc);
		tmp = tmp->next;
	}
}

t_command	*parsing(char *input, t_var *vars)
{
	t_token		*token_list;
	t_command	*command_list;
	int			grammar_exit;

	token_list = tokenize(&input, vars);
	grammar_exit = grammar_check(&token_list, vars);
	if (grammar_exit)
	{
		ft_close_heredoc(token_list);
		if (grammar_exit != 2)
			g_exit = 2;
		return (NULL);
	}
	command_list = build_command_list(token_list);
	return (command_list);
}

// print_token_list(token_list); // for testing
// print_command_list(command_list); // for testing