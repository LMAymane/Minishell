/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extract_operator.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/18 02:27:21 by aylamiri          #+#    #+#             */
/*   Updated: 2025/06/03 20:23:37 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	extract_operator(char **input, t_token **tokens)
{
	if (**input == '>')
	{
		if (*(*input + 1) == '>')
		{
			add_token(tokens, new_token(NODE_APPEND, ">>"));
			(*input)++;
		}
		else
			add_token(tokens, new_token(NODE_REDIR_OUT, ">"));
	}
	else if (**input == '<')
	{
		if (*(*input + 1) == '<')
		{
			add_token(tokens, new_token(NODE_HEREDOC, "<<"));
			(*input)++;
		}
		else
			add_token(tokens, new_token(NODE_REDIR_IN, "<"));
	}
	else if (**input == '|')
		add_token(tokens, new_token(NODE_PIPE, "|"));
	(*input)++;
}
