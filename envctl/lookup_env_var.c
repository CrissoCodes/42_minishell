/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lookup_env_var.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 22:27:05 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/16 20:23:40 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl.h"
#include "libft.h"

t_envvar	*lookup_env_var(char *name, t_hashtable env)
{
	t_list	*key_list;

	if (!ft_strncmp(name, "?", ft_strlen(name)))
		key_list = env[EXITSTAT_VAR];
	else
		key_list = env[hash(name)];
	while (key_list)
	{
		if (!ft_strncmp(((t_envvar *)(key_list->content))->name,
			name, ft_strlen(name)))
			return ((t_envvar *)(key_list->content));
		key_list = key_list->next;
	}
	return (NULL);
}

char	*lookup_env_var_value(char *name, t_hashtable env)
{
	t_envvar	*envvar;

	envvar = lookup_env_var(name, env);
	if (!envvar)
		return (NULL);
	return (envvar->value);
}
