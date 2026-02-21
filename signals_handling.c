/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals_handling.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 23:27:52 by aylamiri          #+#    #+#             */
/*   Updated: 2025/07/01 09:00:18 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sigint_handler(int sig)
{
	g_var = sig;
	if (waitpid(-1, &sig, WNOHANG) == 0)
		return ;
	if (sig == SIGINT)
	{
		write(1, "\n", 1);
		rl_replace_line("", 0);
		rl_on_new_line();
		rl_redisplay();
		set_exit_status(1);
	}
}

void	signal_handler(void)
{
	rl_catch_signals = 0;
	signal(SIGINT, sigint_handler);
	signal(SIGQUIT, SIG_IGN);
}

void	handle_heredoc_sig(int sig)
{
	(void)sig;
	write(1, "\n", 1);
	exit(1);
}

void	handle_signals(void)
{
	signal(SIGINT, handle_heredoc_sig);
	signal(SIGQUIT, SIG_IGN);
}
