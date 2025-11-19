/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_exit_status_var.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 03:55:00 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/19 21:12:31 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl.h"
#include <stdlib.h>

int	set_exit_status_var(int value, t_hashtable env)
{
	const char	*name = "?";
	t_envvar	*var;
	t_list		*var_lst;

	var = lookup_env_var((char *)name, env);
	if (var)
	{
		free(var->value);
		var->value = ft_itoa(value);
		return ((var->value == NULL));
	}
	else
	{
		var = (t_envvar *)ft_calloc(1, sizeof(t_envvar));	// can fail
		if (!var)
			return (1);
		var->name = ft_strdup(name);						// can fail
		var->value = ft_itoa(value);					// can fail
		var->export_env = false;
		var_lst = ft_lstnew(var);							// can fail
		if (!var->name || !var->value || !var_lst)
		{
			//free stuff
			return (1);
		}
		ft_lstadd_front(&(env[EXITSTAT_VAR]), var_lst);
	}
	return (0);
}
