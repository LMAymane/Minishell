/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_token.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 05:33:27 by aylamiri          #+#    #+#             */
/*   Updated: 2025/06/12 16:30:15 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	*new_token(t_token_type type, char *data)
{
	t_token	*token;

	token = ft_malloc1(sizeof(t_token));
	token->type = type;
	token->value = ft_strdup1(data);
	token->next = NULL;
	return (token);
}

void	add_token(t_token **tokens, t_token *new)
{
	t_token	*last;

	if (!*tokens)
		*tokens = new;
	else
	{
		last = *tokens;
		while (last->next)
			last = last->next;
		last->next = new;
	}
}

void	remove_quotes(char **str)
{
	char	*src;
	char	*dst;
	char	quote_char;
	int		in_quote;

	if (!*str || !**str)
		return ;
	src = *str;
	dst = *str;
	in_quote = 0;
	quote_char = '\0';
	while (*src)
	{
		if ((*src == '\'' || *src == '\"')
			&& (!in_quote || *src == quote_char))
		{
			in_quote = !in_quote;
			if (in_quote)
				quote_char = *src;
			src++;
		}
		else
			*dst++ = *src++;
	}
	*dst = '\0';
}

void	add_token_if_valid(char **start, char **input, t_token **tokens)
{
	char	*word;

	if (*input > *start)
	{
		word = ft_strndup(*start, *input - *start);
		if (!word)
		{
			write(2, "Error: ft_malloc1 failed !!\n", 26);
			return ;
		}
		add_token(tokens, new_token(NODE_CMD, word));
	}
}
