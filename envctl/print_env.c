/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_env.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 15:05:52 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/26 21:19:29 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl.h"

static void	print_envar_list(t_list	*list, bool export_only)
{
	while (list)
	{
		if (
			(!export_only || ((t_envvar *)(list->content))->export_env)
			&& ((t_envvar *)(list->content))->value != NULL
		)
		{
			ft_printf(
				"%s=%s\n",
				((t_envvar *)(list->content))->name,
				((t_envvar *)(list->content))->value
			);
		}
		list = list->next;
	}
}

static void	do_nothing(void *a)
{
	void	*b;

	b = a;
	a = b;
}

static t_list	*sort_env(t_hashtable env)
{
	size_t	i;
	t_list	*hash_lst;
	t_list	*res_lst;
	t_list	**res_lst_node;
	t_list	*new_node;

	res_lst = NULL;
	i = 0;
	while (i < HASHSIZE)
	{
		hash_lst = env[i];
		while (hash_lst)
		{
			new_node = ft_lstnew(hash_lst->content);
			//if (!new_node)
				// PANIC
			res_lst_node = &res_lst;
			while (*res_lst_node
				&& ft_strncmp(((t_envvar *)((*res_lst_node)->content))->name,
				((t_envvar *)(new_node->content))->name, -1) < 0)
				res_lst_node = &((*res_lst_node)->next);
			ft_lstadd_front(res_lst_node, new_node);
			hash_lst = hash_lst->next;
		}
		i++;
	}
	return (res_lst);
}

void	print_env(t_hashtable env, bool export_only, bool sorted)
{
	size_t	i;
	t_list	*sorted_lst;

	if (sorted)
	{
		sorted_lst = sort_env(env); // Does not work
		print_envar_list(sorted_lst, export_only);
		ft_lstclear(&sorted_lst, do_nothing);
	}
	else
	{
		i = 0;
		while (i < HASHSIZE)
		{
			print_envar_list(env[i], export_only);
			i++;
		}
	}
}
