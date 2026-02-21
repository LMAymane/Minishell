/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanding_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 23:03:54 by aylamiri          #+#    #+#             */
/*   Updated: 2025/06/16 18:11:33 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_env_value(const char *name, t_env *env)
{
	while (env)
	{
		if (ft_strcmp(env->name, (char *)name) == 0)
			return (env->value);
		env = env->next;
	}
	return (NULL);
}

void	get_status_value(char **result, char **cursor, t_env **env)
{
	char	*status;
	t_env	*tmp;
	char	*new_result;

	tmp = *env;
	while (tmp)
	{
		if (ft_strcmp(tmp->name, "?") == 0)
		{
			tmp->value = ft_itoa(*get_exit_status());
			status = tmp->value;
			break ;
		}
		tmp = tmp->next;
	}
	new_result = ft_strjoin(*result, status);
	*result = new_result;
	(*cursor)++;
}

void	get_var_value(char **result, char **cursor, t_env **env)
{
	int		len;
	char	*var;
	char	*value;
	char	*new_result;
	char	*new;

	len = 0;
	while (ft_isalnum((*cursor)[len]) || (*cursor)[len] == '_')
		len++;
	if (len == 0)
	{
		new_result = ft_strjoin(*result, "$");
		*result = new_result;
		return ;
	}
	var = ft_strndup(*cursor, len);
	value = get_env_value(var, *env);
	if (value)
	{
		new = ft_strjoin(*result, value);
		*result = new;
	}
	*cursor += len;
}

void	join_normal_text(char **result, char **cursor)
{
	char	*text;
	char	*new_result;

	text = ft_strndup(*cursor, 1);
	new_result = ft_strjoin(*result, text);
	*result = new_result;
	(*cursor)++;
}
