/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zahansal <zahansal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/31 11:57:53 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/01 13:31:18 by zahansal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	parent_heredoc(t_heredoc *here, pid_t pid)
{
	int	status;
	int	exit_code;

	close(here->fd_write);
	waitpid(pid, &status, 0);
	if (WIFSIGNALED(status))
	{
		close(here->fd_read);
		set_exit_status(1);
		return (1);
	}
	else if (WIFEXITED(status))
	{
		exit_code = WEXITSTATUS(status);
		if (exit_code == 130 || exit_code != 0)
		{
			close(here->fd_read);
			set_exit_status(1);
			return (1);
		}
	}
	return (0);
}

static int	child_heredoc(t_heredoc *here)
{
	pid_t	pid;

	pid = fork();
	if (pid == 0)
	{
		close(here->fd_read);
		handle_signals();
		here_dic_helper(here);
	}
	else if (pid < 0)
	{
		perror("fork");
		close(here->fd_write);
		close(here->fd_read);
		return (-1);
	}
	return (pid);
}

static int	open_heredoc(t_heredoc *here)
{
	unlink("/tmp/heredoc_temp");
	here->fd_write = open("/tmp/heredoc_temp", O_WRONLY
			| O_CREAT | O_TRUNC, 0666);
	here->fd_read = open("/tmp/heredoc_temp", O_RDONLY);
	if (here->fd_write < 0 || here->fd_read < 0)
	{
		perror("open");
		close(here->fd_write);
		close(here->fd_read);
		return (1);
	}
	unlink("/tmp/heredoc_temp");
	return (0);
}

static int	heredoc_utils(t_heredoc *here)
{
	pid_t	pid;

	if (open_heredoc(here) != 0)
		return (1);
	pid = child_heredoc(here);
	if (pid == -1)
		return (1);
	if (parent_heredoc(here, pid) != 0)
		return (1);
	if (here->index + 1 == here->cmd->heredoc_num)
		here->cmd->fd_heredoc = here->fd_read;
	else
		close(here->fd_read);
	return (0);
}

int	here_doc(t_cmd *cmd, t_env **env)
{
	t_cmd		*tmp;
	t_heredoc	heredoc;

	tmp = cmd;
	while (tmp)
	{
		heredoc.index = 0;
		heredoc.env = env;
		heredoc.cmd = tmp;
		while (heredoc.index < tmp->heredoc_num)
		{
			if (heredoc_utils(&heredoc) != 0)
				return (1);
			heredoc.index++;
		}
		tmp = tmp->next;
	}
	return (0);
}
