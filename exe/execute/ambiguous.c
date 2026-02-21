/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ambiguous.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 11:40:42 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/01 08:35:56 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ambiguous_checker(char *name)
{
	int	i;

	i = 0;
	if (!name || !*name)
		return (1);
	while (name[i])
	{
		if (name[i] == ' ' || name[i] == '\t' || name[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

void	error_ambiguous(char *name)
{
	(void)name;
	write(2, "minishell ", 11);
	write(2, ": ambiguous redirect\n", 21);
}
