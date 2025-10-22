/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_env_var.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 15:51:59 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/02 16:33:53 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl.h"
#include <stdlib.h>

/*
Uses:
	NAME=VALUE : set_env_var(NAME, VALUE, Null, env)
	export NAME=VALUE : set_env_var(NAME, VALUE, True, env)
	export NAME : set_env_var(NAME, Null, True, env)
*/
void	set_env_var(char *name, char *value, bool export_env, t_hashtable env)
{
	t_envvar	*var;
	t_list		*var_lst;

	if (!name)
		return ;
	var = lookup_env_var(name, env);
	if (var)
	{
		if (value)
		{
			free(var->value);
			var->value = ft_strdup(value);					// can fail
		}
		if (export_env)
			var->export_env = true;
	}
	else
	{
		var = (t_envvar *)ft_calloc(1, sizeof(t_envvar));	// can fail
		var->name = ft_strdup(name);						// can fail
		if (value)
			var->value = ft_strdup(value);					// can fail
		var->export_env = export_env;
		var_lst = ft_lstnew(var); 							// can fail
		ft_lstadd_front(&(env[hash(name)]), var_lst);
	}
}
