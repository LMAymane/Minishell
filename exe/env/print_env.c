/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_env.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 15:47:50 by zyahansa          #+#    #+#             */
/*   Updated: 2025/06/29 11:54:28 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	print_env(t_env **head)
{
	t_env	*tmp;

	if (!(*head))
		return (1);
	tmp = *head;
	while (tmp)
	{
		if (tmp->value && tmp->apperence == 0)
			printf("%s=%s\n", tmp->name, tmp->value);
		else if (!tmp->value && tmp->apperence == 0)
			printf("%s\n", tmp->name);
		tmp = tmp->next;
	}
	return (0);
}

static void	print_export(t_env *env)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (tmp->value && tmp->apperence != 1)
			printf("declare -x %s='%s'\n", tmp->name, tmp->value);
		else if (!tmp->value && tmp->apperence != 1)
			printf("declare -x %s\n", tmp->name);
		tmp = tmp->next;
	}
}

static void	swap_value(t_env *currente, t_env *next)
{
	char	*tmp_name;
	char	*tmp_value;
	int		tmp;

	tmp_name = currente->name;
	tmp_value = currente->value;
	tmp = currente->apperence;
	currente->name = next->name;
	currente->value = next->value;
	currente->apperence = next->apperence;
	next->name = tmp_name;
	next->value = tmp_value;
	next->apperence = tmp;
}

void	sort_export(t_env *head)
{
	t_env	*tmp;
	int		list_sorted;

	if (!head)
		return ;
	tmp = head;
	while (1)
	{
		list_sorted = 1;
		tmp = head;
		while (tmp && tmp->next)
		{
			if (ft_strcmp(tmp->name, tmp->next->name) > 0)
			{
				swap_value(tmp, tmp->next);
				list_sorted = 0;
			}
			tmp = tmp->next;
		}
		if (list_sorted)
			break ;
	}
	print_export(head);
}
