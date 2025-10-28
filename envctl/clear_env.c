/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clear_env.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 16:49:08 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/07 19:39:01 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl.h"
#include "libft.h"
#include <stdlib.h>

static void	del_envvar(void *envar)
{
	t_envvar	*var;

	var = (t_envvar *)envar;
	free(var->name);
	free(var->value);
	free(var);
}

void	clear_env(t_hashtable env)
{
	size_t	i;

	i = 0;
	while (i < HASHSIZE)
	{
		ft_lstclear(&env[i], del_envvar);
		i++;
	}
	ft_bzero(env, sizeof(t_hashtable));
}
