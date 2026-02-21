/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/09 14:50:02 by zyahansa          #+#    #+#             */
/*   Updated: 2025/06/12 16:31:07 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_env	*ft_lstnew(char *name, char *value, int apperence)
{
	t_env	*element;

	element = ft_malloc(sizeof(t_env));
	if (!element)
		return (NULL);
	element->full_path_line = ft_strjoin(ft_strjoin(name, "="), value);
	element->name = name;
	element->value = value;
	element->apperence = apperence;
	element->next = NULL;
	return (element);
}

t_env	*ft_lstnew1(char *name, char *value, int apperence)
{
	t_env	*element;

	element = ft_malloc1(sizeof(t_env));
	if (!element)
		return (NULL);
	element->full_path_line = ft_strjoin1(ft_strjoin1(name, "="), value);
	element->name = name;
	element->value = value;
	element->apperence = apperence;
	element->next = NULL;
	return (element);
}
