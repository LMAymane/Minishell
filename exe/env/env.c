/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:52:16 by zyahansa          #+#    #+#             */
/*   Updated: 2025/06/29 11:32:54 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	env_utils(t_env **head)
{
	char	*buffer;

	buffer = getcwd(NULL, 0);
	ft_lstadd_back(head, ft_lstnew("PWD", ft_strdup(buffer), 0));
	ft_lstadd_back(head, ft_lstnew("OLDPWD", "", 0));
	free(buffer);
	ft_lstadd_back(head, ft_lstnew("SHLVL", ft_strdup("1"), 0));
	ft_lstadd_back(head, ft_lstnew("_", "/usr/bin/env", 0));
	ft_lstadd_back(head, ft_lstnew("PATH", PATH, 1));
	ft_lstadd_back(head, ft_lstnew("?", ft_strdup("0"), 1));
}

t_env	*ft_env(char **env)
{
	t_env	*head;
	int		i;
	int		j;

	i = -1;
	j = 0;
	head = NULL;
	if (env && *env)
	{
		while (env[++i])
			ft_lstadd_back(&head, ft_lstnew(
					substr((env[i]), &j, '='), ft_strdup(env[i] + j + 1), 0));
		ft_lstadd_back(&head, ft_lstnew("?", ft_strdup("0"), 1));
	}
	else
	{
		env_utils(&head);
	}
	return (head);
}
