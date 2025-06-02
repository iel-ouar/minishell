/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_command_list.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdriouec <sdriouec@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 11:07:13 by sdriouec          #+#    #+#             */
/*   Updated: 2025/05/23 11:08:16 by sdriouec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../globals/globals.h"

t_command	*create_command_node(void)
{
	t_command	*command;

	command = gc_calloc(sizeof(t_command));
	if (!command)
		return (NULL);
	return (command);
}

t_command	*add_new_command(t_command *last_command)
{
	t_command	*new;

	new = create_command_node();
	last_command->next = new;
	return (new);
}

void	set_command_data(t_command *command, t_token **token,
		bool *ambiguous_flag)
{
	while (*token && (*token)->token_type != E_PIPE)
	{
		if ((*token)->token_type == E_WORD)
			command->args = set_word_data(command->args, token);
		else if ((*token)->token_type > 1)
		{
			command->redirection = set_redirection_list(command->redirection,
					token);
			if (!command->redirection)
			{
				print_error("minishell: $");
				print_error((*token)->next->var_name);
				print_error(": ambiguous redirect\n");
				*ambiguous_flag = true;
				return ;
			}
		}
		*token = (*token)->next;
	}
}

t_command	*build_command_list(t_token *token)
{
	t_command	*command;
	t_command	*last_command;
	t_token		*tmp;
	bool		ambiguous_flag;

	command = NULL;
	tmp = token;
	ambiguous_flag = false;
	while (tmp)
	{
		if (!command)
		{
			command = create_command_node();
			last_command = command;
		}
		else
			last_command = add_new_command(last_command);
		set_command_data(last_command, &tmp, &ambiguous_flag);
		if (tmp)
			tmp = tmp->next;
	}
	if (ambiguous_flag)
		return (NULL);
	return (command);
}
