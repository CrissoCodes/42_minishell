/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_env.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 15:05:52 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/02 16:28:47 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl.h"

void	print_env(t_hashtable env, bool export_only)
{
	size_t	i;
	t_list	*node;

	i = 0;
	while (i < HASHSIZE)
	{
		node = env[i];
		while (node)
		{
			if (!export_only || ((t_envvar *)(node->content))->export_env)
				ft_printf("%s=%s\n", ((t_envvar *)(node->content))->name,
					((t_envvar *)(node->content))->value);
			node = node->next;
		}
		i++;
	}
}
