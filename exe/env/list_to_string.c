/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list_to_string.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zahansal <zahansal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 10:10:43 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/01 15:18:23 by zahansal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**list_to_string(t_env **env)
{
	char	*temp;
	char	**holder;
	char	*full_path;
	int		i;

	if (!env || !*env)
		return (NULL);
	holder = ft_malloc(sizeof(char *) * (ft_lstsize(env)));
	i = 0;
	while (*env)
	{
		if ((*env)->name && ft_strcmp((*env)->name, "?") != 0)
		{
			temp = ft_strjoin((*env)->name, "=");
			if ((*env)->value)
				full_path = ft_strjoin(temp, (*env)->value);
			else
				full_path = ft_strjoin(temp, "");
			holder[i] = ft_strdup(full_path);
			i++;
		}
		(*env) = (*env)->next;
	}
	holder[i] = NULL;
	return (holder);
}
