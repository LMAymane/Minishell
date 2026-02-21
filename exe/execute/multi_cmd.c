/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   multi_cmd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 11:42:25 by zyahansa          #+#    #+#             */
/*   Updated: 2025/06/30 17:11:27 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	create_pipe(t_cmd *tmp, int *fd_pipe)
{
	if (tmp->next && (pipe(fd_pipe) == -1))
	{
		perror("pipe");
		set_exit_status(1);
		return (1);
	}
	return (0);
}

static void	parent_process(pid_t *pids, int *i, t_cmd *tmp, pid_t pid)
{
	pids[(*i)++] = pid;
	if (tmp->fd_heredoc != -1)
		close(tmp->fd_heredoc);
}

//===============================================================

static void	setup_pipe(t_cmd *tmp, int *pre_pipe, int *fd_pipe)
{
	if (*pre_pipe != -1)
		close(*pre_pipe);
	if (tmp->next)
	{
		close(fd_pipe[1]);
		*pre_pipe = fd_pipe[0];
	}
}

static int	start_exe(t_cmd *cmd, t_env **env, pid_t *pids)
{
	t_cmd	*tmp;
	int		fd_pipe[2];
	int		pre_pipe;
	pid_t	pid;
	int		i;

	tmp = cmd;
	pre_pipe = -1;
	i = 0;
	while (tmp)
	{
		if (create_pipe(tmp, fd_pipe) == 1)
			return (1);
		pid = fork();
		if (pid == 0)
			child_process(tmp, env, pre_pipe, fd_pipe);
		else if (pid < 0)
			return (fork_error(pids, i, fd_pipe, tmp));
		else
			parent_process(pids, &i, tmp, pid);
		setup_pipe(tmp, &pre_pipe, fd_pipe);
		tmp = tmp->next;
	}
	return (0);
}

void	exe_multi_cmd(t_cmd *cmd, t_env **env)
{
	pid_t	*pids;
	int		cmd_count;

	cmd_count = count_commands(cmd);
	pids = ft_malloc1(sizeof(pid_t) * cmd_count);
	if (start_exe(cmd, env, pids) == 0)
		ft_wait_for_processes(pids, cmd_count);
}
