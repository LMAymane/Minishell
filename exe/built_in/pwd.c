/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 11:19:34 by zyahansa          #+#    #+#             */
/*   Updated: 2025/06/29 12:12:23 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_pwd(t_env **head)
{
	char	*buffer;

	buffer = getcwd(NULL, 0);
	if (!buffer)
	{
		buffer = get_env(head, "PWD");
		if (!buffer)
		{
			perror("pwd");
			return (1);
		}
		write(1, buffer, ft_strlen(buffer));
		write(1, "\n", 1);
		return (0);
	}
	write(1, buffer, ft_strlen(buffer));
	write(1, "\n", 1);
	free(buffer);
	return (0);
}
