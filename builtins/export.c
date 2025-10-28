/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 20:37:06 by crirodr2          #+#    #+#             */
/*   Updated: 2025/10/23 18:13:00 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
Use:
	NAME=VALUE : set_env_var(NAME, VALUE, Null, env)
	export NAME=VALUE : set_env_var(NAME, VALUE, True, env)
	export NAME : set_env_var(NAME, Null, True, env)
	@param
*/

#include "envctl/envctl.h"
#include <stdbool.h>
#include <stdlib.h>

/*
*	@param <argument> Either a NULL pointer or a "NAME" or "NAME=VALUE" string
*/
void	export_cmd(char *argument, t_hashtable env)
{
	char	*ptr;
	char	*name;
	char	*value;

	if (!argument)
	{
		// print the fucking env ALPHABETICALLY
		print_env(env, true, true);
		return ;
	}
	ptr = ft_strchr(argument, '=');
	if (ptr)
	{
		name = ft_substr(argument, 0, ptr - argument);		// can fail
		value = ft_strdup(ptr + 1);							// can fail
	}
	else
	{
		name = ft_strdup(argument);							// can fail
		value = NULL;
	}
	set_env_var(name, value, true, env);
	free(name);
	free(value);
}
