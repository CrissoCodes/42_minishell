/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_tmp_var.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 02:55:46 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/16 02:55:46 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl.h"
#include <stdlib.h>

void	set_tmp_var(char *name, char *value, t_hashtable env)
{
	t_envvar	*var;
	t_list		*var_lst;

	if (!name)
		return ;
	var = lookup_tmp_var(name, env);
	if (var)
	{
		if (value)
		{
			free(var->value);
			var->value = ft_strdup(value);					// can fail
		}
		var->export_env = true;
	}
	else
	{
		var = (t_envvar *)ft_calloc(1, sizeof(t_envvar));	// can fail
		var->name = ft_strdup(name);						// can fail
		if (value)
			var->value = ft_strdup(value);					// can fail
		var->export_env = true;
		var_lst = ft_lstnew(var);							// can fail
		ft_lstadd_front(&(env[TMP_VAR]), var_lst);
	}
}
