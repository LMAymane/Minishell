/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_error.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zahansal <zahansal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 18:49:38 by aylamiri          #+#    #+#             */
/*   Updated: 2025/06/28 12:21:44 by zahansal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	quotes_checker(char *input)
{
	int		i;
	char	flag;

	i = 0;
	flag = 0;
	while (input[i])
	{
		if (input[i] == '\'' || input[i] == '\"')
		{
			if (!flag)
				flag = input[i];
			else if (flag == input[i])
				flag = 0;
		}
		i++;
	}
	return (flag == 0);
}

int	redirection_checker(char *input)
{
	int	s_q;
	int	d_q;

	s_q = 0;
	d_q = 0;
	while (*input)
	{
		quotes_number(*input, &s_q, &d_q);
		if ((!(s_q % 2) && !(d_q % 2)) && (*input == '>' || *input == '<'))
		{
			if (!check_operator(&input))
				return (0);
		}
		else
			input++;
	}
	return (1);
}

int	operators_error_check(char *input)
{
	int	single_q;
	int	double_q;
	int	flag;

	flag = 0;
	single_q = 0;
	double_q = 0;
	if (*input == '|')
		return (0);
	while (*input)
	{
		quotes_number(*input, &single_q, &double_q);
		if (*input == '|' && (!(single_q % 2) && !(double_q % 2)))
		{
			if (flag)
				return (0);
			flag = 1;
		}
		else if (!ft_space(*input))
			flag = 0;
		input++;
	}
	if (flag)
		return (0);
	return (1);
}

int	logical_operators_check(char *input)
{
	int	s_q;
	int	d_q;

	s_q = 0;
	d_q = 0;
	while (*input)
	{
		quotes_number(*input, &s_q, &d_q);
		if ((*input == '|' || *input == '&') && (!(s_q % 2) && !(d_q % 2)))
		{
			if (*input == *(input + 1))
				return (0);
		}
		input++;
	}
	return (1);
}

int	syntax_error_checker(char *input)
{
	if (!quotes_checker(input))
	{
		write(2, "Syntax Error: Unclosed quotes !\n", 33);
		return (0);
	}
	else if (!redirection_checker(input))
	{
		write(2, "Syntax Error: Invalid redirection !\n", 37);
		return (0);
	}
	else if (!operators_error_check(input))
	{
		write(2, "Syntax Error: Operator isn't in the correct place !\n", 53);
		return (0);
	}
	else if (!logical_operators_check(input))
	{
		write(2, "Syntax Error: This is a logical operator !\n", 44);
		return (0);
	}
	return (1);
}
