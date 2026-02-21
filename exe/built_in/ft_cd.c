/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 11:15:16 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/01 20:03:39 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	update_env(t_env **env, char *name, char *value)
{
	t_env	*tmp;

	tmp = *env;
	if (!name)
		return ;
	while (tmp)
	{
		if (ft_strcmp(tmp->name, name) == 0)
		{
			tmp->value = value;
			return ;
		}
		tmp = tmp->next;
	}
}

static int	handle_cd(char *cwd_pwd, t_env **env)
{
	char	*tmp;

	tmp = ft_strchr(cwd_pwd, '/');
	if (!tmp)
		return (1);
	*tmp = '\0';
	if (chdir(cwd_pwd) != 0)
	{
		perror("cd");
		return (1);
	}
	update_env(env, "PWD", tmp);
	update_env(env, "OLDPWD", tmp);
	return (0);
}

static int	chdir_error(char *dire, char *cwd_pwd, t_env **env)
{
	if (ft_strcmp(dire, "..") == 0)
		return (handle_cd(cwd_pwd, env));
	write(2, "minishell: cd: ", 16);
	write(2, dire, ft_strlen(dire));
	perror(" ");
	return (1);
}

static char	*get_new_pwd(t_env **env)
{
	char	*cwd;
	char	*pwd;
	char	*tmp;
	char	*result;

	cwd = getcwd(NULL, 0);
	if (cwd)
	{
		result = ft_strdup(cwd);
		free(cwd);
		return (result);
	}
	pwd = get_env(env, "PWD");
	if (!pwd)
		return (NULL);
	tmp = ft_strjoin(pwd, "/..");
	return (tmp);
}

int	ft_cd(char **cmd, t_env **env)
{
	char	*cwd_pwd;
	char	*dire;
	char	*new_pwd;

	cwd_pwd = get_oldpwd(env);
	if (!cwd_pwd)
		return (1);
	dire = get_target(env, cmd);
	if (!dire)
		return (1);
	if (chdir(dire) != 0)
		return (chdir_error(dire, cwd_pwd, env));
	update_env(env, "OLDPWD", cwd_pwd);
	new_pwd = get_new_pwd(env);
	if (new_pwd)
		update_env(env, "PWD", new_pwd);
	return (0);
}
