/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   count_redirections.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 18:01:17 by aylamiri          #+#    #+#             */
/*   Updated: 2025/06/16 18:01:50 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_redirections(t_token *token, t_token_type type)
{
	int		counter;
	t_token	*current;

	counter = 0;
	current = token;
	while (current && current->type != NODE_PIPE)
	{
		if (current->type == type)
			counter++;
		current = current->next;
	}
	return (counter);
}
