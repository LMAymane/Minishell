/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 18:15:18 by zyahansa          #+#    #+#             */
/*   Updated: 2025/06/29 12:10:43 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	print_error_unset(char *s)
{
	write(2, "unset: ", 8);
	write(2, s, ft_strlen(s));
	write(2, " : not a valid identifier\n", 27);
}

static int	is_valid(char *var)
{
	int	i;

	i = 0;
	if (var[0] >= '0' && var[0] <= '9')
	{
		print_error_unset(var);
		return (0);
	}
	while (var[i])
	{
		if (!((var[i] >= 'a' && var[i] <= 'z')
				|| ((var[i] >= 'A' && var[i] <= 'Z'))
				|| (var[i] >= '0' && var[i] <= '9')
				|| (var[i] == '_')))
		{
			print_error(var);
			return (1);
		}
		i++;
	}
	return (0);
}

static void	unset_helper(char *cmd, t_env **head)
{
	t_env	*tmp;
	t_env	*prev;

	tmp = *head;
	prev = NULL;
	while (tmp)
	{
		if (ft_strcmp(tmp->name, cmd) == 0)
		{
			if (prev)
				prev->next = tmp->next;
			else
				*head = tmp->next;
			break ;
		}
		prev = tmp;
		tmp = tmp->next;
	}
}

void	ft_unset(char **cmd, t_env **head)
{
	int	i;

	i = 1;
	if (!cmd || !head || !*head)
		return ;
	while (cmd[i])
	{
		if (is_valid(cmd[i]) == 0)
			unset_helper(cmd[i], head);
		i++;
	}
}
