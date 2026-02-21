/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/30 16:14:52 by zyahansa          #+#    #+#             */
/*   Updated: 2025/06/17 18:53:21 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ft_strdup(char *s1)
{
	char		*tab;
	size_t		i;
	size_t		len;

	if (!s1)
		return (NULL);
	len = ft_strlen(s1);
	tab = (char *)ft_malloc(len + 1);
	if (!tab)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		tab[i] = s1[i];
		i++;
	}
	tab[i] = '\0';
	return (tab);
}

char	*ft_strdup1(char *s1)
{
	char		*tab;
	size_t		i;
	size_t		len;

	if (!s1)
		return (NULL);
	len = ft_strlen(s1);
	tab = (char *)ft_malloc1(len + 1);
	if (!tab)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		tab[i] = s1[i];
		i++;
	}
	tab[i] = '\0';
	return (tab);
}
