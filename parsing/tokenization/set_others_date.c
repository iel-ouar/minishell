/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_others_date.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 11:39:17 by sdriouec          #+#    #+#             */
/*   Updated: 2025/05/24 18:21:06 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../globals/globals.h"

void	assign_token_data(t_token *token, char *quoted_content)
{
	token->token_type = E_WORD;
	token->value = quoted_content;
	*is_delimiter() = false;
}

void	check_and_assign(t_token *token, char *content, char quote)
{
	if (quote)
		token->unclosed = true;
	assign_token_data(token, content);
}

void	set_current_quote(t_token *token, char **input, char *current_quote)
{
	*current_quote = *(*input)++;
	token->quoted = true;
}

char	*expand_variable(t_token *token, char **input,
		char *quoted_content, t_var *vars)
{
	char	*var;
	char	*start;
	int		len;

	start = *input + 1;
	len = 0;
	if (*(*input + 1) == '?')
	{
		(*input)++;
		return (ft_strjoin(quoted_content, ft_itoa(g_exit)));
	}
	while (is_alpha(*(*input + 1)) || is_digit(*(*input + 1))
		|| *(*input + 1) == '_')
	{
		len++;
		(*input)++;
	}
	var = ft_substr(start, 0, len);
	if (token)
		token->var_name = var;
	return (ft_strjoin(quoted_content, ft_getenv(var, vars)));
}

void	set_others_data(t_token *token, char **input, t_var *vars)
{
	char	*content;
	char	current_quote;

	current_quote = 0;
	content = NULL;
	while (**input)
	{
		if (is_quote(**input) && !current_quote)
			set_current_quote(token, input, &current_quote);
		if (**input == current_quote)
			content = put_empty_string(content, &current_quote);
		else if (should_expand(*input) && current_quote != '\'')
			content = expand_variable(token, input, content, vars);
		else
			content = ft_join_char(content, **input);
		if (**input)
			(*input)++;
		if (!current_quote && is_space_pipe_red(**input))
			return (assign_token_data(token, content));
	}
	check_and_assign(token, content, current_quote);
}
