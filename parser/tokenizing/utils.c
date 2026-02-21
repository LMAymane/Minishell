/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 21:37:15 by aylamiri          #+#    #+#             */
/*   Updated: 2025/07/01 09:34:40 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_after_heredoc_token(t_token *tokens)
{
	t_token	*current;

	current = tokens;
	if (!current)
		return (0);
	while (current->next)
		current = current->next;
	return (current->type == NODE_HEREDOC);
}

int	is_after_redirection_token(t_token *tokens)
{
	t_token	*current;

	current = tokens;
	if (!current)
		return (0);
	while (current->next)
		current = current->next;
	return (current->type == NODE_REDIR_OUT
		|| current->type == NODE_REDIR_IN
		|| current->type == NODE_APPEND
		|| current->type == NODE_HEREDOC);
}

int	is_delimiter_quoted(char *str)
{
	int	len;

	if (!str)
		return (0);
	len = strlen(str);
	if (len < 2)
		return (0);
	if (str[0] == '\"' && str[len - 1] == '\"')
		return (1);
	if (str[0] == '\'' && str[len - 1] == '\'')
		return (1);
	return (0);
}

void	add_heredoc_delimeter(char *begin, char *end, t_token **tokens)
{
	char	*delimiter;

	(*tokens)->flag = 0;
	delimiter = ft_strndup(begin, end - begin);
	if (is_delimiter_quoted(delimiter))
		(*tokens)->flag = 1;
	remove_quotes(&delimiter);
	add_token(tokens, new_token(NODE_HEREDOC_DELIMITER, delimiter));
}
