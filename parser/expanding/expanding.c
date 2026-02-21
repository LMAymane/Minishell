/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanding.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 14:21:33 by aylamiri          #+#    #+#             */
/*   Updated: 2025/06/29 22:48:34 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handle_quotes(char **result, char **cursor, int *in_single,
	int *in_double)
{
	if (**cursor == '\'' && !*in_double)
		*in_single = !*in_single;
	else if (**cursor == '"' && !*in_single)
		*in_double = !*in_double;
	join_normal_text(result, cursor);
}

void	handle_variable(char **result, char **cursor, t_env **env_cpy)
{
	(*cursor)++;
	if (**cursor == '?')
		get_status_value(result, cursor, env_cpy);
	else
		get_var_value(result, cursor, env_cpy);
}

char	*expand_token(char *input, t_env **env_cpy)
{
	char	*result;
	char	*cursor;
	int		in_single_quote;
	int		in_double_quote;

	if (!input)
		return (NULL);
	result = ft_strdup1("");
	cursor = input;
	in_single_quote = 0;
	in_double_quote = 0;
	while (*cursor)
	{
		if ((*cursor == '\'' && !in_double_quote)
			|| (*cursor == '"' && !in_single_quote))
			handle_quotes(&result, &cursor, &in_single_quote, &in_double_quote);
		else if (*cursor == '$' && !in_single_quote)
			handle_variable(&result, &cursor, env_cpy);
		else
			join_normal_text(&result, &cursor);
	}
	return (result);
}
