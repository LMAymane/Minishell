/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 15:49:12 by zyahansa          #+#    #+#             */
/*   Updated: 2025/06/30 17:27:57 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	redirection_in(t_cmd *tmp)
{
	int	i;
	int	fd;

	i = -1;
	while (tmp->redirect_in[++i])
	{
		if (ambiguous_checker(tmp->redirect_in[i]) == 1)
		{
			error_ambiguous("NULL");
			set_exit_status(1);
			return (1);
		}
		fd = open(tmp->redirect_in[i], O_RDONLY);
		if (fd == -1)
		{
			write(2, "minishell: ", 11);
			write(2, tmp->redirect_in[i], ft_strlen(tmp->redirect_in[i]));
			write(2, " : No such file or directory\n", 29);
			set_exit_status(1);
			return (1);
		}
		dup2(fd, STDIN_FILENO);
		close(fd);
	}
	return (0);
}

int	redirection_out(t_cmd *tmp)
{
	int	i;
	int	fd;

	i = -1;
	while (tmp->redirect_out[++i])
	{
		if (ambiguous_checker(tmp->redirect_out[i]) == 1)
		{
			error_ambiguous("NULL");
			set_exit_status(1);
			return (1);
		}
		fd = open(tmp->redirect_out[i], O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (fd == -1)
		{
			write(2, "minishell: ", 11);
			write(2, tmp->redirect_out[i], ft_strlen(tmp->redirect_out[i]));
			perror(" ");
			set_exit_status(1);
			return (1);
		}
		dup2(fd, STDOUT_FILENO);
		close(fd);
	}
	return (0);
}

int	redirection_append(t_cmd *tmp)
{
	int	i;
	int	fd;

	i = -1;
	while (tmp->redirect_append[++i])
	{
		if (ambiguous_checker(tmp->redirect_append[i]) == 1)
		{
			error_ambiguous("NULL");
			set_exit_status(1);
			return (1);
		}
		fd = open(tmp->redirect_append[i], O_WRONLY | O_CREAT | O_APPEND, 0644);
		if (fd == -1)
		{
			write(2, "minishell: ", 11);
			write(2,
				tmp->redirect_append[i], ft_strlen(tmp->redirect_append[i]));
			perror(" ");
			set_exit_status(1);
			return (1);
		}
		(1) && dup2(fd, STDOUT_FILENO), close(fd);
	}
	return (0);
}

int	heredoc(t_cmd *tmp)
{
	if (tmp->fd_heredoc != -1)
	{
		dup2(tmp->fd_heredoc, STDIN_FILENO);
		close(tmp->fd_heredoc);
	}
	return (0);
}

int	redirection(t_cmd *cmd)
{
	int	status;

	status = 0;
	if (cmd->first_file_in_type == NODE_HEREDOC)
	{
		status = first_file_type_case1(cmd);
		if (status != 0)
			return (1);
	}
	else if (cmd->first_file_in_type == NODE_REDIR_IN)
		status = first_file_type_case2(cmd);
	if (cmd->last_file_type == NODE_REDIR_OUT)
	{
		status = last_file_case1(cmd);
		if (status != 0)
			return (1);
	}
	else if (cmd->last_file_type == NODE_APPEND)
	{
		status = last_file_case2(cmd);
		if (status != 0)
			return (1);
	}
	return (status);
}
