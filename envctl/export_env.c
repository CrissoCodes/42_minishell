/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_env.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 16:00:42 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/07 21:11:38 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl.h"

#include <assert.h> // REMOVE

static char	*sepjoin(char const *s1, char const *s2, char sep)
{
	char	*new;
	size_t	len1;
	size_t	len2;
	size_t	tmp;

	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	new = ft_calloc(len1 + len2 + 1 + 1, sizeof(char));
	if (!new)
		return (NULL);
	tmp = 0;
	while (tmp < len1)
	{
		new[tmp] = s1[tmp];
		tmp++;
	}
	new[tmp] = sep;
	tmp = 0;
	while (tmp < len2)
	{
		new[len1 + tmp + 1] = s2[tmp];
		tmp++;
	}
	new[len1 + len2 + 1] = '\0';
	return (new);
}

static size_t	get_export_len(t_hashtable env)
{
	size_t	size;
	size_t	i;
	t_list	*node;

	size = 0;
	node = env[TMP_VAR];
	while (node)
	{
		size++;
		node = node->next;
	}
	i = 0;
	while (i < HASHSIZE)
	{
		node = env[i];
		while (node)
		{
			if (((t_envvar *)(node->content))->export_env
				&& ((t_envvar *)(node->content))->value
				&& !lookup_tmp_var(((t_envvar *)(node->content))->name, env))
				size++;
			node = node->next;
		}
		i++;
	}
	return (size);
}

static void	helper_export(char	**export, t_list *node, size_t *explen)
{
	while (node)
	{
		export[(*explen)--] = sepjoin(((t_envvar *)(node->content))->name,
				((t_envvar *)(node->content))->value, '=');	// can fail
		node = node->next;
	}
}

char	**export_env(t_hashtable env)
{
	size_t	i;
	t_list	*node;
	char	**export;
	size_t	explen;

	explen = get_export_len(env);
	export = (char **)ft_calloc(explen + 1, sizeof(char *));	// can fail
	export[explen--] = NULL;
	helper_export(export, env[TMP_VAR], &explen);
	i = 0;
	while (i < HASHSIZE)
	{
		node = env[i];
		while (node)
		{
			if (((t_envvar *)(node->content))->export_env
				&& ((t_envvar *)(node->content))->value
				&& !lookup_tmp_var(((t_envvar *)(node->content))->name, env))
				export[explen--] = sepjoin(((t_envvar *)(node->content))->name,
						((t_envvar *)(node->content))->value, '=');	// can fail
			node = node->next;
		}
		i++;
	}
	assert(explen == (size_t) -1); // REMOVE
	return (export);
}
