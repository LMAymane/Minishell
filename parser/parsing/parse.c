/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/18 00:48:38 by aylamiri          #+#    #+#             */
/*   Updated: 2025/07/01 09:29:10 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_cmd	*parse(char *input, t_env **env)
{
	t_token	*tokens;
	t_cmd	*cmd;
	char	*trimmed_input;

	cmd = NULL;
	trimmed_input = ft_strtrim(input, " \t\n\v\f\r");
	free(input);
	if (!syntax_error_checker(trimmed_input))
		return (NULL);
	tokens = tokenize(trimmed_input, env);
	if (!tokens)
	{
		set_exit_status(44);
		return (NULL);
	}
	cmd = parse_tokens(tokens);
	return (cmd);
}
