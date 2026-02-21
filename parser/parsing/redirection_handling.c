/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection_handling.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/27 15:33:49 by aylamiri          #+#    #+#             */
/*   Updated: 2025/06/29 22:06:13 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	redirect_in(t_token *token, t_cmd *cmd)
{
	int		i;
	int		count;
	t_token	*current;

	i = 0;
	count = count_redirections(token, NODE_REDIR_IN);
	cmd->redirect_in = ft_malloc1(sizeof(char *) * (count + 1));
	current = token;
	while (current && current->type != NODE_PIPE)
	{
		if (current->type == NODE_REDIR_IN && current->next != NULL)
		{
			if (!current->next->value || !*(current->next->value)
				|| strcmp(current->next->value, "|") == 0)
				cmd->redirect_in[i] = ft_strdup1("");
			else
				cmd->redirect_in[i] = ft_strdup1(current->next->value);
			i++;
		}
		current = current->next;
	}
	cmd->redirect_in[i] = NULL;
}

static void	redirect_out(t_token *token, t_cmd *cmd)
{
	int		i;
	int		count;
	t_token	*current;

	i = 0;
	count = count_redirections(token, NODE_REDIR_OUT);
	cmd->redirect_out = ft_malloc1(sizeof(char *) * (count + 1));
	current = token;
	while (current && current->type != NODE_PIPE)
	{
		if (current->type == NODE_REDIR_OUT && current->next != NULL)
		{
			if (!current->next->value || !*(current->next->value)
				|| strcmp(current->next->value, "|") == 0)
				cmd->redirect_out[i] = ft_strdup1("");
			else
				cmd->redirect_out[i] = ft_strdup1(current->next->value);
			i++;
		}
		current = current->next;
	}
	cmd->redirect_out[i] = NULL;
}

static void	redirect_append(t_token *token, t_cmd *cmd)
{
	int		i;
	int		count;
	t_token	*current;

	i = 0;
	count = count_redirections(token, NODE_APPEND);
	cmd->redirect_append = ft_malloc1(sizeof(char *) * (count + 1));
	current = token;
	while (current && current->type != NODE_PIPE)
	{
		if (current->type == NODE_APPEND && current->next != NULL)
		{
			if (!current->next->value || !*(current->next->value)
				|| strcmp(current->next->value, "|") == 0)
				cmd->redirect_append[i] = ft_strdup1("");
			else
				cmd->redirect_append[i] = ft_strdup1(current->next->value);
			i++;
		}
		current = current->next;
	}
	cmd->redirect_append[i] = NULL;
}

static void	handle_heredoc(t_token *token, t_cmd *cmd)
{
	int		i;
	t_token	*current;

	i = 0;
	cmd->heredoc_num = count_redirections(token, NODE_HEREDOC);
	cmd->heredoc_delimiters = ft_malloc1(sizeof(char *)
			* (cmd->heredoc_num + 1));
	current = token;
	while (current && current->type != NODE_PIPE)
	{
		if (current->type == NODE_HEREDOC && current->next != NULL)
		{
			cmd->heredoc_delimiters[i] = ft_strdup1(current->next->value);
			i++;
		}
		current = current->next;
	}
	cmd->heredoc_delimiters[i] = NULL;
}

void	redirection_handling(t_token *token, t_cmd *cmd)
{
	redirect_in(token, cmd);
	redirect_out(token, cmd);
	redirect_append(token, cmd);
	handle_heredoc(token, cmd);
	cmd->last_file_type = detect_the_last_file_type(token, cmd);
	cmd->first_file_in_type = detect_the_first_file_in(token, cmd);
}
