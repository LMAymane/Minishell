/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zyahansa <zyahansa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 17:50:08 by zyahansa          #+#    #+#             */
/*   Updated: 2025/06/29 11:22:46 by zyahansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_valid_name(char *str, char *s)
{
	int	i;

	i = 0;
	if (!str)
		return (1);
	if (ft_isdigit(str[0]) || str[0] == '\0')
		return (print_error(s));
	while (str[i])
	{
		if (ft_isalnum(str[i]) == 0 && str[i] != '_' )
			return (print_error(s));
		i++;
	}
	return (0);
}

static int	append(char *s)
{
	int	i;

	i = 0;
	if (!s)
		return (1);
	while (s[i] && s[i + 1])
	{
		if ((s[i] == '+' && s[i + 1] == '='))
			return (0);
		i++;
	}
	return (1);
}

static int	add_variable(t_env **env, char *s)
{
	int		i;
	char	*name;
	char	*value;
	int		flags;

	flags = 0;
	if (!s[0])
		return (1);
	i = 0;
	name = substr(s, &i, '+');
	value = ft_strdup(s + i + 2);
	if (!value)
		value = ft_strdup("");
	if (is_valid_name(name, s) == 1)
		return (1);
	variable_helper2(name, value, env, &flags);
	if (flags == 0)
		ft_lstadd_back(env, ft_lstnew(name, value, 0));
	return (0);
}

static int	make_variable(t_env **env, char *s)
{
	char	*name;
	int		i;
	char	*value;

	if (!s[0])
		return (print_error(""), (1));
	i = 0;
	if (ft_strchr(s, '='))
	{
		name = substr(s, &i, '=');
		value = ft_strdup(s + i + 1);
		if (!value)
			value = ft_strdup("");
	}
	else
	{
		name = ft_strdup(s);
		value = NULL;
	}
	if (is_valid_name(name, s) == 1)
		return (1);
	return (variable_helper(name, value, env), 0);
}

int	ft_export(t_cmd *cmd, t_env **env)
{
	t_cmd	*tmp;
	int		i;
	int		status;

	tmp = cmd;
	status = 0;
	if (!tmp->args[1])
		sort_export(*env);
	else
	{
		i = 1;
		while (tmp->args[i])
		{
			if (append(tmp->args[i]) == 0)
				status += add_variable(env, tmp->args[i]);
			else
				status += make_variable(env, tmp->args[i]);
			i++;
		}
	}
	if (status >= 1)
		return (1);
	return (0);
}
