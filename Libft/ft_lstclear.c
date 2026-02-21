/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 21:17:43 by zyahansa          #+#    #+#             */
/*   Updated: 2025/04/29 17:08:33 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_lstclear(t_env**lst, void (*del)(void *))
{
	t_env	*tmp;
	t_env	*suiv;

	if (!lst || !del)
		return ;
	tmp = *lst;
	while (tmp)
	{
		suiv = tmp->next;
		del(tmp->name);
		free(tmp);
		tmp = suiv;
	}
	*lst = NULL;
}
