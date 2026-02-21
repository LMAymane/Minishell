/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   detect_the_last_file_type.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 19:36:13 by aylamiri          #+#    #+#             */
/*   Updated: 2025/06/16 17:21:56 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token_type	detect_the_last_file_type(t_token *token, t_cmd *cmd)
{
	t_token_type	last_type;

	last_type = cmd->type;
	while (token && token->type != NODE_PIPE)
	{
		if ((token->type == NODE_REDIR_IN
				|| token->type == NODE_REDIR_OUT
				|| token->type == NODE_APPEND
				|| token->type == NODE_HEREDOC)
			&& token->next != NULL)
			last_type = token->type;
		token = token->next;
	}
	return (last_type);
}

t_token_type	detect_the_first_file_in(t_token *token, t_cmd *cmd)
{
	t_token_type	first_type;

	first_type = cmd->type;
	while (token && token->type != NODE_PIPE)
	{
		if ((token->type == NODE_REDIR_IN
				|| token->type == NODE_HEREDOC)
			&& token->next != NULL)
		{
			first_type = token->type;
			break ;
		}
		token = token->next;
	}
	return (first_type);
}
