/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 11:19:23 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/01 20:06:20 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_numeric(const char *str)
{
	int	i;

	i = 0;
	if (!str || !str[0])
		return (1);
	while (str[i] == ' ' || str[i] == '\t')
		i++;
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (!str[i] || str[i] < '0' || str[i] > '9')
		return (1);
	while (str[i] >= '0' && str[i] <= '9')
		i++;
	while (str[i] == ' ' || str[i] == '\t')
		i++;
	if (str[i])
		return (1);
	return (0);
}

static void	exit_helper(char *cmd)
{
	if (is_numeric(cmd) == 1)
	{
		write(2, "exit: numeric argument required\n", 32);
		set_exit_status(255);
		exit(255);
	}
	else
	{
		set_exit_status(ft_atoi(cmd));
		exit(*get_exit_status());
	}
}

static int	too_many_arg(char **arg)
{
	if (is_numeric(arg[1]) == 1)
	{
		write(2, "exit : numeric argument required\n", 34);
		set_exit_status(255);
		exit(255);
	}
	write(2, "exit: too many arguments\n", 26);
	return (1);
}

void	ft_exit(t_cmd *cmd, int flag, int *status)
{
	int	i;

	i = 0;
	while (cmd->args[i])
		i++;
	if (flag == 0)
		printf("exit\n");
	if (i > 2)
	{
		too_many_arg(cmd->args);
		*status = 1;
		return ;
	}
	else if (i == 2)
		exit_helper(cmd->args[1]);
	else
		exit(*get_exit_status());
}
