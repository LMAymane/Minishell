/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 12:14:17 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/01 20:02:29 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_env(t_env **head, char *name)
{
	t_env	*tmp;

	tmp = *head;
	while (tmp)
	{
		if (ft_strcmp(tmp->name, name) == 0)
		{
			return (tmp->value);
		}
		tmp = tmp->next;
	}
	return (NULL);
}

char	*get_target(t_env **env, char **cmd)
{
	char	*dire;

	if ((!cmd[1]))
	{
		dire = get_env(env, "HOME");
		if (!dire)
		{
			ft_putstr_fd("cd: HOME not set\n", 2);
			return (NULL);
		}
		return (dire);
	}
	return (cmd[1]);
}

static char	*get_oldpwd(t_env **env)
{
	char	*cwd;
	char	*result;
	char	*pwd;

	cwd = getcwd(NULL, 0);
	if (cwd)
	{
		result = ft_strdup(cwd);
		free(cwd);
		return (result);
	}
	pwd = get_env(env, "PWD");
	if (!pwd)
		return (perror("cd"), NULL);
	return (ft_strdup(pwd));
}
