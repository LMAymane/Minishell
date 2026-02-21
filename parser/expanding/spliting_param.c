/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   spliting_param.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:11:14 by aylamiri          #+#    #+#             */
/*   Updated: 2025/06/17 18:50:16 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*skip_whitespace(char *str)
{
	while (*str && (*str == ' ' || *str == '\t' || *str == '\n'))
		str++;
	return (str);
}

static char	*find_word_end(char *str)
{
	while (*str && *str != ' ' && *str != '\t' && *str != '\n')
		str++;
	return (str);
}

static size_t	count_words(char *str)
{
	size_t	count;
	char	*current;

	if (!str)
		return (0);
	count = 0;
	current = skip_whitespace(str);
	while (*current)
	{
		count++;
		current = find_word_end(current);
		current = skip_whitespace(current);
	}
	return (count);
}

static void	fill_words(char **result, char *current, int word_count)
{
	int		i;
	char	*word_start;
	char	*word_end;

	i = 0;
	while (*current && i < word_count)
	{
		word_start = current;
		word_end = find_word_end(current);
		result[i] = ft_strndup(word_start, word_end - word_start);
		i++;
		current = skip_whitespace(word_end);
	}
	result[i] = NULL;
}

char	**ft_split_string_by_whitespace(char *str, int *count)
{
	char	**result;
	char	*current;
	int		word_count;

	if (!str || !count)
		return (NULL);
	word_count = count_words(str);
	*count = word_count;
	if (word_count == 0)
		return (NULL);
	result = ft_malloc1(sizeof(char *) * (word_count + 1));
	current = skip_whitespace(str);
	fill_words(result, current, word_count);
	return (result);
}
