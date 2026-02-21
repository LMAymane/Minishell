/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_args.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 17:08:07 by aylamiri          #+#    #+#             */
/*   Updated: 2025/06/16 17:22:22 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	check_condition(t_token *token)
{
	return ((token->type == NODE_REDIR_IN
			|| token->type == NODE_REDIR_OUT
			|| token->type == NODE_APPEND
			|| token->type == NODE_HEREDOC)
		&& (token->next));
}

static int	count_args(t_token *token)
{
	int		count;
	t_token	*current;

	count = 0;
	current = token;
	while (current && current->type != NODE_PIPE)
	{
		if (current->type == NODE_CMD)
			count++;
		else if (check_condition(current))
			current = current->next;
		current = current->next;
	}
	return (count);
}

void	fill_args(t_token *token, t_cmd *cmd)
{
	t_token	*current;
	int		i;
	int		args_count;

	i = 0;
	args_count = count_args(token);
	cmd->args = ft_malloc1(sizeof(char *) * (args_count + 1));
	current = token;
	while (current && current->type != NODE_PIPE)
	{
		if (current->type == NODE_CMD)
		{
			cmd->args[i] = ft_strdup1(current->value);
			i++;
		}
		else if (check_condition(current))
			current = current->next;
		current = current->next;
	}
	cmd->args[i] = NULL;
}
