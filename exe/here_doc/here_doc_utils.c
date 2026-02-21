/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 11:58:02 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/01 09:30:26 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	write_heredoc(int fd_write, char *str, t_env **env, int flag)
{
	char	*exp_str;

	if (flag)
	{
		write(fd_write, str, ft_strlen(str));
		write(fd_write, "\n", 1);
	}
	else
	{
		exp_str = expand_token(str, env);
		write(fd_write, exp_str, ft_strlen(exp_str));
		write(fd_write, "\n", 1);
	}
}

void	here_dic_helper(t_heredoc *here)
{
	char	*str;

	handle_signals();
	while (1)
	{
		str = readline("> ");
		if (!str)
		{
			close(here->fd_write);
			exit(0);
		}
		if (ft_strcmp(here->cmd->heredoc_delimiters[here->index], str) == 0)
		{
			free(str);
			close(here->fd_write);
			exit(0);
		}
		write_heredoc(here->fd_write, str, here->env, here->cmd->flag);
		free(str);
	}
}
