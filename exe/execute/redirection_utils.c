/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zahansal <zahansal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 15:49:12 by zyahansa          #+#    #+#             */
/*   Updated: 2025/06/29 15:57:38 by zahansal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	last_file_case1(t_cmd *tmp)
{
	int	status;

	if (tmp->last_file_type == NODE_REDIR_OUT)
	{
		if (tmp->redirect_append)
		{
			status = redirection_append(tmp);
			if (status != 0)
				return (status);
		}
		if (tmp->redirect_out)
		{
			status = redirection_out(tmp);
			if (status != 0)
				return (status);
		}
	}
	return (0);
}

int	last_file_case2(t_cmd *tmp)
{
	int	status;

	if (tmp->redirect_out)
	{
		status = redirection_out(tmp);
		if (status != 0)
			return (status);
	}
	if (tmp->redirect_append)
	{
		status = redirection_append(tmp);
		if (status != 0)
			return (status);
	}
	return (0);
}

int	first_file_type_case1(t_cmd *tmp)
{
	int	status;

	if (tmp->fd_heredoc != -1)
	{
		status = heredoc(tmp);
		if (status != 0)
			return (status);
	}
	if (tmp->redirect_in)
	{
		status = redirection_in(tmp);
		if (status != 0)
			return (status);
	}
	return (0);
}

int	first_file_type_case2(t_cmd *tmp)
{
	int	status;

	if (tmp->redirect_in)
	{
		status = redirection_in(tmp);
		if (status != 0)
			return (status);
	}
	if (tmp->fd_heredoc != -1)
	{
		status = heredoc(tmp);
		if (status != 0)
			return (status);
	}
	return (0);
}

int	first_file_in_type_norm(t_cmd *cmd)
{
	int	status;

	status = first_file_type_case2(cmd);
	if (status != 0)
		return (1);
	return (0);
}
