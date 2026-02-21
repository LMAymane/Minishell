/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_tokens.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 18:35:32 by aylamiri          #+#    #+#             */
/*   Updated: 2025/07/01 09:23:54 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_cmd	*init_new_cmd(t_token *token)
{
	t_cmd	*new;

	new = ft_malloc1(sizeof(t_cmd));
	new->args = NULL;
	new->redirect_in = NULL;
	new->redirect_out = NULL;
	new->redirect_append = NULL;
	new->herdoc_expand_flag = 0;
	new->fd_heredoc = -1;
	new->flag = token->flag;
	new->type = token->type;
	new->next = NULL;
	return (new);
}

static t_cmd	*create_new_cmd(t_token *token)
{
	t_cmd	*new_cmd;

	new_cmd = init_new_cmd(token);
	fill_args(token, new_cmd);
	redirection_handling(token, new_cmd);
	return (new_cmd);
}

static t_token	*advance_to_next_cmd(t_token *token)
{
	while (token && token->type != NODE_PIPE)
		token = token->next;
	if (token && token->type == NODE_PIPE)
		token = token->next;
	return (token);
}

static void	add_cmd_to_list(t_cmd **head, t_cmd **last_cmd, t_cmd *new_cmd)
{
	if (!(*head))
		*head = new_cmd;
	else
		(*last_cmd)->next = new_cmd;
	*last_cmd = new_cmd;
}

t_cmd	*parse_tokens(t_token *token)
{
	t_cmd	*head;
	t_cmd	*new_cmd;
	t_cmd	*last_cmd;
	t_token	*current_token;

	current_token = token;
	head = NULL;
	last_cmd = NULL;
	while (current_token)
	{
		new_cmd = create_new_cmd(current_token);
		add_cmd_to_list(&head, &last_cmd, new_cmd);
		current_token = advance_to_next_cmd(current_token);
	}
	return (head);
}
