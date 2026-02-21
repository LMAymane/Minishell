/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extract_word.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aylamiri <aylamiri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/18 03:29:28 by aylamiri          #+#    #+#             */
/*   Updated: 2025/06/30 23:01:39 by aylamiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_assignment(char *str)
{
	int	i;

	i = 0;
	if (!str || !ft_isalpha(str[0]) || str[0] == '=')
		return (0);
	while (str[i] && (ft_isalnum(str[i]) || str[i] == '_'))
		i++;
	if ((str[i] == '=' || (str[i] == '+' && str[i + 1] == '=')) && i > 0)
		return (1);
	return (0);
}

static void	split_values_helper(char **expand, char **split_v, t_token **tok)
{
	int	i;
	int	count;

	count = 0;
	i = 0;
	split_v = ft_split_string_by_whitespace(*expand, &count);
	while (i < count)
	{
		add_token(tok, new_token(NODE_CMD, ft_strdup1(split_v[i])));
		i++;
	}
}

static int	should_split_words(char *original, char *expanded)
{
	if (is_assignment(original))
		return (0);
	if (!contains_whitespace(expanded))
		return (0);
	if (is_entirely_quoted(original))
		return (0);
	if (ft_strchr(original, '\'') || ft_strchr(original, '"'))
		return (contains_unquoted_variables(original));
	return (1);
}

void	expand_and_add_token(char *begin, char *in, t_token **tok, t_env **env)
{
	char	*tmp;
	char	*expanded;
	char	**split_values;
	int		is_after_redir;

	split_values = NULL;
	tmp = ft_strndup(begin, in - begin);
	expanded = expand_token(tmp, env);
	is_after_redir = is_after_redirection_token(*tok);
	if (!expanded || !*expanded)
	{
		if (is_after_redir)
			add_token(tok, new_token(NODE_CMD, ft_strdup1("")));
		set_exit_status(0);
		return ;
	}
	remove_quotes(&expanded);
	if (should_split_words(tmp, expanded))
		split_values_helper(&expanded, split_values, tok);
	else
		add_token(tok, new_token(NODE_CMD, expanded));
}

void	extract_word(char **input, t_token **tokens, t_env **env)
{
	char	*start;
	int		in_quote;
	char	quote_char;
	int		is_after_heredoc;

	start = *input;
	is_after_heredoc = is_after_heredoc_token(*tokens);
	in_quote = 0;
	quote_char = '\0';
	while (**input)
	{
		quotes_status(**input, &in_quote, &quote_char);
		if (!in_quote && ft_strchr(" \t\n><|", **input))
			break ;
		(*input)++;
	}
	if (*input > start)
	{
		if (is_after_heredoc)
			add_heredoc_delimeter(start, *input, tokens);
		else
			expand_and_add_token(start, *input, tokens, env);
	}
}
