/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_building_helper.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 11:03:29 by zahansal          #+#    #+#             */
/*   Updated: 2025/06/29 11:49:06 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	built_in_with_redirection(t_cmd *cmd_list, t_env **head)
{
	if (cmd_list->redirect_in[0] || cmd_list->redirect_out[0]
		|| cmd_list->redirect_append[0] || cmd_list->heredoc_num > 0)
	{
		if (redirection(cmd_list) == 0)
			run_built_in(cmd_list, head, 0);
	}
	else
		run_built_in(cmd_list, head, 0);
	return (0);
}
