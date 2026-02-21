/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   one_cmd.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 17:24:21 by zyahansa          #+#    #+#             */
/*   Updated: 2025/06/29 11:43:45 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	exit_1(void)
{
	set_exit_status(1);
	exit(1);
}

static void	exe_cmd_utils(char **new_av, char **env)
{
	char	*path;

	path = get_path_line(new_av[0], env);
	if (path)
	{
		execve(path, new_av, env);
	}
	set_exit_status(127);
	exit(127);
}

char	*get_path(char **holder, char *cmd)
{
	int		i;
	char	*cmd_path;
	char	*tmp;

	i = 0;
	if (!cmd)
		exit_1();
	if (ft_strchr(cmd, '/'))
		return (ft_check(cmd));
	while (holder[i])
	{
		tmp = ft_strjoin(holder[i], "/");
		if (!tmp)
			return (NULL);
		cmd_path = ft_strjoin(tmp, cmd);
		if (!cmd_path)
			exit_1();
		if (access(cmd_path, X_OK | F_OK) == 0)
			return (cmd_path);
		i++;
	}
	return (NULL);
}

char	*get_path_line(char *cmd, char **env)
{
	int		i;
	char	**holder;
	char	*path;

	i = -1;
	holder = NULL;
	while (env[++i])
	{
		if (ft_strncmp(env[i], "PATH=", 5) == 0)
		{
			holder = ft_split(env[i] + 5, ':');
			break ;
		}
	}
	if (!holder)
	{
		if (access(cmd, X_OK | F_OK) == 0)
			return (ft_strdup(cmd));
		exit_error_one_cmd(cmd, "path not found");
		return (NULL);
	}
	path = get_path(holder, cmd);
	if (!path || ft_strcmp(cmd, "") == 0)
		exit_error_one_cmd(cmd, "command not found");
	return (path);
}

void	exe_cmd(char **av, char **env)
{
	if (!av[0])
	{
		set_exit_status(0);
		exit(0);
	}
	if (ft_strchr(av[0], '/'))
	{
		check_file_exists(av);
		check_file_isdirec(av);
		hech_file_executable(av);
		execve(av[0], av, env);
		perror("minishell");
		exit(126);
	}
	else
		exe_cmd_utils(av, env);
}
