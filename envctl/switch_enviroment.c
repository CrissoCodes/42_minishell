/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   switch_enviroment.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 14:43:07 by crirodr2          #+#    #+#             */
/*   Updated: 2025/11/10 14:43:07 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "envctl.h"
#include "parsing/ast.h"
#include <stdlib.h>

int	switch_enviroment_variable(t_hashtable env, t_assignment *loc_var)
{
	t_envvar		*ptr;
	t_envvar		bckup;

	bckup.name = loc_var->name;
	bckup.value = loc_var->value;
	bckup.export_env = loc_var->export_env;
	//ft_printf("in - %s : %s : %i\n", bckup.name, bckup.value, bckup.export_env);	// REMOVE
	ptr = lookup_env_var(loc_var->name, env);
	if (ptr)
	{
		//ft_printf("env - %s : %s : %i\n", ptr->name, ptr->value, ptr->export_env);	// REMOVE
		loc_var->value = ft_strdup(ptr->value);							// Can fail
		loc_var->export_env = ptr->export_env;
	}
	else
	{
		loc_var->value = NULL;
		loc_var->export_env = false;
	}
	//if (bckup.value == NULL && bckup.export_env == false)	// export can create VALUE=null but then export_env must be true
		unset_env_var(bckup.name, env);
	if (!(bckup.value == NULL && bckup.export_env == false))
		set_env_var(bckup.name, bckup.value, bckup.export_env, env);	// Can fail
	free(bckup.value);
	return (0);
}

int	switch_enviroment(t_hashtable env, t_list *loc_env)
{
	t_envvar	*ptr;
	t_envvar	bckup;

	while (loc_env)
	{
		if (switch_enviroment_variable(env, (t_assignment *)(loc_env->content)))
			return (1);
		loc_env = loc_env->next;
	}
	return (0);
}
