/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-ouar <iel-ouar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 11:03:22 by sdriouec          #+#    #+#             */
/*   Updated: 2025/05/28 18:54:18 by iel-ouar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../globals/globals.h"

int	g_exit;

void	ft_exit(int n, t_var **stock_env)
{
	if (n == 0)
	{
		ft_fds_collector(-100, 0);
		rl_clear_history();
		free_stock_env(stock_env);
		write(2, "exit\n", 5);
		exit(g_exit);
	}
	else if (n == 1)
	{
		ft_fds_collector(-100, 0);
		gc_calloc(-1);
		free_stock_env(stock_env);
		rl_clear_history();
		exit(g_exit);
	}
}

void	handle_ctr_c(int signum)
{
	(void)signum;
	write(2, "\n", 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
	g_exit = 130;
}

void	init_signals(void)
{
	signal(SIGQUIT, SIG_IGN);
	signal(SIGINT, handle_ctr_c);
}

int	main(int ac, char **av, char **envp)
{
	char		*input;
	char		*tmp;
	t_var		*stock_env;
	t_command	*cmd;

	(void)av;
	if (ac != 1)
		return (1);
	init_signals();
	stock_env = copy_envp(envp);
	while (true)
	{
		input = readline("minishell$ ");
		if (!input)
			ft_exit (0, &stock_env);
		else if (*input)
		{
			tmp = ft_strdup(input);
			add_history(input);
			cmd = parsing(tmp, stock_env);
			execution(&cmd, &stock_env);
		}
		free(input);
		gc_calloc(-1);
	}
}
