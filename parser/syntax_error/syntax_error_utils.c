/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_error_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 18:51:12 by aylamiri          #+#    #+#             */
/*   Updated: 2025/06/04 13:33:49 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	quotes_number(char c, int *s_q, int *d_q)
{
	if (c == '\'')
		(*s_q)++;
	else if (c == '\"')
		(*d_q)++;
}

char	*skip_space_syn(char *input)
{
	while (*input == ' ' || *input == '\t')
		input++;
	return (input);
}

int	ft_space(char a)
{
	return (a == ' ' || a == '\t' || a == '\n'
		|| a == '\v' || a == '\f' || a == '\r');
}

int	check_operator(char **input)
{
	char	*operator;

	operator = *input;
	(*input)++;
	if (*operator == **input)
		(*input)++;
	*input = skip_space_syn(*input);
	if (**input == '\0' || is_operator(**input))
		return (0);
	return (1);
}
