/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage_collector.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zahansal <zahansal@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 17:10:09 by aylamiri          #+#    #+#             */
/*   Updated: 2025/06/26 17:38:18 by zahansal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static	t_gc_manager	*get_gc(void)
{
	static t_gc_manager	gc_manager = {NULL, NULL};

	return (&gc_manager);
}

void	*ft_malloc1(size_t size)
{
	void			*ptr;
	t_c_gc_node		*node;
	t_gc_manager	*gc;

	gc = get_gc();
	ptr = malloc(size);
	if (!ptr)
		exit(1);
	node = malloc(sizeof(t_c_gc_node));
	if (!node)
	{
		gc_free_all1();
		exit(1);
	}
	node->ptr = ptr;
	node->next = gc->gc_cmd_list;
	gc->gc_cmd_list = node;
	return (ptr);
}

void	*ft_malloc(size_t size)
{
	void			*ptr;
	t_gc_node		*node;
	t_gc_manager	*gc;

	gc = get_gc();
	ptr = malloc(size);
	if (!ptr)
		exit(1);
	node = malloc(sizeof(t_gc_node));
	if (!node)
	{
		gc_free_all();
		exit(1);
	}
	node->ptr = ptr;
	node->next = gc->gc_env_list;
	gc->gc_env_list = node;
	return (ptr);
}

void	gc_free_all1(void)
{
	t_c_gc_node		*current;
	t_c_gc_node		*next;
	t_gc_manager	*gc;

	gc = get_gc();
	current = gc->gc_cmd_list;
	while (current)
	{
		next = current->next;
		if (current->ptr)
			free(current->ptr);
		free(current);
		current = next;
	}
	gc->gc_cmd_list = NULL;
}

void	gc_free_all(void)
{
	t_gc_node		*tmp;
	t_gc_manager	*gc;

	gc = get_gc();
	while (gc->gc_env_list)
	{
		tmp = gc->gc_env_list;
		free(gc->gc_env_list->ptr);
		gc->gc_env_list = gc->gc_env_list->next;
		free(tmp);
	}
}
