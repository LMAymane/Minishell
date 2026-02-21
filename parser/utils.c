/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/18 02:04:26 by aylamiri          #+#    #+#             */
/*   Updated: 2025/06/16 17:02:16 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	skip_space(char *input, int *i)
{
	if (!input || !i)
		return ;
	while (input[*i] == ' ' || input[*i] == '\t')
		(*i)++;
}

int	check_line(char **line)
{
	char	*ptr;

	ptr = *line;
	if (!line || !*line || !**line)
	{
		free(*line);
		return (0);
	}
	while (*ptr == ' ' || *ptr == '\n' || *ptr == '\t')
		ptr++;
	if (*ptr == '\0')
	{
		free(*line);
		return (0);
	}
	return (1);
}

int	is_operator(char c)
{
	return (c == '>' || c == '<' || c == '|');
}

static size_t	ft_strnlen(const char *s, size_t maxlen)
{
	size_t	len;

	len = 0;
	while (len < maxlen && s[len])
		len++;
	return (len);
}

char	*ft_strndup(const char *s1, size_t n)
{
	size_t	size;
	size_t	i;
	char	*str;

	i = 0;
	size = ft_strnlen(s1, n);
	str = ft_malloc1(size + 1);
	while (i < size)
	{
		str[i] = s1[i];
		i++;
	}
	str[i] = '\0';
	return (str);
}
