/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   one_cmd_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/19 12:07:40 by zyahansa          #+#    #+#             */
/*   Updated: 2025/06/29 11:42:39 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	hech_file_executable(char **av)
{
	if (access(av[0], X_OK) != 0)
	{
		write(2, "minishell : ", 10);
		write(2, av[0], ft_strlen(av[0]));
		write(2, " Permission denied\n", 20);
		set_exit_status(126);
		exit(126);
	}
}

void	check_file_isdirec(char **av)
{
	struct stat	file;

	if (stat(av[0], &file) == 0 && (S_ISDIR(file.st_mode)))
	{
		write(2, "minishell : ", 10);
		write(2, av[0], ft_strlen(av[0]));
		write(2, " is a directory\n", 17);
		set_exit_status(126);
		exit(126);
	}
}

void	check_file_exists(char **av)
{
	if (access(av[0], F_OK) != 0)
	{
		write(2, "minishell : ", 10);
		write(2, av[0], ft_strlen(av[0]));
		write(2, " No such file or directory\n", 28);
		set_exit_status(127);
		exit(127);
	}
}

char	*ft_check(char *cmd)
{
	if (access(cmd, X_OK | F_OK) == 0)
		return (cmd);
	write(2, cmd, ft_strlen(cmd));
	perror(" ");
	return (NULL);
}

void	exit_error_one_cmd(char *cmd, char *error_msg)
{
	write(2, "minishell : ", 13);
	write(2, cmd, ft_strlen(cmd));
	write(2, " : ", 4);
	write(2, error_msg, ft_strlen(error_msg));
	write(2, "\n", 2);
}
