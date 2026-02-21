/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zahansal <zahansal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 11:20:27 by zyahansa          #+#    #+#             */
/*   Updated: 2025/07/01 15:15:14 by zahansal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	print_error(char *str)
{
	write(2, "export: '", 9);
	write(2, str, ft_strlen(str));
	write(2, "' : not a valid identifier\n", 28);
	return (1);
}

int	variable_helper(char *name, char *value, t_env **env)
{
	t_env	*tmp;

	tmp = *env;
	while (tmp)
	{
		if (ft_strcmp(name, "_") == 0)
			return (0);
		if (ft_strcmp(name, tmp->name) == 0)
		{
			if (value)
			{
				tmp->value = ft_strdup(value);
				tmp->apperence = 0;
				return (0);
			}
			else
			{
				tmp->apperence = 0;
				return (0);
			}
		}
		tmp = tmp->next;
	}
	ft_lstadd_back(env, ft_lstnew(name, value, 0));
	return (0);
}

static void	update_value(t_env *tmp, char *value)
{
	char	*tmp_value;

	tmp_value = ft_strjoin(tmp->value, value);
	tmp->value = tmp_value;
	tmp->apperence = 0;
}

void	variable_helper2(char *name, char *value, t_env **env, int *flags)
{
	t_env	*tmp;

	tmp = *env;
	while (tmp)
	{
		if (ft_strcmp(name, tmp->name) == 0)
		{
			*flags = 1;
			if (ft_strcmp(name, "_") == 0)
				return ;
			if (tmp->value)
			{
				update_value(tmp, value);
				return ;
			}
			else if (!tmp->value)
			{
				tmp->value = ft_strdup(value);
				tmp->apperence = 0;
				return ;
			}
		}
		tmp = tmp->next;
	}
}
