/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_env_var.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 15:51:59 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/19 21:12:06 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl.h"
#include <stdlib.h>

int	set_env_var(char *name, char *value, bool export_env, t_hashtable env)
{
	t_envvar	*var;
	t_list		*var_lst;

	if (!name)
		return (2);
	var = lookup_env_lst(name, env[hash(name)]);
	if (var)
	{
		if (value)
		{
			free(var->value);
			var->value = ft_strdup(value);					// can fail
			if (!var->value)
				return (1);
		}
		if (export_env)
			var->export_env = true;
	}
	else
	{
		var = (t_envvar *)ft_calloc(1, sizeof(t_envvar));	// can fail
		if (!var)
			return (1);
		var->name = ft_strdup(name);						// can fail
		if (value)
			var->value = ft_strdup(value);					// can fail
		var->export_env = export_env;
		var_lst = ft_lstnew(var);							// can fail
		if (!var->name || (value && !var->value) || !var_lst)
		{
			//free stuff
			return (1);
		}
		ft_lstadd_front(&(env[hash(name)]), var_lst);
	}
}

