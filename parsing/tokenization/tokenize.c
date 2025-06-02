/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdriouec <sdriouec@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 12:45:41 by sdriouec          #+#    #+#             */
/*   Updated: 2025/05/25 18:07:12 by sdriouec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../globals/globals.h"

t_token	*create_new_token(void)
{
	t_token	*token;

	token = gc_calloc(sizeof(t_token));
	if (!token)
		return (NULL);
	return (token);
}

t_token	*add_new_token(t_token *last_token)
{
	t_token	*new_token;

	new_token = create_new_token();
	last_token->next = new_token;
	return (new_token);
}

void	set_token_data(t_token *token, char **input, t_var *vars)
{
	if (is_pipe(**input))
		set_pipe_data(token, input);
	else if (is_redirection(**input))
		set_redirection_data(token, input);
	else
		set_others_data(token, input, vars);
}

t_token	*tokenize(char **input, t_var *vars)
{
	t_token	*head_token;
	t_token	*last_token;

	head_token = NULL;
	while (**input)
	{
		if (!is_space(**input))
		{
			if (!head_token)
			{
				head_token = create_new_token();
				last_token = head_token;
			}
			else
				last_token = add_new_token(last_token);
			set_token_data(last_token, input, vars);
		}
		else
			(*input)++;
	}
	return (head_token);
}
