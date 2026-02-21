/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 17:05:23 by aylamiri          #+#    #+#             */
/*   Updated: 2025/07/01 09:29:41 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	*tokenize(char *input, t_env **env)
{
	t_token	*tokens;
	int		i;

	tokens = NULL;
	i = 0;
	while (*input)
	{
		while (*input && ft_strchr(" \t\n", *input))
			input++;
		if (is_operator(input[i]))
			extract_operator(&input, &tokens);
		else
			extract_word(&input, &tokens, env);
	}
	return (tokens);
}
