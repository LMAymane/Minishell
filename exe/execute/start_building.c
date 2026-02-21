/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_building.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 10:17:30 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/01 20:07:40 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	restore_fd(int *fd_tmp)
{
	if (dup2(fd_tmp[0], STDIN_FILENO) == -1)
	{
		perror("dup2");
		close(fd_tmp[0]);
		close(fd_tmp[1]);
		return (1);
	}
	if (dup2(fd_tmp[1], STDOUT_FILENO) == -1)
	{
		perror("dup2");
		close(fd_tmp[0]);
		close(fd_tmp[1]);
		return (1);
	}
	return (0);
}

static int	fd_backup(int *fd_tmp)
{
	fd_tmp[0] = dup(STDIN_FILENO);
	if (fd_tmp[0] == -1)
	{
		perror("dup");
		return (1);
	}
	fd_tmp[1] = dup(STDOUT_FILENO);
	if (fd_tmp[1] == -1)
	{
		perror("dup");
		close(fd_tmp[0]);
		return (1);
	}
	return (0);
}

int	is_builtin(t_cmd *cmd_list)
{
	if (!cmd_list || cmd_list->args[0] == NULL)
		return (1);
	if (ft_strcmp(cmd_list->args[0], "echo") == 0)
		return (0);
	else if (ft_strcmp(cmd_list->args[0], "pwd") == 0)
		return (0);
	else if (ft_strcmp(cmd_list->args[0], "env") == 0)
		return (0);
	else if (ft_strcmp(cmd_list->args[0], "cd") == 0)
		return (0);
	else if (ft_strcmp(cmd_list->args[0], "exit") == 0)
		return (0);
	else if (ft_strcmp(cmd_list->args[0], "unset") == 0)
		return (0);
	else if (ft_strcmp(cmd_list->args[0], "export") == 0)
		return (0);
	else
		return (1);
}

int	run_built_in(t_cmd *cmd, t_env **head, int flag)
{
	int	status;

	status = 0;
	if (ft_strcmp(cmd->args[0], "echo") == 0)
		status = ft_echo(cmd->args);
	else if (ft_strcmp(cmd->args[0], "pwd") == 0)
		status = ft_pwd(head);
	else if (ft_strcmp(cmd->args[0], "env") == 0)
		status = print_env(head);
	else if (ft_strcmp(cmd->args[0], "cd") == 0)
		status = ft_cd(cmd->args, head);
	else if (ft_strcmp(cmd->args[0], "exit") == 0)
		ft_exit(cmd, flag, &status);
	else if (ft_strcmp(cmd->args[0], "unset") == 0)
		ft_unset(cmd->args, head);
	else if (ft_strcmp(cmd->args[0], "export") == 0)
		status = ft_export(cmd, head);
	set_exit_status(status);
	return (status);
}

int	ft_execute(t_cmd *cmd_list, t_env **head)
{
	int	fd_tmp[2];

	if (!cmd_list)
		return (1);
	if (here_doc(cmd_list, head) != 0)
		return (1);
	if (fd_backup(fd_tmp) == 1)
		return (set_exit_status(1), 1);
	if (!cmd_list->next)
	{
		if (is_builtin(cmd_list) == 0)
			built_in_with_redirection(cmd_list, head);
		else
			exe_multi_cmd(cmd_list, head);
	}
	else
		exe_multi_cmd(cmd_list, head);
	if (restore_fd(fd_tmp))
		return (set_exit_status(1), 1);
	close (fd_tmp[0]);
	close (fd_tmp[1]);
	return (0);
}
