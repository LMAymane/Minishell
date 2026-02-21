/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 17:50:08 by zyahansa          #+#    #+#             */
/*   Updated: 2025/06/29 11:16:01 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_check_n(char *flag)
{
	int	i;

	i = 0;
	if (flag[0] == '-')
		i++;
	else
		return (1);
	while (flag[i])
	{
		if (flag[i] != 'n')
			return (1);
		i++;
	}
	if (i == 1)
		return (1);
	return (0);
}

int	ft_echo(char **cmd)
{
	int	index;
	int	flag;

	index = 1;
	flag = 0;
	while (cmd[index] && ft_check_n(cmd[index]) == 0)
	{
		index++;
		flag = 1;
	}
	while (cmd[index])
	{
		write(1, cmd[index], ft_strlen(cmd[index]));
		index++;
		if (cmd[index])
			write(1, " ", 1);
	}
	if (flag == 0)
		write(1, "\n", 1);
	return (0);
}
