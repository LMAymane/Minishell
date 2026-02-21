/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   muti_cmd_utils2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 17:18:27 by zyahansa          #+#    #+#             */
/*   Updated: 2025/06/30 17:21:25 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_wait_for_processes(pid_t *pids, int cmd_count)
{
	int	i;
	int	status;

	i = -1;
	while (++i < cmd_count)
	{
		waitpid(pids[i], &status, 0);
		if (i == cmd_count - 1)
		{
			if (WIFEXITED(status))
				set_exit_status(WEXITSTATUS(status));
			else if (WIFSIGNALED(status))
			{
				set_exit_status(128 + WTERMSIG(status));
				g_var = WTERMSIG(status);
				if (g_var == SIGINT)
					write(1, "\n", 1);
				else if (g_var == SIGQUIT)
					write(1, "Quit: 3\n", 8);
			}
		}
	}
}
