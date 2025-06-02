/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grammar_check.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdriouec <sdriouec@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 11:19:32 by sdriouec          #+#    #+#             */
/*   Updated: 2025/05/25 22:42:15 by sdriouec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../globals/globals.h"

int	check_arrow_syntax(t_token *tmp)
{
	if (tmp->token_type == E_RED_IN && !ft_strcmp(tmp->value, "<"))
		return (0);
	else if (tmp->token_type == E_RED_OUT && !ft_strcmp(tmp->value, ">"))
		return (0);
	else if (tmp->token_type == E_RED_APP && !ft_strcmp(tmp->value, ">>"))
		return (0);
	else if (tmp->token_type == E_HEREDOC && !ft_strcmp(tmp->value, "<<"))
		return (0);
	return (1);
}

void	print_arrow_error(char *s, t_type type, bool separated)
{
	int		i;
	int		n;
	char	c;

	if (separated)
		i = 0;
	else if (type == E_RED_APP || type == E_HEREDOC)
		i = 2;
	else
		i = 1;
	n = 2;
	c = s[i];
	print_error("minishell: syntax error near unexpected token `");
	while (s[i] && n > 0)
	{
		if (s[i] == c)
		{
			write(2, &s[i], 1);
			i++;
			n--;
		}
		else
			break ;
	}
	print_error("'\n");
}

int	check_pipe_grammar(t_token *prev, t_token *tmp)
{
	if (!prev || prev->token_type != E_WORD || !(tmp)->next
		|| ft_strlen((tmp)->value) != 1)
	{
		print_error("minishell: syntax error near unexpected token `|'\n");
		return (1);
	}
	return (0);
}

int	check_redirection_grammar(t_token *tmp)
{
	if (check_arrow_syntax(tmp))
	{
		print_arrow_error(tmp->value, tmp->token_type, false);
		return (1);
	}
	else if (!(tmp)->next)
	{
		print_error(
			"minishell: syntax error near unexpected token `newline'\n");
		return (1);
	}
	else if (tmp->next->token_type == E_PIPE)
	{
		print_error("minishell: syntax error near unexpected token `|'\n");
		return (1);
	}
	else if (tmp->next->token_type > 1)
	{
		print_arrow_error(tmp->next->value, tmp->token_type, true);
		return (1);
	}
	return (0);
}

int	grammar_check(t_token **token, t_var *vars)
{
	t_token	*tmp;
	t_token	*prev;

	tmp = *token;
	prev = NULL;
	while (tmp)
	{
		if (tmp->unclosed)
			return (print_error("minishell: Unclosed quotes\n"), 1);
		if (tmp->token_type == E_HEREDOC && !check_arrow_syntax(tmp)
			&& is_valid_delimiter(tmp->next))
		{
			if (run_heredoc(&tmp, vars, *token))
				return (2);
			tmp = tmp->next;
		}
		else if (tmp->token_type == E_PIPE && check_pipe_grammar(prev, tmp))
			return (1);
		else if (tmp->token_type > 1 && check_redirection_grammar(tmp))
			return (1);
		prev = tmp;
		tmp = tmp->next;
	}
	return (0);
}
