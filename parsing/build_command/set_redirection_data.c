/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_redirection_data.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdriouec <sdriouec@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 11:17:21 by sdriouec          #+#    #+#             */
/*   Updated: 2025/05/23 11:18:10 by sdriouec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../globals/globals.h"

t_redirection	*create_redirection_node(void)
{
	t_redirection	*redirection;

	redirection = gc_calloc(sizeof(t_redirection));
	if (!redirection)
		return (NULL);
	return (redirection);
}

t_redirection	*add_redirection_node(t_redirection *redirection)
{
	t_redirection	*new;

	new = create_redirection_node();
	redirection->next = new;
	return (new);
}

t_redirection	*set_redirection_list(t_redirection *redirection,
				t_token **token)
{
	static t_redirection	*last;

	if (!redirection)
	{
		redirection = create_redirection_node();
		last = redirection;
	}
	else
		last = add_redirection_node(last);
	last->type = (*token)->token_type;
	if (!(*token)->next || !(*token)->next->value)
		return (NULL);
	last->target = (*token)->next->value;
	last->fd = (*token)->fd_heredoc;
	*token = (*token)->next;
	return (redirection);
}
