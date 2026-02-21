/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   multi_cmd_utils1.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 17:08:03 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/01 19:59:02 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_commands(t_cmd *cmd)
{
	int		count;
	t_cmd	*tmp;

	count = 0;
	tmp = cmd;
	while (tmp)
	{
		count++;
		tmp = tmp->next;
	}
	return (count);
}

void	setup_child_pipes(int pre_pipe, int *fd_pipe, t_cmd *tmp)
{
	if (pre_pipe != -1)
	{
		dup2(pre_pipe, STDIN_FILENO);
		close(pre_pipe);
	}
	if (tmp->next)
	{
		close(fd_pipe[0]);
		dup2(fd_pipe[1], STDOUT_FILENO);
		close(fd_pipe[1]);
	}
}

void	execute_child_command(t_cmd *tmp, t_env **env)
{
	int	status;

	status = redirection(tmp);
	if (status != 0)
	{
		set_exit_status(status);
		exit(status);
	}
	if (is_builtin(tmp) == 0)
	{
		status = run_built_in(tmp, env, 1);
		set_exit_status(status);
		exit(status);
	}
	else
		exe_cmd(tmp->args, list_to_string(env));
}

void	child_process(t_cmd *tmp, t_env **env, int pre_pipe, int *fd_pipe)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, sigint_handler);
	setup_child_pipes(pre_pipe, fd_pipe, tmp);
	execute_child_command(tmp, env);
}

int	fork_error(pid_t *pids, int i, int *fd_pipe, t_cmd *tmp)
{
	int	j;

	j = -1;
	perror("fork");
	set_exit_status(1);
	if (tmp->next)
	{
		close(fd_pipe[0]);
		close(fd_pipe[1]);
	}
	while (++j < i)
		waitpid(pids[j], NULL, 0);
	return (1);
}
